/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       wdg_monitor.h
 *@author     jinyangh
 *@date       2025.06.06
 *@brief      看门狗监视管理与故障告警功能底层库模块
 *            功能概述：
 *            1. R5F0：通过共享内存监视R1核心跳，综合判定是否喂狗
 *            2. R5F1：提供看门狗初始化设置和心跳维护接口
 *@par        History
 *Date        Version   Author     Description
 *2025.07.09  1.0       wenjunf    example
 ******************************************************************************/
#ifndef _WDG_MONITOR_H
#define _WDG_MONITOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/*============================================================================*/
/*                     看门狗监视相关宏定义                                     */
/*============================================================================*/

/* R1核看门狗配置无效魔数：R1核在共享内存中写入此值表示禁用看门狗监视 */
#define WDOG_INIT_DISABLE_MAGIC             0x12345678

/* 上电初始化检查超时时间：1200个100ms周期 = 120秒 = 2分钟 */
/* 在这2分钟内持续喂狗，不执行R1核心跳监视 */
#define WDOG_INIT_CHECK_TIMEOUT_100MS       1200

/* R1核心跳超时阈值：30个100ms周期 = 3秒 */
/* 超过此时间未收到R1核心跳更新，认为R1核异常，停止喂狗 */
#define WDOG_HEARTBEAT_TIMEOUT_100MS        30

/*============================================================================*/
/*                     故障确认机制宏定义                                       */
/*============================================================================*/

/* 故障连续出现次数的阈值（条件a）：连续出现N次确认故障有效 */
#define FAULT_CONFIRM_CONTINUOUS_COUNT      5

/* 故障在时间窗口内累计出现次数的阈值（条件b）：时间窗口内累计出现N次确认故障有效 */
#define FAULT_CONFIRM_ACCUMULATE_COUNT      10

/* 故障确认时间窗口大小：1000个10ms周期 = 10秒 */
#define FAULT_CONFIRM_TIME_WINDOW_10MS      1000

/*============================================================================*/
/*                     设备故障位定义（device_fault bitmap）                   */
/*                     每个bit位代表一种设备故障类型                            */
/*                     bit0~bit7 为初始化执行一次的故障（无需确认操作）          */
/*                     bit8~bit31 为周期执行的故障（需确认操作）                 */
/*============================================================================*/

/* --- 初始化执行一次的故障位（bit0~bit7）--- */
#define DEVICE_FAULT_I2C_ERR                (1u << 0)   /* I2C通信错误 */
#define DEVICE_FAULT_OSPI_ERR               (1u << 1)   /* OSPI通信错误 */
#define DEVICE_FAULT_FLASH_ERR              (1u << 2)   /* Flash操作错误 */
#define DEVICE_FAULT_EEPROM_ERR             (1u << 3)   /* EEPROM操作错误 */
#define DEVICE_FAULT_BOARD_ID_ERR           (1u << 4)   /* 板卡ID识别错误 */
#define DEVICE_FAULT_SLOT_ID_ERR            (1u << 5)   /* 插件槽位号识别错误 */
#define DEVICE_FAULT_PCIE_ERR               (1u << 6)   /* PCIe通信错误 */
#define DEVICE_FAULT_INTR_PARAM_ERR         (1u << 7)   /* 中断参数错误 */

/* --- 周期执行的故障位（bit8~bit15）--- */
#define DEVICE_FAULT_MAIN_INTR_TIMEOUT      (1u << 8)   /* 主中断超时 */
#define DEVICE_FAULT_SWI_TIMEOUT            (1u << 9)   /* 软件中断超时 */
#define DEVICE_FAULT_FPGA_INDEX_CAR_STOP    (1u << 10)  /* FPGA索引车厢停止 */
#define DEVICE_FAULT_PCIE_INDEX_CAR_SUM_ERR (1u << 11)  /* PCIe索引车加和校验错误 */
#define DEVICE_FAULT_PCIE_CAR_COUNT_OVR     (1u << 12)  /* PCIe车厢计数溢出 */
#define DEVICE_FAULT_PCIE_CAR_LEN_ERR       (1u << 13)  /* PCIe车厢长度错误 */
#define DEVICE_FAULT_FPGA_PORT_ID_ERR       (1u << 14)  /* FPGA端口号错误 */
#define DEVICE_FAULT_PCIE_SEND_CAR_OVR      (1u << 15)  /* PCIe发送车厢溢出 */

/* --- 保留故障位（bit16~bit31，供后续扩展）--- */
#define DEVICE_FAULT_RESV_16                (1u << 16)  /* 保留 */
#define DEVICE_FAULT_RESV_17                (1u << 17)  /* 保留 */
#define DEVICE_FAULT_RESV_18                (1u << 18)  /* 保留 */
#define DEVICE_FAULT_RESV_19                (1u << 19)  /* 保留 */
#define DEVICE_FAULT_RESV_20                (1u << 20)  /* 保留 */
#define DEVICE_FAULT_RESV_21                (1u << 21)  /* 保留 */
#define DEVICE_FAULT_RESV_22                (1u << 22)  /* 保留 */
#define DEVICE_FAULT_RESV_23                (1u << 23)  /* 保留 */
#define DEVICE_FAULT_RESV_24                (1u << 24)  /* 保留 */
#define DEVICE_FAULT_RESV_25                (1u << 25)  /* 保留 */
#define DEVICE_FAULT_RESV_26                (1u << 26)  /* 保留 */
#define DEVICE_FAULT_RESV_27                (1u << 27)  /* 保留 */
#define DEVICE_FAULT_RESV_28                (1u << 28)  /* 保留 */
#define DEVICE_FAULT_RESV_29                (1u << 29)  /* 保留 */
#define DEVICE_FAULT_RESV_30                (1u << 30)  /* 保留 */
#define DEVICE_FAULT_RESV_31                (1u << 31)  /* 保留 */

/* 初始化执行一次的故障掩码（bit0~bit7），这些故障无需经过确认检查 */
#define DEVICE_FAULT_INIT_MASK              0x000000FF

/* R0->R1故障监视帧中的调试信息数量，协议固定为24个32位字。 */
#define MONITOR_FRAME_DEBUG_INFO_NUM        24U
/*============================================================================*/
/*                     本地看门狗监视状态结构体                                  */
/*============================================================================*/
typedef struct
{
    uint32_t core1_heartbeat_old;           /* R1核上一次心跳计数值，用于判断心跳是否更新 */
    uint32_t heartbeat_last_update_time;    /* 最近一次收到R1核心跳更新的时间戳(100ms周期计数) */
    uint32_t init_check_timeout_flag;       /* 初始化检查超时标志(0-未超时，1-已超时/已执行初始化检查) */
    uint32_t watchdog_stop_feed;            /* 停止喂狗标志(1-停止喂狗，0-继续喂狗) */
    uint32_t core1_wdg_disable;             /* R1核看门狗禁用标志(1-R1禁用了看门狗，0-R1启用看门狗) */
} WDG_MONITOR_LOCAL_STRUCT;

/*============================================================================*/
/*                     故障确认状态结构体                                        */
/*============================================================================*/
typedef struct
{
    uint32_t continuous_count;              /* 连续出现次数累计 */
    uint32_t accumulate_count;              /* 时间窗口内累计出现次数 */
    uint32_t accumulate_start_time;         /* 累计计数的起始时间戳(100ms周期计数) */
} FAULT_CONFIRM_STRUCT;
/*============================================================================*/
/*                     看门狗监视模块全局状态结构体                               */
/*============================================================================*/
typedef struct
{
    WDG_MONITOR_LOCAL_STRUCT        wdg_local;          /* 本地看门狗监视状态 */
} WDG_MONITOR_MODULE_STRUCT;

/*============================================================================*/
/*                     Core1 接口声明（由CORE_R5F1宏控制）                       */
/*                     R1核应用层仅需调用这2个接口                               */
/*============================================================================*/
#ifdef CORE_R5F1

/*
 * R1核看门狗监视初始化接口
 * 功能：向共享内存写入看门狗配置无效魔数，表示R1核希望禁用看门狗监视
 * 调用时机：应用层上电初始化阶段调用
 * 注意：如果不调用此接口，默认R1核启用看门狗监视
 */
void wdg_monitor_core1_disable_init(void);

/*
 * R1核心跳更新接口
 * 功能：递增共享内存中的心跳计数器，并自动执行cache回写操作
 * 调用时机：在watchdog_manage_100ms函数内每100ms调用一次
 * 注意：应用层不关心共享内存操作和cache刷写细节，只需调用此接口
 */
void wdg_monitor_core1_heartbeat_update(void);

#endif /* CORE_R5F1 */

/*============================================================================*/
/*                     Core0 接口声明（由CORE_R5F0宏控制）                       */
/*============================================================================*/
#ifdef CORE_R5F0
void wdg_monitor_module_init(void);

/* 100ms周期任务：R1核心跳监视、喂狗判定 */
void wdg_monitor_100ms_task(void);
#endif /* CORE_R5F0 */

#ifdef __cplusplus
}
#endif
#endif /* _WDG_MONITOR_H */
