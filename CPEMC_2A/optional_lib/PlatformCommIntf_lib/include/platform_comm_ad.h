/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_ad.h
 *@author     wenjunf
 *@date       2026.01.14
 *@brief      平台AD采样接口公共层：维护AD车厢缓存、PSCODE数据指针和诊断信息
 *@par        History
 *Date        Version   Author     Description
 *2026.01.14  1.0       wenjunf    初始版本
 *2026.07.09  1.1       wenjunf    保留业务回调，同时提供PSCODE读取接口
 ******************************************************************************/
#ifndef PLATFORM_COMM_AD_H
#define PLATFORM_COMM_AD_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "pcie_fpga.h"

/* AD监视车厢回调类型，用于合并单元刻度校准等保留业务。 */
typedef bool (*callback_recvfrom_ad)(uint8_t *p_car_ad);

/**
 * @brief 将AD监视车厢回调给业务层。
 * @param pCallback 业务层处理函数。
 * @return 成功返回1，尚未收到过AD车厢或参数非法返回-1。
 */
int32_t ad_rxfifo_to_app(callback_recvfrom_ad pCallback);

/**
 * @brief 获取PSCODE可视化算法块使用的AD有效数据区。
 * @return 最近一次解析到的AD数据负载指针；尚未收到过AD车厢时返回NULL。
 */
uint8_t *platform_ad_get_payload(void);

/**
 * @brief 获取AD诊断信息。
 * @return AD诊断信息指针。
 */
diag_info_t *platform_ad_get_diag_info(void);


#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* PLATFORM_COMM_AD_H */
