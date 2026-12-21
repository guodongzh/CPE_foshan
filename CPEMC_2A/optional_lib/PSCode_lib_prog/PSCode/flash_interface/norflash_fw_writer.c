#ifndef CORE_R5F0
#include "norflash_fw_writer.h"

// 6MB is used for firmware download
uint8_t  gFWDDRFileBuf[FW_MAX_FILE_SIZE] __attribute__((aligned(128), section(".bss.filebuf")));
uint8_t *gFwDDRbufPtr   = gFWDDRFileBuf;
uint32_t FW_fileSzieTmp = 0;
uint32_t FW_fileSzie    = 0;
#if MUL_FIRMWARE
/**
 * bit0表示：0：固件烧写位置为4R_App_Image0 1：固件烧写位置为4R_App_Image1
 * bit1表示：0：固件启动位置为4R_App_Image0 1：固件启动位置为4R_App_Image1
 * bit2~bit7 unused：默认为0
 */
#endif
uint8_t FW_BootFlag = 0;

void FW_writeDDR(void *pBuf, int size, int lastFlag)
{
    uint8_t coreid = 0;

    memcpy(gFwDDRbufPtr, pBuf, size);
    gFwDDRbufPtr += size;
    FW_fileSzieTmp = FW_fileSzieTmp + size;

    if (lastFlag == 0xFF)
    {
        gFwDDRbufPtr = gFWDDRFileBuf;
        FW_fileSzie  = FW_fileSzieTmp;

        FW_fileSzieTmp = 0;

        DebugP_log("Debug(R%d): Receive firmware size =%d\n", coreid, FW_fileSzie);

        if (FW_fileSzie > FW_MAX_FILE_SIZE)
        {
            DebugP_log("Error(R%d): OpenMPC Send Firmware oversize!!!\n", coreid);
        }
        else
        {
            DebugP_log("FW download Start\n");
            UniflashtoFirmware();
            //            vTaskDelay(pdMS_TO_TICKS(40000));
            DebugP_log("FW download Over\n");
        }
    }
}

static void UniflashtoFirmware(void)
{
    int32_t  status       = SystemP_SUCCESS;
    uint8_t  bootposition = 0xEA;  // 0xEA: 4R_App_Image0 0xEB: 4R_App_Image1
    uint32_t offset;
    uint32_t startOffset = APP_4R_IMAGE0_OFFSET_BASE;
    uint32_t sectorNum, pageNum;
    uint32_t sectorNumOfSingle;
    uint32_t sectorcount;

    Flash_Attrs *flashAttrs;
    uint8_t     *WriteDataPtr = gFWDDRFileBuf;

#if !MUL_FIRMWARE_START
    (void)bootposition;  // 未启用启动分区记录时保留变量，避免宏开关恢复时改动逻辑。
#endif

    flashAttrs = Flash_getAttrs(CONFIG_FLASH0);

    sectorcount       = FW_fileSzie / flashAttrs->sectorSize;
    sectorNumOfSingle = FW_fileSzie % flashAttrs->sectorSize;
    if (sectorNumOfSingle)
    {
        sectorcount += 1;
    }

    DebugP_log("Erase flash area for firmware update!\n");

#if MUL_FIRMWARE
    // 选择烧写位置
    FW_BootFlag & 0x01 ? (startOffset = APP_4R_IMAGE1_OFFSET_BASE)
                       : (startOffset = APP_4R_IMAGE0_OFFSET_BASE);
    DebugP_log("Start flash write at 0x%X\n", startOffset);
    // 选择启动位置
#if MUL_FIRMWARE_START
    FW_BootFlag & 0x02 ? (bootposition = 0xEB) : (bootposition = 0xEA);
    DebugP_log("Boot position: 0x%X\n", bootposition);
    if (bootposition == 0xEA)
    {
        DebugP_log("Boot position from 0x%X\n", APP_4R_IMAGE0_OFFSET_BASE);
    }
    else if (bootposition == 0xEB)
    {
        DebugP_log("Boot position from 0x%X\n", APP_4R_IMAGE1_OFFSET_BASE);
    }
#endif
#endif

    /* Erase the corresponding sectors according to the amount of data to be written */
    for (uint32_t i = 0; i < flashAttrs->sectorSize * sectorcount; i += flashAttrs->sectorSize)
    {
        offset = startOffset + i;
        status = MultiCoreFlash_offsetToSectorPage(offset, &sectorNum, &pageNum);  // get sector number and page number
        if (status != SystemP_SUCCESS)
        {
            DebugP_log("Board_flashOffsetToSectorPage failed!!!\n");
        }

        /* Erase sector, to which data has to be written */
        status = MultiCoreFlash_eraseSector(FLASH0_CS0, sectorNum);
        if (status != SystemP_SUCCESS)
        {
            DebugP_log("Board_flashEraseSector failed!!!\n");
        }
    }

    /* Write Firmware to flash */
    status = MultiCoreFlash_write(FLASH0_CS0, startOffset, WriteDataPtr, FW_fileSzie);
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("Flash Write of %d bytes failed at 0x%X offset !!!\n", FW_fileSzie, startOffset);
    }
    else
    {
        DebugP_log("Firmware programming completed!\n");
    }

#if MUL_FIRMWARE_START
    // 记录启动位置信息到Flash中
    offset = RSV_OFFSET_BASE;
    status = Flash_offsetToSectorPage(
        gFW_Flash_Handle, offset, &sectorNum, &pageNum);  // get sector number and page number
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("Board_flashOffsetToSectorPage failed!!!\n");
    }

    /* Erase sector, to which data has to be written */
    status = Flash_eraseSector(gFW_Flash_Handle, sectorNum);
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("Board_flashEraseSector failed!!!\n");
    }

    status = Flash_write(gFW_Flash_Handle, offset, &bootposition, sizeof(bootposition));
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("Flash Write of %d bytes failed at 0x%X offset !!!\n", FW_fileSzie, startOffset);
    }
#endif
}
#endif
