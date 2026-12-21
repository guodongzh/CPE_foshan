/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       g_eth_data.c
 *@author     wenjunf
 *@date       2025.09.18
 *@brief      千兆以太网可视化算法块调用适配
 *@par        History
 *Date        Version   Author     Description
 *2026.07.12  1.1       wenjunf    发送车厢由算法块按需申请并提交。
 ******************************************************************************/

#include "f_eth_data.h"
#include "platform_comm_geth.h"

car_tx_t *f_eth_send_data(uint8_t sfp_num)
{
    /* 算法块调用时才申请PCIe发送车厢，避免中断入口为所有Meth_PSCODE口预分配。 */
    return platform_comm_feth_get_tx_car(sfp_num);
}

// 在算法块内调用
int32_t f_eth_send_done(uint8_t sfp_num)
{
    /* 算法块填完length和payload后提交，平台层同步完成车厢长度和校验和。 */
    return platform_comm_feth_submit_tx_car(sfp_num);
}

car_rx_t *f_eth_recv_data(uint8_t sfp_num, train_rx_t **train_cfg)
{
    /* 接收车厢、端口合法性和Meth_PSCODE排除逻辑统一由平台通信接口库负责。 */
    return platform_comm_feth_get_rx_car(sfp_num, train_cfg);
}

diag_info_t *get_feth_diag_info(uint8_t sfp_num)
{
    /* 丢帧、断链和校验统计统一在平台通信接口库内维护，算法库不重复判断。 */
    return platform_comm_feth_diag_info(sfp_num);
}