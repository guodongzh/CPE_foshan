/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       multiCoreFlash.h
 *@author     jinyangh
 *@date       2025.03.07
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.07  1.0       jinyangh   This file provides an interface for multi-core access to Flash.
 *                                 SPI, Flash has been initialized and opened in R0 core,
 *                                 and other cores only need to read, write, and erase.
 ******************************************************************************/
#ifndef _MULTICOREFLASH_H
#define _MULTICOREFLASH_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <string.h>
#include "ti_board_open_close.h"
#include "ti_drivers_open_close.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/*
 * OSPI : used for multi-core access to flash
 */
//SRAM分为两个FIFO段：64级FIFO读分区和64级FIFO写分区。1级FIFO代表4Byte，用于间接访问操作
#define CSL_OSPI_SRAM_SIZE_WORDS        (128U)
#define CSL_OSPI_SRAM_PARTITION_RD      (64U)
#define CSL_OSPI_SRAM_PARTITION_WR      (CSL_OSPI_SRAM_SIZE_WORDS - \
                                         CSL_OSPI_SRAM_PARTITION_RD)

#define CSL_OSPI_SRAM_WATERMARK_WR_LVL  (CSL_OSPI_SRAM_PARTITION_WR / 4U)

#define CSL_OSPI_FIFO_WIDTH             (4U)//4Byte
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/*
 * FLASH : used for multi-core access to flash
 */
// ospi_v0.c
int32_t OSPI_flashExecCmd(const CSL_ospi_flash_cfgRegs *pReg);
int32_t OSPI_waitWriteSRAMLevel(const CSL_ospi_flash_cfgRegs *pReg, uint32_t *sramLvl);// This function is used to wait until the fill level of the current SRAM write partition is less than or equal to the SRAM write threshold
int32_t OSPI_waitIndWriteComplete(const CSL_ospi_flash_cfgRegs *pReg);
void OSPI_writeFifoData(uintptr_t indAddr, const uint8_t *src, uint32_t wrLen);
// multiCoreFlash.c
int32_t MultiCoreFlash_offsetToBlkPage(uint32_t offset, uint32_t *block, uint32_t *page);
int32_t MultiCoreFlash_offsetToSectorPage(uint32_t offset, uint32_t *sector, uint32_t *page);
int32_t MultiCoreFlash_eraseBlk(uint8_t handle, uint32_t blockNum);
int32_t MultiCoreFlash_eraseSector(uint8_t handle, uint32_t sectorNum);
int32_t MultiCoreFlash_read(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len);
int32_t MultiCoreFlash_write(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len);
void    Board_flashchiptoggle(uint8_t flash_chipSelect);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _MULTICOREFLASH_H */