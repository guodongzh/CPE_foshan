/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       app_main.h
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide application layer templates.
 ******************************************************************************/
#ifndef _APP_MAIN_H
#define _APP_MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "spi_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct
{
    uint32_t task_1ms;
    uint32_t task_10ms;
    uint32_t task_100ms;
    uint32_t task_500ms;
    uint32_t task_1s;
    uint32_t task_10s;
    uint32_t task_1min;
    uint32_t task_12h;
    uint32_t task_24h;
    uint32_t start_time;
    uint32_t read_optical_U_analog_data_task;
    uint32_t set_rtc_time_12h;  // 对时后每12小时设置一次时钟
} TASK_TIME_STRUCT;

typedef struct
{
    uint32_t read_optical_U_analog_data_task;
    uint32_t set_rtc_time_12h;  // 对时后每12小时设置一次时钟
} rtc_irgb_template;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern spi_init_param_t spi_init_param_shm;
extern spi_init_param_t spi_init_param_private;

void app_init(void);
void app_main(void);
void app_register_init(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _APP_MAIN_H */