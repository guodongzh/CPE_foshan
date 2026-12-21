/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pscPlatform.h
 *@author     jinyangh
 *@date       2026.02.25
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.02.25  1.0       jinyangh    example
 ******************************************************************************/
#ifndef _PSCPLATFORM_H
#define _PSCPLATFORM_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "CacheP.h"
#include "pscTypes.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define PSC_CORE_NUM    4

#ifdef CORE_R5F0
#define CORE_NR  0
#define PLATFORM_CPEMC_2A_R0 /* add your own plaform definitions, if required */
#endif
#ifdef CORE_R5F1
#define CORE_NR  1
#define PLATFORM_CPEMC_2A_R1 /* add your own plaform definitions, if required */
#endif
#ifdef CORE_R5F2
#define CORE_NR  2
#define PLATFORM_CPEMC_2A_R2 /* add your own plaform definitions, if required */
#endif
#ifdef CORE_R5F3
#define CORE_NR  3
#define PLATFORM_CPEMC_2A_R3 /* add your own plaform definitions, if required */
#endif

// CPE平台的整体可视化地址范围（包含所有核的可视化地址范围，用于管理核做有效地址判断）
#define PSCODE_ADDR_BASE            0xAF110000
#define PSCODE_ADDR_SIZE            0x4000000
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern PSCCHAR      g_hardware_name[];
extern PSCCHAR      g_platform_name[];
extern tPscSetData *setDataTablePtr;
extern tPscResVersionTable resVersionMultiCore[PSC_CORE_NUM];

uint8_t   PscGetCoreId(void);
void      PscResVersionShare(void);
void      PscGetResVersionShare(void);
uint32_t  PscGetCoreIsrTime(void);
void      PscCacheInv(const void *addr, uint32_t size);
void      PscCacheWb(const void *addr, uint32_t size);
void      PscSetVariableStart();
void      PscSetVariableEnd();
void      PscGetWatchDataStart();
void      PscGetWatchDataEnd();
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _PSCPLATFORM_H */