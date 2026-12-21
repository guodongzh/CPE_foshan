/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ti_drivers_open_close.c
 *@author     wenjunf
 *@date       2025.08.18
 *@brief      外设接口驱动初始化
 *@par        History
 *Date        Version   Author     Description
 *2025.08.18  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "ti_drivers_open_close.h"
#include "CycleCounterP.h"
#include "ti_dpl_config.h"
#include "wdg_monitor.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/*
 * I2C
 */
/* I2C Driver handles */
I2C_Handle gI2cHandle[CONFIG_I2C_NUM_INSTANCES];
/* I2C Driver Parameters */
I2C_Params gI2cParams[CONFIG_I2C_NUM_INSTANCES] = {
    {
        .transferMode        = I2C_MODE_BLOCKING,
        .transferCallbackFxn = NULL,
        .bitRate             = I2C_400KHZ,
    },
    {
        .transferMode        = I2C_MODE_BLOCKING,
        .transferCallbackFxn = NULL,
        .bitRate             = I2C_400KHZ,
    },
};

/* I2C atrributes */
I2C_HwAttrs gI2cHwAttrs[CONFIG_I2C_NUM_INSTANCES] = {
    {
        .baseAddr      = CSL_I2C0_CFG_BASE,
        .intNum        = 193,
        .eventId       = 0,
        .funcClk       = 96000000U,
        .enableIntr    = 0,
        .ownTargetAddr = {0x1C, 0x1C, 0x1C, 0x1C},
    },
    {
        .baseAddr      = CSL_I2C1_CFG_BASE,
        .intNum        = 194,
        .eventId       = 0,
        .funcClk       = 96000000U,
        .enableIntr    = 0,
        .ownTargetAddr = {0x1C, 0x1C, 0x1C, 0x1C},
    },
};

/* I2C objects - initialized by the driver */
I2C_Object gI2cObjects[CONFIG_I2C_NUM_INSTANCES];
/* I2C driver configuration */
I2C_Config gI2cConfig[CONFIG_I2C_NUM_INSTANCES] = {
    {
        .object  = &gI2cObjects[CONFIG_I2C0],
        .hwAttrs = &gI2cHwAttrs[CONFIG_I2C0],
    },
    {
        .object  = &gI2cObjects[CONFIG_I2C1],
        .hwAttrs = &gI2cHwAttrs[CONFIG_I2C1],
    },
};

uint32_t gI2cConfigNum = CONFIG_I2C_NUM_INSTANCES;

/*
 * OSPI
 */
/* OSPI Driver handles */
OSPI_Handle gOspiHandle[CONFIG_OSPI_NUM_INSTANCES];
/* OSPI Driver Parameters */
OSPI_Params gOspiParams[CONFIG_OSPI_NUM_INSTANCES] = {
    {
        .ospiDmaChIndex = -1,
    },
};

OSPI_Attrs gOspiAttrs[CONFIG_OSPI_NUM_INSTANCES] = {
    {
        .baseAddr      = CSL_FSS0_OSPI0_CTRL_BASE,
        .dataBaseAddr  = CSL_FSS0_DAT_REG1_BASE,
        .inputClkFreq  = 133333333U,
        .intrNum       = 171U,
        .intrEnable    = FALSE,
        .intrPriority  = 4U,
        .dmaEnable     = FALSE,
        .phyEnable     = FALSE,
        .dacEnable     = FALSE,
        .chipSelect    = OSPI_CS1,  // TODO 默认应用程序使用 CS1-FALSH1
        .frmFmt        = OSPI_FF_POL0_PHA0,
        .decChipSelect = OSPI_DECODER_SELECT4,
        .baudRateDiv   = 4,
    },
};
/* OSPI objects - initialized by the driver */
OSPI_Object gOspiObjects[CONFIG_OSPI_NUM_INSTANCES];
/* OSPI driver configuration */
OSPI_Config gOspiConfig[CONFIG_OSPI_NUM_INSTANCES] = {
    {
        &gOspiAttrs[CONFIG_OSPI0],
        &gOspiObjects[CONFIG_OSPI0],
    },
};

uint32_t       gOspiConfigNum                                = CONFIG_OSPI_NUM_INSTANCES;
uint32_t       gOspiDmaConfigNum                             = CONFIG_OSPI_NUM_DMA_INSTANCES;
OSPI_DmaConfig gOspiDmaConfig[CONFIG_OSPI_NUM_DMA_INSTANCES] = {};

/*
 * MCSPI
 */

/* MCSPI atrributes */
static MCSPI_Attrs gMcspiAttrs[CONFIG_MCSPI_NUM_INSTANCES] =
    {
        {
            .baseAddr           = CSL_MCU_MCSPI1_CFG_BASE,
            .inputClkFreq       = 50000000U,
            .intrNum            = 209,
            .operMode           = MCSPI_OPER_MODE_POLLED,
            .chMode             = MCSPI_CH_MODE_SINGLE,
            .pinMode            = MCSPI_PINMODE_4PIN,
            .initDelay          = MCSPI_INITDLY_0,
        },
};
/* MCSPI objects - initialized by the driver */
static MCSPI_Object gMcspiObjects[CONFIG_MCSPI_NUM_INSTANCES];
/* MCSPI driver configuration */
MCSPI_Config gMcspiConfig[CONFIG_MCSPI_NUM_INSTANCES] =
    {
        {
            &gMcspiAttrs[CONFIG_MCSPI0],
            &gMcspiObjects[CONFIG_MCSPI0],
        },
};

uint32_t gMcspiConfigNum = CONFIG_MCSPI_NUM_INSTANCES;

MCSPI_DmaConfig gMcspiDmaConfig =
    {
        .fxns        = NULL,
        .mcspiDmaArgs = (void *)NULL,
};

uint32_t gMcspiDmaConfigNum = CONFIG_MCSPI_NUM_DMA_INSTANCES;

/* MCSPI Driver handles */
MCSPI_Handle gMcspiHandle[CONFIG_MCSPI_NUM_INSTANCES];
/* MCSPI Driver Open Parameters */
MCSPI_OpenParams gMcspiOpenParams[CONFIG_MCSPI_NUM_INSTANCES] =
    {
        {
            .transferMode           = MCSPI_TRANSFER_MODE_BLOCKING,
            .transferTimeout        = SystemP_WAIT_FOREVER,
            .transferCallbackFxn    = NULL,
            .msMode                 = MCSPI_MS_MODE_CONTROLLER,
            .mcspiDmaIndex = -1,
        },
};
/* MCSPI Driver Channel Configurations */
MCSPI_ChConfig gConfigMcspi0ChCfg[CONFIG_MCSPI0_NUM_CH] =
    {
        {
            .chNum              = MCSPI_CHANNEL_0,
            .frameFormat        = MCSPI_FF_POL0_PHA0,
            .bitRate            = 40000000, // 40MHz
            .csPolarity         = MCSPI_CS_POL_LOW,
            .trMode             = MCSPI_TR_MODE_TX_RX,
            .inputSelect        = MCSPI_IS_D1,
            .dpe0               = MCSPI_DPE_ENABLE,
            .dpe1               = MCSPI_DPE_DISABLE,
            .slvCsSelect        = MCSPI_SLV_CS_SELECT_0,
            .startBitEnable     = FALSE,
            .startBitPolarity   = MCSPI_SB_POL_LOW,
            .csIdleTime         = MCSPI_TCS0_0_CLK,
            .defaultTxData      = 0x0U,
            .txFifoTrigLvl      = 16U,
            .rxFifoTrigLvl      = 16U,
        },
};


/*
 * IPC-RPMessage
 */
uint8_t gRPMessageVringMem[IPC_RPMESSAGE_NUM_VRINGS][IPC_RPMESSAGE_VRING_SIZE]
    __attribute__((aligned(128), section(".bss.ipc_vring_mem")));

#ifdef CORE_R5F0
const RPMessage_ResourceTable gRPMessage_linuxResourceTable
    __attribute__((section(".resource_table"), aligned(4096))) = {
        {
            1U,      /* we're the first version that implements this */
            2U,      /* number of entries, MUST be 2 */
            {0U, 0U} /* reserved, must be zero */
        },
        /* offsets to the entries */
        {offsetof(RPMessage_ResourceTable, vdev), offsetof(RPMessage_ResourceTable, trace)},
        /* vdev entry */
        {RPMESSAGE_RSC_TYPE_VDEV, RPMESSAGE_RSC_VIRTIO_ID_RPMSG, 0U, 1U, 0U, 0U, 0U, 2U, {0U, 0U}},
        /* the two vrings */
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 1U, 0U},
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 2U, 0U},
        {
            (RPMESSAGE_RSC_TRACE_INTS_VER0 | RPMESSAGE_RSC_TYPE_TRACE),
            (uint32_t)gDebugMemLog,
            DebugP_MEM_LOG_SIZE,
            0,
            "trace:r5fss0_0",
        },
};
#endif
#ifdef CORE_R5F1
const RPMessage_ResourceTable gRPMessage_linuxResourceTable
    __attribute__((section(".resource_table"), aligned(4096))) = {
        {
            1U,      /* we're the first version that implements this */
            2U,      /* number of entries, MUST be 2 */
            {0U, 0U} /* reserved, must be zero */
        },
        /* offsets to the entries */
        {offsetof(RPMessage_ResourceTable, vdev), offsetof(RPMessage_ResourceTable, trace)},
        /* vdev entry */
        {RPMESSAGE_RSC_TYPE_VDEV, RPMESSAGE_RSC_VIRTIO_ID_RPMSG, 0U, 1U, 0U, 0U, 0U, 2U, {0U, 0U}},
        /* the two vrings */
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 1U, 0U},
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 2U, 0U},
        {
            (RPMESSAGE_RSC_TRACE_INTS_VER0 | RPMESSAGE_RSC_TYPE_TRACE),
            (uint32_t)gDebugMemLog,
            DebugP_MEM_LOG_SIZE,
            0,
            "trace:r5fss0_1",
        },
};
#endif
#ifdef CORE_R5F2
const RPMessage_ResourceTable gRPMessage_linuxResourceTable
    __attribute__((section(".resource_table"), aligned(4096))) = {
        {
            1U,      /* we're the first version that implements this */
            2U,      /* number of entries, MUST be 2 */
            {0U, 0U} /* reserved, must be zero */
        },
        /* offsets to the entries */
        {offsetof(RPMessage_ResourceTable, vdev), offsetof(RPMessage_ResourceTable, trace)},
        /* vdev entry */
        {RPMESSAGE_RSC_TYPE_VDEV, RPMESSAGE_RSC_VIRTIO_ID_RPMSG, 0U, 1U, 0U, 0U, 0U, 2U, {0U, 0U}},
        /* the two vrings */
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 1U, 0U},
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 2U, 0U},
        {
            (RPMESSAGE_RSC_TRACE_INTS_VER0 | RPMESSAGE_RSC_TYPE_TRACE),
            (uint32_t)gDebugMemLog,
            DebugP_MEM_LOG_SIZE,
            0,
            "trace:r5fss1_0",
        },
};
#endif
#ifdef CORE_R5F3
const RPMessage_ResourceTable gRPMessage_linuxResourceTable
    __attribute__((section(".resource_table"), aligned(4096))) = {
        {
            1U, /* we're the first version that implements this */
            2U, /* number of entries, MUST be 2 */
            {0U, 0U} /* reserved, must be zero */
        },
        /* offsets to the entries */
        {offsetof(RPMessage_ResourceTable, vdev), offsetof(RPMessage_ResourceTable, trace)},
        /* vdev entry */
        {RPMESSAGE_RSC_TYPE_VDEV, RPMESSAGE_RSC_VIRTIO_ID_RPMSG, 0U, 1U, 0U, 0U, 0U, 2U, {0U, 0U}},
        /* the two vrings */
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 1U, 0U},
        {RPMESSAGE_RSC_VRING_ADDR_ANY, 4096U, 256U, 2U, 0U},
        {
            (RPMESSAGE_RSC_TRACE_INTS_VER0 | RPMESSAGE_RSC_TYPE_TRACE),
            (uint32_t)gDebugMemLog,
            DebugP_MEM_LOG_SIZE,
            0,
            "trace:r5fss1_1",
        },
};
#endif

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static int32_t UDMA_Lib_Init();
static void    IpcNotify_initByCoreId(uint32_t coreId);
static void    RPMessage_initByCoreId(uint32_t coreId);
static void    DDR_QOS_init(void);
static void    pwr_faila_alma_init(void);
void           monitor_lock(monitor_t monitor_type);
void           monitor_unlock(monitor_t monitor_type);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void System_init(void)
{
    /* DPL init sets up address transalation unit, on some CPUs this is needed
     * to access SCICLIENT services, hence this needs to happen first
     */
    Dpl_init();
    /* We should do sciclient init before we enable power and clock to the peripherals */
    /* SCICLIENT init */
    {
        int32_t retVal = SystemP_SUCCESS;
        retVal         = Sciclient_init(SELF_CORE_ID);
        DebugP_assertNoLog(SystemP_SUCCESS == retVal);
    }

    /* initialize PMU */
    CycleCounterP_init(SOC_getSelfCpuClk());
    /* initialize PowerClock */
    PowerClock_init();
    /* Now we can do pinmux */
    Pinmux_init();
    /* finally we initialize all peripheral drivers */
    GPIO_init();
#ifdef CORE_R5F0
    pwr_faila_alma_init();
    I2C_init();
    OSPI_init();
    DDR_QOS_init();
#endif
#ifdef CORE_R5F1
    MCSPI_init();
#endif
    /* UDMA-BCDMA*/
    //    UDMA_Lib_Init();
    /* IPC Notify */
    IpcNotify_initByCoreId(SELF_CORE_ID);
    /* IPC RPMessage */
    RPMessage_initByCoreId(SELF_CORE_ID);
}

void Drivers_open(void)
{
#ifdef CORE_R5F0
    Drivers_i2cOpen();
    Drivers_ospiOpen();
#endif
#ifdef CORE_R5F1
    Drivers_mcspiOpen();
#endif
}

#ifdef CORE_R5F0
void Drivers_i2cOpen(void)
{
    uint32_t instCnt;
    int32_t  status = SystemP_SUCCESS;

    for (instCnt = 0U; instCnt < CONFIG_I2C_NUM_INSTANCES; instCnt++)
    {
        gI2cHandle[instCnt] = NULL; /* Init to NULL so that we can exit gracefully */
    }

    /* Open all instances */
    for (instCnt = 0U; instCnt < CONFIG_I2C_NUM_INSTANCES; instCnt++)
    {
        gI2cHandle[instCnt] = I2C_open(instCnt, &gI2cParams[instCnt]);
        if (NULL == gI2cHandle[instCnt])
        {
            DebugP_logError("I2C open failed for instance %d !!!\r\n", instCnt);
            status = SystemP_FAILURE;
            break;
        }
    }
    (void)status;
    // DebugP_assert(status == SystemP_SUCCESS);
}

void Drivers_ospiOpen(void)
{
    uint32_t instCnt;
    int32_t  status = SystemP_SUCCESS;

    for (instCnt = 0U; instCnt < CONFIG_OSPI_NUM_INSTANCES; instCnt++)
    {
        gOspiHandle[instCnt] = NULL; /* Init to NULL so that we can exit gracefully */
    }

    /* Open all instances */
    for (instCnt = 0U; instCnt < CONFIG_OSPI_NUM_INSTANCES; instCnt++)
    {
        gOspiHandle[instCnt] = OSPI_open(instCnt, &gOspiParams[instCnt]);
        if (NULL == gOspiHandle[instCnt])
        {
            DebugP_logError("OSPI open failed for instance %d !!!\r\n", instCnt);
            status = SystemP_FAILURE;
            break;
        }
    }
    (void)status;
    // DebugP_assert(status == SystemP_SUCCESS);
}
#endif

static void DDR_QOS_init(void)
{
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS0_CORE0_MEM_R_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS0_CORE0_MEM_W_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS0_CORE1_MEM_R_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS0_CORE1_MEM_W_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS1_CORE0_MEM_R_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS1_CORE0_MEM_W_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS1_CORE1_MEM_R_CBASS_MAP);
    write_reg((QOS_R5_RW_MEM_MAP_EPRIORITY << 12) | (QOS_R5_RW_MEM_MAP_ORDERID << 4), QOS_R5FSS1_CORE1_MEM_W_CBASS_MAP);
    write_reg(DDR_DEF_PRIMAPx_VAL, COS_DDR16SS_V2A_DEF_PRI_MAP_REG);
}


#ifdef CORE_R5F1
void Drivers_mcspiOpen(void)
{
    uint32_t instCnt, chCnt;
    int32_t  status = SystemP_SUCCESS;

    for(instCnt = 0U; instCnt < CONFIG_MCSPI_NUM_INSTANCES; instCnt++)
    {
        gMcspiHandle[instCnt] = NULL;   /* Init to NULL so that we can exit gracefully */
    }

    /* Open all instances */
    for(instCnt = 0U; instCnt < CONFIG_MCSPI_NUM_INSTANCES; instCnt++)
    {
        gMcspiHandle[instCnt] = MCSPI_open(instCnt, &gMcspiOpenParams[instCnt]);
        if(NULL == gMcspiHandle[instCnt])
        {
            DebugP_logError("MCSPI open failed for instance %d !!!\r\n", instCnt);
            status = SystemP_FAILURE;
            break;
        }
    }

    /* Channel configuration */
    for(chCnt = 0U; chCnt < CONFIG_MCSPI0_NUM_CH; chCnt++)
    {
        status = MCSPI_chConfig(
            gMcspiHandle[CONFIG_MCSPI0],
            &gConfigMcspi0ChCfg[chCnt]);
        if(status != SystemP_SUCCESS)
        {
            DebugP_logError("CONFIG_MCSPI0 channel %d config failed !!!\r\n", chCnt);
            break;
        }
    }

    DebugP_assert(status == SystemP_SUCCESS);
}
#endif


/*
 * GPIO
 */
void GPIO_init()
{
    uint32_t baseAddr;

#ifdef CORE_R5F0
    /* LED0-Core0 */
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR);
    GPIO_setDirMode(baseAddr, SELF_CORE_LED_PIN, SELF_CORE_LED_DIR);

    // FPGA复位
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(F_CFG_PROG_B_B_BASE_ADDR);
    GPIO_setDirMode(baseAddr, F_CFG_PROG_B_B_PIN, F_CFG_PROG_B_B_DIR);
    GPIO_pinWriteLow(baseAddr, F_CFG_PROG_B_B_PIN);
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(F_CFG_PROG_B_A_BASE_ADDR);
    GPIO_setDirMode(baseAddr, F_CFG_PROG_B_A_PIN, F_CFG_PROG_B_A_DIR);
    GPIO_pinWriteLow(baseAddr, F_CFG_PROG_B_A_PIN);

    // FPGA_FLASH_SEL
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(M_FPGA_FLASH_SEL_A_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_FPGA_FLASH_SEL_A_PIN, M_FPGA_FLASH_SEL_A_DIR);
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(M_FPGA_FLASH_SEL_B_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_FPGA_FLASH_SEL_B_PIN, M_FPGA_FLASH_SEL_B_DIR);

    // PWR_FAILA and PWR_ALMA
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR_FAILA_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR_FAILA_PIN, M_PWR_FAILA_DIR);
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR_FAILB_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR_FAILB_PIN, M_PWR_FAILB_DIR);
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR_ALMA_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR_ALMA_PIN, M_PWR_ALMA_DIR);
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR_ALMB_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR_ALMB_PIN, M_PWR_ALMB_DIR);

    
#endif
#ifdef CORE_R5F1
    /* LED1-Core1 */
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR);
    GPIO_setDirMode(baseAddr, SELF_CORE_LED_PIN, SELF_CORE_LED_DIR);

    // AT24C256_WP
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(M_AT24C256_WP_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_AT24C256_WP_PIN, M_AT24C256_WP_DIR);
    // 禁用写保护
    GPIO_pinWriteLow(baseAddr, M_AT24C256_WP_PIN);

    // 电源告警(在位/5V掉电)
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR0_EXT_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR0_EXT_PIN, M_PWR0_EXT_DIR);
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR0_FALA_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR0_FALA_PIN, M_PWR0_FALA_DIR);
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR1_EXT_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR1_EXT_PIN, M_PWR1_EXT_DIR);
    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(M_PWR1_FALA_BASE_ADDR);
    GPIO_setDirMode(baseAddr, M_PWR1_FALA_PIN, M_PWR1_FALA_DIR);
#endif
#ifdef CORE_R5F2
    /* LED2-Core2 */
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR);
    GPIO_setDirMode(baseAddr, SELF_CORE_LED_PIN, SELF_CORE_LED_DIR);
#endif
#ifdef CORE_R5F3
    /* LED3-Core3 */
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR);
    GPIO_setDirMode(baseAddr, SELF_CORE_LED_PIN, SELF_CORE_LED_DIR);
#endif
}

/*
 * UDMA
 */
static int32_t UDMA_Lib_Init()
{
    int32_t       retVal;
    Udma_InitPrms initPrms;

    UdmaInitPrms_init(UDMA_INST_ID_BCDMA_0, &initPrms);
    retVal = Udma_init(&gUdmaDrvObj, &initPrms);
    if (UDMA_SOK != retVal)
    {
        DebugP_log("UDMA_Lib_Init: UDMA init failed!!\n");
    }
    return retVal;
}

/*
 * IPC Notify
 */
void IpcNotify_getConfig(IpcNotify_InterruptConfig **interruptConfig, uint32_t *interruptConfigNum)
{
    /* extern globals that are specific to this core */
#ifdef CORE_R5F0
    extern IpcNotify_InterruptConfig gIpcNotifyInterruptConfig_r5fss0_0[];
    extern uint32_t                  gIpcNotifyInterruptConfigNum_r5fss0_0;

    *interruptConfig    = &gIpcNotifyInterruptConfig_r5fss0_0[0];
    *interruptConfigNum = gIpcNotifyInterruptConfigNum_r5fss0_0;
#endif
#ifdef CORE_R5F1
    /* extern globals that are specific to this core */
    extern IpcNotify_InterruptConfig gIpcNotifyInterruptConfig_r5fss0_1[];
    extern uint32_t                  gIpcNotifyInterruptConfigNum_r5fss0_1;

    *interruptConfig    = &gIpcNotifyInterruptConfig_r5fss0_1[0];
    *interruptConfigNum = gIpcNotifyInterruptConfigNum_r5fss0_1;
#endif
#ifdef CORE_R5F2
    /* extern globals that are specific to this core */
    extern IpcNotify_InterruptConfig gIpcNotifyInterruptConfig_r5fss1_0[];
    extern uint32_t                  gIpcNotifyInterruptConfigNum_r5fss1_0;

    *interruptConfig    = &gIpcNotifyInterruptConfig_r5fss1_0[0];
    *interruptConfigNum = gIpcNotifyInterruptConfigNum_r5fss1_0;
#endif
#ifdef CORE_R5F3
    extern IpcNotify_InterruptConfig gIpcNotifyInterruptConfig_r5fss1_1[];
    extern uint32_t                  gIpcNotifyInterruptConfigNum_r5fss1_1;

    *interruptConfig    = &gIpcNotifyInterruptConfig_r5fss1_1[0];
    *interruptConfigNum = gIpcNotifyInterruptConfigNum_r5fss1_1;
#endif
}

/* IPC Notify initialization function */
static void IpcNotify_initByCoreId(uint32_t coreId)
{
    IpcNotify_Params notifyParams;
    int32_t          status = SystemP_SUCCESS;

    /* initialize parameters to default */
    IpcNotify_Params_init(&notifyParams);

    /* specify the core on which this API is called */
    notifyParams.selfCoreId = coreId;

    /* Configure core list based on core ID */
    switch (coreId)
    {
    case CSL_CORE_ID_R5FSS0_0:
        notifyParams.numCores      = 5;
        notifyParams.coreIdList[0] = CSL_CORE_ID_R5FSS0_1;
        notifyParams.coreIdList[1] = CSL_CORE_ID_R5FSS1_0;
        notifyParams.coreIdList[2] = CSL_CORE_ID_R5FSS1_1;
        notifyParams.coreIdList[3] = CSL_CORE_ID_M4FSS0_0;
        notifyParams.coreIdList[4] = CSL_CORE_ID_A53SS0_0;
        notifyParams.linuxCoreId   = CSL_CORE_ID_A53SS0_0;
        break;

    case CSL_CORE_ID_R5FSS0_1:
        notifyParams.numCores      = 5;
        notifyParams.coreIdList[0] = CSL_CORE_ID_R5FSS0_0;
        notifyParams.coreIdList[1] = CSL_CORE_ID_R5FSS1_0;
        notifyParams.coreIdList[2] = CSL_CORE_ID_R5FSS1_1;
        notifyParams.coreIdList[3] = CSL_CORE_ID_M4FSS0_0;
        notifyParams.coreIdList[4] = CSL_CORE_ID_A53SS0_0;
        notifyParams.linuxCoreId   = CSL_CORE_ID_A53SS0_0;
        break;

    case CSL_CORE_ID_R5FSS1_0:
        notifyParams.numCores      = 5;
        notifyParams.coreIdList[0] = CSL_CORE_ID_R5FSS0_0;
        notifyParams.coreIdList[1] = CSL_CORE_ID_R5FSS0_1;
        notifyParams.coreIdList[2] = CSL_CORE_ID_R5FSS1_1;
        notifyParams.coreIdList[3] = CSL_CORE_ID_M4FSS0_0;
        notifyParams.coreIdList[4] = CSL_CORE_ID_A53SS0_0;
        notifyParams.linuxCoreId   = CSL_CORE_ID_A53SS0_0;
        break;

    case CSL_CORE_ID_R5FSS1_1:
        notifyParams.numCores      = 5;
        notifyParams.coreIdList[0] = CSL_CORE_ID_R5FSS0_0;
        notifyParams.coreIdList[1] = CSL_CORE_ID_R5FSS0_1;
        notifyParams.coreIdList[2] = CSL_CORE_ID_R5FSS1_0;
        notifyParams.coreIdList[3] = CSL_CORE_ID_M4FSS0_0;
        notifyParams.coreIdList[4] = CSL_CORE_ID_A53SS0_0;
        notifyParams.linuxCoreId   = CSL_CORE_ID_A53SS0_0;
        break;

    case CSL_CORE_ID_M4FSS0_0:
        notifyParams.numCores      = 5;
        notifyParams.coreIdList[0] = CSL_CORE_ID_R5FSS0_0;
        notifyParams.coreIdList[1] = CSL_CORE_ID_R5FSS0_1;
        notifyParams.coreIdList[2] = CSL_CORE_ID_R5FSS1_0;
        notifyParams.coreIdList[3] = CSL_CORE_ID_R5FSS1_1;
        notifyParams.coreIdList[4] = CSL_CORE_ID_A53SS0_0;
        notifyParams.linuxCoreId   = CSL_CORE_ID_A53SS0_0;
        break;

    default:
        DebugP_log("IpcNotify_initByCoreId: CoreId error!!\n");
        status = SystemP_FAILURE;
        DebugP_assert(status == SystemP_SUCCESS);
        break;
    }

    /* initialize the IPC Notify module */
    status = IpcNotify_init(&notifyParams);
    DebugP_assert(status == SystemP_SUCCESS);
}

/* IPC RPMessage initialization function */
static void RPMessage_initByCoreId(uint32_t coreId)
{
    RPMessage_Params rpmsgParams;
    int32_t          status = SystemP_SUCCESS;

    /* initialize parameters to default */
    RPMessage_Params_init(&rpmsgParams);

    /* Configure VRING mapping based on core ID */
    switch (coreId)
    {
    case CSL_CORE_ID_R5FSS0_0:
        /* TX VRINGs */
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[0];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[1];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[2];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[3];
        /* RX VRINGs */
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[4];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[8];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[12];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[16];
        break;

    case CSL_CORE_ID_R5FSS0_1:
        /* TX VRINGs */
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[4];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[5];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[6];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[7];
        /* RX VRINGs */
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[0];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[9];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[13];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[17];
        break;

    case CSL_CORE_ID_R5FSS1_0:
        /* TX VRINGs */
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[8];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[9];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[10];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[11];
        /* RX VRINGs */
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[1];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[5];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[14];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[18];
        break;

    case CSL_CORE_ID_R5FSS1_1:
        /* TX VRINGs */
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[12];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[13];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[14];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[15];
        /* RX VRINGs */
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[2];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[6];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[10];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_M4FSS0_0] = (uintptr_t)gRPMessageVringMem[19];
        break;

    case CSL_CORE_ID_M4FSS0_0:
        /* TX VRINGs */
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[16];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[17];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[18];
        rpmsgParams.vringTxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[19];
        /* RX VRINGs */
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_0] = (uintptr_t)gRPMessageVringMem[3];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS0_1] = (uintptr_t)gRPMessageVringMem[7];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_0] = (uintptr_t)gRPMessageVringMem[11];
        rpmsgParams.vringRxBaseAddr[CSL_CORE_ID_R5FSS1_1] = (uintptr_t)gRPMessageVringMem[15];
        break;

    default:
        DebugP_log("RPMessage_initByCoreId: CoreId error!!\n");
        status = SystemP_FAILURE;
        DebugP_assert(status == SystemP_SUCCESS);
        break;
    }

    /* Other VRING properties */
    rpmsgParams.vringSize          = IPC_RPMESSAGE_VRING_SIZE;
    rpmsgParams.vringNumBuf        = IPC_RPMESSAGE_NUM_VRING_BUF;
    rpmsgParams.vringMsgSize       = IPC_RPMESSAGE_MAX_VRING_BUF_SIZE;
    rpmsgParams.linuxResourceTable = &gRPMessage_linuxResourceTable;
    rpmsgParams.linuxCoreId        = CSL_CORE_ID_A53SS0_0;

    /* initialize the IPC RP Message module */
    status = RPMessage_init(&rpmsgParams);
    DebugP_assert(status == SystemP_SUCCESS);
}

void lld_delay_us(uint32_t us)
{
    // 计算所需循环次数（基于 800MHz 时钟和汇编指令周期）
    // 公式：n (us) * 800 cycles/us / 2 cycles_per_loop = 400n
    uint32_t cycles = us * 400;

    // 内联汇编实现精确循环（避免编译器优化）
    __asm__ volatile("1: subs %0, %0, #1 \n"  // 1 cycle (SUBS)
                     "   bne 1b         \n"   // 1 cycle (BNE not taken), 2 if taken
                     : "+r"(cycles));
}

/**
 * @brief     : 装置故障、异常告警信号的初始化
 * @attention : 故障、异常告警信号低电平有效，有效是指故障灭，异常亮。
 *              当引脚M_PWR_FAILA=0，M_PWR_FAILB=1时，装置故障有效（灭）；
 *              当引脚M_PWR_ALMA=0，M_PWR_ALMB=1时，装置异常有效（亮）；
 *              故障：上电后默认亮
 *              当RST#_watchdog引脚为高电平（看门狗不复位）时，输入是什么，输出就是什么（需要MCU_WDGINPUT引脚发出一个上升沿，才能触发告警）；
 *              当RST#_watchdog引脚为低电平（看门狗复位）时，一直输出高电平；
 *              异常：上电后默认亮
 *              无论看门狗是否复位，输入是什么，输出就是什么（需要MCU_WDGINPUT引脚发出一个上升沿，才能触发告警）；
 */
void pwr_faila_alma_init(void)
{
    monitor_lock(FAIL_SPINK_LOCK_ID);
    monitor_lock(ALM_SPINK_LOCK_ID);

    // 每次装置上电后，都关闭故障告警和异常告警灯
    // 故障：M_PWR_FAILA = 0，M_PWR_FAILB = 1时 => M_PWR_FAIL为低电平--LED灭
    GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_FAILA_BASE_ADDR), M_PWR_FAILA_PIN);
    GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_FAILB_BASE_ADDR), M_PWR_FAILB_PIN);

    // 异常：M_PWR_ALMA = 1，M_PWR_ALMB = 0时 => M_PWR_ALM为高电平--LED灭
    GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_ALMA_BASE_ADDR), M_PWR_ALMA_PIN);
    GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_ALMB_BASE_ADDR), M_PWR_ALMB_PIN);

    monitor_unlock(FAIL_SPINK_LOCK_ID);
    monitor_unlock(ALM_SPINK_LOCK_ID);
}

/**
 * @brief          : 电源告警
 * @param type     : 0x01为故障告警，0x02为异常告警，0x03为故障加异常告警
 * @param enable   : 0为关闭，1为开启告警灯
 */
void pwr_warning(uint8_t type, uint8_t enable)
{
    if (enable)
    {
        if (type & 0x01)
        {
            monitor_lock(FAIL_SPINK_LOCK_ID);
            // 故障：M_PWR_FAILA = 1，M_PWR_FAILB = 0时 => M_PWR_FAIL为高电平--LED亮
            GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_FAILA_BASE_ADDR), M_PWR_FAILA_PIN);
            GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_FAILB_BASE_ADDR), M_PWR_FAILB_PIN);
            monitor_unlock(FAIL_SPINK_LOCK_ID);
        }

        if (type & 0x02)
        {
            monitor_lock(ALM_SPINK_LOCK_ID);
            // 异常：M_PWR_ALMA = 0，M_PWR_ALMB = 1时 => M_PWR_ALM为低电平--LED亮
            GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_ALMA_BASE_ADDR), M_PWR_ALMA_PIN);
            GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_ALMB_BASE_ADDR), M_PWR_ALMB_PIN);
            monitor_unlock(ALM_SPINK_LOCK_ID);
        }
    }
    else
    {
        if (type & 0x01)
        {
            monitor_lock(FAIL_SPINK_LOCK_ID);
            // 故障：M_PWR_FAILA = 0，M_PWR_FAILB = 1时 => M_PWR_FAIL为低电平--LED灭
            GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_FAILA_BASE_ADDR), M_PWR_FAILA_PIN);
            GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_FAILB_BASE_ADDR), M_PWR_FAILB_PIN);
            monitor_unlock(FAIL_SPINK_LOCK_ID);
        }

        if (type & 0x02)
        {
            monitor_lock(ALM_SPINK_LOCK_ID);
            // 异常：M_PWR_ALMA = 1，M_PWR_ALMB = 0时 => M_PWR_ALM为高电平--LED灭
            GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_ALMA_BASE_ADDR), M_PWR_ALMA_PIN);
            GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(M_PWR_ALMB_BASE_ADDR), M_PWR_ALMB_PIN);
            monitor_unlock(ALM_SPINK_LOCK_ID);
        }
    }
}

/**
 * @brief          : 喂狗
 * @attention      : 看门狗初始化超时时间：35s；正常喂狗超时时间：1.12s
 */
void watchdog_input(void)
{
    monitor_lock(WATCH_DOG_SPINK_LOCK_ID);
    GPIO_pinWriteLow ((uint32_t)AddrTranslateP_getLocalAddr(MCU_WDGINPUT_BASE_ADDR), MCU_WDGINPUT_PIN);
    lld_delay_us(1);
    GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(MCU_WDGINPUT_BASE_ADDR), MCU_WDGINPUT_PIN);
    lld_delay_us(1);
    monitor_unlock(WATCH_DOG_SPINK_LOCK_ID);
}

/**
 * @brief              : 监视功能的硬件锁
 * @param monitor_type : 上锁类型
 */
void monitor_lock(monitor_t monitor_type)
{
    int32_t status = SystemP_FAILURE;

    /* Spin till lock is acquired */
    while (1U)
    {
        status = Spinlock_lock(CSL_SPINLOCK0_BASE, monitor_type);
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }
}

/**
 * @brief              : 监视功能的硬件锁
 * @param monitor_type : 上锁类型
 */
void monitor_unlock(monitor_t monitor_type)
{
    Spinlock_unlock(CSL_SPINLOCK0_BASE, monitor_type);
}