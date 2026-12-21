/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       mpu_config.c
 *@author     wenjunf
 *@date       2024.07.08
 *@brief      MPU缓存配置
 *@par        History
 *Date        Version   Author     Description
 *2024.07.08  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include <kernel/dpl/MpuP_armv7.h>
#include "ti_dpl_config.h"
#include "CacheP.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/* ----------- CacheP ----------- */
const CacheP_Config gCacheConfig RODATA_CFG_SECTION = {
    .enable            = 1,
    .enableForceWrThru = 0,
};

/* ----------- MpuP_armv7 ----------- */
#define CONFIG_MPU_NUM_REGIONS (9u)

const MpuP_Config gMpuConfig RODATA_CFG_SECTION = {
    .numRegions             = CONFIG_MPU_NUM_REGIONS,
    .enableBackgroundRegion = 0,
    .enableMpu              = 1,
};

const MpuP_RegionConfig gMpuRegionConfig[CONFIG_MPU_NUM_REGIONS] RODATA_CFG_SECTION = {
    {
        /* Region 0 configuration: complete 32 bit address space = 2Gbits */
        .baseAddr = 0x0u,
        .size     = MpuP_RegionSize_2G,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 0,
                .isBufferable         = 0,
                .isSharable           = 1,
                .isExecuteNever       = 1,
                .tex                  = 0,
                .accessPerm           = MpuP_AP_S_RW_U_R,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 1 configuration:32 KB ATCM */
        .baseAddr = 0x0u,
        .size     = MpuP_RegionSize_32K,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 0,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_S_RW_U_R,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 2 configuration: 32 KB BTCM */
        .baseAddr = 0x41010000u,
        .size     = MpuP_RegionSize_32K,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 0,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_S_RW_U_R,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 3 configuration:2 MB MSRAM RAM */
        .baseAddr = 0x70000000u,
        .size     = MpuP_RegionSize_2M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 0,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 4 configuration: 2GB DDR RAM Cached */
        .baseAddr = 0x80000000u,
        .size     = MpuP_RegionSize_2G,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 0,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
#ifdef CORE_R5F0
    {
        /* Region 5 configuration: IPC to Linux R0 Space: 1MB DDR RAM */
        .baseAddr = 0xA0000000u,
        .size     = MpuP_RegionSize_1M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 0,
                .isBufferable         = 0,
                .isSharable           = 1,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
#endif /* #ifdef CORE_R5F0 */
#ifdef CORE_R5F1
    {
        /* Region 5 configuration: IPC to Linux R1 Space: 1MB DDR RAM */
        .baseAddr = 0xA1000000u,
        .size     = MpuP_RegionSize_1M,
        .attrs    = {.isEnable             = 1,
                     .isCacheable          = 0,
                     .isBufferable         = 0,
                     .isSharable           = 1,
                     .isExecuteNever       = 1,
                     .tex                  = 1,
                     .accessPerm           = MpuP_AP_ALL_RW,
                     .subregionDisableMask = 0x0u},
    },
#endif /* #ifdef CORE_R5F1 */
#ifdef CORE_R5F2
    {
        /* Region 5 configuration: IPC to Linux R2 Space: 1MB DDR RAM */
        .baseAddr = 0xA2000000u,
        .size     = MpuP_RegionSize_1M,
        .attrs    = {.isEnable             = 1,
                     .isCacheable          = 0,
                     .isBufferable         = 0,
                     .isSharable           = 1,
                     .isExecuteNever       = 1,
                     .tex                  = 1,
                     .accessPerm           = MpuP_AP_ALL_RW,
                     .subregionDisableMask = 0x0u},
    },
#endif /* #ifdef CORE_R5F2 */
#ifdef CORE_R5F3
    {
        /* Region 5 configuration: IPC to Linux R3 Space: 1MB DDR RAM */
        .baseAddr = 0xA3000000u,
        .size     = MpuP_RegionSize_1M,
        .attrs    = {.isEnable             = 1,
                     .isCacheable          = 0,
                     .isBufferable         = 0,
                     .isSharable           = 1,
                     .isExecuteNever       = 1,
                     .tex                  = 1,
                     .accessPerm           = MpuP_AP_ALL_RW,
                     .subregionDisableMask = 0x0u},
    },
#endif /* #ifdef CORE_R5F3 */
    {
        /* Region 6 configuration: Four Remote Data Space: 1MB DDR RAM */
        .baseAddr = 0xA4000000u,
        .size     = MpuP_RegionSize_1M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 0,
                .isBufferable         = 0,
                .isSharable           = 1,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
// TFR MPU
#if 0
    {
        /* Region 7 configuration: TFR Data Space: 80MB*2=160MB DDR RAM */
        .baseAddr = 0xA4100000u,
        .size     = MpuP_RegionSize_128M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 0,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 8 configuration: TFR Data Space: 80MB*2=160MB DDR RAM */
        .baseAddr = 0xAC100000u,
        .size     = MpuP_RegionSize_32M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
#endif
    {
        /* Region 9 configuration:64 KB DDR LOG RAM */
        .baseAddr = 0xAF100000u,
        .size     = MpuP_RegionSize_64K,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 0,
                .isBufferable         = 0,
                .isSharable           = 1,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
#if 1
//    {
//        /* Region 10 configuration: OpenMPC_VAR_MEM: 16MB*4 DDR RAM */
//        .baseAddr = 0xAF110000u,
//        .size     = MpuP_RegionSize_64M,
//        .attrs =
//            {
//                .isEnable             = 1,
//                .isCacheable          = 1,
//                .isBufferable         = 1,
//                .isSharable           = 0,
//                .isExecuteNever       = 1,
//                .tex                  = 1,
//                .accessPerm           = MpuP_AP_ALL_RW,
//                .subregionDisableMask = 0x0u,
//            },
//    },
#else
    {
        /* Region 10 configuration: OpenMPC_VAR_MEM: 16MB*4 DDR RAM */
        .baseAddr = 0xB60A0000u,
        .size     = MpuP_RegionSize_64M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
#endif
#if 0
    {
        /* Region 11 configuration: PCIE_Inbound: 32MB RAM*/
        .baseAddr = 0xB4000000u,
        .size     = MpuP_RegionSize_32M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 12 configuration: ETH_RX_SHM_MEM: 32*2=64KB RAM*/
        .baseAddr = 0xB6000000u,
        .size     = MpuP_RegionSize_64K,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 13 configuration: TX_RX_ETH_MEM1: set no cache*/
        .baseAddr = 0xB6010000u,
        .size     = MpuP_RegionSize_512K,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
    {
        /* Region 14 configuration: TX_RX_ETH_MEM1: set no cache*/
        .baseAddr = 0xB6090000u,
        .size     = MpuP_RegionSize_64K,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 1,
                .isBufferable         = 1,
                .isSharable           = 0,
                .isExecuteNever       = 1,
                .tex                  = 1,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
#endif
    {
        /* Region 15 configuration: PCIE0_DAT0 */
        .baseAddr = 0x68000000u,
        .size     = MpuP_RegionSize_128M,
        .attrs =
            {
                .isEnable             = 1,
                .isCacheable          = 0,
                .isBufferable         = 0,
                .isSharable           = 1,
                .isExecuteNever       = 1,
                .tex                  = 0,
                .accessPerm           = MpuP_AP_ALL_RW,
                .subregionDisableMask = 0x0u,
            },
    },
};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/* This function is called by _c_int00 */
void BOOT_SECTION __mpu_init()
{
    MpuP_init();

    CacheP_init();
}