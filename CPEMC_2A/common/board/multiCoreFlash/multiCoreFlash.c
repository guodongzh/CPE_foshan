/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       multiCoreFlash.c
 *@author     jinyangh
 *@date       2025.03.07
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.07  1.0       jinyangh   This file provides an interface for multi-core access to Flash.
 *                                 SPI, Flash has been initialized and opened in R0 core,
 *                                 and other cores only need to read, write, and erase.
 ******************************************************************************/
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "multiCoreFlash.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static uint8_t MultiCoreOSPI_getCmdExt(uint8_t cmd);
static int32_t MultiCoreFlash_norOspiCmdRead(Flash_Config *config, uint8_t cmd, uint32_t cmdAddr, uint8_t numAddrBytes, uint8_t dummyBits, uint8_t *rxBuf, uint32_t rxLen);
static int32_t MultiCoreFlash_norOspiCmdWrite(uint8_t cmd, uint32_t cmdAddr,uint8_t numAddrBytes, uint8_t *txBuf, uint32_t txLen);
static int32_t MultiCoreFlash_norOspiWaitReady(Flash_Config *config, uint32_t timeOut);
static int32_t MultiCoreOSPI_readDirect(OSPI_Transaction *trans);
static int32_t MultiCoreOSPI_writeIndirect(OSPI_Transaction *trans);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
static uint8_t MultiCoreOSPI_getCmdExt(uint8_t cmd)
{
    uint8_t cmdExt       = OSPI_CMD_INVALID_OPCODE;
    Flash_Config *config = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];

    if(NULL != config)
    {
        switch(config->devConfig->cmdExtType)
        {
        case OSPI_CMD_EXT_TYPE_REPEAT:
            cmdExt = cmd;
            break;
        case OSPI_CMD_EXT_TYPE_INVERSE:
            cmdExt = ~cmd;
            break;
        case OSPI_CMD_EXT_TYPE_NONE:
            cmdExt = OSPI_CMD_INVALID_OPCODE;
            break;
        default:
            cmdExt = OSPI_CMD_INVALID_OPCODE;
            break;
        }
    }

    return cmdExt;
}

// Command read: Read a maximum of 8 bytes data
static int32_t MultiCoreFlash_norOspiCmdRead(Flash_Config *config, uint8_t cmd, uint32_t cmdAddr, uint8_t numAddrBytes, uint8_t dummyBits, uint8_t *rxBuf, uint32_t rxLen)
{
    int32_t status                     = SystemP_SUCCESS;
    OSPI_Config *ospiConfig            = (OSPI_Config *)&gOspiConfig[CONFIG_OSPI0];
    const CSL_ospi_flash_cfgRegs *pReg = (const CSL_ospi_flash_cfgRegs *)(ospiConfig->attrs->baseAddr);

    /* Clear flash command control register */
    CSL_REG32_WR(&pReg->FLASH_CMD_CTRL_REG, 0U);

    /* Set command opcode */
    CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_CMD_OPCODE_FLD, cmd);

    /* Enable read data in command control register */
    CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_ENB_READ_DATA_FLD, TRUE);

    /* Set number of read data bytes */
    CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_NUM_RD_DATA_BYTES_FLD, rxLen-1);

    /* Set dummyCycles for the command */
    if(dummyBits != OSPI_CMD_INVALID_DUMMY)
    {
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_NUM_DUMMY_CYCLES_FLD, dummyBits);
    }
    else
    {
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_NUM_DUMMY_CYCLES_FLD, config->devConfig->protocolCfg.dummyClksCmd);
    }

    uint32_t dualOpCode = CSL_REG32_FEXT(&pReg->CONFIG_REG, OSPI_FLASH_CFG_CONFIG_REG_DUAL_BYTE_OPCODE_EN_FLD);
    if(dualOpCode == 1)
    {
        uint8_t cmdExt = MultiCoreOSPI_getCmdExt(cmd);
        /* Set extended STIG opcode */
        CSL_REG32_FINS(&pReg->OPCODE_EXT_LOWER_REG, OSPI_FLASH_CFG_OPCODE_EXT_LOWER_REG_EXT_STIG_OPCODE_FLD, cmdExt);
    }

    if(cmdAddr != OSPI_CMD_INVALID_ADDR)
    {
        /* Enable Command address in command control register */
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_ENB_COMD_ADDR_FLD, TRUE);

        /* Set number of address bytes */
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_NUM_ADDR_BYTES_FLD, numAddrBytes - 1);

        /* Update the flash cmd address register */
        CSL_REG32_WR(&pReg->FLASH_CMD_ADDR_REG, cmdAddr);
    }

    status = OSPI_flashExecCmd(pReg);

    if(status == 0)
    {
        uint32_t regVal = CSL_REG32_RD(&pReg->FLASH_RD_DATA_LOWER_REG);
        uint32_t rdLen = (rxLen > 4U) ? 4U : rxLen;
        (void)memcpy((void *)rxBuf, (void *)(&regVal), rdLen);
        rxBuf += rdLen;

        if(rxLen > 4U)
        {
            regVal = CSL_REG32_RD(&pReg->FLASH_RD_DATA_UPPER_REG);
            rdLen = rxLen - rdLen;
            (void)memcpy((void *)rxBuf, (void *)(&regVal), rdLen);
        }
    }

    return status;
}

// Command write: Write a maximum of 8 bytes data
static int32_t MultiCoreFlash_norOspiCmdWrite(uint8_t cmd, uint32_t cmdAddr,uint8_t numAddrBytes, uint8_t *txBuf, uint32_t txLen)
{
    int32_t status                     = SystemP_SUCCESS;
    OSPI_Config *ospiConfig            = (OSPI_Config *)&gOspiConfig[CONFIG_OSPI0];
    const CSL_ospi_flash_cfgRegs *pReg = (const CSL_ospi_flash_cfgRegs *)(ospiConfig->attrs->baseAddr);

    /* Clear the flash command control register */
    CSL_REG32_WR(&pReg->FLASH_CMD_CTRL_REG, 0U);

    /* Set command opcode */
    CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_CMD_OPCODE_FLD, cmd);

    /* Set command address if needed */
    if(cmdAddr != OSPI_CMD_INVALID_ADDR)
    {
        /* Enable Command address in command control register */
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_ENB_COMD_ADDR_FLD, TRUE);

        /* Set number of address bytes */
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_NUM_ADDR_BYTES_FLD, numAddrBytes - 1);

        /* Update the flash cmd address register */
        CSL_REG32_WR(&pReg->FLASH_CMD_ADDR_REG, cmdAddr);
    }

    uint32_t dualOpCode = CSL_REG32_FEXT(&pReg->CONFIG_REG, OSPI_FLASH_CFG_CONFIG_REG_DUAL_BYTE_OPCODE_EN_FLD);
    if(dualOpCode == 1)
    {
        uint8_t cmdExt = MultiCoreOSPI_getCmdExt(cmd);
        /* Set extended STIG opcode */
        CSL_REG32_FINS(&pReg->OPCODE_EXT_LOWER_REG, OSPI_FLASH_CFG_OPCODE_EXT_LOWER_REG_EXT_STIG_OPCODE_FLD, cmdExt);
    }

    if (txLen != 0U)
    {
        uint32_t wrLen  = 0;
        uint32_t wrData = 0;

        /* Enable write data in command control register */
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_ENB_WRITE_DATA_FLD, TRUE);

        /* Set number of data bytes to write */
        CSL_REG32_FINS(&pReg->FLASH_CMD_CTRL_REG, OSPI_FLASH_CFG_FLASH_CMD_CTRL_REG_NUM_WR_DATA_BYTES_FLD, txLen-1);

        wrLen = txLen > 4U ? 4U : txLen;
        memcpy(&wrData, txBuf, wrLen);
        CSL_REG32_WR(&pReg->FLASH_WR_DATA_LOWER_REG, wrData);

        if (txLen > 4U)
        {
            wrData = 0;
            txBuf += wrLen;
            wrLen  = txLen - wrLen;
            memcpy(&wrData, txBuf, wrLen);
            CSL_REG32_WR(&pReg->FLASH_WR_DATA_UPPER_REG, wrData);
        }
    }

    status = OSPI_flashExecCmd(pReg);

    return status;
}


static int32_t MultiCoreFlash_norOspiWaitReady(Flash_Config *config, uint32_t timeOut)
{
    int32_t status           = SystemP_SUCCESS;
    Flash_DevConfig *devCfg  = config->devConfig;

    uint8_t readStatus[2]  = { 0 };
    uint8_t numAddrBytes   = OSPI_CMD_INVALID_OPCODE;
    uint32_t cmdAddr       = OSPI_CMD_INVALID_ADDR;
    uint8_t cmd            = devCfg->cmdRdsr;//Read Status Register CMD
    uint8_t bitMask        = devCfg->srWip;
    uint8_t numBytesToRead = 1;
    uint8_t dummyBits      = 0;

    /* Do RDSR based on xspi WIP status */
    if((devCfg->xspiWipRdCmd != 0x00) && (config->devConfig->protocolCfg.protocol == FLASH_CFG_PROTO_8D_8D_8D))
    {
        /* Check XSPI WIP configuration */
        cmd            = devCfg->xspiWipRdCmd;
        cmdAddr        = devCfg->xspiWipReg;
        bitMask        = devCfg->xspiWipBit;
        numBytesToRead = 2; /* Can't read odd bytes in Octal DDR mode */
        dummyBits      = devCfg->protocolCfg.dummyClksCmd;
        if(devCfg->enable4BAddr == TRUE)
        {
            numAddrBytes = 4;
        }
        else
        {
            numAddrBytes = 3;
        }
    }

    while((status != SystemP_SUCCESS) || (timeOut > 0))
    {
        status = MultiCoreFlash_norOspiCmdRead(config, cmd, cmdAddr, numAddrBytes, dummyBits, readStatus, numBytesToRead);
        if((status == SystemP_SUCCESS) && ((readStatus[0] & bitMask) == 0))
        {
            break;
        }
        timeOut--;
    }

    if((readStatus[0] & bitMask)==0)
    {
        status = SystemP_SUCCESS;
    }
    else
    {
        status = SystemP_FAILURE;
    }

    return status;
}

//// Note: Direct access read function, and no DMA
static int32_t MultiCoreOSPI_readDirect(OSPI_Transaction *trans)
{
    int32_t status                     = SystemP_SUCCESS;
    OSPI_Config *ospiConfig            = (OSPI_Config *)&gOspiConfig[CONFIG_OSPI0];
    const OSPI_Attrs *attrs            = ospiConfig->attrs;
    const CSL_ospi_flash_cfgRegs *pReg = (const CSL_ospi_flash_cfgRegs *)(attrs->baseAddr);

    uint8_t *pSrc       = NULL_PTR;
    uint8_t *pDst       = (uint8_t *) trans->buf;
    uint32_t addrOffset = trans->addrOffset;

    //启用直接访问模式：存储器映射的“直接”操作模式，用于执行闪存数据传输和从闪存执行代码。（内存映射，直接读地址的数据）
    /* Enable Direct Access Mode */
    CSL_REG32_FINS(&pReg->CONFIG_REG, OSPI_FLASH_CFG_CONFIG_REG_ENB_DIR_ACC_CTLR_FLD, 1);

    CSL_REG32_WR(&pReg->IND_AHB_ADDR_TRIGGER_REG, 0x04000000);

    pSrc = (uint8_t *)(attrs->dataBaseAddr + addrOffset);//获取数据接口使用的基址（内存映射的地址）

    memcpy(pDst, pSrc, trans->count);//直接访问

    return status;
}
//// Note: Indirect access write function, write a maximum of one page of data at a time
static int32_t MultiCoreOSPI_writeIndirect(OSPI_Transaction *trans)
{
    int32_t status                     = SystemP_SUCCESS;
    OSPI_Config *ospiConfig            = (OSPI_Config *)&gOspiConfig[CONFIG_OSPI0];
    const OSPI_Attrs *attrs            = ospiConfig->attrs;
    const CSL_ospi_flash_cfgRegs *pReg = (const CSL_ospi_flash_cfgRegs *)(attrs->baseAddr);

    uint8_t *pSrc = (uint8_t *) trans->buf;
    uint32_t remainingSize, sramLevel, wrBytes, wrFlag = 0;

    /* Disable DAC Mode */
    CSL_REG32_FINS(&pReg->CONFIG_REG, OSPI_FLASH_CFG_CONFIG_REG_ENB_DIR_ACC_CTLR_FLD, 0U);//not supported DAC mode

    CSL_REG32_WR(&pReg->IND_AHB_ADDR_TRIGGER_REG, 0);

    /* Set write address in indirect mode */
    CSL_REG32_WR(&pReg->INDIRECT_WRITE_XFER_START_REG, trans->addrOffset);

    /* Set the Indirect Write Transfer Start Address Register */
    CSL_REG32_WR(&pReg->INDIRECT_WRITE_XFER_NUM_BYTES_REG, trans->count);

    /* Reset watermark register */
    CSL_REG32_WR(&pReg->INDIRECT_WRITE_XFER_WATERMARK_REG, 0);//SRAM的阈值寄存器

    /* Set the Indirect Write Transfer Watermark Register */
    CSL_REG32_WR(&pReg->INDIRECT_WRITE_XFER_WATERMARK_REG, CSL_OSPI_SRAM_WATERMARK_WR_LVL);//设置间接写阈值

    /* Start the indirect write transfer */
    CSL_REG32_FINS(&pReg->INDIRECT_WRITE_XFER_CTRL_REG, OSPI_FLASH_CFG_INDIRECT_WRITE_XFER_CTRL_REG_START_FLD, 1);

    //OSPI_TRANSFER_MODE_POLLING
    if(attrs->intrEnable == FALSE)
    {
        if(OSPI_waitWriteSRAMLevel(pReg, &sramLevel) != 0)
        {
            wrFlag = 1U;
            status = SystemP_FAILURE;
            trans->status = OSPI_TRANSFER_FAILED;
        }
        else
        {
            remainingSize = trans->count;
            while(remainingSize > 0U)//Write data to SRAM
            {
                if(OSPI_waitWriteSRAMLevel(pReg, &sramLevel) != 0)
                {
                    wrFlag = 1U;
                    status = SystemP_FAILURE;
                    break;
                }

                wrBytes = (CSL_OSPI_SRAM_PARTITION_WR - sramLevel) * CSL_OSPI_FIFO_WIDTH;//（SRAM写分区级别-SRAM当前填充级别）*FIFO宽度（4Byte）=可以写入的SRAM字节数
                wrBytes = (wrBytes > remainingSize) ? remainingSize : wrBytes;

                OSPI_writeFifoData(attrs->dataBaseAddr, pSrc, wrBytes);

                pSrc += wrBytes;
                remainingSize -= wrBytes;
            }

            if(wrFlag == 0U && OSPI_waitIndWriteComplete(pReg) != 0)
            {
                wrFlag = 1U;
                status = -1;
            }
        }
    }

    if(wrFlag == 1U)
    {
        trans->status = OSPI_TRANSFER_FAILED;
        /* Cancel the indirect write */
        CSL_REG32_FINS(&pReg->INDIRECT_WRITE_XFER_CTRL_REG, OSPI_FLASH_CFG_INDIRECT_WRITE_XFER_CTRL_REG_CANCEL_FLD, 1);
    }

    return status;
}

int32_t MultiCoreFlash_offsetToBlkPage(uint32_t offset, uint32_t *block, uint32_t *page)
{
    int32_t status       = SystemP_FAILURE;
    Flash_Config *config = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];

    if(config && block && page)
    {
        uint32_t blockSize  = config->attrs->blockSize;
        uint32_t blockCount = config->attrs->blockCount;
        uint32_t pageSize   = config->attrs->pageSize;
        uint32_t pageCount  = config->attrs->pageCount;
        uint32_t leftover;

        status   = SystemP_SUCCESS;

        *block 	 = offset   / blockSize;
        leftover = offset   % blockSize;
        *page 	 = leftover / pageSize;
        if (leftover % pageSize)
        {
            /* All writes must be page aligned for now */
            status = SystemP_FAILURE;
        }
        if (*block >= blockCount || *page >= pageCount)
        {
            /* beyond limits for this flash */
            status = SystemP_FAILURE;
        }
    }
    return status;
}

int32_t MultiCoreFlash_offsetToSectorPage(uint32_t offset, uint32_t *sector, uint32_t *page)
{
    int32_t status       = SystemP_FAILURE;
    Flash_Config *config = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];

    if(config && sector && page)
    {
        uint32_t sectorSize  = config->attrs->sectorSize;
        uint32_t sectorCount = config->attrs->sectorCount;
        uint32_t pageSize    = config->attrs->pageSize;
        uint32_t pageCount   = sectorSize / pageSize;
        uint32_t leftover;

        status   = SystemP_SUCCESS;

        *sector  = offset   / sectorSize;
        leftover = offset   % sectorSize;
        *page 	 = leftover / pageSize;
        if (leftover % pageSize)
        {
            /* All writes must be page aligned for now */
            status = SystemP_FAILURE;
        }
        if (*sector >= sectorCount || *page >= pageCount)
        {
            /* beyond limits for this flash */
            status = SystemP_FAILURE;
        }
    }
    return status;
}

int32_t MultiCoreFlash_eraseBlk(uint8_t handle, uint32_t blockNum)
{
    int32_t status          = SystemP_SUCCESS;
    Flash_Config *config    = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];
    Flash_Attrs *attrs      = config->attrs;
    Flash_DevConfig *devCfg = config->devConfig;

    /* Spin till lock is acquired */
    while (1U)
    {
        status = Spinlock_lock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }

    Board_flashchiptoggle(handle);

    uint8_t  cmd          = OSPI_CMD_INVALID_OPCODE;
    uint32_t cmdAddr      = OSPI_CMD_INVALID_ADDR;
    uint32_t eraseTimeout = devCfg->flashBusyTimeout;

    uint8_t numAddrBytes    = 3;
    if(devCfg->enable4BAddr == TRUE)
    {
        numAddrBytes = 4;
    }

    if(blockNum == (uint32_t)(-1))//Chip Erase
    {
        cmd = devCfg->eraseCfg.cmdChipErase;
        /* Chip erase times can be several minutes and can vary from flash to
         * flash. Give UINT_MAX so that we wait for as much time it takes to
         * erase the flash completely.
         */
        eraseTimeout = (uint32_t)(-1);
    }
    else
    {
        cmdAddr = blockNum * attrs->blockSize;
        if(numAddrBytes == 3)
        {
            cmd = devCfg->eraseCfg.cmdBlockErase3B;
        }
        else
        {
            cmd = devCfg->eraseCfg.cmdBlockErase4B;
        }

        if(blockNum >= attrs->blockCount)
        {
            status = SystemP_FAILURE;
        }
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiCmdWrite(devCfg->cmdWren, OSPI_CMD_INVALID_ADDR, 0, NULL, 0);
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiWaitReady(config, devCfg->flashBusyTimeout);
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiCmdWrite(cmd, cmdAddr, numAddrBytes, NULL, 0);
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiWaitReady(config, eraseTimeout);
    }

    Spinlock_unlock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);

    return status;
}

int32_t MultiCoreFlash_eraseSector(uint8_t handle, uint32_t sectorNum)
{
    int32_t status          = SystemP_SUCCESS;
    Flash_Config *config    = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];
    Flash_Attrs *attrs      = config->attrs;
    Flash_DevConfig *devCfg = config->devConfig;

    /* Spin till lock is acquired */
    while (1U)
    {
        status = Spinlock_lock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }

    Board_flashchiptoggle(handle);

    uint8_t  cmd          = OSPI_CMD_INVALID_OPCODE;
    uint32_t cmdAddr      = OSPI_CMD_INVALID_ADDR;
    uint32_t eraseTimeout = devCfg->flashBusyTimeout;

    uint8_t numAddrBytes    = 3;
    if(devCfg->enable4BAddr == TRUE)
    {
        numAddrBytes = 4;
    }

    if(sectorNum == (uint32_t)(-1))//Chip Erase
    {
        cmd = devCfg->eraseCfg.cmdChipErase;
        /* Chip erase times can be several minutes and can vary from flash to
         * flash. Give UINT_MAX so that we wait for as much time it takes to
         * erase the flash completely.
         */
        eraseTimeout = (uint32_t)(-1);
    }
    else
    {
        cmdAddr = sectorNum * attrs->sectorSize;
        if(numAddrBytes == 3)
        {
            cmd = devCfg->eraseCfg.cmdSectorErase3B;
        }
        else
        {
            cmd = devCfg->eraseCfg.cmdSectorErase4B;
        }

        if(sectorNum >= attrs->sectorCount)
        {
            status = SystemP_FAILURE;
        }
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiCmdWrite(devCfg->cmdWren, OSPI_CMD_INVALID_ADDR, 0, NULL, 0);
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiWaitReady(config, devCfg->flashBusyTimeout);
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiCmdWrite(cmd, cmdAddr, numAddrBytes, NULL, 0);
    }
    if(SystemP_SUCCESS == status)
    {
        status = MultiCoreFlash_norOspiWaitReady(config, eraseTimeout);
    }

    Spinlock_unlock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);

    return status;
}

//// Note: This function does not enable PHY
int32_t MultiCoreFlash_read(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len)
{
    int32_t status       = SystemP_SUCCESS;
    Flash_Config *config = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];
    Flash_Attrs *attrs   = config->attrs;

    /* Spin till lock is acquired */
    while (1U)
    {
        status = Spinlock_lock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }

    Board_flashchiptoggle(handle);

    /* Validate address input */
    if((offset + len) > (attrs->flashSize))
    {
        status = SystemP_FAILURE;
    }
    if (status == SystemP_SUCCESS)
    {
        OSPI_Transaction transaction;

        OSPI_Transaction_init(&transaction);
        transaction.addrOffset = offset;
        transaction.buf        = (void *)buf;
        transaction.count      = len;
        status = MultiCoreOSPI_readDirect(&transaction);
    }

    Spinlock_unlock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);

    return status;
}

// Each cycle is a page write, and each cycle writes a maximum of one page of data
int32_t MultiCoreFlash_write(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len)
{
    int32_t status          = SystemP_SUCCESS;
    Flash_Config *config    = (Flash_Config*)&gFlashConfig[CONFIG_FLASH0];
    Flash_DevConfig *devCfg = config->devConfig;
    Flash_Attrs *attrs      = config->attrs;

    /* Spin till lock is acquired */
    while (1U)
    {
        status = Spinlock_lock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }

    Board_flashchiptoggle(handle);

    /* Validate address input */
    if((offset + len) > (attrs->flashSize))
    {
        status = SystemP_FAILURE;
    }
    /* Check if the offset is aligned to page */
    if(0 != (offset % attrs->pageSize))
    {
        status = SystemP_FAILURE;
    }
    if(SystemP_SUCCESS == status)
    {
        uint32_t chunkLen, actual;
        OSPI_Transaction transaction;

        for (actual = 0; actual < len; actual += chunkLen)
        {
            status = MultiCoreFlash_norOspiCmdWrite(devCfg->cmdWren, OSPI_CMD_INVALID_ADDR, 0, NULL, 0);

            if(status == SystemP_SUCCESS)
            {
                status = MultiCoreFlash_norOspiWaitReady(config, devCfg->flashBusyTimeout);
            }

            if(status == SystemP_SUCCESS)
            {
                /* Send Page Program command */
                if((len - actual) < (attrs->pageSize))
                {
                    chunkLen = (len - actual);
                }
                else
                {
                    chunkLen = attrs->pageSize;
                }

                OSPI_Transaction_init(&transaction);
                transaction.addrOffset = offset + actual;
                transaction.buf        = (void *)(buf + actual);
                transaction.count      = chunkLen;
                status = MultiCoreOSPI_writeIndirect(&transaction);
            }

            if(status == SystemP_SUCCESS)
            {
                status = MultiCoreFlash_norOspiWaitReady(config, devCfg->flashWriteTimeout);
            }
        }
    }

    Spinlock_unlock(CSL_SPINLOCK0_BASE, FLASH_SPINK_LOCK_ID);

    return status;
}

void Board_flashchiptoggle(uint8_t flash_chipSelect)
{
    uint32_t     regVal;
    OSPI_Config *config;
    config         = &gOspiConfig[0];

    const OSPI_Attrs *attrs = config->attrs;

    const CSL_ospi_flash_cfgRegs *pReg = (const CSL_ospi_flash_cfgRegs *)attrs->baseAddr;

    /* Chip Select */
    regVal              = CSL_REG32_RD(&pReg->CONFIG_REG);
    uint32_t chipSelect = OSPI_CHIP_SELECT(flash_chipSelect);  // flash片选
    uint32_t decSelect  = attrs->decChipSelect;

    regVal &= ~(CSL_OSPI_FLASH_CFG_CONFIG_REG_PERIPH_SEL_DEC_FLD_MASK |
                CSL_OSPI_FLASH_CFG_CONFIG_REG_PERIPH_CS_LINES_FLD_MASK);
    regVal |= (decSelect << CSL_OSPI_FLASH_CFG_CONFIG_REG_PERIPH_SEL_DEC_FLD_SHIFT) |
              (chipSelect << CSL_OSPI_FLASH_CFG_CONFIG_REG_PERIPH_CS_LINES_FLD_SHIFT);
    CSL_REG32_WR(&pReg->CONFIG_REG, regVal);
}