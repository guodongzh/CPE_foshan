/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       app_Fat.c
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide FAT table configuration templates.
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#ifdef WINNT
#include "must_all_include.h"
#else
#include "common_lib_all_include.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
FILE_FAT_TABLE_STRUCT File_Fat_Table = {
    .Fat_flag = 0x87654321,
    .AppType  = "BM_Linux_CSD601",  // 应用标识符，可区分不同系统使用的 FAT 表

    .File_Fat = {
        {
            // 文件 0：共用配置文件0
            .Name       = "ShareCfg.cfg",      // 共享配置文件（其实还有一份备用的，但是不暴露出来，这两份配置文件分别占1个扇区）
            .Sector_ID  = 0,                   // 存储空间起始扇区
            .Sector_Num = 1,                   // 存储空间扇区数
            .Flash_Pro  = FLASH_PRO_CPU_DATA,  // Flash属性
        },
        {
            // 文件 10：IRIGB_IP配置文件
            .Name       = "irigb_ip.cfg",
            .Sector_ID  = 2,
            .Sector_Num = 1,
            .Flash_Pro  = FLASH_PRO_CPU_DATA,
        },
        {
            // 文件 3：Core0 核程序（例如 R5F）
            .Name       = "R5F0.appimage.hs_fs",
            .Sector_ID  = 256,
            .Sector_Num = 384,
            .Flash_Pro  = FLASH_PRO_CPU_IMAGE,
        },
        {
            // 文件 4：Core1 核程序
            .Name       = "R5F1.appimage.hs_fs",
            .Sector_ID  = 640,
            .Sector_Num = 384,
            .Flash_Pro  = FLASH_PRO_CPU_IMAGE,
        },
        {
            // 文件 5：Core2 核程序
            .Name       = "R5F2.appimage.hs_fs",
            .Sector_ID  = 1024,
            .Sector_Num = 384,
            .Flash_Pro  = FLASH_PRO_CPU_IMAGE,
        },
        {
            // 文件 6：Core3 核程序
            .Name       = "R5F3.appimage.hs_fs",
            .Sector_ID  = 1408,
            .Sector_Num = 384,
            .Flash_Pro  = FLASH_PRO_CPU_IMAGE,
        },
        {
            // 文件 7：Linux 主核系统镜像（通常为 A 核 appimage）
            .Name       = "linux.appimage.hs_fs",
            .Sector_ID  = 1792,
            .Sector_Num = 512,
            .Flash_Pro  = FLASH_PRO_CPU_IMAGE,
        },
        {
            // 文件 8：FPGA 程序镜像
            .Name       = "FPGA.bin",
            .Sector_ID  = 0,
            .Sector_Num = 2560,
            .Flash_Pro  = FLASH_PRO_FPGA_IMAGE,
        },
        {
            // 文件 9：SBL 程序镜像
            .Name       = "sbl_flash.hs_fs.tiimage",
            .Sector_ID  = 0,
            .Sector_Num = 256,
            .Flash_Pro  = FLASH_PRO_CPU_IMAGE,
        },
        {
            // FAT 表结束标志
            .Name = "FAT_END",
        }}};

#endif
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */