/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       statcom.c
 *@author     wenjunf
 *@date       2024.05.13
 *@brief      脉冲板-阀控接口移植-宽频震荡低成本控制器接口
 *@par        History
 *Date        Version   Author     Description
 *2024.05.13  1.0       wenjunf    初始版本
 *2024.07.10  2.0       wenjunf    代码整理
 *2025.03.31  3.0       jinyangh   example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "statcom.h"

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// 扩展高速光口配置数据
#ifdef CORE_R5F1
sw_cfg_chk_t sw1_cfg_all = {0u};
#endif
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
#ifdef CORE_R5F1
void sw_set_cfg(sw_cfg_t *cfg_data)
{
    cfg_data->frame_head   = CPU_TO_FPGA;
    cfg_data->train_id     = FAST_B_TRAIN;
    cfg_data->cfg_len      = sizeof(CAparamTyp_t) + sizeof(PUCfgTyp_t);
    cfg_data->ctrl_fbk_len = sizeof(SWFbkTyp_t) - sizeof(HeadFbkTyp_t);

    uint32_t *data      = (uint32_t *)cfg_data;
    uint32_t  check_sum = 0;
    for (int i = 0; i < sizeof(*cfg_data) / 4 - 1; ++i)
    {
        check_sum += data[i];
    }
    cfg_data->SWCfg_AddSum = check_sum;

    memcpy(&sw1_cfg_all.cfg_data, cfg_data, sizeof(*cfg_data));
}

uint32_t sw_get_cfg(sw_cfg_t *cfg_data)
{
    memcpy(cfg_data, &sw1_cfg_all.cfg_data_bak, sizeof(*cfg_data));
    return sw1_cfg_all.cfg_state;
}

void sw_pcie_send_cfg(void)
{
    int32_t retVal;
    if (sw1_cfg_all.cfg_data.frame_head == CPU_TO_FPGA)
    {
        // 表示应用已搭建脉冲箱配置算法块，底层才进行配置过程
        retVal =
            pcie_send_cfg_use_cpu(&sw1_cfg_all.cfg_data, &sw1_cfg_all.cfg_data_bak, SW1_CFG_ADDR, sizeof(sw_cfg_t));
        if (UDMA_SOK != retVal)
        {
            sw1_cfg_all.cfg_state = 0;
            STATCOM_log("[R1] [Error] send SW1 init failed!!\n");
        }
        else
        {
            sw1_cfg_all.cfg_state = 1;
            STATCOM_log("[R1] [Success] send SW1 init OK!!\n");
        }
    }
}

/**
 * @brief 构造脉冲箱下行数据车厢并填充相关数据
 *
 * @param tx_cfg 下行列车配置结构体指针
 * @param gps_car_header GPS信息头
 * @param pPcieCmdPtr PCIe命令结构体指针
 */
void sw_build_tx_car(train_tx_t *tx_cfg, train_rx_t *train_cfg, uint8_t tx_irq_num, pcie_cmd_ptr_t *pPcieCmdPtr)
{
    car_tx_t   *b_car;
    gps_info_t *gps_info_p = NULL;
    uint32_t    check_sum;
    uint16_t    length;
    uint32_t   *sum_data;

    // 脉冲箱下行数据进快速1号大车厢
    uint16_t sw_car_length = CAR_HEADER_LEN + 4 + sizeof(SWCmdTyp_t);
    train_tx_get_buff(tx_cfg, CAR_TYPE_B, &b_car);

    if (b_car != NULL)
    {
        //        memset(b_car, 0u, sw_car_length);
        b_car->fream_head = CPU_TO_FPGA;
        b_car->port_frame_cnt++;
        b_car->msg_type           = FRAME_TYPE_SW;
        b_car->irq_num            = tx_irq_num;
        b_car->send_mode1         = 1;                   // 立即发送
        b_car->send_mode2         = 0;                   // 触发发送
        b_car->length             = sizeof(SWCmdTyp_t);  // 脉冲箱下行数据固定长度:140字节
        b_car->solt1_port_bit_map = 0x1 << 10;           // SW1跟外部机箱硬件端子号绑定

        gps_info_p = (gps_info_t *)(&(b_car->payload) + sizeof(broadcast_cmd_t));
#if 0
        gps_info_p->Day = train_cfg->header->gps_day;
        gps_info_p->Hour = train_cfg->header->gps_hr;
        gps_info_p->Min = train_cfg->header->gps_mn;
        gps_info_p->Sec = train_cfg->header->gps_s;
        gps_info_p->us_Sec = train_cfg->header->gps_us;
#else
        gps_info_p->Year   = 2025;  // 后续需要修改索引车字段
        gps_info_p->Day    = 135;   // 2025.5.15
        gps_info_p->Hour   = 13;
        gps_info_p->Min    = 26;
        gps_info_p->Sec    = 10;
        gps_info_p->us_Sec = 200;
#endif
        pPcieCmdPtr->sw_payload                      = &b_car->payload;
        tx_cfg->car_len_b[tx_cfg->write_index_b - 1] = sw_car_length;

        // 计算脉冲箱列车头32字节的加和校验
        check_sum = 0;
        length    = CAR_HEADER_LEN / 4;
        sum_data  = (uint32_t *)b_car;
        for (int k = 0; k < length; ++k)
        {
            check_sum += sum_data[k];
        }
        pPcieCmdPtr->sw_car_head_sum = check_sum;
    }
}

/**
 * @brief 计算脉冲箱下行数据的应用加和校验及列车总加和校验
 *
 * @param pPcieCmdPtr PCIe命令结构体指针，包含待校验的数据
 */
void sw_calc_checksum(pcie_cmd_ptr_t *pPcieCmdPtr)
{
    if (pPcieCmdPtr->sw_payload != NULL)
    {
        uint32_t  check_sum;
        uint16_t  length;
        uint32_t *sum_data = (uint32_t *)pPcieCmdPtr->sw_payload;

        // 应用数据长度（单位：4字节）
        length = sizeof(SWCmdTyp_t) / 4 - 1;

        // 计算应用数据加和校验
        check_sum = 0;
        for (int i = 0; i < length; ++i)
        {
            check_sum += sum_data[i];
        }

        // 填入应用数据加和校验
        sum_data[length] = check_sum;

        // 填入列车总加和校验
        sum_data[length + 1] = pPcieCmdPtr->sw_car_head_sum + check_sum * 2;
    }
}
#endif

/**
 * @brief 解析SW类型数据帧
 * @param car 指向接收车厢数据的指针
 * @param train_cfg 指向列车接收配置的指针
 * @param i 当前处理的车厢索引
 */
void parse_sw_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i)
{
    register uint32_t *sum_data  = NULL;
    register uint32_t  check_sum = 0;
    register uint16_t  length    = 0;

    check_sum = 0;
    sum_data  = (uint32_t *)(&car[i]->payload + 4);
    length    = (sizeof(SWFbkTyp_t) - sizeof(HeadFbkTyp_t)) / 4 - 1;
    for (register uint32_t k = 0; k < length; ++k)
    {
        check_sum += sum_data[k];
    }
    if (check_sum == sum_data[length])
    {
        /**
         * 检帧计数是否丢帧
         * 过零点编译器自动扩大位宽，需要强转数据类型保证位宽正确，让计数值归零
         */
        if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_sw_frame_cnt + 1))
        {
            // 丢帧
            g_pcie_fbk_ptr.sw_payload = &car[i]->payload;
            g_pcie_fbk_ptr.sw_diag_info.lost_frm_cnt++;
            g_pcie_fbk_ptr.sw_diag_info.time_tag   = car[i]->time_cnt;
            g_pcie_fbk_ptr.sw_diag_info.data_valid = 0;
        }
        else
        {
            g_pcie_fbk_ptr.sw_payload              = &car[i]->payload;
            g_pcie_fbk_ptr.sw_diag_info.time_tag   = car[i]->time_cnt;
            g_pcie_fbk_ptr.sw_diag_info.data_valid = 1;
            g_pcie_fbk_ptr.sw_diag_info.data_oks++;
        }
        train_cfg->pre_sw_frame_cnt = car[i]->port_frame_cnt;
    }
    else
    {
        // 应用负载加和校验错误
        g_pcie_fbk_ptr.sw_payload              = NULL;
        g_pcie_fbk_ptr.sw_diag_info.time_tag   = car[i]->time_cnt;
        g_pcie_fbk_ptr.sw_diag_info.data_valid = 0;
        g_pcie_fbk_ptr.sw_diag_info.app_sum_errs++;
    }
}

/**
 * @brief 处理SW类型数据的车厢加和校验错误
 */
void handle_sw_car_sum_error(void)
{
    g_pcie_fbk_ptr.sw_diag_info.car_sum_errs++;
    g_pcie_fbk_ptr.sw_diag_info.data_valid = 0;
}

/**
 * @brief 处理SW类型数据的索引车加和校验错误
 */
void handle_sw_header_sum_error(void)
{
    g_pcie_fbk_ptr.sw_diag_info.head_sum_errs++;
    g_pcie_fbk_ptr.sw_diag_info.data_valid = 0;
    g_pcie_fbk_ptr.sw_payload              = NULL;
}

uint8_t *sw_send_cmd(void)
{
    return g_pcie_cmd_ptr.sw_payload;
}

uint8_t *sw_recv_fbk(void)
{
    return g_pcie_fbk_ptr.sw_payload;
}

diag_info_t *get_sw_diag_info(void)
{
    return &g_pcie_fbk_ptr.sw_diag_info;
}