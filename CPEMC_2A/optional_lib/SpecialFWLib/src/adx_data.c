/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       adx_data.c
 *@author     wenjunf
 *@date       2024.07.09
 *@brief      AD可视化算法块调用适配
 ******************************************************************************/

#include "adx_data.h"
#include "platform_comm_ad.h"

uint8_t *adx_rd(void)
{
    /* 算法库只保留PSCODE可视化调用名，实际AD数据指针由平台通信接口库维护。 */
    return platform_ad_get_payload();
}

diag_info_t *get_ad_diag_info(void)
{
    /* 诊断统计、丢帧判断和有效标志统一在平台通信接口库中处理。 */
    return platform_ad_get_diag_info();
}
