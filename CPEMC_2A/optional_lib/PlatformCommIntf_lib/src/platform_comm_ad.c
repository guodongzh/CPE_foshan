/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_ad.c
 *@author     wenjunf
 *@date       2026.01.14
 *@brief      平台AD采样接口公共层：合并单元回调与PSCODE算法块共用
 *@par        History
 *Date        Version   Author     Description
 *2026.01.14  1.0       wenjunf    初始版本
 *2026.07.09  1.1       wenjunf    明确AD车厢回调和PSCODE数据指针职责
 ******************************************************************************/

#include "platform_comm_ad.h"
#include "pcie_fpga.h"

static uint8_t *s_ad_monitor_car = NULL; // 当前周期AD完整车厢，供保留业务回调使用

/**
 * @brief 解析AD类型车厢。
 * @param car 当前列车中的车厢指针数组。
 * @param train_cfg 当前接收列车配置。
 * @param i 当前车厢索引。
 */
void parse_ad_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i)
{
    if (car == NULL || car[i] == NULL || train_cfg == NULL || i >= CAR_NUM)
    {
        s_ad_monitor_car = NULL;
        g_pcie_fbk_ptr.ad_diag_info.data_valid = 0;
        return;
    }

    /*
     * AD接收同时服务两类上层：
     * 1. PSCODE可视化算法块只读取AD有效数据区；
     * 2. 合并单元刻度校准等通用业务继续通过回调取得完整车厢。
     */
    s_ad_monitor_car                       = (uint8_t *)&car[i]->fream_head;
    /*
     * AD车厢复用通用车厢头，真正给PSCODE算法块使用的数据从eth_type位置开始。
     * 合并单元刻度校准仍通过s_ad_monitor_car拿完整车厢，两个入口互不抢占。
     */
    g_pcie_fbk_ptr.ad_payload              = (uint8_t *)&car[i]->eth_type;
    g_pcie_fbk_ptr.ad_diag_info.time_tag   = car[i]->time_cnt;

    if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_ad_frame_cnt + 1U))
    {
        g_pcie_fbk_ptr.ad_diag_info.lost_frm_cnt++;
        g_pcie_fbk_ptr.ad_diag_info.data_valid = 0;
    }
    else
    {
        g_pcie_fbk_ptr.ad_diag_info.data_valid = 1;
        g_pcie_fbk_ptr.ad_diag_info.data_oks++;
    }

    train_cfg->pre_ad_frame_cnt = car[i]->port_frame_cnt;
}

/**
 * @brief 处理AD类型数据的车厢加和校验错误
 */
void handle_ad_car_sum_error(void)
{
    g_pcie_fbk_ptr.ad_diag_info.car_sum_errs++;
    g_pcie_fbk_ptr.ad_diag_info.data_valid = 0;
    g_pcie_fbk_ptr.ad_payload = NULL;
    s_ad_monitor_car = NULL;
}

/**
 * @brief 处理AD类型数据的索引车加和校验错误
 */
void handle_ad_header_sum_error(void)
{
    g_pcie_fbk_ptr.ad_diag_info.head_sum_errs++;
    g_pcie_fbk_ptr.ad_diag_info.data_valid = 0;
    g_pcie_fbk_ptr.ad_payload              = NULL;
    s_ad_monitor_car                       = NULL;
}

int32_t ad_rxfifo_to_app(callback_recvfrom_ad pCallback)
{
    if (pCallback != NULL && s_ad_monitor_car != NULL)
    {
        pCallback(s_ad_monitor_car);
        return 1;
    }
    return -1;
}

uint8_t *platform_ad_get_payload(void)
{
    return g_pcie_fbk_ptr.ad_payload;
}

diag_info_t *platform_ad_get_diag_info(void)
{
    return &g_pcie_fbk_ptr.ad_diag_info;
}
