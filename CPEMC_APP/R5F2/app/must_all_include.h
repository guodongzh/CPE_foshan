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

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "main.h"
#include "app_main.h"
#include "app_register.h"
#include "handle_int_prog.h"
//lib
#include "pscode_main.h"
#include "pscode_func_run.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define  PSCODE_FUNC_RUN      1
#define  UDP_IP_STACK_EN      0


#ifdef WINNT
typedef char                    sint8;
typedef char                    int8;
typedef char                    bool;
typedef unsigned char           uint8;
typedef short                   int16;
typedef short                   sint16;
typedef unsigned short          uint16;
typedef int                     int32;
typedef int                     sint32;
typedef unsigned int            uint32;
typedef long long               int64;
typedef unsigned long long      uint64;
typedef float                   float32;
typedef double                  float64;

#define SWITCH_ON               0xaa
#define SWITCH_OFF              0x55
#define TRUE                    1
#define true                    1
#define FALSE                   0
#define false                   0
#endif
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
