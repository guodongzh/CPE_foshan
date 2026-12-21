
#ifndef CORE_R5F0
//
// Created by Fwenjun on 2023/11/9 009.
//

#ifndef _NORFLASH_FW_WRITER_H_
#define _NORFLASH_FW_WRITER_H_

#include "multiCoreFlash.h"
/************************************************************************************
 * Base Address                 0x6000 0000
 ************************************************************************************
 * Region Type	                Start Address           End Address	        Size
 * SBL（Bootloader）	        0x6000 0000             0x6010 0000	        0x10 0000 （1MB）
 * 4R_App_Image0（Default）	0x6010 0000	        0x6070 0000	        0x60 0000 （6MB）
 * A53_Linux_SPL	        0x6070 0000	        0x6090 0000	        0x20 0000 （2MB）
 * 4R_App_Image1（Backup）	0x6090 0000	        0x60F0 0000	        0x60 0000 （6MB）
 * Reserved	                0x60F0 0000	        0x6100 0000	        0x10 0000 （1MB）
 * **********************************************************************************
 */
#define ORIGINAL_DOWNLOAD           0//可视化上位机原下载功能
#define MUL_FIRMWARE                1//多固件烧写开关
#define MUL_FIRMWARE_START          0//多固件启动开关
#define APP_4R_IMAGE0_OFFSET_BASE  (0x100000U) // SBL: 0x0~0x100000 (1MB)
#define APP_4R_IMAGE1_OFFSET_BASE  (0x900000U) // SBL: 0x0~0x100000 (1MB)
#define RSV_OFFSET_BASE            (0xF00000U) // SBL: 0x0~0x100000 (1MB)

#define FW_MAX_FILE_SIZE (0x600000) /* 6MB */
#define DEBUG_SIZE  (0x10000)       /* 64KB */

extern uint8_t FW_BootFlag;

void FW_writeDDR(void *pBuf, int size, int lastFlag);
static void UniflashtoFirmware(void);
#endif // _SMARTPLC__NORFLASH_FW_WRITER_H_
#endif