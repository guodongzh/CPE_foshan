/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       app_main.c
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide application layer templates.
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "must_all_include.h"
#include "ipc_scada_rpmsg.h"
#include "platform_comm_geth.h"
#include "software_ver.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/* 运行期开关在上电初始化时缓存，周期任务不重复读取共享内存。 */
core_runtime_state_t g_core_runtime_state = {SWITCH_OFF, SWITCH_OFF, SWITCH_OFF};

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static uint32_t get_time_tick();
static void init_core_runtime_state(void)
{
    core_runtime_switch_cfg_t runtime_cfg = {0};
    g_core_runtime_state.scada_rpmsg_ready_enable = Scada_RPMessage_InitByShareCfg();
    if (platform_comm_geth_share_runtime_switch(1U, &runtime_cfg) != 0U)
    {
        g_core_runtime_state.pscode_func_run_enable = runtime_cfg.pscode_func_run;
    }
}

void app_bsp_param_init(void);
void app_init_main_prog(void);
void app_register_init(void);
void app_loop_task(void *arg);
void app_1ms_task(void *arg);
void app_1s_task(void *arg);
void app_intr_template(void *arg);
void app_task_time_out(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
// 修改应用层逻辑时不可修改此函数
void app_init(void)
{
    app_bsp_param_init();
    app_init_main_prog();
    app_register_init();
}

// 修改应用层逻辑时不可修改此函数
void app_main(void)
{
    while (1)
    {
        for (uint8_t i = 0; i < task_cfg.loop_task_number; i++)
        {
            if ((task_loop_rt[i].task_time * SOFT_INT_TIME_US) >= task_cfg.loop_task_def[i].task_max_timeout_us)
            {
                // 判断任务是否超时未执行：比如任务1执行了500ms，导致定时周期为200ms的任务2未能按时执行，则执行任务超时处理函数
                app_task_time_out();
            }

            if ((task_loop_rt[i].task_time * SOFT_INT_TIME_US) >= task_cfg.loop_task_def[i].task_period_time_us)
            {
                task_cfg.loop_task_def[i].p_task_prog(NULL);
                task_loop_rt[i].task_time = 0;
            }
        }
    }
}

void app_bsp_param_init(void)
{
    // 配置平台暴露出去的可配置参数，例如：中断时间、采样率等。
    spi_get_init_param_cfg_state();
}

void app_init_main_prog(void)
{
    // 应用层逻辑初始化
    file_system_init();
    initSocketManager();
    protocol_stack_init();
    init_core_softver(); // init software version
    DebugP_log("[R%d] SourceCode VSC Version: 0x%x\r\n", getCoreNr(), APP_VSC_VERSION);
    DebugP_log("[R%d] VSC Commit Time: 20%d-%d-%d\r\n", getCoreNr(), APP_VSC_YEAR, APP_VSC_MONTH, APP_VSC_DAY);
    /* RPMessage初始化由ShareCfg总开关决定，不受PSCODE编译开关影响。 */
#ifdef PSCODE_FUNC_RUN
    init_core_runtime_state();
    /* PSCODE库保留编译进镜像，是否初始化由ShareCfg运行期开关决定。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        pscode_main();
    }
#endif
}

void app_register_init(void)
{
    // 应用层注册中断和定时任务
    register_loop_task(app_loop_task, 0, 1000);
    register_loop_task(app_1ms_task, 1000, 10000);
    register_loop_task(app_1s_task, 1000000, 10000000);
    // register_intr_task(app_intr_template, 5, 10000);

    /* 修改应用层逻辑时不可修改此处 */
    // 计算任务注册表的32bit校验和(结构体已经是4字节对齐了)
    for (uint8_t i = 0; i < (sizeof(task_cfg) / 4) - 1; i++)
    {
        task_cfg.task_sum += ((uint32_t *)&task_cfg)[i];
    }
}

void app_loop_task(void *arg)
{
    // 循环任务
    static uint32_t time_count     = 0;
    uint32_t        time_count_max = 50000000;
    uint32_t        time_start, time_end, time = 0, index;

    time_start = get_time_tick();

    // app do something start
#ifdef PSCODE_FUNC_RUN
    /* PSCODE库保留编译进镜像，运行期关闭时不读取算法监视量。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        PscGetWatchData();
    }

    /* RPMsg已投入并完成A核握手后才进入任务，避免无效函数调用。 */
    if (g_core_runtime_state.scada_rpmsg_ready_enable == SWITCH_ON)
    {
        yt_yk_task();
    }
#endif

    // app do something end
    time_end = get_time_tick();

    for (index = 0; index < task_cfg.loop_task_number; index++)
    {
        if (task_loop_rt[index].p_task_prog == (void *)app_loop_task)
        {
            // 找到对应的task_loop_rt下标
            break;
        }
    }

    if (index >= task_cfg.loop_task_number)
    {
        return;
    }

    if (time_end >= time_start)
    {
        time = GetUsecTime(time_end - time_start);
        time_count++;
    }

    if (time > task_loop_rt[index].max_task_cost_time_us)
    {
        task_loop_rt[index].max_task_cost_time_us = time;
    }

    if (time_count >= time_count_max)
    {
        task_loop_rt[index].max_task_cost_time_us = 0;
    }
}

void app_1ms_task(void *arg)
{
    (void)arg;

#if (UDP_IP_STACK_EN == 1)
    inet_rxfifo_to_app((uint32_t)METH_UDP_IP_SOCKET_ID, tcpip_process, 10, NULL);  // IP、UDP接收处理
    tftp_1ms_swi_task();
#endif
}

void app_1s_task(void *arg)
{
    (void)arg;
    run_led_toggle(); // 翻转运行灯
}

void app_intr_template(void *arg)
{
    // 应用层中断处理函数
    static uint32_t time_count     = 0;
    uint32_t        time_count_max = 1000;  // 10ms的中断10s清除一次记录的处理函数最大运行时间
    uint32_t        time_start, time_end, time = 0, index;

    time_start = get_time_tick();

    // app do something start

    // app do something end

    time_end = get_time_tick();

    for (index = 0; index < task_cfg.intr_task_number; index++)
    {
        if (task_intr_rt[index].p_task_prog == (void *)app_intr_template)
        {
            // 找到对应的task_intr_rt下标
            break;
        }
    }

    if (index >= task_cfg.intr_task_number)
    {
        return;
    }

    if (time_end > time_start)
    {
        time = GetUsecTime(time_end - time_start);
        time_count++;
    }

    if (time > task_intr_rt[index].max_task_cost_time_us)
    {
        task_intr_rt[index].max_task_cost_time_us = time;
    }

    if (time_count >= time_count_max)
    {
        task_intr_rt[index].max_task_cost_time_us = 0;
    }
}

void app_task_time_out(void)
{
    // 任务超时处理函数
}

static uint32_t get_time_tick()
{
    return TimerP_getCount(gClockCtrl.timerBaseAddr);
}