/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform .h
 *@author     jinyangh
 *@date       2025.10.30
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.10.30  1.0       jinyangh    example
 ******************************************************************************/
#ifndef _PLATFORM_H
#define _PLATFORM_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <kernel/dpl/SystemP.h>
#include <kernel/dpl/CacheP.h>
#include <kernel/dpl/DebugP.h>
#include <drivers/soc.h>
#include <drivers/pinmux.h>
#include <drivers/udma.h>
#include <drivers/pcie.h>
#include <drivers/gpio.h>
#include <drivers/adc.h>
#include "ClockP_nortos_priv.h"
#include "tistdtypes.h"
#include "TimerP.h"
#include "ti_dpl_config.h"
#include "ti_drivers_open_close.h"
#include "ti_board_open_close.h"
#include "multiCoreFlash.h"
#include "multiCoreEeprom.h"
#include "pcie_fpga.h"
#include "spi_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/*************************************** 共享内存 *************************************/
#define ENET_RX_SHARE             __attribute__((section(".rx_enetque")))
#define IPC_INFO_SHARE            __attribute__((section(".ipc_shm_info")))
#define ENET_R1_TX_R0_SHARE       __attribute__((section(".r1_tx_r0_enetque")))
#define ENET_R2_TX_R0_SHARE       __attribute__((section(".r2_tx_r0_enetque")))
#define ENET_R3_TX_R0_SHARE       __attribute__((section(".r3_tx_r0_enetque")))
#define ENET_A_TX_R0_SHARE        __attribute__((section(".a53_tx_r0_enetque")))
#define ENET_A_TX_R0_SHARE_INET   __attribute__((section(".a53_tx_r0_enetque_i")))
#define ENET_R0_MULTICAST_SHARE   __attribute__((section(".r0_multicast_que")))
#define ENET_R0_TX_R1_SHARE       __attribute__((section(".r0_tx_r1_enetque")))
#define ENET_R2_TX_R1_SHARE       __attribute__((section(".r2_tx_r1_enetque")))
#define ENET_R3_TX_R1_SHARE       __attribute__((section(".r3_tx_r1_enetque")))
#define ENET_A_TX_R1_SHARE        __attribute__((section(".a53_tx_r1_enetque")))
#define ENET_R1_MULTICAST_SHARE   __attribute__((section(".r1_multicast_que")))
#define ENET_R0_TX_R2_SHARE       __attribute__((section(".r0_tx_r2_enetque")))
#define ENET_R1_TX_R2_SHARE       __attribute__((section(".r1_tx_r2_enetque")))
#define ENET_R3_TX_R2_SHARE       __attribute__((section(".r3_tx_r2_enetque")))
#define ENET_A_TX_R2_SHARE        __attribute__((section(".a53_tx_r2_enetque")))
#define ENET_R2_MULTICAST_SHARE   __attribute__((section(".r2_multicast_que")))
#define ENET_R0_TX_R3_SHARE       __attribute__((section(".r0_tx_r3_enetque")))
#define ENET_R1_TX_R3_SHARE       __attribute__((section(".r1_tx_r3_enetque")))
#define ENET_R2_TX_R3_SHARE       __attribute__((section(".r2_tx_r3_enetque")))
#define ENET_A_TX_R3_SHARE        __attribute__((section(".a53_tx_r3_enetque")))
#define ENET_R3_MULTICAST_SHARE   __attribute__((section(".r3_multicast_que")))
#define ENET_R0_TX_A_SHARE        __attribute__((section(".r0_tx_a53_enetque")))
#define ENET_R1_TX_A_SHARE        __attribute__((section(".r1_tx_a53_enetque")))
#define ENET_R2_TX_A_SHARE        __attribute__((section(".r2_tx_a53_enetque")))
#define ENET_R3_TX_A_SHARE        __attribute__((section(".r3_tx_a53_enetque")))
#define ENET_A_MULTICAST_SHARE    __attribute__((section(".a53_multicast_que")))

/*************************************** pcie ****************************************/
#define SLOW_CAR_ID               (9)

/*************************************** flash ***************************************/
/************************************************************************************
 * Flash 0
 ************************************************************************************
 * Region Type	               Start Address           End Address	Size
 * SBL（Bootloader）	       0x6000 0000             0x6010 0000	0x10 0000 （1MB）
 * R0_App_Image                0x6010 0000             0x6028 0000	0x18 0000 （1MB+512KB）
 * R1_App_Image                0x6028 0000             0x6040 0000	0x18 0000 （1MB+512KB）
 * R2_App_Image                0x6040 0000             0x6058 0000	0x18 0000 （1MB+512KB）
 * R3_App_Image                0x6058 0000             0x6070 0000	0x18 0000 （1MB+512KB）
 * A53_Linux_SPL	       0x6070 0000	       0x6090 0000	0x20 0000 （2MB）
 * R0_bkp_App_Image            0x6090 0000             0x60A8 0000	0x18 0000 （1MB+512KB）
 * R1_bkp_App_Image            0x60A8 0000             0x60C0 0000	0x18 0000 （1MB+512KB）
 * R2_bkp_App_Image            0x60C0 0000             0x60D8 0000	0x18 0000 （1MB+512KB）
 * R3_bkp_App_Image            0x60D8 0000             0x60F0 0000	0x18 0000 （1MB+512KB）
 * Debug_4R_Image              0x60F0 0000             0x60F0 4000      0x00 4000  (16kB)//存储4个调试的R核程序（每个0x1000 Byte的空间），上电后程序卡在入口，等待用JTAG下程序，不存储info信息
 * FAT_FILE_INFO               0x60F0 4000	       0x6100 0000	0x0F C000 （1008KB）//记录FAT表中的文件的信息，每个文件信息大小为一个扇区4096Byte(4096 * 32 * 1 = 128k)
 * **********************************************************************************
 */
/************************************************************************************
 * Flash 1
 ************************************************************************************
 * Region Type	               Start Address           End Address	Size
 * R0_Config_file              0x6000 0000             0x6020 0000	0x20 0000 （2MB）//R0的前两个配置文件用于存放特殊的共享配置文件，所以R0的其他配置文件从第三个编号开始存储
 * R1_Config_file              0x6020 0000	       0x6040 0000	0x20 0000 （2MB）
 * R2_Config_file              0x6040 0000	       0x6060 0000	0x20 0000 （2MB）
 * R3_Config_file              0x6060 0000	       0x6080 0000	0x20 0000 （2MB）
 * FAT_FILE_INFO               0x6080 0000	       0x6090 0000	0x10 0000 （1MB）//记录FAT表中的文件的信息，每个文件信息大小为一个扇区4096Byte(4096 * 32 * 4 = 512k)
 * R0_Report_Manage            0x6090 0000             0x6098 0000      0x08 0000  (512K)
 * R1_Report_Manage            0x6098 0000             0x60A0 0000      0x08 0000  (512K)
 * R2_Report_Manage            0x60A0 0000             0x60A8 0000      0x08 0000  (512K)
 * R3_Report_Manage            0x60A8 0000             0x60B0 0000      0x08 0000  (512K)
 * R0_Setting_Manage           0x60B0 0000             0x60B1 8000      0x01 8000  (96K)
 * R1_Setting_Manage           0x60B1 8000             0x60B3 0000      0x01 8000  (96K)
 * R2_Setting_Manage           0x60B3 0000             0x60B4 8000      0x01 8000  (96K)
 * R3_Setting_Manage           0x60B4 8000             0x60B6 0000      0x01 8000  (96K)
 * Reserved                    0x60B6 0000	       0x6100 0000	0x70 0000 （4736k）
 * **********************************************************************************
 */
/************************************************************************************
 * Flash 2
 ************************************************************************************
 * Region Type	               Start Address           End Address	Size
 * FPGA_Image                  0x6000 0000             0x60F0 0000	0xF0 0000 （15MB）
 * FAT_FILE_INFO               0x60F0 0000	       0x6100 0000	0x10 0000 （1MB）//记录FAT表中的文件的信息，每个文件信息大小为一个扇区4096Byte(4096 * 32 * 1 = 128k)
 * **********************************************************************************
 */
#define FLASH_0                   (FLASH0_CS0)
#define FLASH_1                   (FLASH1_CS1)
#define FLASH_2                   (FLASH2_CS2)
#define FLASH_NUM                 (3)

#define FLASH_PAGE_SIZE           (256)
#define FLASH_SECTOR_SIZE         (4096)

//FPGA_FLASH_SEL
#define M_FPGA_FLASH_SEL_A_BASE_ADDR  (CSL_GPIO0_BASE)
#define M_FPGA_FLASH_SEL_A_PIN        (49)
#define M_FPGA_FLASH_SEL_A_DIR        (GPIO_DIRECTION_OUTPUT)
#define M_FPGA_FLASH_SEL_B_BASE_ADDR  (CSL_GPIO0_BASE)
#define M_FPGA_FLASH_SEL_B_PIN        (51)
#define M_FPGA_FLASH_SEL_B_DIR        (GPIO_DIRECTION_OUTPUT)
#define FPGA_FLASH_GPIO_BASS_A        ((uint32_t)AddrTranslateP_getLocalAddr(M_FPGA_FLASH_SEL_A_BASE_ADDR))
#define FPGA_FLASH_GPIO_PIN_A         (M_FPGA_FLASH_SEL_A_PIN)
#define FPGA_FLASH_GPIO_BASS_B        ((uint32_t)AddrTranslateP_getLocalAddr(M_FPGA_FLASH_SEL_B_BASE_ADDR))
#define FPGA_FLASH_GPIO_PIN_B         (M_FPGA_FLASH_SEL_B_PIN)

/*************************************** file system *********************************/
#define FILE_KEY_NUM                (7)

// FLASH偏移按1M为单位，都是页对齐的地址，1M大小的空间可分为256个扇区，所以相对扇区ID为0-255
#ifdef CORE_R5F0
#define CONFIG_FILE_OFFSET_BASE      (0x000000U)//R0的其他配置文件扇区ID为2-511
#define CONFIG_FILE_INFO_OFFSET_BASE (0x800000U)
#elif defined(CORE_R5F1)
#define CONFIG_FILE_OFFSET_BASE      (0x200000U)//R1的配置文件扇区ID为0-511
#define CONFIG_FILE_INFO_OFFSET_BASE (0x820000U)
#elif defined(CORE_R5F2)
#define CONFIG_FILE_OFFSET_BASE      (0x400000U)//R2的配置文件扇区ID为0-511
#define CONFIG_FILE_INFO_OFFSET_BASE (0x840000U)
#elif defined(CORE_R5F3)
#define CONFIG_FILE_OFFSET_BASE      (0x600000U)//R3的配置文件扇区ID为0-511
#define CONFIG_FILE_INFO_OFFSET_BASE (0x860000U)
#endif
//sbl、app image、spl、fpga image都是只能由R0下载，所以偏移都是0开始
#define APP_IMAGE_OFFSET_BASE       (0x000000U)
#define APP_IMAGE_INFO_OFFSET_BASE  (0xF04000U)
#define FPGA_IMAGE_OFFSET_BASE      (0x000000U)
#define FPGA_IMAGE_INFO_OFFSET_BASE (0xF00000U)

/*************************************** report manage *******************************/
#define REPORT_CORE_SIZE               0x80000
// 此地址用于存放不同类型报文区域中最后一个被擦除的扇区号
// 占用了flash1分配给报告管理功能的区域范围的前4个扇区
#ifdef CORE_R5F0
#define RECORD_ERASED_SECTOR_ADD      (0x900000 - 4096 * 4)
#define OTHER_REPORT_OFFSET           (0x900000 + REPORT_CORE_SIZE * 0)
#define ALM_REPORT_OFFSET             (0x910000 + REPORT_CORE_SIZE * 0)
#define OPERATE_REPORT_OFFSET         (0x920000 + REPORT_CORE_SIZE * 0)
#define RESULT_REPORT_OFFSET          (0x930000 + REPORT_CORE_SIZE * 0)
#define ACTIVE_REPORT_OFFSET          (0x940000 + REPORT_CORE_SIZE * 0)
#define SOE_REPORT_OFFSET             (0x960000 + REPORT_CORE_SIZE * 0)
#elif defined(CORE_R5F1)
#define RECORD_ERASED_SECTOR_ADD      (0x900000 - 4096 * 3)
#define OTHER_REPORT_OFFSET           (0x900000 + REPORT_CORE_SIZE * 1)
#define ALM_REPORT_OFFSET             (0x910000 + REPORT_CORE_SIZE * 1)
#define OPERATE_REPORT_OFFSET         (0x920000 + REPORT_CORE_SIZE * 1)
#define RESULT_REPORT_OFFSET          (0x930000 + REPORT_CORE_SIZE * 1)
#define ACTIVE_REPORT_OFFSET          (0x940000 + REPORT_CORE_SIZE * 1)
#define SOE_REPORT_OFFSET             (0x960000 + REPORT_CORE_SIZE * 1)
#elif defined(CORE_R5F2)
#define RECORD_ERASED_SECTOR_ADD      (0x900000 - 4096 * 2)
#define OTHER_REPORT_OFFSET           (0x900000 + REPORT_CORE_SIZE * 2)
#define ALM_REPORT_OFFSET             (0x910000 + REPORT_CORE_SIZE * 2)
#define OPERATE_REPORT_OFFSET         (0x920000 + REPORT_CORE_SIZE * 2)
#define RESULT_REPORT_OFFSET          (0x930000 + REPORT_CORE_SIZE * 2)
#define ACTIVE_REPORT_OFFSET          (0x940000 + REPORT_CORE_SIZE * 2)
#define SOE_REPORT_OFFSET             (0x960000 + REPORT_CORE_SIZE * 2)
#elif defined(CORE_R5F3)
#define RECORD_ERASED_SECTOR_ADD      (0x900000 - 4096 * 1)
#define OTHER_REPORT_OFFSET           (0x900000 + REPORT_CORE_SIZE * 3)
#define ALM_REPORT_OFFSET             (0x910000 + REPORT_CORE_SIZE * 3)
#define OPERATE_REPORT_OFFSET         (0x920000 + REPORT_CORE_SIZE * 3)
#define RESULT_REPORT_OFFSET          (0x930000 + REPORT_CORE_SIZE * 3)
#define ACTIVE_REPORT_OFFSET          (0x940000 + REPORT_CORE_SIZE * 3)
#define SOE_REPORT_OFFSET             (0x960000 + REPORT_CORE_SIZE * 3)
#endif

/*************************************** setting manage ******************************/
// Flash配置参数
#define FLASH_BASE_OFFSET 0xB00000
#define SECTORS_PER_CORE  24
#define FLASH_CORE_SIZE   (SECTORS_PER_CORE * FLASH_SECTOR_SIZE)  // 96KB

#ifdef CORE_R5F0
#define CURRENT_CORE             0
#define CURRENT_CORE_BASE_OFFSET (FLASH_BASE_OFFSET + CURRENT_CORE * FLASH_CORE_SIZE)
#elif defined(CORE_R5F1)
#define CURRENT_CORE             1
#define CURRENT_CORE_BASE_OFFSET (FLASH_BASE_OFFSET + CURRENT_CORE * FLASH_CORE_SIZE)
#elif defined(CORE_R5F2)
#define CURRENT_CORE             2
#define CURRENT_CORE_BASE_OFFSET (FLASH_BASE_OFFSET + CURRENT_CORE * FLASH_CORE_SIZE)
#elif defined(CORE_R5F3)
#define CURRENT_CORE             3
#define CURRENT_CORE_BASE_OFFSET (FLASH_BASE_OFFSET + CURRENT_CORE * FLASH_CORE_SIZE)
#endif
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/*************************************** core ****************************************/
uint8_t getCoreNr(void);

/*************************************** cache ***************************************/
void cache_inv_com(const void *blockPtr, uint32_t byteCnt, uint32_t type);
void cache_wb_com(const void *addr, uint32_t size, uint32_t type);

/*************************************** flash ***************************************/
extern  uint8_t flash_handle0;
extern  uint8_t flash_handle1;
extern  uint8_t flash_handle2;
int32_t Flash_read_com(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len);
int32_t Flash_write_com(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len);
int32_t Flash_eraseSector_com(uint8_t handle, uint32_t sectorNum);
int32_t Flash_offsetToSectorPage_com(uint8_t handle, uint32_t offset, uint32_t *sector, uint32_t *page);

/*************************************** gpio ****************************************/
void GPIO_pinWriteLow_com(uint32_t baseAddr, uint32_t pinNum);
void GPIO_pinWriteHigh_com(uint32_t baseAddr, uint32_t pinNum);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _PLATFORM_H */