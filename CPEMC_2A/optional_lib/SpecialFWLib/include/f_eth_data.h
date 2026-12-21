/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       f_eth_data.h
 *@author     wenjunf
 *@date       2025.09.18
 *@brief      百兆以太网可视化接口
 *@par        History
 *Date        Version   Author     Description
 *2026.08.13  1.0       wenjunf    初版
 ******************************************************************************/
#ifndef _F_ETH_DATA_H
#define _F_ETH_DATA_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "basedefine.h"
#include "pcie_fpga.h"
#include "g_eth_data.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define __PACKED __attribute__((packed))
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct _f_eth_data
{
    eth_protocol_t eth_proto_head;
    eth_app_head_t eth_app_head;
    uint16_t app_data; // 占位符
} __PACKED f_eth_data_t; // 百兆冗余通信数据结构体（与千兆阀控通信数据结构体一致）
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/**
 * @brief 申请指定SFP普通Meth口的发送车厢。
 * @param sfp_num G1.cfg中的SFP_ID，从1开始。
 * @return 可写车厢指针；端口未注册或发送列车已满时返回NULL。
 * @note  算法块填写length和payload后，必须调用f_eth_send_done提交。
 */
car_tx_t *f_eth_send_data(uint8_t sfp_num);

/**
 * @brief 提交指定SFP普通Meth口的发送车厢。
 * @param sfp_num G1.cfg中的SFP_ID，从1开始。
 * @return 0表示成功，负数表示未申请车厢或报文长度非法。
 */
int32_t f_eth_send_done(uint8_t sfp_num);

/**
 * @brief 获取指定SFP普通Meth口最近一次接收车厢。
 */
car_rx_t *f_eth_recv_data(uint8_t sfp_num, train_rx_t **train_cfg);

/**
 * @brief 获取指定SFP普通Meth口诊断信息。
 */
diag_info_t* get_feth_diag_info(uint8_t sfp_num);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _F_ETH_DATA_H */