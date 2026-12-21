/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       must_all_include.h
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Header files related to the application layer.
 ******************************************************************************/
#ifndef _MUST_ALL_INCLUDE_H
#define _MUST_ALL_INCLUDE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef  CPU_PLATFORM_TI6442
    #define		WATCHDOG_FUNC					// Watchdog功能
    // #define             PSCODE_FUNC_RUN				// PSCODE可视化功能
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#ifndef WINNT
#include "main.h"
#else
#include "../../../../TI_6442_vc_prj/TI_6442_Core0_vc_prj/win_core0_prog/TI6442_Core0_win_prog/prog_all_include.h"
typedef char			bool;
#endif


#include <string.h>
#include "app_main.h"
#include "handle_int_prog.h"
#include "app_register.h"
#include "app_init_prog.h"
#include "hard_drv_prog.h"
#include "cfg_prase_app.h"
#include "wdg_monitor.h"
#ifndef WINNT
#include "down_file_can_interface.h"
#endif

#include "pscode_main.h"
#include "time_all_include.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
typedef char               sint8;
typedef char               int8;
typedef unsigned char      uint8;
typedef short              int16;
typedef short              sint16;
typedef unsigned short     uint16;
typedef int                int32;
typedef int                sint32;
typedef unsigned int       uint32;
typedef long long          int64;
typedef unsigned long long uint64;
typedef float              float32;
typedef double             float64;

#ifndef SWITCH_ON
#define SWITCH_ON               0xaa
#endif
#ifndef SWITCH_OFF
#define SWITCH_OFF              0x55
#endif
#ifndef TRUE
#define TRUE                    1
#endif
#ifndef FALSE
#define FALSE                   0
#endif
#ifndef true
#define true  1
#endif
#ifndef false
#define false                   0
#endif

//#define		TIME_MANAGE_FUNC			//对时管理功能宏定义

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _MUST_ALL_INCLUDE_H */