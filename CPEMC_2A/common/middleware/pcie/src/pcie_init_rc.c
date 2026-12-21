/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pcie_init_rc.c
 *@author     wenjunf
 *@date       2025.03.14
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.14  1.0       wenjunf    example
 ******************************************************************************/
#ifdef CORE_R5F0
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "pcie_init_rc.h"
#include "pcie_fpga.h"
#include "wdg_monitor.h"
#include "common_lib_base_types.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
Pcie_MsiIsrCtrl gPcieMsiIsrCtrlConfigPcie0;
uint8_t         gPcieMsiRingMemConfigPcie0[128] __attribute__((aligned(128)));

Pcie_MsixIsrCtrl gPcieMsixIsrCtrlConfigPcie0;
uint8_t          gPcieMsixRingMemConfigPcie0[128] __attribute__((aligned(128)));
Pcie_MsixTbl     gPcieMsixTblConfigPcie0 __attribute__((aligned(128)));

/* Outbound region settings */
Pcie_ObAtuCfg obAtuConfigPcie0[] = {
    {
        .regionIndex      = 1,
        .tlpType          = PCIE_TLP_TYPE_MEM,
        .lowerBaseAddr    = PCIE_XDMA_MEM_BASE,  // 暂未使用
        .upperBaseAddr    = 0x0,
        .regionWindowSize = 4095,
        .lowerTargetAddr  = PCIE_OB_LO_XDMA_RC,
        .upperTargetAddr  = 0x0,
    },
    {
        .regionIndex      = 2,
        .tlpType          = PCIE_TLP_TYPE_MEM,
        .lowerBaseAddr    = PCIE_XDMA_BYPASS_BASE,  // 用于CPU下发配置
        .upperBaseAddr    = 0x0,
        .regionWindowSize = 4095,
        .lowerTargetAddr  = PCIE_OB_LO_XDMA_BYPASS_RC,
        .upperTargetAddr  = 0x0,
    },
};

/* Inbound region settings */
Pcie_IbAtuCfg ibAtuConfigPcie0[] = {
    {
        .regionIndex      = 0,
        .tlpType          = PCIE_TLP_TYPE_MEM,
        .lowerBaseAddr    = (uint32_t)ib_space,
        .upperBaseAddr    = 0x0,
        .regionWindowSize = PCIE_INBOUND_LIMIT_MASK,
        .lowerTargetAddr  = (uint32_t)ib_space,
        .upperTargetAddr  = 0x0,
        .barAperture      = PCIE_RCBARA_32M,
        .barCfg           = PCIE_BARC_32B_MEM_BAR_NON_PREFETCH,
    },
    {
        .regionIndex      = 1,
        .tlpType          = PCIE_TLP_TYPE_MEM,
        .lowerBaseAddr    = (uint32_t)ib_sram_space,
        .upperBaseAddr    = 0x0,
        .regionWindowSize = PCIE_INBOUND_LIMIT_MASK,
        .lowerTargetAddr  = (uint32_t)ib_sram_space,
        .upperTargetAddr  = 0x0,
        .barAperture      = PCIE_RCBARA_256K,
        .barCfg           = PCIE_BARC_32B_MEM_BAR_NON_PREFETCH,
    },
};

/* PCIe Driver Attributes */
Pcie_Attrs gPcieAttrs[CONFIG_PCIE_NUM_INSTANCES] = {
    {
        .deviceNum         = 0,
        .operationMode     = PCIE_RC_MODE,
        .gen               = PCIE_GEN2,
        .numLanes          = 1,
        .obAtu             = obAtuConfigPcie0,
        .obAtuNum          = 2,
        .ibAtu             = ibAtuConfigPcie0,
        .ibAtuNum          = 2,
        .msiGlobalEventNum = 0,
        .msiRingNum        = 0,
        .msiIntNum         = 0,
        .msiIrqEnableFlag  = 0,
        .msiIsrCtrl        = &gPcieMsiIsrCtrlConfigPcie0,
        .msiRingMem        = &gPcieMsiRingMemConfigPcie0[0],

        .msixGlobalEventNum = 0,
        .msixRingNum        = 0,
        .msixIntNum         = 0,
        .msixIrqEnableFlag  = 0,
        .epMsixTbl          = &gPcieMsixTblConfigPcie0,
        .msixIsrCtrl        = &gPcieMsixIsrCtrlConfigPcie0,
        .msixRingMem        = &gPcieMsixRingMemConfigPcie0[0],
    },
};

/* Pcie objects - initialized by the driver */
static Pcie_Object gPcieObjects[CONFIG_PCIE_NUM_INSTANCES];

/* Pcie driver configuration */
Pcie_Config gPcieConfig[CONFIG_PCIE_NUM_INSTANCES] = {
    {
        &gPcieObjects[CONFIG_PCIE0],
        &gPcieAttrs[CONFIG_PCIE0],
    },
};

uint32_t gPcieConfigNum = CONFIG_PCIE_NUM_INSTANCES;

/* PCIe Driver handles */
Pcie_Handle gPcieHandle[CONFIG_PCIE_NUM_INSTANCES];
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void Drivers_pcieInit(void);
static void Drivers_pcieOpen(void);
static void Drivers_pcieClose(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void pcie_rc_init_main(void)
{
    int32_t  status = SystemP_SUCCESS;
    uint32_t devId;
    uint32_t vndId;

    Drivers_pcieInit();
    Drivers_pcieOpen();

    /* Get EP Device Id and Vendor Id */
    status = Pcie_getVendorId(gPcieHandle[CONFIG_PCIE0], PCIE_LOCATION_REMOTE, &vndId, &devId);
    if (SystemP_SUCCESS == status)
    {
        DebugP_log("[R0] PCIe Endpoint Device ID: 0x%X\r\n", devId);
        DebugP_log("[R0] PCIe Endpoint Vendor ID: 0x%X\r\n", vndId);
        drv_init_flag.gPcieOpenFlag = SWITCH_ON;
        cache_wb_com(&drv_init_flag, sizeof(drv_init_flag), CacheP_TYPE_ALL);
    }
    else
    {
        DebugP_logError("[R0] PCIe Unable to read Endpoint Device & Vendor ID!\r\n");
    }
}

static void Drivers_pcieInit(void)
{
    Pcie_init();
}

static void Drivers_pcieOpen(void)
{
    uint32_t instCnt;
    int32_t  status = SystemP_SUCCESS;

    for (instCnt = 0U; instCnt < CONFIG_PCIE_NUM_INSTANCES; instCnt++)
    {
        gPcieHandle[instCnt] = NULL; /* Init to NULL so that we can exit gracefully */
    }

    /* Open all instances */
    for (instCnt = 0U; instCnt < CONFIG_PCIE_NUM_INSTANCES; instCnt++)
    {
        gPcieHandle[instCnt] = Pcie_open(instCnt);
        if (NULL == gPcieHandle[instCnt])
        {
            DebugP_logError("Pcie open failed for instance %d !!!\r\n", instCnt);
            status = SystemP_FAILURE;
            break;
        }
    }

    if (SystemP_FAILURE == status)
    {
        Drivers_pcieClose(); /* Exit gracefully */
    }

    return;
}

static void Drivers_pcieClose(void)
{
    uint32_t instCnt;

    /* Close all instances that are open */
    for (instCnt = 0U; instCnt < CONFIG_PCIE_NUM_INSTANCES; instCnt++)
    {
        if (gPcieHandle[instCnt] != NULL)
        {
            Pcie_close(gPcieHandle[instCnt]);
            gPcieHandle[instCnt] = NULL;
        }
    }

    return;
}
#endif