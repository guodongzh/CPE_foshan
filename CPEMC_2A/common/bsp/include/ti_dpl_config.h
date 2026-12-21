/******************************************************************************
*@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
*@file       ti_dpl_config.h
*@author     wenjunf
*@date       2025.08.18
*@brief      dpl初始化
*@par        History
*Date        Version   Author     Description
*2025.08.18  1.0       wenjunf    初始版本
******************************************************************************/

#ifndef TI_DPL_CONFIG_H
#define TI_DPL_CONFIG_H

#ifdef __cplusplus
extern "C"
{
#endif
/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include <drivers/soc.h>
#include <kernel/dpl/HwiP.h>
#include <kernel/dpl/ClockP.h>
#include <ClockP_nortos_priv.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define RODATA_CFG_SECTION __attribute__((section(".rodata.cfg")))
#define BOOT_SECTION __attribute__((section(".text.boot")))

#ifdef CORE_R5F0
#define TIMER8_CLOCK_SRC_MUX_ADDR   (0x430081D0u)
#define TIMER8_CLOCK_SRC_MCU_HFOSC0 (0x0u)
#define TIMER8_BASE_ADDR            (0x2480000u)
#endif  /* #ifdef CORE_R5F0 */
#ifdef CORE_R5F1
#define TIMER9_CLOCK_SRC_MUX_ADDR   (0x430081D4u)
#define TIMER9_CLOCK_SRC_MCU_HFOSC0 (0x0u)
#define TIMER9_BASE_ADDR            (0x2490000u)
#endif  /* #ifdef CORE_R5F1 */
#ifdef CORE_R5F2
#define TIMER10_CLOCK_SRC_MUX_ADDR (0x430081D8u)
#define TIMER10_CLOCK_SRC_MCU_HFOSC0 (0x0u)
#define TIMER10_BASE_ADDR     (0x24A0000u)
#endif  /* #ifdef CORE_R5F2 */
#ifdef CORE_R5F3
#define TIMER11_CLOCK_SRC_MUX_ADDR (0x430081DCu)
#define TIMER11_CLOCK_SRC_MCU_HFOSC0 (0x0u)
#define TIMER11_BASE_ADDR     (0x24B0000u)
#endif  /* #ifdef CORE_R5F3 */

#define MC_HW_VER ("2.0")
#define MC_FW_RELEASE_R0_VER ("1.0.1.3")
#define MC_FW_RELEASE_R1_VER ("1.0.1.3")
#define MC_FW_RELEASE_R2_VER ("1.0.1.3")
#define MC_FW_RELEASE_R3_VER ("1.0.1.3")

#include "app_version.h"

#ifdef CORE_R5F0
#define MAINCTRL_CORE0_PROG_VER_H     1					// 主控R0核手写版本高
#define MAINCTRL_CORE0_PROG_VER_L     1					// 主控R0核手写版本低
#endif

#ifdef CORE_R5F1
#define MAINCTRL_CORE1_PROG_VER_H     1					//主控版本高
#define MAINCTRL_CORE1_PROG_VER_L     1					//主控版本低
#endif

#ifdef CORE_R5F2
#define MAINCTRL_CORE2_PROG_VER_H     1					// 主控R2核手写版本高
#define MAINCTRL_CORE2_PROG_VER_L     1					// 主控R2核手写版本低
#endif

#ifdef CORE_R5F3
#define MAINCTRL_CORE3_PROG_VER_H     1					// 主控R3核手写版本高
#define MAINCTRL_CORE3_PROG_VER_L     1					// 主控R3核手写版本低
#endif

#define SOFTVER_FLAG_INIT_COMPLETE (0x3Fu) // bit0~bit5 are valid
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct _MCFwReleaseVer_t
{
    uint8_t major[2];// 大版本
    uint8_t minor[2];// 小版本
} MCFwReleaseVer_t; // 主控CPU固件版本


typedef struct _SoftVerInfo_t
{
    uint32_t versionflag;       // 版本号初始化标志，当为0x3F时，版本号初始化完成，可上传到可视化界面
    uint8_t MCHwVer[2];         // 主控CPU硬件版本:手写
    uint32_t MCLowLibVer;       // 主控CPU底层软件库版本：git
    uint32_t MCAppVer[4u];      // 主控CPU核心应用软件版本:git
    MCFwReleaseVer_t MCFwReleaseVer[4]; // 主控CPU可视化固件发布版本:手写
    uint16_t FPGASoftVer;       // FPGA软件版本
    uint8_t  FPGAFunVer;        // FPGA功能版本
    uint8_t  pcie_ver;          // pcie应用协议内部接口版本
    uint32_t soft_code;         // 软件校验码
    uint16_t MC_ImageCRC[4];     // 主控程序镜像CRC
    uint32_t  MC_R0_Ver[2];      // 主控R0程序总版本:手写
    uint8_t MC_R0_Ver_ASC[32];   // 主控R0程序非标版本：手写
    uint8_t MC_R0_buildtime[3];  // 主控R0程序的编译时间：年月日
    uint16_t MC_R0_CfgCRC;       // 主控R0程序配置文件CRC
    uint32_t  MC_R1_Ver[2];      // 主控R1程序总版本:手写
    uint32_t  MC_R2_Ver[2];      // 主控R2程序总版本:手写
    uint8_t MC_R2_Ver_ASC[32];   // 主控R2程序非标版本：手写
    uint8_t MC_R2_buildtime[3];  // 主控R2程序的编译时间：年月日
    uint16_t MC_R2_CfgCRC;       // 主控R2程序配置文件CRC
    uint32_t  MC_R3_Ver[2];      // 主控R3程序总版本:手写
    uint8_t MC_R3_Ver_ASC[32];   // 主控R3程序非标版本：手写
    uint8_t MC_R3_buildtime[3];  // 主控R3程序的编译时间：年月日
    uint16_t MC_R3_CfgCRC;       // 主控R3程序配置文件CRC
} SoftVerInfo_t; // 主控CPU软件版本信息
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/* Buffer used for trace, address and size of this buffer is put in the resource table so that Linux
 * can read it */
extern char gDebugMemLog[];
extern SoftVerInfo_t gSoftVerInfo;
extern SoftVerInfo_t gSoftVerInfo_shm;

void Dpl_init(void);
void init_core_softver(void);
bool get_fpga_version(uint16_t *fpga_softver, uint8_t  *fpga_funver);
void get_softver_all(void);
#ifdef __cplusplus
}
#endif

#endif /* TI_DPL_CONFIG_H */