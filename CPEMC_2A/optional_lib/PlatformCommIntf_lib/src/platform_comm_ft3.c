/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_ft3.c
 *@author     jinyangh
 *@date       2026.03.04
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.03.04  1.0       jinyangh    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "platform_comm_ft3.h"
#include "spi_fpga.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// spi接口配置
// 配置下发由R5F1核负责
#ifdef CORE_R5F1
ft3_tx_ctrl_t    ft3_tx_cfg_ctrl                 = {0};
spi_ft3_cfg_chk_t spi_ft3_tx_cfg_all[FT3_TX_PORT_NUM];
spi_ft3_cfg_chk_t spi_ft3_rx_cfg_all[FT3_RX_PORT_NUM];
uint32_t                 spi_ft3_tx_ch_bit_map = 0;
uint32_t                 spi_ft3_rx_ch_bit_map = 0;
#endif
uint32_t                 ft3_car_pos = 0;
// 接收共享给R2,R3核访问
ft3_rx_ctrl_t ft3_rx_cfg_ctrl = {0};
// 设为共享内存,R2,R3核也可访问
ft3_rx_shm_cfg_t g_ft3_rx_shm_cfg __attribute__((section(".ft3_rx_cfg_shm"))) = {0};

static train_rx_t *ft3_recv_train_cfg[FT3_RX_PORT_NUM] = {NULL};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * @brief 将传入的端口号映射为底层真正的端口号
 * @param src_port 端口号：1-32, 对应实际面板丝印端口号
 * @return 底层真正的端口号ID
 */
uint8_t platform_comm_ft3_get_true_portid(uint8_t src_port)
{
    if (src_port < 1 || src_port > 32)
    {
        return 0;
    }
    return src_port - 1;
}

#ifdef CORE_R5F1
/**
 * @brief 智能终端/合并单元底层编码实现应用层配置FT3端口
 * @param is_tx 1为发送，0为接收
 * @param src_port 端口号：1-32, 对应实际面板丝印端口号
 * @param p_ft3_app_cfg 配置参数
 * @return 无
 */
void platform_comm_ft3_spi_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg)
{
    spi_ft3_cfg_t *cfg_data;
    uint8_t        errcode = CFG_INIT_VAL;
    static uint32_t ft3_cfg_cnt = 0;

    if (src_port < 1 || src_port > 32 || p_ft3_app_cfg == NULL)
    {
        return;
    }

    src_port = platform_comm_ft3_get_true_portid(src_port);

    if (is_tx)
    {
        spi_ft3_tx_ch_bit_map |= (1 << src_port);
        cfg_data = &spi_ft3_tx_cfg_all[src_port].cfg_data;
    }
    else
    {
        spi_ft3_rx_ch_bit_map |= (1 << src_port);
        cfg_data = &spi_ft3_rx_cfg_all[src_port].cfg_data;
    }

    ft3_cfg_cnt++;
    if (ft3_cfg_cnt <= 12)
    {
        cfg_data->train_id = FAST_S_TRAIN;  // FT3端口通常设为快速小列车
    }
    else
    {
        cfg_data->train_id = EXP_TRAIN;  // 底板FT3端口为FT3双收, 设为特快列车
    }
    cfg_data->FT3Type                             = p_ft3_app_cfg->FT3Type;
    cfg_data->blk_num                             = p_ft3_app_cfg->blk_num;
    cfg_data->last_blk_len                        = p_ft3_app_cfg->last_blk_len;
    cfg_data->max_time_out                        = p_ft3_app_cfg->max_time_out;
    cfg_data->comm_t_set                          = p_ft3_app_cfg->comm_t_set;
    cfg_data->bps_div                             = p_ft3_app_cfg->bps_div;
    cfg_data->pol_commdis.bits.polset             = p_ft3_app_cfg->polset;
    cfg_data->pol_commdis.bits.unlock_com_err_dis = p_ft3_app_cfg->unlock_com_err_dis;
    cfg_data->monitor_mode                        = p_ft3_app_cfg->monitor_mode;
    cfg_data->monitor_samp_slow_mode              = p_ft3_app_cfg->monitor_samp_slow_mode;
    cfg_data->monitor_samp_slow_point             = p_ft3_app_cfg->monitor_samp_slow_point;
    cfg_data->DevName                             = p_ft3_app_cfg->DevName;  // FT3接收逻辑设备名
    if (cfg_data->blk_num == 1)  // 可能为非标准FT3帧,且数据长度双字节对齐
    {
        if ((cfg_data->last_blk_len >= 1) && (cfg_data->last_blk_len <= 90u) && (cfg_data->last_blk_len % 2 == 0))
        {
            // ft3帧头(2Bytes)+有效数据(双字节对齐)+CRC(2Bytes)
            cfg_data->frm_data_len = 2 + cfg_data->last_blk_len;  // last_blk_len包含CRC
        }
        else
        {
            errcode = ERR_LAST_BLK_LEN;
        }
    }
    else if (cfg_data->blk_num >= 2 && cfg_data->blk_num <= 5)
    {
        if (cfg_data->last_blk_len >= 1 && cfg_data->last_blk_len <= 18u && cfg_data->last_blk_len % 2 == 0)
        {
            cfg_data->frm_data_len = 2 + 18 * (cfg_data->blk_num - 1) + cfg_data->last_blk_len;
        }
        else
        {
            errcode = ERR_LAST_BLK_LEN;
        }
    }
    else
    {
        errcode = ERR_BLK_NUM;
    }

    if (is_tx)
    {
        spi_ft3_tx_cfg_all[src_port].cfg_state = errcode;
        ft3_tx_cfg_ctrl.ft3_ch_bit_map |= (1 << src_port);
    }
    else
    {
        spi_ft3_rx_cfg_all[src_port].cfg_state = errcode;
        ft3_rx_cfg_ctrl.ft3_ch_bit_map |= (1 << src_port);
    }
}

/**
 * @brief 获取应用层配置的FT3端口
 * @param is_tx 1为发送，0为接收
 * @param src_port 端口号：1-32, 对应实际面板丝印端口号
 * @param p_ft3_app_cfg 配置参数
 * @param frm_data_len 帧数据长度
 * @return 错误码
 */
uint8_t platform_comm_ft3_spi_get_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg, uint32_t *frm_data_len)
{
    uint8_t        errcode      = 0;
    spi_ft3_cfg_t *cfg_data_bak = NULL;

    if (src_port < 1 || src_port > 32 || p_ft3_app_cfg == NULL)
    {
        errcode = ERR_CH_NUM;
        return errcode;
    }

    src_port        = platform_comm_ft3_get_true_portid(src_port);
    if (is_tx)
    {
        cfg_data_bak = &spi_ft3_tx_cfg_all[src_port].cfg_data_bak;
        errcode = spi_ft3_tx_cfg_all[src_port].cfg_state;
    }
    else
    {
        cfg_data_bak = &spi_ft3_rx_cfg_all[src_port].cfg_data_bak;
        errcode = spi_ft3_rx_cfg_all[src_port].cfg_state;
    }

    p_ft3_app_cfg->FT3Type                 = cfg_data_bak->FT3Type;
    p_ft3_app_cfg->blk_num                 = cfg_data_bak->blk_num;
    p_ft3_app_cfg->last_blk_len            = cfg_data_bak->last_blk_len;
    p_ft3_app_cfg->max_time_out            = cfg_data_bak->max_time_out;
    p_ft3_app_cfg->comm_t_set              = cfg_data_bak->comm_t_set;
    p_ft3_app_cfg->bps_div                 = cfg_data_bak->bps_div;
    p_ft3_app_cfg->polset                  = cfg_data_bak->pol_commdis.bits.polset;
    p_ft3_app_cfg->unlock_com_err_dis      = cfg_data_bak->pol_commdis.bits.unlock_com_err_dis;
    p_ft3_app_cfg->monitor_mode            = cfg_data_bak->monitor_mode;
    p_ft3_app_cfg->monitor_samp_slow_mode  = cfg_data_bak->monitor_samp_slow_mode;
    p_ft3_app_cfg->monitor_samp_slow_point = cfg_data_bak->monitor_samp_slow_point;
    *frm_data_len                          = cfg_data_bak->frm_data_len;
    p_ft3_app_cfg->DevName                 = cfg_data_bak->DevName;
    return errcode;
}

/**
 * @brief spi下发FT3配置信息
 * @param 无
 * @return 无
 */
void spi_send_ft3_config()
{
    int32_t  retVal;
    uint8_t  tx_port_idx = 0;
    uint8_t  rx_port_idx = 0;
    extern spi_cfg_status_monitor_t spi_cfg_status_monitor;
#if (DRV_TEST_MODE == 1)
    spi_ft3_port_default_cfg();  // test , 配置默认参数, 调试使用
#endif

    for (int ch_num = 0; ch_num < FT3_TX_PORT_NUM; ++ch_num)
    {
        // 若配置参数不符合要求则不下发配置
        if ((spi_ft3_tx_cfg_all[ch_num].cfg_state == CFG_INIT_VAL) && ((1 << ch_num) & spi_ft3_tx_ch_bit_map))
        {
            spi_cfg_status_monitor.ft3_cfg_num++;
            retVal = spi_send_config_to_fpga(FRAME_TYPE_FT3,
                                             ch_num,
                                             0,  // 槽位默认为0
                                             &spi_ft3_tx_cfg_all[ch_num].cfg_data,
                                             &spi_ft3_tx_cfg_all[ch_num].cfg_data_bak,
                                             sizeof(spi_ft3_cfg_t));
            if (retVal == 0)
            {
                ft3_tx_cfg_ctrl.port_num++;
                ft3_tx_cfg_ctrl.port_id[tx_port_idx++] = ch_num;
                ft3_tx_cfg_ctrl.last_blk_len[ch_num]   = spi_ft3_tx_cfg_all[ch_num].cfg_data.last_blk_len;
                uint16_t tx_length                     = CAR_HEADER_LEN + 4 + spi_ft3_tx_cfg_all[ch_num].cfg_data.frm_data_len;
                uint16_t tx_diff                       = tx_length % ALIGNED_SIZE;
                if (tx_diff != 0)
                {
                    tx_diff = ALIGNED_SIZE - tx_diff;
                    tx_length += tx_diff;
                }
                ft3_tx_cfg_ctrl.car_len[ch_num]     = tx_length;
                ft3_tx_cfg_ctrl.payload_len[ch_num] = spi_ft3_tx_cfg_all[ch_num].cfg_data.frm_data_len;
                
                spi_cfg_status_monitor.ft3_ok_count++;
                spi_ft3_tx_cfg_all[ch_num].cfg_state = CFG_PASS;
                DebugP_log("[R1][Success] CH:%d, spi ft3-tx cfg OK!!\r\n", ch_num + 1);
            }
            else
            {
                spi_cfg_status_monitor.ft3_err_port_bit |= (1 << ch_num);
                spi_ft3_tx_cfg_all[ch_num].cfg_state = CFG_FAIL;
                DebugP_log("[R1][Error] CH:%d, spi ft3-tx cfg failed!!\r\n", ch_num + 1);
            }
        }
    }

    for (int ch_num = 0; ch_num < FT3_RX_PORT_NUM; ++ch_num)
    {
        // 若配置参数不符合要求则不下发配置
        if ((spi_ft3_rx_cfg_all[ch_num].cfg_state == CFG_INIT_VAL) && ((1 << ch_num) & spi_ft3_rx_ch_bit_map))
        {
            spi_cfg_status_monitor.ft3_cfg_num++;
            retVal = spi_send_config_to_fpga(FRAME_TYPE_FT3,
                                             ch_num,
                                             0,  // 槽位默认为0
                                             &spi_ft3_rx_cfg_all[ch_num].cfg_data,
                                             &spi_ft3_rx_cfg_all[ch_num].cfg_data_bak,
                                             sizeof(spi_ft3_cfg_t));
            if (retVal == 0)
            {
                ft3_rx_cfg_ctrl.port_num++;
                ft3_rx_cfg_ctrl.port_id[rx_port_idx++] = ch_num;
                ft3_rx_cfg_ctrl.last_blk_len[ch_num]   = spi_ft3_rx_cfg_all[ch_num].cfg_data.last_blk_len;
                uint16_t rx_length                     = CAR_HEADER_LEN + 4 + spi_ft3_rx_cfg_all[ch_num].cfg_data.frm_data_len;
                uint16_t rx_diff                       = rx_length % ALIGNED_SIZE;
                if (rx_diff != 0)
                {
                    rx_diff = ALIGNED_SIZE - rx_diff;
                    rx_length += rx_diff;
                }
                ft3_rx_cfg_ctrl.car_len[ch_num]     = rx_length;
                ft3_rx_cfg_ctrl.payload_len[ch_num] = spi_ft3_rx_cfg_all[ch_num].cfg_data.frm_data_len;
                
                spi_cfg_status_monitor.ft3_ok_count++;
                spi_ft3_rx_cfg_all[ch_num].cfg_state = CFG_PASS;
                DebugP_log("[R1][Success] CH:%d, TrainID:%d, spi ft3-rx cfg OK!!\r\n", ch_num + 1, spi_ft3_rx_cfg_all[ch_num].cfg_data.train_id);
            }
            else
            {
                spi_cfg_status_monitor.ft3_err_port_bit |= (1 << ch_num);
                spi_ft3_rx_cfg_all[ch_num].cfg_state = CFG_FAIL;
                DebugP_log("[R1][Error] CH:%d, TrainID:%d, spi ft3-rx cfg failed!!\r\n", ch_num + 1, spi_ft3_rx_cfg_all[ch_num].cfg_data.train_id);
            }
        }
    }

    memcpy(&g_ft3_rx_shm_cfg.ft3_rx_cfg, &ft3_rx_cfg_ctrl, sizeof(ft3_rx_cfg_ctrl));
    g_ft3_rx_shm_cfg.cfg_state = FT3_RX_CFG_FLAG;
    CacheP_wb(&g_ft3_rx_shm_cfg, sizeof(g_ft3_rx_shm_cfg), CacheP_TYPE_ALL);
}

void spi_ft3_port_default_cfg(void)
{
    ft3_cfg_use_t ft3_cfg_data = {0};

    ft3_cfg_data.blk_num            = 1;     // payload个数
    ft3_cfg_data.last_blk_len       = 18;    // 最后1个payload长度,包含CRC
    ft3_cfg_data.max_time_out       = 250;   // 超时时间，以80ns为1个单位，20us
    ft3_cfg_data.comm_t_set         = 125;   // FT3发送周期，20us
    ft3_cfg_data.bps_div            = 5;     // 40MHz分频系数，时钟为200MHz
    ft3_cfg_data.polset             = 1;     // 极性
    ft3_cfg_data.unlock_com_err_dis = 0;     // 通讯故障屏蔽位
    ft3_cfg_data.monitor_samp_slow_mode = 0xFE;  // 中断沿抽点
    ft3_cfg_data.monitor_mode       = 2;     // 发回拉
    ft3_cfg_data.DevName            = 1;

    for (int i = 0; i < 8; ++i)
    {
        platform_comm_ft3_spi_cfg(0, 25 + i, &ft3_cfg_data);  // 配置FT3子板第一个接收端口
    }
}

/**
 * @brief 构建FT3下行数据车厢
 * @param tx_cfg 发送列车配置
 */
void     ft3_build_tx_car(train_tx_t *tx_cfg, uint8_t tx_irq_num, pcie_cmd_ptr_t *pPcieCmdPtr)
{
    car_tx_t *s_car = NULL;
    static uint16_t test_tx_car_cnt[FT3_TX_PORT_NUM] = {0};
    for (int i = 0; i < ft3_tx_cfg_ctrl.port_num; ++i)
    {
        uint8_t  port_id_arry_idx = ft3_tx_cfg_ctrl.port_id[i];
        uint16_t ft3_car_len      = ft3_tx_cfg_ctrl.car_len[port_id_arry_idx];
        uint16_t ft3_payload_len  = ft3_tx_cfg_ctrl.payload_len[port_id_arry_idx];

        // 获取车厢缓冲区
        if (train_tx_get_buff(tx_cfg, CAR_TYPE_S, &s_car) != 0 || s_car == NULL)
        {
            // 底层当前帧出错则不下发当前端口数据,后续可加入可视化诊断信息
            pPcieCmdPtr->ft3_payload[port_id_arry_idx] = NULL;
            continue;
        }

        test_tx_car_cnt[port_id_arry_idx] = (uint16_t)(test_tx_car_cnt[port_id_arry_idx] + 1);

        // 初始化车厢数据
        //        memset(s_car, 0u, ft3_car_len);
        s_car->fream_head                = CPU_TO_FPGA;
        s_car->port_frame_cnt            = test_tx_car_cnt[port_id_arry_idx];
        s_car->msg_type                  = FRAME_TYPE_FT3;
        s_car->irq_num                   = tx_irq_num;
        s_car->send_mode1                = 1;  // 立即发送
        s_car->send_mode2                = 0;  // 触发发送
        s_car->length                    = ft3_payload_len;
        s_car->solt1_port_bit_map        = 0x1 << port_id_arry_idx;
        *((uint16_t *)&(s_car->payload)) = FT3_FRAME_HEAD;  // FT3帧头由底层填写

        // 保存payload指针用于可视化应用写入
        pPcieCmdPtr->ft3_payload[port_id_arry_idx]   = &s_car->payload;
        tx_cfg->car_len_s[tx_cfg->write_index_s - 1] = ft3_car_len;

        // 计算FT3车厢头校验和
        uint32_t  check_sum = 0;
        uint16_t  length    = CAR_HEADER_LEN / 4;
        uint32_t *sum_data  = (uint32_t *)s_car;
        for (int k = 0; k < length; ++k)
        {
            check_sum += sum_data[k];
        }
        pPcieCmdPtr->ft3_car_head_sum[port_id_arry_idx] = check_sum;
    }
}

/**
 * @brief 计算FT3下行数据校验和
 */
void ft3_calc_checksum(pcie_cmd_ptr_t *pPcieCmdPtr)
{
    for (int i = 0; i < ft3_tx_cfg_ctrl.port_num; ++i)
    {
        uint8_t port_id_arry_idx = ft3_tx_cfg_ctrl.port_id[i];

        if (pPcieCmdPtr->ft3_payload[port_id_arry_idx] == NULL)
        {
            continue;
        }

        uint32_t  check_sum = 0;
        uint32_t *sum_data  = (uint32_t *)pPcieCmdPtr->ft3_payload[port_id_arry_idx];
        uint16_t  length    = (ft3_tx_cfg_ctrl.car_len[port_id_arry_idx] - CAR_HEADER_LEN) / 4 - 1;
        for (int k = 0; k < length; ++k)
        {
            check_sum += sum_data[k];
        }

        // 填入列车总加和校验
        sum_data[length] = pPcieCmdPtr->ft3_car_head_sum[port_id_arry_idx] + check_sum;
    }
}
#endif

#if defined(CORE_R5F2) || defined(CORE_R5F3)
uint8_t get_ft3_cfg_state(void)
{
    uint32_t sec_cnt = 0u;
    CacheP_inv(&g_ft3_rx_shm_cfg, sizeof(g_ft3_rx_shm_cfg), CacheP_TYPE_ALL);
    while (g_ft3_rx_shm_cfg.cfg_state != FT3_RX_CFG_FLAG)
    {
        CacheP_inv(&g_ft3_rx_shm_cfg, sizeof(g_ft3_rx_shm_cfg), CacheP_TYPE_ALL);
        ClockP_sleep(1);
        sec_cnt++;
        if (sec_cnt >= 5u)  // 超过5秒即认为配置异常情况
        {
            DebugP_log("[R%d][Error] ft3-rx cfg err!!\n", getCoreNr());
            memset(&ft3_rx_cfg_ctrl, 0u, sizeof(ft3_rx_cfg_ctrl));
            return 0;
        }
    }
    DebugP_log("[R%d][Success] ft3-rx cfg OK!!\n", getCoreNr());
    memcpy(&ft3_rx_cfg_ctrl, &g_ft3_rx_shm_cfg.ft3_rx_cfg, sizeof(ft3_rx_cfg_ctrl));
    CacheP_wb(&ft3_rx_cfg_ctrl, sizeof(ft3_rx_cfg_ctrl), CacheP_TYPE_ALL);
    return 1;
}
#endif

/**
 * @brief 解析FT3类型数据帧
 * @param car 指向接收车厢数据的指针
 * @param train_cfg 指向列车接收配置的指针
 * @param i 当前处理的车厢索引
 */
void parse_ft3_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i)
{
    if (car == NULL || train_cfg == NULL || i >= CAR_NUM || car[i] == NULL)
    {
        return;
    }

    if (car[i]->src_port >= 0 && car[i]->src_port <= 31)
    {
        // 如果同一端口有多帧报文，需要全部缓存起来，不能覆盖
        if (ft3_car_pos >= FT3_RX_PORT_NUM)
        {
            ft3_car_pos = 0;
        }
        g_pcie_fbk_ptr.ft3_monitor_car[ft3_car_pos] = (uint8_t *)&car[i]->fream_head;
        g_pcie_fbk_ptr.ft3_monitor_diag_info.data_valid  = 1;
        ft3_car_pos++;

        g_pcie_fbk_ptr.ft3_diag_info[car[i]->src_port].time_tag = car[i]->time_cnt;
        if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_ft3_frame_cnt[car[i]->src_port] + 1U))
        {
            g_pcie_fbk_ptr.ft3_diag_info[car[i]->src_port].lost_frm_cnt++;
            g_pcie_fbk_ptr.ft3_diag_info[car[i]->src_port].data_valid = 0U;
        }
        else
        {
            g_pcie_fbk_ptr.ft3_car[car[i]->src_port] = (uint8_t *)&car[i]->fream_head;
            ft3_recv_train_cfg[car[i]->src_port] = train_cfg;
        }
        train_cfg->pre_ft3_frame_cnt[car[i]->src_port] = car[i]->port_frame_cnt;
    }
}

// 重置FT3诊断处理标志位
void reset_ft3_diag_processing_flags(void)
{
    // 重置FT3诊断处理标志位
    memset(g_pcie_fbk_ptr.ft3_car, 0, sizeof(g_pcie_fbk_ptr.ft3_car));
    g_pcie_fbk_ptr.ft3_monitor_diag_info.data_valid = 0;
    ft3_car_pos = 0;
}

/**
 * @brief 处理ft3类型数据的车厢加和校验错误
 * @param src_port ft3接收端口ID
 */
void handle_ft3_car_sum_error(uint32_t src_port)
{
    g_pcie_fbk_ptr.ft3_monitor_diag_info.car_sum_errs++;
    g_pcie_fbk_ptr.ft3_monitor_diag_info.data_valid = 0;

    if (!(src_port >= 0 && src_port <= 31))
    {
        src_port = 0;
    }
    g_pcie_fbk_ptr.ft3_diag_info[src_port].car_sum_errs++;
    g_pcie_fbk_ptr.ft3_diag_info[src_port].data_valid = 0;
}

/**
 * @brief 处理FT3类型数据的索引车加和校验错误
 * @param 无
 * @return 无
 */
void handle_ft3_header_sum_error(void)
{
    g_pcie_fbk_ptr.ft3_monitor_diag_info.head_sum_errs++;
    g_pcie_fbk_ptr.ft3_monitor_diag_info.data_valid = 0;

    // 可视化算法块信息结构体错误处理
    for (int i = 0; i < ft3_rx_cfg_ctrl.port_num; ++i)
    {
        uint8_t ft3_rx_port_id = ft3_rx_cfg_ctrl.port_id[i];
        g_pcie_fbk_ptr.ft3_diag_info[ft3_rx_port_id].head_sum_errs++;
        g_pcie_fbk_ptr.ft3_diag_info[ft3_rx_port_id].data_valid = 0;
        g_pcie_fbk_ptr.ft3_car[ft3_rx_port_id]                  = NULL;
    }
}

/**
 * @brief 从FT3端口接收数据并传递给应用层处理函数
 * @param pCallback 指向应用层接收数据处理函数的指针
 * @param nCount 回调执行次数，最大为32帧，最小为1帧，超过32帧或小于1帧，均返回-1
 * @return int32_t 成功返回处理次数，失败返回-1
 */
int32_t ft3_rxfifo_to_app(callback_recvfrom_ft3 pCallback, uint32_t nCount)
{
    if (pCallback == NULL || nCount == 0 || nCount > FT3_RX_PORT_NUM)
    {
        return -1;
    }

    int32_t valid_frame_cnt = 0;

    // 根据底层缓存的最大帧数与应用回调执行次数比较，取较小值
    const uint32_t max_count = (nCount > ft3_car_pos) ? ft3_car_pos : nCount;
    for (uint32_t idx = 0; idx < max_count; idx++)
    {
        if (g_pcie_fbk_ptr.ft3_monitor_car[idx] == NULL)
        {
            // 这里不是break的原因是因为g_pcie_fbk_ptr.ft3_monitor_car赋值时，
            // 是把车厢地址赋值到对应端口的g_pcie_fbk_ptr.ft3_monitor_car指针中
            continue;
        }
        pCallback(g_pcie_fbk_ptr.ft3_monitor_car[idx]);
        valid_frame_cnt++;
    }

    return valid_frame_cnt;
}

car_rx_t *platform_comm_ft3_recv_data(uint8_t port, train_rx_t **train_cfg)
{
    if ((port >= 1) && (port <= 32) && (train_cfg != NULL))
    {
        port = platform_comm_ft3_get_true_portid(port);
        *train_cfg = ft3_recv_train_cfg[port];
        return (car_rx_t *)g_pcie_fbk_ptr.ft3_car[port];
    }
    return NULL;
}

diag_info_t *platform_comm_ft3_get_diag_info(uint8_t port_num)
{
    port_num = platform_comm_ft3_get_true_portid(port_num);

    if ((1 << port_num) & ft3_rx_cfg_ctrl.ft3_ch_bit_map)
    {
        return &g_pcie_fbk_ptr.ft3_diag_info[port_num];
    }
    return NULL;
}
