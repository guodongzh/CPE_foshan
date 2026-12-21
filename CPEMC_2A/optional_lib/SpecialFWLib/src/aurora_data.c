/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       aurora_data.c
 *@author     Xuquanbing
 *@date       2025.12.04
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.12.04  1.0       Xuquanbing
 *2025.12.29  1.1       LiuRui     refactor
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "aurora_data.h"

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
pcie_aurora_fbk_t pcie_aurora_fbk = {0};
pcie_aurora_data_t pcie_aurora_data = {0};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/********算法库调用接口*********/
void aurora_send_data(uint8_t sfp_num,
                      uint8_t blk_num,
                      uint32_t data1,
                      uint32_t data2,
                      uint32_t data3,
                      uint32_t data4,
                      uint32_t data5,
                      uint32_t data6,
                      uint32_t data7,
                      uint32_t data8)
{
    if ((sfp_num >= 5 && sfp_num <= 6) && (blk_num < AURORA_MAX_BLK_NUM))
    {
        uint8_t ch_num = sfp_num - 5;

        aurora_frm_t *p_blk_data = (aurora_frm_t *)(pcie_aurora_data.payload[ch_num]);
        p_blk_data->blk_data[blk_num].data[0] = data1;
        p_blk_data->blk_data[blk_num].data[1] = data2;
        p_blk_data->blk_data[blk_num].data[2] = data3;
        p_blk_data->blk_data[blk_num].data[3] = data4;
        p_blk_data->blk_data[blk_num].data[4] = data5;
        p_blk_data->blk_data[blk_num].data[5] = data6;
        p_blk_data->blk_data[blk_num].data[6] = data7;
        p_blk_data->blk_data[blk_num].data[7] = data8;
    }
}

aurora_data_t *aurora_recv_data(uint8_t sfp_num, uint8_t blk_num)
{
    aurora_data_t *data = NULL;
    if ((sfp_num >= 5 && sfp_num <= 6) && blk_num < AURORA_MAX_BLK_NUM)
    {
        uint8_t ch_num = sfp_num - 5;
        if (pcie_aurora_fbk.payload[ch_num] != NULL)
        {
            aurora_frm_t *aurora_frm = (aurora_frm_t *)pcie_aurora_fbk.payload[ch_num];
            data = &aurora_frm->blk_data[blk_num];
        }
    }
    return data;
}

diag_info_t *get_aurora_diag_info(uint8_t sfp_num)
{
    if (sfp_num >= 5 && sfp_num <= 6)
    {
        uint8_t ch_num = sfp_num - 5;
        // 断链告警
        static uint32_t last_time_cnt[32] = {0};
        if (!pcie_aurora_fbk.diag_process_flag[ch_num])
        {
            if (pcie_aurora_fbk.diag_info[ch_num].time_tag == last_time_cnt[ch_num])
            {
                pcie_aurora_fbk.payload[ch_num]              = NULL;
                pcie_aurora_fbk.diag_info[ch_num].time_tag   = last_time_cnt[ch_num];
                pcie_aurora_fbk.diag_info[ch_num].data_valid = 0;
            }
            last_time_cnt[ch_num] = pcie_aurora_fbk.diag_info[ch_num].time_tag;
            pcie_aurora_fbk.diag_process_flag[ch_num] = 1;
        }
        return &(pcie_aurora_fbk.diag_info[ch_num]);
    }
    return NULL;
}
/********算法库调用接口*********/


void aurora_build_tx_car(train_tx_t *tx_cfg, uint8_t tx_irq_num, pcie_aurora_data_t *p_aurora_data)
{
    car_tx_t *car = NULL;

    for (int ch_num = 0; ch_num < AURORA_NUM; ++ch_num)
    {
        uint16_t aurora_car_len = CAR_HEADER_LEN + CHECK_SUM_LEN + AURORA_PAYLOAD_LEN;
        uint16_t tx_diff = aurora_car_len % ALIGNED_SIZE;
        if (tx_diff != 0)
        {
            tx_diff = ALIGNED_SIZE - tx_diff;
            aurora_car_len += tx_diff;
        }
        int car_index = train_tx_get_buff(tx_cfg, CAR_TYPE_B, &car);
        if (car_index != 0 || car == NULL)
        {
            p_aurora_data->payload[ch_num] = NULL;
            continue;
        }
        car->fream_head = CPU_TO_FPGA;
        car->port_frame_cnt++;
        car->msg_type = FRAME_TYPE_AURORA;
        car->solt1_port_bit_map = (0x1 << (8 + ch_num * 2));  // Aurora接口与千兆是互斥的，一般对应的SFP为5-6
        car->irq_num = tx_irq_num;
        car->send_mode1 = 1;
        car->send_mode2 = 1;
        car->length = AURORA_PAYLOAD_LEN;
        p_aurora_data->payload[ch_num] = &car->payload;
        tx_cfg->car_len_b[tx_cfg->write_index_b - 1] = aurora_car_len;

        uint32_t check_sum = 0;
        uint16_t length = CAR_HEADER_LEN / 4;
        uint32_t *sum_data = (uint32_t *)car;
        for (int k = 0; k < length; ++k)
        {
            check_sum += sum_data[k];
        }
        p_aurora_data->car_head_sum[ch_num] = check_sum;
    }
}

void aurora_calc_checksum(pcie_aurora_data_t *p_aurora_data)
{
    for (int ch_num = 0; ch_num < AURORA_NUM; ++ch_num)
    {
        if (p_aurora_data->payload[ch_num] == NULL)
        {
            continue;
        }

        uint32_t check_sum = 0;
        uint32_t *sum_data = (uint32_t *)p_aurora_data->payload[ch_num];
        /*check and clear*/
        uint16_t aurora_car_len = CAR_HEADER_LEN + CHECK_SUM_LEN + AURORA_PAYLOAD_LEN;
        uint16_t tx_diff = aurora_car_len % ALIGNED_SIZE;
        if (tx_diff != 0)
        {
            tx_diff = ALIGNED_SIZE - tx_diff;
            aurora_car_len += tx_diff;
            uint8_t *p_clr = p_aurora_data->payload[ch_num] + AURORA_PAYLOAD_LEN;
            memset(p_clr, 0u, tx_diff);
        }

        uint16_t length = ((aurora_car_len - CAR_HEADER_LEN) / 4) - 1;
        for (int k = 0; k < length; ++k)
        {
            check_sum += sum_data[k];
        }
        sum_data[length] = p_aurora_data->car_head_sum[ch_num] + check_sum;
    }
}

void reset_aurora_diag_processing_flags(void)
{
    // 重置Aurora接口诊断处理标志位
    memset(pcie_aurora_fbk.diag_process_flag, 0, sizeof(pcie_aurora_fbk.diag_process_flag));
}

void parse_aurora_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i)
{
    uint8_t  src_slot     = car[i]->src_slot;
    uint8_t  src_port     = car[i]->src_port;
    uint16_t aurora_frm_len = car[i]->length;
    uint8_t  port_id      = 0;
    if ((src_slot == 0) && (src_port == 8 || src_port == 10))  // TODO AURORA接口与配置文件结合起来，不写死，千兆固定在SFP为5-6,对应端口号为8,10
    {
        port_id                          = (src_port == 8) ? 0 : 1;
        pcie_aurora_fbk.diag_info[port_id].time_tag = car[i]->time_cnt;
        if (aurora_frm_len <= AURORA_PAYLOAD_LEN)
        {
            if (car[i]->port_frame_cnt !=
                (uint16_t)(train_cfg->pre_aurora_frame_cnt[port_id] + 1))
            {
                pcie_aurora_fbk.payload[port_id] = NULL;
                pcie_aurora_fbk.diag_info[port_id].lost_frm_cnt++;
                pcie_aurora_fbk.diag_info[port_id].data_valid = 0;
            }
            else
            {
                pcie_aurora_fbk.payload[port_id] = &car[i]->payload;
                pcie_aurora_fbk.diag_info[port_id].data_valid = 1;
                pcie_aurora_fbk.diag_info[port_id].data_oks++;
            }
        }
        else
        {
            pcie_aurora_fbk.payload[port_id] = NULL;
            pcie_aurora_fbk.diag_info[port_id].data_valid = 0;
            pcie_aurora_fbk.diag_info[port_id].app_sum_errs++;
        }
        train_cfg->pre_aurora_frame_cnt[port_id] = car[i]->port_frame_cnt;
    }
}



void handle_aurora_car_sum_error(uint32_t src_port)
{
    uint8_t  port_id      = 0;
    if ((src_port != 8) && (src_port != 10))
    {
        port_id = 0;
    }
    else
    {
        port_id = (src_port == 8) ? 0 : 1;
    }

    pcie_aurora_fbk.diag_info[port_id].car_sum_errs++;
    pcie_aurora_fbk.diag_info[port_id].data_valid = 0;
}

void handle_aurora_header_sum_error(void)
{
    for (uint32_t i = 0; i < AURORA_NUM; ++i)
    {
        pcie_aurora_fbk.diag_info[i].head_sum_errs++;
        pcie_aurora_fbk.diag_info[i].data_valid = 0;
        pcie_aurora_fbk.payload[i]              = NULL;
    }
}