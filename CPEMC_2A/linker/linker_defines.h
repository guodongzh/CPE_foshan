/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       linker_defines.h
 *@author     wenjunf
 *@date       2024.07.08
 *@brief      linker.cmd头文件定义
 *@par        History
 *Date        Version   Author     Description
 *2024.07.08  1.0       wenjunf    初始版本
 ******************************************************************************/
#ifndef _LINKER_DEFINES_H
#define _LINKER_DEFINES_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define __VECS MCU_R5F_TCMA_VECS
#define __BOOT MCU_R5F_TCMA

#if defined(CORE_R5F0)

#define ENET_SYSCFG_ICSSG0_ENABLED        0
#define ENET_SYSCFG_ICSSG1_ENABLED        1
#define ENET_SYSCFG_DUAL_MAC              1
#define ENET_SYSCFG_PREMPTION_ENABLE      0
#define ENET_SYSCFG_DUALMAC_PORT1_ENABLED 1

/* Choose which core as current project run */
#define __CORE_DDR_SPACE                  R0_DDR_SPACE
#define __CORE_RESOURCE_TABLE_SPACE       R0_RESOURCE_TABLE_DDR_SPACE
#define __CORE_IPC_LINUX_SPACE            R0_IPC_LINUX_DDR_SPACE
#define __CORE_IPC_4RMT_SPACE             R0_REMOTE_ALLOCATED_START
#define __CORE_IPC_TFR_SPACE              R0_TFR_DDR_SPACE
#define __CORE_FAST_DATA_SPACE            R0_FAST_DATA_SPACE

#elif defined(CORE_R5F1)

#define ENET_SYSCFG_ICSSG0_ENABLED        0
#define ENET_SYSCFG_ICSSG1_ENABLED        0
#define ENET_SYSCFG_DUAL_MAC              1
#define ENET_SYSCFG_PREMPTION_ENABLE      0
#define ENET_SYSCFG_DUALMAC_PORT1_ENABLED 1

/* Choose which core as current project run */
#define __CORE_DDR_SPACE                  R1_DDR_SPACE
#define __CORE_RESOURCE_TABLE_SPACE       R1_RESOURCE_TABLE_DDR_SPACE
#define __CORE_IPC_LINUX_SPACE            R1_IPC_LINUX_DDR_SPACE
#define __CORE_IPC_4RMT_SPACE             R1_REMOTE_ALLOCATED_START
#define __CORE_IPC_TFR_SPACE              R1_TFR_DDR_SPACE
#define __CORE_FAST_DATA_SPACE            R1_FAST_DATA_SPACE

#elif defined(CORE_R5F2)

#define ENET_SYSCFG_ICSSG0_ENABLED        0
#define ENET_SYSCFG_ICSSG1_ENABLED        0
#define ENET_SYSCFG_DUAL_MAC              1
#define ENET_SYSCFG_PREMPTION_ENABLE      0
#define ENET_SYSCFG_DUALMAC_PORT1_ENABLED 1

/* Choose which core as current project run */
#define __CORE_DDR_SPACE                  R2_DDR_SPACE
#define __CORE_RESOURCE_TABLE_SPACE       R2_RESOURCE_TABLE_DDR_SPACE
#define __CORE_IPC_LINUX_SPACE            R2_IPC_LINUX_DDR_SPACE
#define __CORE_IPC_4RMT_SPACE             R2_REMOTE_ALLOCATED_START
#define __CORE_IPC_TFR_SPACE              R2_TFR_DDR_SPACE
#define __CORE_FAST_DATA_SPACE            R2_FAST_DATA_SPACE

#elif defined(CORE_R5F3)

#define ENET_SYSCFG_ICSSG0_ENABLED        0
#define ENET_SYSCFG_ICSSG1_ENABLED        0
#define ENET_SYSCFG_DUAL_MAC              1
#define ENET_SYSCFG_PREMPTION_ENABLE      0
#define ENET_SYSCFG_DUALMAC_PORT1_ENABLED 1

/* Choose which core as current project run */
#define __CORE_DDR_SPACE                  R3_DDR_SPACE
#define __CORE_RESOURCE_TABLE_SPACE       R3_RESOURCE_TABLE_DDR_SPACE
#define __CORE_IPC_LINUX_SPACE            R3_IPC_LINUX_DDR_SPACE
#define __CORE_IPC_4RMT_SPACE             R3_REMOTE_ALLOCATED_START
#define __CORE_IPC_TFR_SPACE              R3_TFR_DDR_SPACE
#define __CORE_FAST_DATA_SPACE            R3_FAST_DATA_SPACE

#endif

/*-------------------------------------------------------------------*/
/* DDR Start of various memory locations for all R5 core and A53 core*/
/*-------------------------------------------------------------------*/
#define IPC_LINUX_ALLOCATED_START          0xA0000000 /* R5 Used */
#define RESOURCE_TABLE_DDR_ALLOCATED_START 0xA0100000 /* R5 Used */
#define DDR1_0_ALLOCATED_START             0xA0101000 /* R5 Used */

/*------------------------------------------------------*/
/* MSRAM Size of various Memory Locations for A53 core */
/*------------------------------------------------------*/
#define MSRAM_TOTAL_SIZE                   0x200000     /* 2MB */
#define MSRAM_FOR_R5F_SIZE                 0x80000     /* 512KB */
#define MSRAM_START                        0x70080000

/*------------------------------------------------------*/
/* DDR Size of various Memory Locations for each core(A53 and R0,R1,R2,R3) */
/*------------------------------------------------------*/
#define IPC_LINUX_SIZE                     0x100000 /* 1MB */
#define BOOT_RESOURCE_TABLE_SIZE           0x1000   /* 4KB */
#define CORE_SINGLE_SIZE                   0xEFF000 /* 15MB-4KB */

/* CORE_TOTAL_SIZE = IPC_LINUX_SIZE + BOOT_RESOURCE_TABLE_SIZE + CORE_SINGLE_SIZE */
#define CORE_TOTAL_SIZE                    0x1000000 /* 16MB */
#define FW_FILE_BUF_SPACE_SIZE             0x1000000 /* 16MB */
#define CORE_4RMT_TOTAL_SIZE               0x40000   /* 256KB */
#define CORE_4RMT_DATA_SIZE                0xc00     /* 3KB */
#define TFR_SPACE_SIZE                     0x5000000 /* 80MB */
#define SOFTWARE_VER_SIZE                  0x400     /* 1KB */
#define DRV_SYNC_SHM_MEM_SIZE              0x400     /* 1KB */
#define ETH_SHM_INFO_SIZE                  0x800     /* 2KB */
#define FT3_CFG_SHM_MEM_SIZE               0x400     /* 1KB */
#define USER_SHM_MEM_SIZE                  0x2C00    /* 11KB */
#define LOG_SHM_MEM_SIZE                   0x4000    /* 16KB */
#define R5_IPC_SHM_MEM_SIZE                0x8000    /* 32KB */
#define FAST_DATA_SIZE                     0x800     /* 2KB */
#define OPENMPC_DBUG_VAR_SIZE              0x1000000 /* 16MB */
#define PSCODE_RES_MEM_SIZE                0x400     /* 1KB */
#define PSCODE_WATCH_MEM_SIZE              0x1000    /* 4KB */
#define PSCODE_WATCH_DATA_SIZE             0x800     /* 2KB */
#define PSCODE_VARS_MEM_SIZE               0x400     /* 1KB */
#define PSCODE_FORCE_MEM_SIZE              0x1400    /* 5KB */
#define PSCODE_WAVE_LIST_MEM_SIZE          0x400     /* 1KB */
#define PSCODE_WAVE_DATA_MEM_SIZE          0x1C00    /* 7KB */
#define ANALOG_DATA_SIZE                   0x400     /* 1KB */
#define INIT_PARAM_SIZE                    0x400     /* 1KB */
#define REPORT_INFO_SIZE                   0x400     /* 1KB */
#define IRIGB_SHM_SIZE                     0x400     /* 1KB */
#define FPGA_MONITOR_SHM_SIZE              0x1000    /* 4KB */
#define E2_SETTING_SIZE                    0x8000    /* 32KB */
#define SETTING_BAK_INFO_SIZE              0x400     /* 1KB */
#define SETTING_ERR_DATA_SIZE              0xC00     /* 3KB */
#define WDG_SHM_SIZE                       0x400     /* 1KB */
#define IPC_DATA_DRV_SIZE                  0x8000    /* 32KB */
#define R1_CFG_PRASE_SHM_SIZE              0x400     /* 1KB */
#define GETH_REG_SHM_MEM_SIZE              0x1000    /* 4KB；覆盖Geth注册表、端口配置及采样参数共享结构 */
#define PCIE_IB_ALIGN_SIZE                 (0xEF0000 - PSCODE_RES_MEM_SIZE - PSCODE_WATCH_MEM_SIZE - PSCODE_WATCH_DATA_SIZE - PSCODE_VARS_MEM_SIZE\
                                                     - PSCODE_FORCE_MEM_SIZE - PSCODE_WAVE_LIST_MEM_SIZE - PSCODE_WAVE_DATA_MEM_SIZE\
                                                     - ANALOG_DATA_SIZE - INIT_PARAM_SIZE - REPORT_INFO_SIZE - IRIGB_SHM_SIZE - FPGA_MONITOR_SHM_SIZE\
                                                     - E2_SETTING_SIZE - SETTING_BAK_INFO_SIZE - SETTING_ERR_DATA_SIZE - FAST_DATA_SIZE * 4 - WDG_SHM_SIZE \
                                                     - IPC_DATA_DRV_SIZE * 4 - R1_CFG_PRASE_SHM_SIZE - GETH_REG_SHM_MEM_SIZE)
#define IB_MEM_SIZE                        0x2000000 /* 32MB */
#define ETH_RX_SHM_SIZE                    0x10000   /* 64KB */
#define R5_ETH_TX_BUF_SIZE                 0x1000    /* 4KB */
#define A53_ETH_TX_BUF_SIZE                0x10000   /* 64KB */
#define CAN_RX_SHM_SIZE                    0x3000    /* 12KB */
#define CAN_REG_SHM_SIZE                   0x400     /* 1KB */

#define A53_SHARE_MEM_SIZE                 0x800000  /* 8MB */

/*---------------------------------*/
/* DDR Start address for each core */
/*---------------------------------*/
/* R核与A核的Boot-IPC通信缓存，不可用于应用通信使用 */
#define R0_IPC_LINUX_START                 (IPC_LINUX_ALLOCATED_START)
#define R1_IPC_LINUX_START                 (R0_IPC_LINUX_START + CORE_TOTAL_SIZE)
#define R2_IPC_LINUX_START                 (R1_IPC_LINUX_START + CORE_TOTAL_SIZE)
#define R3_IPC_LINUX_START                 (R2_IPC_LINUX_START + CORE_TOTAL_SIZE)

/* R核与A核的Boot资源表空间 */
#define R0_BOOT_RESOURCE_TABLE_START       (RESOURCE_TABLE_DDR_ALLOCATED_START)
#define R1_BOOT_RESOURCE_TABLE_START       (R0_BOOT_RESOURCE_TABLE_START + CORE_TOTAL_SIZE)
#define R2_BOOT_RESOURCE_TABLE_START       (R1_BOOT_RESOURCE_TABLE_START + CORE_TOTAL_SIZE)
#define R3_BOOT_RESOURCE_TABLE_START       (R2_BOOT_RESOURCE_TABLE_START + CORE_TOTAL_SIZE)

/* 4个R5核的代码和数据空间 */
#define R0_ALLOCATED_START                 (DDR1_0_ALLOCATED_START)
#define R1_ALLOCATED_START                 (R0_ALLOCATED_START + CORE_TOTAL_SIZE)
#define R2_ALLOCATED_START                 (R1_ALLOCATED_START + CORE_TOTAL_SIZE)
#define R3_ALLOCATED_START                 (R2_ALLOCATED_START + CORE_TOTAL_SIZE)

/* R核与A核共享的四遥数据空间 */
#define R0_REMOTE_ALLOCATED_START          (R3_IPC_LINUX_START + CORE_TOTAL_SIZE)
#define R1_REMOTE_ALLOCATED_START          (R0_REMOTE_ALLOCATED_START + CORE_4RMT_TOTAL_SIZE)
#define R2_REMOTE_ALLOCATED_START          (R1_REMOTE_ALLOCATED_START + CORE_4RMT_TOTAL_SIZE)
#define R3_REMOTE_ALLOCATED_START          (R2_REMOTE_ALLOCATED_START + CORE_4RMT_TOTAL_SIZE)

#define SCADA_CFG_START                    __CORE_IPC_4RMT_SPACE
#define YX_DATA_START                      (SCADA_CFG_START + CORE_4RMT_DATA_SIZE)
#define YK_DATA_START                      (YX_DATA_START + CORE_4RMT_DATA_SIZE)
#define YC_DATA_START                      (YK_DATA_START + CORE_4RMT_DATA_SIZE)
#define YT_DATA_START                      (YC_DATA_START + CORE_4RMT_DATA_SIZE)

/* R核与A核共享的录波数据空间 */
#define R2_TFR_ALLOCATED_START             (R3_REMOTE_ALLOCATED_START + CORE_4RMT_TOTAL_SIZE)
#define R3_TFR_ALLOCATED_START             (R2_TFR_ALLOCATED_START + TFR_SPACE_SIZE)

/* R核的上位机固件烧写空间 */
#define FW_FILE_BUF_SPACE_START          (R3_TFR_ALLOCATED_START + TFR_SPACE_SIZE)

/* CPEMC_1A和FPGA软件版本号和DI,DO板软件版本号空间 */
#define SOFTVER_SHM_MEM_START                (FW_FILE_BUF_SPACE_START + FW_FILE_BUF_SPACE_SIZE)

/* R核间用于Flash初始化同步的共享标志位数据空间 */
#define DRV_SYNC_SHM_MEM_START              (SOFTVER_SHM_MEM_START + SOFTWARE_VER_SIZE)

/* R核间用于以太网核间通信的公用标志数据空间 */
#define ETH_SHM_INFO_START              (DRV_SYNC_SHM_MEM_START + DRV_SYNC_SHM_MEM_SIZE)

/* R1核->R2~R3用于写FT3配置端口信息的共享数据空间 */
#define FT3_CFG_SHM_START              (ETH_SHM_INFO_START + ETH_SHM_INFO_SIZE)

/* R核间的共享打印和IPC-Vring空间 */
#define R5_USER_SHM_MEM_START              (FT3_CFG_SHM_START + FT3_CFG_SHM_MEM_SIZE)
#define R5_LOG_SHM_MEM_START               (R5_USER_SHM_MEM_START + USER_SHM_MEM_SIZE)
#define R5_IPC_SHM_MEM_START               (R5_LOG_SHM_MEM_START + LOG_SHM_MEM_SIZE)

#if 1
#define R0_OPENMPC_DBUG_VAR_START          (R5_IPC_SHM_MEM_START + R5_IPC_SHM_MEM_SIZE)
#define R1_OPENMPC_DBUG_VAR_START          (R0_OPENMPC_DBUG_VAR_START + OPENMPC_DBUG_VAR_SIZE)
#define R2_OPENMPC_DBUG_VAR_START          (R1_OPENMPC_DBUG_VAR_START + OPENMPC_DBUG_VAR_SIZE)
#define R3_OPENMPC_DBUG_VAR_START          (R2_OPENMPC_DBUG_VAR_START + OPENMPC_DBUG_VAR_SIZE)
#else
#define R0_OPENMPC_DBUG_VAR_START          (0xB60A0000)
#define R1_OPENMPC_DBUG_VAR_START          (R0_OPENMPC_DBUG_VAR_START + OPENMPC_DBUG_VAR_SIZE)
#define R2_OPENMPC_DBUG_VAR_START          (R1_OPENMPC_DBUG_VAR_START + OPENMPC_DBUG_VAR_SIZE)
#define R3_OPENMPC_DBUG_VAR_START          (R2_OPENMPC_DBUG_VAR_START + OPENMPC_DBUG_VAR_SIZE)
#endif

#define PSCODE_RES_MEM_START               (0xb2110000 + OPENMPC_DBUG_VAR_SIZE)
#define PSCODE_WATCH_MEM_START             (PSCODE_RES_MEM_START       + PSCODE_RES_MEM_SIZE)
#define PSCODE_WATCH_DATA_START            (PSCODE_WATCH_MEM_START     + PSCODE_WATCH_MEM_SIZE)
#define PSCODE_VARS_MEM_START              (PSCODE_WATCH_DATA_START    + PSCODE_WATCH_DATA_SIZE)
#define PSCODE_FORCE_MEM_START             (PSCODE_VARS_MEM_START      + PSCODE_VARS_MEM_SIZE)
#define PSCODE_WAVE_LIST_MEM_START         (PSCODE_FORCE_MEM_START     + PSCODE_FORCE_MEM_SIZE)
#define PSCODE_WAVE_DATA_MEM_START         (PSCODE_WAVE_LIST_MEM_START + PSCODE_WAVE_LIST_MEM_SIZE)

#define ANALOG_DATA_SHM_START              (PSCODE_WAVE_DATA_MEM_START + PSCODE_WAVE_DATA_MEM_SIZE)
#define INIT_PARAM_SHM_START               (ANALOG_DATA_SHM_START  + ANALOG_DATA_SIZE)
#define REPORT_INFO_SHM_START              (INIT_PARAM_SHM_START   + INIT_PARAM_SIZE)
#define IRIGB_SHM_START                    (REPORT_INFO_SHM_START  + REPORT_INFO_SIZE)
#define FPGA_MONITOR_SHM_START             (IRIGB_SHM_START        + IRIGB_SHM_SIZE)
#define E2_SETTING_START                   (FPGA_MONITOR_SHM_START + FPGA_MONITOR_SHM_SIZE)
#define SETTING_BAK_INFO_START             (E2_SETTING_START       + E2_SETTING_SIZE)
#define SETTING_ERR_DATA_START             (SETTING_BAK_INFO_START + SETTING_BAK_INFO_SIZE)

/* 将IPC通信算法块地址由MSRAM移至DDR */
#define R0_FAST_DATA_START                 (SETTING_ERR_DATA_START  + SETTING_ERR_DATA_SIZE)
#define R1_FAST_DATA_START                 (R0_FAST_DATA_START      + FAST_DATA_SIZE)
#define R2_FAST_DATA_START                 (R1_FAST_DATA_START      + FAST_DATA_SIZE)
#define R3_FAST_DATA_START                 (R2_FAST_DATA_START      + FAST_DATA_SIZE)

/* WDG共享数据空间 */
#define WDG_SHM_START                     (R3_FAST_DATA_START + FAST_DATA_SIZE)

/* 4个R5核的共享数据空间（底层，不是算法块的IPC） */
#define R0_IPC_DATA_DRV_START              (WDG_SHM_START + WDG_SHM_SIZE)
#define R1_IPC_DATA_DRV_START              (R0_IPC_DATA_DRV_START + IPC_DATA_DRV_SIZE)
#define R2_IPC_DATA_DRV_START              (R1_IPC_DATA_DRV_START + IPC_DATA_DRV_SIZE)
#define R3_IPC_DATA_DRV_START              (R2_IPC_DATA_DRV_START + IPC_DATA_DRV_SIZE)

/* 各个接口配置共享空间 */
#define R1_CFG_PRASE_START                 (R3_IPC_DATA_DRV_START + IPC_DATA_DRV_SIZE)

#define GETH_REG_SHM_START                 (R1_CFG_PRASE_START + R1_CFG_PRASE_SHM_SIZE)

/* PCIE Inbound Region */
#define PCIE_IB_ALIGN_MEM_START            (GETH_REG_SHM_START + GETH_REG_SHM_MEM_SIZE)
#define IB_MEM_BASE                        (PCIE_IB_ALIGN_MEM_START + PCIE_IB_ALIGN_SIZE)

/* 以太网报文接收缓存空间 */
#define ETH_RX_SHM_START                   (IB_MEM_BASE + IB_MEM_SIZE)

/* 以太网报文发送缓存空间 */
#define R1_TX_R0_ETH_MEM_START             (ETH_RX_SHM_START           + ETH_RX_SHM_SIZE)
#define R2_TX_R0_ETH_MEM_START             (R1_TX_R0_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE  * 2)
#define R3_TX_R0_ETH_MEM_START             (R2_TX_R0_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE  * 2)
#define A53_TX_R0_ETH_MEM_START            (R3_TX_R0_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE  * 2)
#define A53_TX_R0_ETH_I_MEM_START          (A53_TX_R0_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE)
#define R0_MULTICAST_ETH_MEM_START         (A53_TX_R0_ETH_I_MEM_START  + A53_ETH_TX_BUF_SIZE / 2)

#define R0_TX_R1_ETH_MEM_START             (R0_MULTICAST_ETH_MEM_START + R5_ETH_TX_BUF_SIZE)
#define R2_TX_R1_ETH_MEM_START             (R0_TX_R1_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define R3_TX_R1_ETH_MEM_START             (R2_TX_R1_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define A53_TX_R1_ETH_MEM_START            (R3_TX_R1_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define R1_MULTICAST_ETH_MEM_START         (A53_TX_R1_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)

#define R0_TX_R2_ETH_MEM_START             (R1_MULTICAST_ETH_MEM_START + R5_ETH_TX_BUF_SIZE)
#define R1_TX_R2_ETH_MEM_START             (R0_TX_R2_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define R3_TX_R2_ETH_MEM_START             (R1_TX_R2_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define A53_TX_R2_ETH_MEM_START            (R3_TX_R2_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define R2_MULTICAST_ETH_MEM_START         (A53_TX_R2_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)

#define R0_TX_R3_ETH_MEM_START             (R2_MULTICAST_ETH_MEM_START + R5_ETH_TX_BUF_SIZE)
#define R1_TX_R3_ETH_MEM_START             (R0_TX_R3_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define R2_TX_R3_ETH_MEM_START             (R1_TX_R3_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define A53_TX_R3_ETH_MEM_START            (R2_TX_R3_ETH_MEM_START     + R5_ETH_TX_BUF_SIZE)
#define R3_MULTICAST_ETH_MEM_START         (A53_TX_R3_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)

#define R0_TX_A53_ETH_MEM_START            (R3_MULTICAST_ETH_MEM_START + R5_ETH_TX_BUF_SIZE)
#define R1_TX_A53_ETH_MEM_START            (R0_TX_A53_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)
#define R2_TX_A53_ETH_MEM_START            (R1_TX_A53_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)
#define R3_TX_A53_ETH_MEM_START            (R2_TX_A53_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)
#define A53_MULTICAST_ETH_MEM_START        (R3_TX_A53_ETH_MEM_START    + A53_ETH_TX_BUF_SIZE / 2)

/* CAN网报文共享接收内存区域 */
#define CAN_RX_SHM_START                   (A53_MULTICAST_ETH_MEM_START + A53_ETH_TX_BUF_SIZE / 2)
/* CAN寄存器共享接收内存区域 */
#define CAN_REG_SHM_START                  (CAN_RX_SHM_START + CAN_RX_SHM_SIZE)
/* CAN网报文共享发送内存区域 */
#define R0_TX_R1_CAN_START                 (CAN_REG_SHM_START + CAN_REG_SHM_SIZE)
#define R2_TX_R1_CAN_START                 (R0_TX_R1_CAN_START + CAN_REG_SHM_SIZE)
#define R3_TX_R1_CAN_START                 (R2_TX_R1_CAN_START + CAN_REG_SHM_SIZE)

/* 此地址用于A核与R核的核间通信，固定地址 */
#define A53_SHARE_MEM_START                (0xBF800000)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _LINKER_DEFINES_H */