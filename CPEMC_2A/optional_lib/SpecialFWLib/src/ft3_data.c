/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ft3_data.c
 *@author     wenjunf
 *@date       2025.04.18
 *@brief      ft3接口
 *@par        History
 *Date        Version   Author     Description
 *2025.03.31  1.0        LiuRui
 *2025.04.18  2.0        wenjunf
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "ft3_data.h"

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
#ifdef CORE_R5F1
#if 0
/**
 * @brief 可视化配置算法块实现FT3应用配置
 * @param p_ft3_app_cfg 应用配置指针
 * @param sfp_num SFP编号(1-32)
 * @param is_tx 是否为发送端口(1:是,0:否)
 */
void spi_ft3_set_cfg(ft3_cfg_use_t *p_ft3_app_cfg, uint8_t sfp_num, uint8_t is_tx)
{
    uint8_t   errcode = CFG_INIT_VAL;
    uint32_t  ch_num  = 0;
    spi_ft3_cfg_t *cfg_data = NULL;

    if (sfp_num < 1 || sfp_num > 32 || p_ft3_app_cfg == NULL)
    {
        return;
    }

    ch_num = sfp_num - 1;  // 0~31
    if (is_tx)
    {
        ft3_tx_cfg_ctrl.ft3_ch_bit_map |= (1 << ch_num);
        cfg_data = &spi_ft3_tx_cfg_all[ch_num].cfg_data;
    }
    else
    {
        ft3_rx_cfg_ctrl.ft3_ch_bit_map |= (1 << ch_num);
        cfg_data = &spi_ft3_rx_cfg_all[ch_num].cfg_data;
    }

    // 底板若配置了FT3接口，则该接口数据经配置放入特快列车
    if (sfp_num >= 1 && sfp_num <= 16)
    {
        cfg_data->train_id = EXP_TRAIN;
    }

    cfg_data->FT3Type				  =p_ft3_app_cfg->FT3Type;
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
        cfg_data->frm_data_len = 2 + 18 * cfg_data->blk_num;
        cfg_data->last_blk_len = 18;  // 若为标准ft3,该值由底层填写,应用可忽略
    }
    else
    {
        errcode = ERR_BLK_NUM;
    }

    if (is_tx)
    {
        spi_ft3_tx_cfg_all[ch_num].cfg_state = errcode;
    }
    else
    {
        spi_ft3_rx_cfg_all[ch_num].cfg_state = errcode;
    }
}

/*
 * @brief 可视化配置读取算法块获取FPGA实际返回的FT3应用配置
 * @param p_ft3_app_cfg 应用配置指针
 * @param sfp_num SFP编号(1-32)
 * @param is_tx 是否为发送端口(1:是,0:否)
 */
uint8_t spi_ft3_get_cfg(ft3_cfg_use_t *p_ft3_app_cfg, uint8_t sfp_num, uint8_t is_tx)
{
    uint8_t  errcode = 0;
    uint32_t ch_num  = 0;
    uint8_t* tx_cfg_data_bak = NULL;
    uint8_t* rx_cfg_data_bak = NULL;

    if (sfp_num < 1 || sfp_num > 32 || p_ft3_app_cfg == NULL)
    {
        errcode = ERR_CH_NUM;
    }

    ch_num = sfp_num - 1;  // 0~31
    tx_cfg_data_bak = (uint8_t *)&spi_ft3_tx_cfg_all[ch_num].cfg_data_bak.FT3Type;
    rx_cfg_data_bak = (uint8_t *)&spi_ft3_rx_cfg_all[ch_num].cfg_data_bak.FT3Type;
    if (is_tx)
    {
        memcpy(p_ft3_app_cfg, tx_cfg_data_bak, sizeof(*p_ft3_app_cfg));
        errcode = spi_ft3_tx_cfg_all[ch_num].cfg_state;
    }
    else
    {
        memcpy(p_ft3_app_cfg, rx_cfg_data_bak, sizeof(*p_ft3_app_cfg));
        errcode = spi_ft3_rx_cfg_all[ch_num].cfg_state;
    }

    return errcode;
}
#endif

// 标准FT3算法块按Block块填写FT3帧发送
void ft3_send_data(uint8_t  port_num,
                   uint8_t  blk_num,
                   uint16_t data1,
                   uint16_t data2,
                   uint16_t data3,
                   uint16_t data4,
                   uint16_t data5,
                   uint16_t data6,
                   uint16_t data7,
                   uint16_t data8)
{
    if (port_num >= 1 && port_num <= 32 && blk_num < FT3_MAX_BLK_NUM)
    {
        port_num = platform_comm_ft3_get_true_portid(port_num);
        if ((1 << port_num) & ft3_tx_cfg_ctrl.ft3_ch_bit_map)
        {
            // 底层填入ft3帧头,应用只需要填ft3数据
            // 指针偏移到ft3有效数据(ft3帧头占2字节)
            ft3_blk_data_t *p_blk_data            = (ft3_blk_data_t *)(g_pcie_cmd_ptr.ft3_payload[port_num] + 2u);
            p_blk_data->blk_data[blk_num].data[0] = data1;
            p_blk_data->blk_data[blk_num].data[1] = data2;
            p_blk_data->blk_data[blk_num].data[2] = data3;
            p_blk_data->blk_data[blk_num].data[3] = data4;
            p_blk_data->blk_data[blk_num].data[4] = data5;
            p_blk_data->blk_data[blk_num].data[5] = data6;
            p_blk_data->blk_data[blk_num].data[6] = data7;
            p_blk_data->blk_data[blk_num].data[7] = data8;
            p_blk_data->blk_data[blk_num].crc     = 0;  // 填0,crc由fpga计算
        }
    }
}
#if 0
// 非标准FT3算法块填写FT3帧发送
uint16_t *extend_ft3_send_data(uint8_t sfp_num, uint8_t port_num, uint8_t *ext_data_len)
{
    if (sfp_num >= 1 && sfp_num <= 16 && port_num <= 1)
    {
        uint32_t ch_bit_map = 2 * (sfp_num - 1) + port_num;  // 0~31
        uint32_t ch_num     = ch_bit_map;
        if ((1 << ch_bit_map) & ft3_tx_cfg_ctrl.ft3_ch_bit_map)
        {
            int8_t seq_idx = -1;
            for (uint8_t si = 0; si < ft3_tx_cfg_ctrl.port_num; si++)
            {
                if (ft3_tx_cfg_ctrl.port_id[si] == ch_num)
                {
                    seq_idx = si;
                    break;
                }
            }
            if (seq_idx >= 0)
            {
                if ((ft3_tx_cfg_ctrl.last_blk_len[ch_num] != STD_FT3_BLK_LEN) &&
                    (g_pcie_cmd_ptr.ft3_payload[seq_idx] != NULL))
                {
                    // 指针偏移到ft3有效数据(ft3帧头占2字节)
                    *ext_data_len = ft3_tx_cfg_ctrl.last_blk_len[ch_num] / 2 - 1;
                    return (uint16_t *)(g_pcie_cmd_ptr.ft3_payload[seq_idx] + 2);
                }
            }
        }
    }
    *ext_data_len = 0;
    return NULL;
}
#endif

void     spi_ft3_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg)
{
        platform_comm_ft3_spi_cfg(is_tx, src_port, p_ft3_app_cfg);
}
uint8_t  spi_ft3_get_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg, uint32_t *frm_data_len)
{
        return platform_comm_ft3_spi_get_cfg(is_tx, src_port, p_ft3_app_cfg, frm_data_len);
}
#endif

#ifndef CORE_R5F0
#if 0
// 标准FT3接收算法块获取接收数据
uint16_t *ft3_recv_data(uint8_t sfp_num, uint8_t port_num, uint8_t blk_num)
{
    uint16_t *data = NULL;
    if (sfp_num >= 1 && sfp_num <= 16 && port_num <= 1)
    {
        uint32_t ch_bit_map = 2 * (sfp_num - 1) + port_num;  // 0~31
        uint32_t ch_num     = ch_bit_map;
        if (((1 << ch_bit_map) & ft3_rx_cfg_ctrl.ft3_ch_bit_map) && (blk_num < FT3_MAX_BLK_NUM))
        {
            int8_t seq_idx = -1;
            for (uint8_t si = 0; si < ft3_rx_cfg_ctrl.port_num; si++)
            {
                if (ft3_rx_cfg_ctrl.port_id[si] == ch_num)
                {
                    seq_idx = si;
                    break;
                }
            }
            if (seq_idx >= 0 && g_pcie_fbk_ptr.ft3_payload[seq_idx] != NULL)
            {
                std_ft3_frm_t *ft3_frm_ptr = (std_ft3_frm_t *)g_pcie_fbk_ptr.ft3_payload[seq_idx];
                data                       = &ft3_frm_ptr->blk_data[blk_num].data[0];
            }
        }
    }
    return data;
}

// 非标准FT3接收算法块获取接收数据
uint16_t *extend_ft3_recv_data(uint8_t sfp_num, uint8_t port_num, uint8_t *valid_num)
{
    if (sfp_num >= 1 && sfp_num <= 16 && port_num <= 1)
    {
        uint32_t ch_bit_map = 2 * (sfp_num - 1) + port_num;  // 0~31
        uint32_t ch_num     = ch_bit_map;
        if ((1 << ch_bit_map) & ft3_rx_cfg_ctrl.ft3_ch_bit_map)
        {
            int8_t seq_idx = -1;
            for (uint8_t si = 0; si < ft3_rx_cfg_ctrl.port_num; si++)
            {
                if (ft3_rx_cfg_ctrl.port_id[si] == ch_num)
                {
                    seq_idx = si;
                    break;
                }
            }
            if (seq_idx >= 0)
            {
                if ((ft3_rx_cfg_ctrl.last_blk_len[ch_num] != STD_FT3_BLK_LEN) &&
                    (g_pcie_fbk_ptr.ft3_payload[seq_idx] != NULL))
                {
                    *valid_num                     = (ft3_rx_cfg_ctrl.last_blk_len[ch_num] / 2) - 1;  // 双字节为单位,不传CRC
                    ext_ft3_frm_t *ext_ft3_frm_ptr = (ext_ft3_frm_t *)g_pcie_fbk_ptr.ft3_payload[seq_idx];
                    return &ext_ft3_frm_ptr->ext_data[0];
                }
            }
        }
    }
    *valid_num = 0;
    return NULL;
}

// FT3自诊断信息读取算法块获取FT3接收的diag信息
diag_info_t *get_ft3_diag_info(uint8_t sfp_num, uint8_t port_num)
{
    if (sfp_num >= 1 && sfp_num <= 16 && port_num <= 1)
    {
        uint32_t ch_bit_map = 2 * (sfp_num - 1) + port_num;  // 0~31
        uint32_t ch_num     = ch_bit_map;
        if ((1 << ch_bit_map) & ft3_rx_cfg_ctrl.ft3_ch_bit_map)
        {
            int8_t seq_idx = -1;
            for (uint8_t si = 0; si < ft3_rx_cfg_ctrl.port_num; si++)
            {
                if (ft3_rx_cfg_ctrl.port_id[si] == ch_num)
                {
                    seq_idx = si;
                    break;
                }
            }
            if (seq_idx < 0)
            {
                return NULL;
            }
            // 断链告警
            static uint32_t last_time_cnt[32] = {0};
            if (!g_pcie_fbk_ptr.ft3_diag_process_flag[seq_idx])
            {
                if (g_pcie_fbk_ptr.ft3_diag_info[seq_idx].time_tag == last_time_cnt[seq_idx])
                {
                    g_pcie_fbk_ptr.ft3_payload[seq_idx] = NULL;
                    g_pcie_fbk_ptr.ft3_diag_info[seq_idx].time_tag   = last_time_cnt[seq_idx];
                    g_pcie_fbk_ptr.ft3_diag_info[seq_idx].data_valid = 0;
                }
                last_time_cnt[seq_idx]                        = g_pcie_fbk_ptr.ft3_diag_info[seq_idx].time_tag;
                g_pcie_fbk_ptr.ft3_diag_process_flag[seq_idx] = 1;
            }
            return &g_pcie_fbk_ptr.ft3_diag_info[seq_idx];
        }
    }
    return NULL;
}

// ? 是否不需要该接口
diag_info_t *get_only_ft3_diag_info(uint8_t sfp_num, uint8_t port_num)
{
    if (sfp_num >= 1 && sfp_num <= 16 && port_num <= 1)
    {
        uint32_t ch_bit_map = 2 * (sfp_num - 1) + port_num;  // 0~31
        uint32_t ch_num     = ch_bit_map;
        if ((1 << ch_bit_map) & ft3_rx_cfg_ctrl.ft3_ch_bit_map)
        {
            int8_t seq_idx = -1;
            for (uint8_t si = 0; si < ft3_rx_cfg_ctrl.port_num; si++)
            {
                if (ft3_rx_cfg_ctrl.port_id[si] == ch_num)
                {
                    seq_idx = si;
                    break;
                }
            }
            if (seq_idx < 0)
            {
                return NULL;
            }
            // 断链告警
            static uint32_t last_time_cnt[32] = {0};
            if (g_pcie_fbk_ptr.ft3_diag_info[seq_idx].time_tag == last_time_cnt[seq_idx])
            {
                g_pcie_fbk_ptr.ft3_payload[seq_idx] = NULL;
                g_pcie_fbk_ptr.ft3_diag_info[seq_idx].time_tag   = last_time_cnt[seq_idx];
                g_pcie_fbk_ptr.ft3_diag_info[seq_idx].data_valid = 0;
            }
            last_time_cnt[seq_idx] = g_pcie_fbk_ptr.ft3_diag_info[seq_idx].time_tag;

            return &g_pcie_fbk_ptr.ft3_diag_info[seq_idx];
        }
    }
    return NULL;
}
#endif

car_rx_t *ft3_recv_data(uint8_t port, train_rx_t **train_cfg)
{
    return platform_comm_ft3_recv_data(port, train_cfg);
}

diag_info_t *get_ft3_diag_info(uint8_t port_num)
{
    return platform_comm_ft3_get_diag_info(port_num);
}
#endif