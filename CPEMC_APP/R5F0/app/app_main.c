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
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
rtc_irgb_template rtc_irgb_task = {
    .read_optical_U_analog_data_task = 0,
    .set_rtc_time_12h = 0,
};
extern gpio_isr_errs_t gpio_isr_errs;
/* 运行期开关在上电初始化时缓存，周期任务不重复读取共享内存。 */
core_runtime_state_t g_core_runtime_state = {SWITCH_OFF, SWITCH_OFF, SWITCH_OFF};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
void            app_loop_task(void *arg);
void            app_1ms_task(void *arg);
void            app_10ms_task(void *arg);
void            app_100ms_task(void *arg);
void            app_1s_task(void *arg);
void            app_10s_task(void *arg);
void            app_intr_template(void *arg);
void            app_task_time_out(void);
static uint32_t get_time_tick();
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
// 应用层主循环沿用现有调度模型，不在这里改调度方式。
void app_main(void)
{
    while (1)
    {
        for (uint32_t i = 0; i < task_cfg.loop_task_number; i++)
        {
            if ((task_loop_rt[i].task_time * SOFT_INT_TIME_US) >= task_cfg.loop_task_def[i].task_max_timeout_us)
            {
                // 任务达到最大超时阈值仍未完成时，进入统一超时处理钩子。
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

void app_register_init(void)
{
    // 注册应用层循环任务和分频任务，维持 Core0 现有 PSCODE/平台侧节拍。
    register_loop_task(app_loop_task, 0, 1000);
    register_loop_task(app_1ms_task, 1000, 10000);
    register_loop_task(app_10ms_task, 10000, 100000);
    register_loop_task(app_100ms_task, 100000, 1000000);
    register_loop_task(app_1s_task, 1000000, 10000000);
    register_loop_task(app_10s_task, 10000000, 50000000);
    // register_intr_task(app_intr_template, 5, 10000);

    // 计算任务注册表的 32bit 校验和，保持与现有调度框架一致。
    for (uint32_t i = 0; i < (sizeof(task_cfg) / 4) - 1; i++)
    {
        task_cfg.task_sum += ((uint32_t *)&task_cfg)[i];
    }
}

void app_loop_task(void *arg)
{
    // 主循环任务负责承接 Core0 平台侧的常规轮询工作。
    static uint32_t time_count     = 0;
    uint32_t        time_count_max = 50000000;
    uint32_t        time_start, time_end, time = 0, index;

    (void)arg;
    time_start = get_time_tick();

    // app do something start
    get_softver_all();
    // app do something end

    time_end = get_time_tick();

    for (index = 0; index < task_cfg.loop_task_number; index++)
    {
        if (task_loop_rt[index].p_task_prog == (void *)app_loop_task)
        {
            // 找到对应的任务运行时统计项。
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
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.scan_acore_inet_unicast_pkt_enable == SWITCH_ON)
    {
        inet_recv_to_rxfifo();  // 仅在ShareCfg投入时R0核扫描A53内网单播共享队列
    }
#endif
    inet_rxfifo_to_app((uint32_t)METH_UDP_IP_SOCKET_ID, tcpip_process, 10, NULL);  // IP/UDP 协议栈接收处理
#ifndef WINNT
    tftp_1ms_swi_task();
    down_file_app_rec_can1_socket_put_together_loop();	// 将IO板卡CAN1升级报文拼成整帧
    down_file_app_rec_can2_socket_put_together_loop();	// 将面板CAN2升级报文拼成整帧
#endif
#ifdef PSCODE_FUNC_RUN
    /* PSCODE库保留编译进镜像，运行期关闭时完全跳过上位机通信。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        PLC_Comm(NULL); // 装置与PSCODE上位机软件通信功能
    }
#endif
}

void app_10ms_task(void *arg)
{
    (void)arg;
#ifdef PSCODE_FUNC_RUN
    /* PSCODE库保留编译进镜像，运行期关闭时完全跳过波形绘制。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        PscDrawWave(); // PSCODE波形绘制保持在10ms任务中
    }
#endif
#ifndef WINNT
    if (rtc_irgb_task.read_optical_U_analog_data_task == SWITCH_ON)
    {
        if (read_analog_data_task() == 1)
        {  // 0：本轮模拟量尚未读取完成；1：本轮模拟量已读取完成
            rtc_irgb_task.read_optical_U_analog_data_task = 0;
        }
    }

#if defined(SMARTDEV_FUNC)
    uint32_t monitor_data_r0_2_r1[16] = {
        g_train_rx[2].sum_err_cnt_header,
        g_train_rx[2].sum_err_cnt_car,
        g_train_rx[2].heart_beat_sotp_errs,
        g_train_rx[2].header->irq_time_stamp,
        g_train_rx[2].car_num_over_errs,
        g_train_rx[2].car_len_errs,
        g_train_rx[2].eth_port_errs,
        g_train_rx[2].eth_lan_lost_errs,
        g_train_rx[2].eth_lost_errs[0],
        g_train_rx[2].eth_lost_errs[1],
        g_train_rx[2].eth_lost_errs[2],
        g_train_rx[2].eth_lost_errs[3],
        gpio_isr_errs.hwi_cycle_errs,
        gpio_isr_errs.hwi_reentry_errs,
        gpio_isr_errs.hwi_timeout_errs,
        gpio_isr_errs.swi_timeout_errs,
    };
    ipc_data_drv_write(0,  (uint8_t *)&monitor_data_r0_2_r1, sizeof(monitor_data_r0_2_r1));
#endif
#endif
}

// 100ms 任务
void app_100ms_task(void *arg)
{
    (void)arg;
    wdg_monitor_100ms_task(); // 看门狗状态维护
}

void app_1s_task(void *arg)
{
    (void)arg;
    rtc_irgb_task.set_rtc_time_12h++;
    irigb_sync_task_1s(); // FIXME: 后续待整改接口
    if (sync_logic_inf.m_SyncState == eSCHS_Follow)
    {  // 在同步跟随状态下
        if (rtc_irgb_task.set_rtc_time_12h >= (12 * 3600))
        {  // 每 12 小时回写一次时钟芯片
            rtc_irgb_task.set_rtc_time_12h = 0;
            RtcSetTimeSoc(&Irigb_Decoder_lib.tmSOC_UTC);
        }
    }

	if(Irigb_shake_inf.cpu_2_FPGA_Irigb_src_jump_flag==SWITCH_ON)
	{
		Irigb_shake_inf.cpu_2_FPGA_src_jump_high_continue_s++;
		Irigb_shake_inf.cpu_2_FPGA_src_jump_low_continue_s=0;
	}
	else
	{
		Irigb_shake_inf.cpu_2_FPGA_src_jump_low_continue_s++;
		Irigb_shake_inf.cpu_2_FPGA_src_jump_high_continue_s=0;
	}

	if(Irigb_sync_monitor_inf.Irigb_jump_delay_s>0)
	{
		Irigb_sync_monitor_inf.Irigb_jump_delay_s--;
	}

    run_led_toggle(); // 翻转运行灯
}

void app_10s_task(void *arg)
{
    (void)arg;
    rtc_irgb_task.read_optical_U_analog_data_task = SWITCH_ON;  // 周期触发一次光功率采样读取
    Share_Ram_time_test_inf.time_test_inf[TEST_INF_UINT32_MAX_PPS_OUT_CNT0_INT_DIFF_125M] = 0;
}

void app_intr_template(void *arg)
{
    // 应用层中断模板，当前主要保留耗时统计框架。
    static uint32_t time_count     = 0;
    uint32_t        time_count_max = 1000;  // 周期清零一次最大执行时长统计
    uint32_t        time_start, time_end, time = 0, index;

    (void)arg;
    time_start = get_time_tick();

    // app do something start

    // app do something end

    time_end = get_time_tick();

    for (index = 0; index < task_cfg.intr_task_number; index++)
    {
        if (task_intr_rt[index].p_task_prog == (void *)app_intr_template)
        {
            // 找到对应的中断任务运行时统计项。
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
    // 任务超时处理钩子，当前保持空实现。
}

static uint32_t get_time_tick()
{
    return TimerP_getCount(gClockCtrl.timerBaseAddr);
}