/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       wdg_monitor.c
 *@author     jinyangh
 *@date       2025.06.06
 *@brief      看门狗监视管理与故障告警功能实现
 *            本文件同时包含Core0和Core1的实现，通过CORE_R5F0/CORE_R5F1宏隔离
 *            Core0功能：看门狗监视、R1核心跳判定、故障告警管理、故障确认检查
 *            Core1功能：看门狗无效魔数设置、心跳更新
 *            功能概述：
 *            1. Core0：通过共享内存监视R1核心跳，综合判定是否喂狗
 *            2. Core0：管理设备故障位（支持32个故障位），通过核间以太网发送告警帧
 *            3. Core0：故障确认检查机制，初始化故障位（bit0~7）无需确认
 *            4. Core0：共享内存访问使用cache一致性操作（读前inv，写后wb）
 *            5. Core1：提供简洁接口，应用层无需关心共享内存和cache操作细节
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   example
 ******************************************************************************/

/*============================================================================*/
/*                     Core0 实现（由CORE_R5F0宏控制）                          */
/*============================================================================*/
#ifdef CORE_R5F0

#include <string.h>
#include "wdg_monitor.h"
#include "ipc_common.h"
#include "enet_queue_common.h"
#include "platform.h"
#include "net_tftp.h"

/*
 * 外部函数声明
 * watchdog_input - 喂狗操作函数（来自BSP层ti_drivers_open_close.c）
 */
extern void watchdog_input(void);
static void wdg_pinmux_init(void);

/* 看门狗监视模块全局状态实例 */
static WDG_MONITOR_MODULE_STRUCT s_wdg_module;

/*
 * 100ms周期计数器
 * 用于：计算上电后的经过周期数（2分钟超时判定）、心跳超时判定、故障确认时间窗口判定
 */
static uint32_t s_task_100ms_counter = 0;
/*============================================================================*/
/*                    看门狗监视模块初始化                                      */
/*============================================================================*/
void wdg_monitor_module_init(void)
{
    /* 清零模块全局状态 */
    memset(&s_wdg_module, 0, sizeof(s_wdg_module));
    s_task_100ms_counter = 0;
}

static void wdg_pinmux_init(void)
{
    static Pinmux_PerCfg_t Wdt_PinMuxGpioCfg[2][2] = {

    /* Watchdog Input */
    /* GPIO1_45 -> SPI0_D0 (A13) */
    {
        {PIN_SPI0_D0, ( PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )},
        {PINMUX_END, PINMUX_END},
    },

    {{PINMUX_END, PINMUX_END}},
};
    // Init Watchdog Input Pin
    Pinmux_config(Wdt_PinMuxGpioCfg[0], PINMUX_DOMAIN_ID_MAIN);
    // Watchdog Input
    uint32_t baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(MCU_WDGINPUT_BASE_ADDR);
    GPIO_setDirMode(baseAddr, MCU_WDGINPUT_PIN, MCU_WDGINPUT_DIR);
}

/*============================================================================*/
/*                    100ms周期任务：R1核心跳监视与喂狗判定                     */
/*============================================================================*/
/*
 * 执行逻辑：
 * 1. 上电后前2分钟内：
 *    - 读取共享内存中的R1核看门狗配置无效魔数，判定R1核是否禁用看门狗
 *    - 在得到R1核明确意图前，持续喂狗（watchdog_input）
 *    - 不执行R1核心跳监视代码（因判定R1核是否启用看门狗是心跳监视的前提条件）
 *    - 检查下载重启标志，若发送下载重启则停止喂狗
 * 2. 2分钟后（R1核禁用了看门狗）：
 *    - 持续喂狗，同时检查下载重启标志是否触发
 * 3. 2分钟后（R1核启用看门狗）：
 *    - 监视R1核心跳，超时则停止喂狗
 *    - 检查下载重启标志，必要时停止喂狗
 * 4. 下载重启标志与R1核状态独立判断，3个阶段均需检查，或关系
 * 5. 访问共享内存前调用cache_inv_com确保读到最新数据
 */
void wdg_monitor_100ms_task(void)
{
    WDG_MONITOR_LOCAL_STRUCT *p_local = &s_wdg_module.wdg_local;
    uint32_t heart;
    static uint8_t wdg_pinmux_init_flag = 0;
    
    if (wdg_pinmux_init_flag == 0)
    {
        wdg_pinmux_init();
        wdg_pinmux_init_flag = 1;
    }

    s_task_100ms_counter++;

    /*
     * 阶段1：上电后前2分钟（初始化检查阶段）
     * 在这个阶段读取R1核的看门狗无效标志，但在这2分钟内不明确R1核的意图，
     * 所以在没得到R1核的意图前需要持续喂狗，并且不能执行读取R1核心跳的监视功能代码。
     */
    if (s_task_100ms_counter <= WDOG_INIT_CHECK_TIMEOUT_100MS)
    {
        /* 首次进入时读取共享内存中R1核的看门狗配置无效魔数 */
        if (p_local->init_check_timeout_flag == 0)
        {
            p_local->init_check_timeout_flag = 1;

            /* 读取共享内存前先无效化cache，确保获取R1核写入的最新值 */
            cache_inv_com((void *)&g_wdg_monitor_shm, sizeof(g_wdg_monitor_shm), CacheP_TYPE_ALL);

            /* 判定R1核是否禁用看门狗监视 */
            if (g_wdg_monitor_shm.core1_wdg_cfg_disable_magic == WDOG_INIT_DISABLE_MAGIC)
            {
                p_local->core1_wdg_disable = 1;
            }
        }

        /*
         * 前2分钟内不明确R1核的意图，持续喂狗。
         * 注意：即使core1_wdg_disable=1（R1禁用看门狗），在前2分钟也持续喂狗，
         * 因为判定R1核是否启用看门狗监视是心跳监视的前提条件，需要先完成初始化阶段。
         * 下载重启标志与R1核状态无关，需要独立判断，若发送下载重启则停止喂狗。
         */
        if (tftp_get_stop_feed_watchdog_flag() == 1)
        {
            p_local->watchdog_stop_feed = 1;
            return;
        }
        watchdog_input();
        return;
    }

    /*
     * 阶段2：2分钟后（正常运行阶段）
     * 如果R1核禁用了看门狗监视，则持续喂狗
     * 下载重启标志需要与R1核禁用标志独立判断，若发送下载重启则停止喂狗
     */
    if (p_local->core1_wdg_disable)
    {
        if (tftp_get_stop_feed_watchdog_flag() == 1)
        {
            p_local->watchdog_stop_feed = 1;
            return;
        }
        watchdog_input();
        return;
    }

    /*
     * 阶段3：R1核心跳监视
     * 读取R1核心跳计数前，先无效化cache确保读取最新值
     */
    cache_inv_com((void *)&g_wdg_monitor_shm, sizeof(g_wdg_monitor_shm), CacheP_TYPE_ALL);
    heart = g_wdg_monitor_shm.core1_heartbeat_cnt;

    /* 判断心跳是否有更新 */
    if (heart != p_local->core1_heartbeat_old)
    {
        p_local->core1_heartbeat_old = heart;
        p_local->heartbeat_last_update_time = s_task_100ms_counter;
    }

    /* 心跳超时判定：超过3秒未收到R1核心跳更新，认为R1核异常 */
    if ((s_task_100ms_counter - p_local->heartbeat_last_update_time)
        > WDOG_HEARTBEAT_TIMEOUT_100MS)
    {
        p_local->watchdog_stop_feed = 1;
        return;
    }

    /* 下载重启标志检查：如果正在下载或重启，停止喂狗 */
    if (tftp_get_stop_feed_watchdog_flag() == 1)
    {
        p_local->watchdog_stop_feed = 1;
        return;
    }

    /* 所有条件正常，继续喂狗 */
    p_local->watchdog_stop_feed = 0;
    watchdog_input();
}

#endif /* CORE_R5F0 */

/*============================================================================*/
/*                     Core1 实现（由CORE_R5F1宏控制）                          */
/*============================================================================*/
#ifdef CORE_R5F1

#include "wdg_monitor.h"
#include "ipc_common.h"
#include "platform.h"

/*============================================================================*/
/*                    R1核看门狗监视初始化                                      */
/*============================================================================*/
/*
 * 功能：向共享内存写入看门狗配置无效魔数
 *       表示R1核希望禁用R0核的看门狗监视功能
 * 调用时机：应用层上电初始化阶段调用一次
 * 写入后自动执行cache回写操作，确保R0核能读到最新数据
 * 注意：如果不调用此接口，R0核默认R1核启用看门狗监视
 */
void wdg_monitor_core1_disable_init(void)
{
    /* 向共享内存写入看门狗配置无效魔数 */
    g_wdg_monitor_shm.core1_wdg_cfg_disable_magic = WDOG_INIT_DISABLE_MAGIC;

    /*
     * 写共享内存后必须执行cache回写操作，确保数据刷新到共享内存物理地址。
     * R0核在读取前会先无效化cache，两者配合保证cache一致性。
     */
    cache_wb_com((void *)&g_wdg_monitor_shm, sizeof(g_wdg_monitor_shm), CacheP_TYPE_ALLD);
}

/*============================================================================*/
/*                    R1核心跳更新接口                                          */
/*============================================================================*/
/*
 * 功能：递增共享内存中的心跳计数器，并自动执行cache回写操作
 * 调用时机：在watchdog_manage_100ms函数内每100ms调用一次
 * 应用层只需在100ms任务中调用此接口，无需关心共享内存和cache操作细节
 */
void wdg_monitor_core1_heartbeat_update(void)
{
    /* 递增心跳计数器，通知R0核本核正常运行 */
    g_wdg_monitor_shm.core1_heartbeat_cnt++;

    /*
     * 写共享内存后执行cache回写，确保数据刷新到物理内存。
     * R0核读取前会执行cache无效化操作，两者配合保证数据一致性。
     */
    cache_wb_com((void *)&g_wdg_monitor_shm, sizeof(g_wdg_monitor_shm), CacheP_TYPE_ALLD);
}

#endif /* CORE_R5F1 */