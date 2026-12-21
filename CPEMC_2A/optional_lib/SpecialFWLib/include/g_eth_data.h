/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       g_eth_data.h
 *@author     wenjunf
 *@date       2025.09.18
 *@brief      千兆以太网可视化接口
 *@par        History
 *Date        Version   Author     Description
 *2025.09.18  1.0       wenjunf    初版
 *2026.07.12  1.1       wenjunf    增加普通Geth发送提交接口
 ******************************************************************************/
#ifndef _G_ETH_DATA_H
#define _G_ETH_DATA_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "basedefine.h"
#include "pcie_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define __PACKED __attribute__((packed))
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct eth_addr
{
    uint8_t mac_addr[6];
}eth_addr_t;

typedef struct eth_protocol
{
    eth_addr_t dst_mac;
    eth_addr_t src_mac;
    uint16_t eth_type;
    uint16_t appid;
    uint16_t eth_overhead;
    uint16_t comm_ver;
    uint8_t resv1[12];
}eth_protocol_t;

typedef struct eth_app_head
{
    uint32_t ft3_head; // 0x05640564
    uint32_t send_timetag;
    uint16_t app_dat_num; // 应用数据数量，每个数据单元16位
    uint16_t frm_idx;
} __PACKED eth_app_head_t;

typedef struct _g_eth_data
{
    eth_protocol_t eth_proto_head;
    eth_app_head_t eth_app_head;
    uint16_t app_data; // 占位符
} __PACKED g_eth_data_t; // 阀控通信结构体

// 合并单元千兆格式
typedef struct _eth_app_head_2
{
    uint16_t report_head;  // 0x0564
    uint16_t len;
    uint8_t app_frm_type;
    uint8_t tag_num;
    uint16_t delay_tine;
    uint16_t st_num;
    uint16_t sq_num;
    uint32_t frm_index;
    uint32_t sta_word;
} __PACKED eth_app_head_2_t;

typedef struct _eth_data_2
{
    eth_protocol_t proto_head;
    eth_app_head_2_t app_head;
    uint8_t app_data[];
} __PACKED eth_data_2_t;

typedef struct _yc_data
{
    uint8_t yc_tag; //0xa1 or 0xa2
    uint8_t yc_data_num;
    uint16_t frm_indx;
    uint32_t chan_vld[4];
    int32_t ana_data[];
} __PACKED yc_data_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/**
 * @brief 千兆配置
 * @param sfp_num 光口号
 * @param geth_cfg_data 配置数据
 * @return 无
 */
void g_eth_cfg(uint8_t sfp_num, geth_cfg_entry_t* geth_cfg_data);

/**
 * @brief 获取千兆配置
 * @param sfp_num 光口号
 * @return 配置后的数据
 */
spi_geth_cfg_t * g_eth_get_cfg(uint8_t sfp_num);

/**
 * @brief 申请指定SFP普通Geth口的发送车厢。
 * @param sfp_num G1.cfg中的SFP_ID，从1开始。
 * @return 可写车厢指针；端口未注册或发送列车已满时返回NULL。
 * @note  算法块填写length和payload后，必须调用g_eth_send_done提交。
 */
car_tx_t *g_eth_send_data(uint8_t sfp_num);

/**
 * @brief 提交指定SFP普通Geth口的发送车厢。
 * @param sfp_num G1.cfg中的SFP_ID，从1开始。
 * @return 0表示成功，负数表示未申请车厢或报文长度非法。
 */
int32_t g_eth_send_done(uint8_t sfp_num);

/**
 * @brief 获取指定SFP普通Geth口最近一次接收车厢。
 */
car_rx_t *g_eth_recv_data(uint8_t sfp_num, train_rx_t **train_cfg);

/**
 * @brief 获取指定SFP普通Geth口诊断信息。
 */
diag_info_t* get_geth_diag_info(uint8_t sfp_num);

/**
 * @brief 获取指定SFP合并单元Geth口最近一次接收车厢。
 */
car_rx_t *get_geth_mu_ad(uint8_t src_port, uint32_t* hard_int_AD_samp_fre_coeff);

/**
 * @brief 获取指定SFP合并单元Geth口诊断信息。
 */
diag_info_t *get_geth_diag_info_mu_ad(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _G_ETH_DATA_H */