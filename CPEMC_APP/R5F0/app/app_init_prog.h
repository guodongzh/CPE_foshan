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
#ifndef _APP_INIT_PROG_H__
#define _APP_INIT_PROG_H__

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "platform_comm_geth.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/

void app_init(void);
void app_bsp_param_init(void);
void app_init_main_prog(void);

extern core_runtime_state_t g_core_runtime_state;
void app_rtc_irigb_init_prog(void);
void set_all_port_ip(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _APP_MAIN_H */