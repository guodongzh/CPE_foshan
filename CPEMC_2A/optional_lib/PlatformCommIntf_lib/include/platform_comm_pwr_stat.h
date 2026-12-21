/**
 *************************************************************************
 * @file      platform_comm_pwr_stat.h
 * @author    wenjunf
 * @date      2024/4/22
 * @brief     电源板告警IO信号接口
 * @attention None
 *************************************************************************
 */
#ifndef PLATFORM_COMM_PWR_STAT_H_
#define PLATFORM_COMM_PWR_STAT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>
#include "ti_drivers_open_close.h"

/**
 * @brief 读取电源板告警IO状态。
 * @param pwrNr 电源板序号。
 * @param pwrext  返回在位状态的缓存指针。
 * @param pwrfala 返回告警状态的缓存指针。
 * @return 0表示读取成功，其他值表示读取失败。
 */
uint8_t platform_comm_get_pwrstat(uint8_t pwrNr, uint8_t *pwrext, uint8_t *pwrfala);



#ifdef __cplusplus
}
#endif

#endif /* PLATFORM_COMM_PWR_STAT_H_ */
