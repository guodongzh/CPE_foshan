/**
 *************************************************************************
 * @file      pwr_stat.h
 * @author    wenjunf
 * @date      2024/4/22
 * @brief     电源板告警IO信号接口
 * @attention None
 *************************************************************************
 */
#ifndef PWR_STAT_H_
#define PWR_STAT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>
#include "platform_comm_pwr_stat.h"

uint8_t  get_pwrstat(uint8_t pwrNr, uint8_t* pwrext, uint8_t* pwrfala);



#ifdef __cplusplus
}
#endif

#endif