/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pscPlatform.c
 *@author     jinyangh
 *@date       2026.02.25
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.02.25  1.0       jinyangh    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "pscPlatform.h"
#include "pscCom.h"
#include "spi_fpga.h"
#include "ipc_data_drv.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
#ifdef CORE_R5F0
PSCCHAR g_hardware_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R0";
PSCCHAR g_platform_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R0";
#endif

#ifdef CORE_R5F1
PSCCHAR g_hardware_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R1";
PSCCHAR g_platform_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R1";
#endif

#ifdef CORE_R5F2
PSCCHAR g_hardware_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R2";
PSCCHAR g_platform_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R2";
#endif

#ifdef CORE_R5F3
PSCCHAR g_hardware_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R3";
PSCCHAR g_platform_name[SIZE_PLATFORM_NAME] = "CPEMC_2A_R3";
#endif

PSCBYTE g_core_name[PSC_CORE_NUM][VERSION_STRING_SIZE / 2] =
    {"R5F0", "R5F1", "R5F2", "R5F3"};

tPscSetData *setDataTablePtr = &SetDataTable;

uint32_t     PscCoreIsrTime[PSC_CORE_NUM]; // 每个核的中断时间
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
uint8_t PscGetCoreId(void)
{
    return CORE_NR;
}

void PscResVersionShare(void)
{
    uint8_t flag = 0xAC;
    ipc_data_drv_write(1, (uint8_t *)&resVersion_g, sizeof(resVersion_g));
    ipc_data_drv_write(0, (uint8_t *)&flag, sizeof (flag));
}

void PscGetResVersionShare(void)
{
    static uint8_t get_ver_flag = 0x07;
    uint8_t flag                = 0;

    if (get_ver_flag)
    {
        if (get_ver_flag & 0x01)
        {
            ipc_data_drv_read(r1, 0, (uint8_t *)&flag, sizeof (flag));
            if (flag == 0xAC)
            {
                ipc_data_drv_read(r1, 1, (uint8_t *)&resVersionMultiCore[1], sizeof (resVersionMultiCore[1]));
                get_ver_flag &= ~0x01;
                flag = 0;
            }
        }

        if (get_ver_flag & 0x02)
        {
            ipc_data_drv_read(r2, 0, (uint8_t *)&flag, sizeof (flag));
            if (flag == 0xAC)
            {
                ipc_data_drv_read(r2, 1, (uint8_t *)&resVersionMultiCore[2], sizeof (resVersionMultiCore[2]));
                get_ver_flag &= ~0x02;
                flag = 0;
            }
        }

        if (get_ver_flag & 0x04)
        {
            ipc_data_drv_read(r3, 0, (uint8_t *)&flag, sizeof (flag));
            if (flag == 0xAC)
            {
                ipc_data_drv_read(r3, 1, (uint8_t *)&resVersionMultiCore[3], sizeof (resVersionMultiCore[3]));
                get_ver_flag &= ~0x04;
                flag = 0;
            }
        }
    }
}

uint32_t PscGetCoreIsrTime(void)
{
    static uint8_t flag = 1;
    if (flag)
    {
        extern spi_init_param_t spi_init_param_private;
        memcpy(PscCoreIsrTime,&spi_init_param_private.core0_main_intr_time, sizeof(PscCoreIsrTime));
        flag = 0;
    }
    return PscCoreIsrTime[g_pscode_udp_info.pscode_src_port - PORT_ID_BASE];
}

void PscCacheInv(const void *addr, uint32_t size)
{
    CacheP_inv((void *)addr, size, CacheP_TYPE_ALL);
}

void PscCacheWb(const void *addr, uint32_t size)
{
    CacheP_wb((void *)addr, size, CacheP_TYPE_ALL);
}

void PscSetVariableStart()
{

}

void PscSetVariableEnd()
{

}

void PscGetWatchDataStart()
{

}

void PscGetWatchDataEnd()
{

}