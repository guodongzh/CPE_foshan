/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ti_board_open_close.c
 *@author     wenjunf
 *@date       2025.08.18
 *@brief      板载设备驱动初始化
 *@par        History
 *Date        Version   Author     Description
 *2025.08.18  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include <string.h>
#include "ti_board_open_close.h"
#include "ti_drivers_open_close.h"
#include "multiCoreEeprom.h"
#include "wdg_monitor.h"
#include "common_lib_base_types.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// Share drivers open flag bit
drv_init_flag_t drv_init_flag __attribute__((aligned(128), section(".bss.flag_shared_mem"), used));

/* EEPROM Object - initalized during EEPROM_open() */
EEPROM_Object gEepromObject_AT24C;

/* EEPROM Driver handles - opened during Board_I2C0_eepromOpen() */
EEPROM_Handle gEepromHandle[CONFIG_EEPROM_NUM_INSTANCES];

EEPROM_Attrs gEepromAttrs_AT24C = {
    .size      = 32U * 1024U,  // 32KB < 64KB (2Byte寻址)
    .pageCount = 512U,
    .pageSize  = 64U,
};

/* EEPROM Config */
EEPROM_Config gEepromConfig[CONFIG_EEPROM_NUM_INSTANCES] = {
    {
        .attrs  = &gEepromAttrs_AT24C,
        .fxns   = &gEepromFxns_AT24C,
        .object = (void *)&gEepromObject_AT24C,
    },
};
uint32_t gEepromConfigNum = CONFIG_EEPROM_NUM_INSTANCES;

/* EEPROM params */
EEPROM_Params gEepromParams[CONFIG_EEPROM_NUM_INSTANCES] = {
    {
        .driverInstance = CONFIG_I2C0,
        .i2cAddress     = 0x50,
    },
};

/*
 * FLASH
 */
/* FLASH Object - initialized during Flash_open() */
Flash_NorOspiObject gFlashObject_IS25LP128F;

/* FLASH Driver handles - opened during Board_flashOpen() */
Flash_Handle gFlashHandle[CONFIG_FLASH_NUM_INSTANCES];

/* FLASH Attrs */
Flash_Attrs gFlashAttrs_IS25LP128F = {
    .flashName      = "IS25LP128F",
    .deviceId       = 0x6018,
    .manufacturerId = 0x9D,
    .flashSize      = 16777216,
    .blockCount     = 256,
    .blockSize      = 65536,
    .pageCount      = 256,
    .pageSize       = 256,
    .sectorCount    = 4096,
    .sectorSize     = 4096,
};

/* FLASH DevConfig */
Flash_DevConfig gFlashDevCfg_IS25LP128F = {
    .cmdExtType        = OSPI_CMD_EXT_TYPE_NONE,
    .enable4BAddr      = FALSE,
    .addrByteSupport   = 1,
    .fourByteAddrEnSeq = 0xA9,
    .cmdWren           = 0x06,
    .cmdRdsr           = 0x05,
    .srWip             = (1 << 0),
    .srWel             = (1 << 1),
    .xspiWipRdCmd      = 0x00,
    .xspiWipReg        = 0x00000000,
    .xspiWipBit        = (1 << 0),
    .resetType         = 0x30,
    .eraseCfg =
        {
            .blockSize        = 65536,
            .sectorSize       = 4096,
            .cmdBlockErase3B  = 0xD8,
            .cmdBlockErase4B  = 0xD8,
            .cmdSectorErase3B = 0x20,
            .cmdSectorErase4B = 0x20,
            .cmdChipErase     = 0xC7,
        },
    .idCfg =
        {
            .cmd      = 0x9F, /* Constant */
            .numBytes = 3,
            .dummy4   = 0,
            .dummy8   = 0,
        },
    .protocolCfg =
        {
            .protocol     = FLASH_CFG_PROTO_1S_1S_4S,
            .isDtr        = FALSE,
            .cmdRd        = 0x6B,
            .cmdWr        = 0x32,
            .modeClksCmd  = 0,
            .modeClksRd   = 0,
            .dummyClksCmd = 0,
            .dummyClksRd  = 8,
            .enableType   = 2,
            .enableSeq    = 0xFF,
            .dummyCfg =
                {
                    .isAddrReg  = FALSE,
                    .cmdRegRd   = 0x00,
                    .cmdRegWr   = 0x00,
                    .cfgReg     = 0x00800003,
                    .shift      = 0,
                    .mask       = 0x00,
                    .cfgRegBitP = 0,
                },
        },
    .flashWriteTimeout = 200,
    .flashBusyTimeout  = 36000000,
};

/* FLASH Config */
Flash_Config gFlashConfig[CONFIG_FLASH_NUM_INSTANCES] = {
    {
        .attrs     = &gFlashAttrs_IS25LP128F,
        .fxns      = &gFlashNorOspiFxns,
        .devConfig = &gFlashDevCfg_IS25LP128F,
        .object    = (void *)&gFlashObject_IS25LP128F,
    },
};

/* Externs of quirk functions and custom protocol functions */
extern int32_t Flash_quirkSpansionUNHYSADisable(Flash_Config *config);

/* FLASH Open Params - populated from SysConfig options */
Flash_Params gFlashParams[CONFIG_FLASH_NUM_INSTANCES] = {
    {
        .quirksFxn    = Flash_quirkSpansionUNHYSADisable,
        .custProtoFxn = NULL,
    },
};

uint32_t gFlashConfigNum = CONFIG_FLASH_NUM_INSTANCES;

uint16_t GPEMCBoardInfo = 0;
uint8_t  GPEMCSlotID = 0;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
int32_t Board_driversOpen(void)
{
    int32_t status = SystemP_SUCCESS;
#ifdef CORE_R5F0
    status = Board_flashOpen();
    if (status == SystemP_SUCCESS)
    {
        status = Board_I2C0_eepromOpen();
        if (status == SystemP_SUCCESS)
        {
            status = Board_I2C0_PCA9555Open();
        }
    }
#else
    MultiCoreDriversReady();
#endif
    return status;
}

#ifdef CORE_R5F0
int32_t Board_I2C0_eepromOpen()
{
    uint32_t instCnt;
    int32_t  status = SystemP_SUCCESS;

    for (instCnt = 0U; instCnt < CONFIG_EEPROM_NUM_INSTANCES; instCnt++)
    {
        gEepromHandle[instCnt] = NULL; /* Init to NULL so that we can exit gracefully */
    }

    /* Open all instances */
    for (instCnt = 0U; instCnt < CONFIG_EEPROM_NUM_INSTANCES; instCnt++)
    {
        gEepromHandle[instCnt] = EEPROM_open(instCnt, &gEepromParams[instCnt]);
        if (NULL == gEepromHandle[instCnt])
        {
            DebugP_logError("EEPROM open failed for instance %d !!!\r\n", instCnt);
            status = SystemP_FAILURE;
            break;
        }
    }

    if (SystemP_SUCCESS == status)
    {
        // Synchronization flag bit: Eeprom is open
        drv_init_flag.gEepromOpenFlag = SWITCH_ON;
        CacheP_wb(&drv_init_flag, sizeof(drv_init_flag), CacheP_TYPE_ALL);
    }

    return status;
}

int32_t Board_I2C0_PCA9555Open(void)
{
    uint8_t         txBuffer[3];
    uint8_t         rxBuffer[2];
    uint16_t        boardid = 0x0;
    uint16_t        slotid  = 0x0;
    int32_t         status;
    uint8_t         deviceAddress;
    I2C_Handle      i2cHandle;
    I2C_Transaction i2cTransaction;

    /**
     * 1. Read I2C0 PCA9555 BID
     */
    i2cHandle = gI2cHandle[CONFIG_I2C0];

    /* Determine if I2C sensor is present */
    deviceAddress = PCA9555_I2C0_BID_ADDR;
    status        = I2C_probe(i2cHandle, deviceAddress);
    if (status != SystemP_SUCCESS)
    {
        DebugP_logError("[R0] PCA9555 not found at device address 0x%02x \r\n", deviceAddress);
    }

    if (status == SystemP_SUCCESS)
    {
        // 1. PCA9555 默认上电后Port0,Port1都为输入模式
        // 2. PCA9555 直接读取Port0,Port1的电平状态
        I2C_Transaction_init(&i2cTransaction);
        i2cTransaction.writeBuf      = txBuffer;
        i2cTransaction.writeCount    = 1;
        i2cTransaction.targetAddress = deviceAddress;
        txBuffer[0]                  = PCA9555_CMD_BYTE_REG0;
        status                       = I2C_transfer(i2cHandle, &i2cTransaction);

        if (status == SystemP_SUCCESS)
        {
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.readBuf       = rxBuffer;
            i2cTransaction.readCount     = 2;
            i2cTransaction.targetAddress = deviceAddress;

            rxBuffer[0] = rxBuffer[1] = 0;  // clear RX buffer every time we read
            status                    = I2C_transfer(i2cHandle, &i2cTransaction);
            if (status == SystemP_SUCCESS)
            {
                boardid        = ((uint16_t)rxBuffer[1] << 8) | rxBuffer[0];
                GPEMCBoardInfo = boardid;
                DebugP_log("[R0] PCA9555 Board ID: 0x%x\r\n", boardid);
            }
            else
            {
                DebugP_logError("[R0] PCA9555 Board ID read failed!\r\n");
            }
        }
    }

    /**
     * 2. Read I2C0 PCA9555 BK_SLOT_ID
     */
    i2cHandle = gI2cHandle[CONFIG_I2C0];

    /* Determine if I2C sensor is present */
    deviceAddress = PCA9555_I2C0_BK_SLOT_ID_ADDR;
    status        = I2C_probe(i2cHandle, deviceAddress);
    if (status != SystemP_SUCCESS)
    {
        DebugP_logError("[R0] PCA9555 not found at device address 0x%02x \r\n", deviceAddress);
    }

    if (status == SystemP_SUCCESS)
    {
        // 1. PCA9555 默认上电后Port0,Port1都为输入模式
        // 2. PCA9555 直接读取Port0,Port1的电平状态
        I2C_Transaction_init(&i2cTransaction);
        i2cTransaction.writeBuf      = txBuffer;
        i2cTransaction.writeCount    = 1;
        i2cTransaction.targetAddress = deviceAddress;
        txBuffer[0]                  = PCA9555_CMD_BYTE_REG0;
        status                       = I2C_transfer(i2cHandle, &i2cTransaction);

        if (status == SystemP_SUCCESS)
        {
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.readBuf       = rxBuffer;
            i2cTransaction.readCount     = 2;
            i2cTransaction.targetAddress = deviceAddress;

            rxBuffer[0] = rxBuffer[1] = 0;  // clear RX buffer every time we read
            status                    = I2C_transfer(i2cHandle, &i2cTransaction);
            if (status == SystemP_SUCCESS)
            {
                slotid      = rxBuffer[0] & 0x1F;
                if(slotid >= 0x05)
                {
                    slotid = 0;
                }
                GPEMCSlotID = slotid;
                DebugP_log("[R0] PCA9555 Board Channel ID: 0x%x\r\n", slotid);
            }
            else
            {
                DebugP_logError("[R0] PCA9555 Board ID read failed!\r\n");
            }
        }
    }

    return status;
}

int32_t Board_flashOpen()
{
    uint32_t instCnt;
    int32_t  status = SystemP_SUCCESS;

    /* Set the peripheral instance to use in the under lying flash implementation */
    gFlashConfig[CONFIG_FLASH0].attrs->driverInstance = CONFIG_OSPI0;

    for (instCnt = 0U; instCnt < CONFIG_FLASH_NUM_INSTANCES; instCnt++)
    {
        gFlashHandle[instCnt] = NULL; /* Init to NULL so that we can exit gracefully */
    }

    /* Set the underlying driver instance to the FLASH config */
    gFlashAttrs_IS25LP128F.driverInstance = CONFIG_OSPI0;

    /* Open all instances */
    for (instCnt = 0U; instCnt < CONFIG_FLASH_NUM_INSTANCES; instCnt++)
    {

        gFlashHandle[instCnt] = Flash_open(instCnt, &gFlashParams[instCnt]);
        if (NULL == gFlashHandle[instCnt])
        {
            DebugP_logError("FLASH open failed for instance %d !!!\r\n", instCnt);
            status = SystemP_FAILURE;
            break;
        }
    }

    if (SystemP_SUCCESS == status)
    {
        // Synchronization flag bit: Flash is open
        drv_init_flag.gFlashOpenFlag = SWITCH_ON;
        CacheP_wb(&drv_init_flag, sizeof(drv_init_flag), CacheP_TYPE_ALL);
    }

    return status;
}
#else
void MultiCoreDriversReady()
{
    while (1)
    {
        CacheP_inv(&drv_init_flag, sizeof(drv_init_flag), CacheP_TYPE_ALL);
        if ((drv_init_flag.gFlashOpenFlag == SWITCH_ON) && (drv_init_flag.gEepromOpenFlag == SWITCH_ON))
        {
            break;
        }
    }
}
#endif