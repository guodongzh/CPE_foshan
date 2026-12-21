#include "must_all_include.h"
#ifndef	WINNT
#include "fault_injection_test.h"
#include "eeprom_op.h"
#endif

uint32_t core0_blk_debug_info[16] = {0};

TASK_TIME_STRUCT task_time;

bool             tcpip_process(NET_RAW_PKG_INFO *pInfo);

void            app_loop_task(void *arg);
void            app_1ms_task(void *arg);
void            app_10ms_task(void *arg);
void            app_100ms_task(void *arg);
void            app_1s_task(void *arg);
void            app_intr_template(void *arg);
void            app_task_time_out(void);
static uint32_t get_time_tick();

void            loop_task_prog(void);
void             task_loop_10s_prog(void);
void             task_loop_1min_prog(void);


void delay_us(uint32_t xus);
void delay_ms(uint32_t xms);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
// 修改应用层逻辑时不可修改此函数
// 应用层主循环沿用 statcom_lite_project 现有调度模型，不在这里改调度方式。
void app_main(void)
{
    // uint32	loop_i;
    //	for(loop_i=0;loop_i<20;loop_i++){			//延时10秒
    //		delay_ms_app(1000);
    //	}
	uint32_t i;

    task_time.PowerOnWaitTime_int_1ms = 0;
#ifdef WINNT
    Read_All_Report_Index();
#endif

#if !((defined KAIPU_TEST_MODE) || (defined WINNT))
    init_prog_sum(LOADCFG_INIT_PRO_SUM);  // 计算校验和
    init_all_cfg_struct_sum_prog();       // 计算各配置结构体的校验和
#endif

#ifndef WATCHDOG_FUNC
    wdg_monitor_core1_disable_init();  // Core1看门狗退出
#endif

    Operate_Power_Equ_Alarm_Relay_prog(0);  // 灭装置告警继电器
    Operate_Power_Run_Alarm_Relay_prog(0);  // 灭运行异常继电器
    task_time.prog_init_over_flag = SWITCH_ON;
    while (1)
    {
        for (i = 0; i < task_cfg.loop_task_number; i++)
        {
            if ((task_loop_rt[i].task_time * SOFT_INT_TIME_US) >= task_cfg.loop_task_def[i].task_max_timeout_us)
            {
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
	uint32_t i;

    // 主循环任务承接常规业务轮询；1ms/10ms/1s 任务负责监视收发与时基维护。
    register_loop_task(app_loop_task, 0, 1000);
    register_loop_task(app_1ms_task, 1000, 10000);
    register_loop_task(app_10ms_task, 10000, 100000);
    register_loop_task(app_100ms_task, 100000, 1000000);
    register_loop_task(app_1s_task, 1000000, 10000000);
//    register_intr_task(app_intr_template, 5, 10000);

    for (i = 0; i < (sizeof(task_cfg) / 4) - 1; i++)
    {
        task_cfg.task_sum += ((uint32_t *)&task_cfg)[i];
    }
}

void app_loop_task(void *arg)
{
    static uint32_t time_count     = 0;
    uint32_t        time_count_max = 50000000;
    uint32_t        time_start, time_end, time = 0, index;

    (void)arg;
    time_start = get_time_tick();

    loop_task_prog();
    handle_Reset_Key_loop_prog();  // 主循环处理复归按钮
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        PscGetWatchData();
        eeprom_flush_prog();
    }
    /* RPMsg已投入并完成A核握手后才进入任务，避免无效函数调用。 */
    if (g_core_runtime_state.scada_rpmsg_ready_enable == SWITCH_ON)
    {
        yt_yk_task();
    }
#endif
    time_end = get_time_tick();

    // 继续沿用工程现有的任务耗时统计方式，便于观察最大执行时长。
    for (index = 0; index < task_cfg.loop_task_number; index++)
    {
        if (task_loop_rt[index].p_task_prog == (void *)app_loop_task)
        {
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

// 循环处理任务
void loop_task_prog(void)
{
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    uint8 DIO_Src_Can_ID;

    if (app_rec_can_socket_put_together_loop(CAN1_LOOP_REC_QUEUE_FLAG, &DIO_Src_Can_ID) == TRUE)
    {  // 接收到末尾帧，则应用处理
        app_handle_loop_can1_socket(DIO_Src_Can_ID);
    }

#endif

#ifdef MMI_SLOT_FUNC_RUN
    if (app_rec_can2_socket_put_together_mmi_loop() == TRUE)
    {  // 接收到末尾帧，则应用处理
        app_handle_loop_can2_socket();
    }
#endif

    inet_rxfifo_to_app((uint32)ETH_REC_TOOLS_SOCKET_ID, Process_Tools_EthRec_main, 10, NULL);
}


void app_1ms_task(void *arg)
{
   
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_eth_comm_state_monitor_inf;
    uint8                                   report_buff[128];
    uint8                                   report_type;
	(void)arg;

#if !((defined KAIPU_TEST_MODE) || (defined WINNT))  // 开普版本不要程序校验和
    cal_prog_sum();                                  // 计算程序校验和
#endif

    inet_rxfifo_to_app((uint32)METH_UDP_IP_SOCKET_ID, tcpip_process, 10, NULL);  // IP、UDP接收处理

    tftp_1ms_swi_task();

    if(monitor_tools_eth_check_send_report.send_report_flag == SENDING_REPORT)
    {  // 正在发送报文
		if(monitor_tools_eth_check_send_report.send_continue_ram_flag !=SWITCH_ON)		//没有连续调取Ram内容
		{
			if (monitor_tools_eth_check_send_report.sendlife_time > 0)
			{
				monitor_tools_eth_check_send_report.sendlife_time--;
				if (monitor_tools_eth_check_send_report.sendlife_time == 0)
				{                                                              // 生存时间到
					monitor_tools_eth_check_send_report.send_report_flag = 0;  // 请发送标志
					monitor_tools_eth_check_send_report.send_continue_ram_flag=0;
				}
			}
		}
		if (Send_Tools_many_eth() == TRUE)
		{  // 有报文发送报文
			return;
		}
    }
    else
    {
        // 填写报告
        if (Pop_Int_soe_inf_queue(&report_buff[0]) == TRUE)
        {
            report_type = report_buff[1];  // 报文类型
            // chengenmin 2025-08-05
            if ((report_type < REPORT_OTHER_TYPE_ID) || (report_type > REPORT_SOE_TYPE_ID))
            {
                // if((report_type<REPORT_ACTIVE_TYPE_ID)||(report_type>REPORT_RESULT_TYPE_ID)){
                p_each_eth_comm_state_monitor_inf                  = &all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf;
                p_each_eth_comm_state_monitor_inf->send_err_locate = 65;
                p_each_eth_comm_state_monitor_inf->send_socket_err_number++;
                return;
            }
            send_Equ_report(report_type, &report_buff[0]);  // 向工具发送SOE报文
            if (Save_Report_to_Flash(report_type, &report_buff[0], MAX_REPORT_LENGTH) == TRUE)
            {                                                                                  // 将报文存盘
                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number++;  // 写FLASH次数+1
            }
            else
            {
                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;  // 写FLASH次数+1
            }
        }
        else
        {
            if (Pop_Loop_Report_Save_Flash_queue(&report_buff[0]) == TRUE)
            {
                report_type = report_buff[1];  // 报文类型
                // chengenmin 2025-08-05
                if ((report_type < REPORT_OTHER_TYPE_ID) || (report_type > REPORT_SOE_TYPE_ID))
                {
                    // if((report_type<REPORT_ACTIVE_TYPE_ID)||(report_type>REPORT_RESULT_TYPE_ID)){
                    p_each_eth_comm_state_monitor_inf                  = &all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf;
                    p_each_eth_comm_state_monitor_inf->send_err_locate = 65;
                    p_each_eth_comm_state_monitor_inf->send_socket_err_number++;
                    return;
                }
                send_Equ_report(report_type, &report_buff[0]);  // 向工具发送SOE报文
                if (Save_Report_to_Flash(report_type, &report_buff[0], MAX_REPORT_LENGTH) == TRUE)
                {                                                                                  // 将报文存盘
                    tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number++;  // 写FLASH次数+1
                }
                else
                {
                    tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;  // 写FLASH次数+1
                }
            }
        }
    }
}

void app_10ms_task(void *arg)
{
    (void)arg;
	// 记录距最近一次收到工具报文的 10ms 计数，供通信状态页面与超时判断使用。
    tools_monitor_run_inf.base.rec_tools_delay_time_10ms++;
    if (tools_monitor_run_inf.base.rec_tools_delay_time_10ms > 100000)
    {
        tools_monitor_run_inf.base.rec_tools_delay_time_10ms = 100000;
    }
#ifdef SMARTDEV_FUNC
    ipc_data_drv_read(r0, 0, (uint8_t *)&core0_blk_debug_info, sizeof(core0_blk_debug_info));
#endif
}

// 100ms任务
void app_100ms_task(void *arg)
{
    (void)arg;
    watchdog_manage_100ms();  // watchdog管理

#ifdef GOOSESUB_FUNC_RUN
    GooseSub_testunsame.yaoxin_lost_time_100ms++;
    if (GooseSub_testunsame.yaoxin_lost_time_100ms > 10000)
    {
        GooseSub_testunsame.yaoxin_lost_time_100ms = 10000;
    }
    CheckGooseSub_Net_Storm_100ms_Loop();  // 网络风暴处理
#endif

#ifdef MMI_SLOT_FUNC_RUN
    mmi_led_task_100ms();  // Add by jin-chx at 25.19.18 for test LED
#endif

    if ((task_time.start_time < ALARM_DELAY_LONG_60) || (all_resetcmd_flag.send_reset_delay_flag == SWITCH_ON))
    {                               // 前60秒不判告警
        refresh_alarm_report();     // 没有延时告警
        judge_alm_Equ_run_state();  // 判断总的告警状态
        return;
    }
    Judge_All_Alm_main_100ms();  // 判断告警主程序
}

// 1秒任务
void app_1s_task(void *arg)
{
	int8	 retval;
    (void)arg;
	(void)retval;
    task_time.start_time++;
    if (task_time.start_time >= 10000)
    {
        task_time.start_time = 10000;
    }


 

#ifdef KAIPU_TEST_MODE
    falsify_ram_task_1s();  // 内存篡改1秒任务
	if(task_time.start_time==5)
	{
		if (tools_monitor_run_inf.Equ_restart_inf.Write_Equ_restart_report_flag == SWITCH_ON)
		{
			save_equ_restart_report();  // 存装置重启报告
			tools_monitor_run_inf.Equ_restart_inf.Write_Equ_restart_report_flag = 0;
		}
		input_restart_self_check_time();
	}	
#else
	if(task_time.start_time==5)
	{
		input_restart_self_check_time();
	#if ((!(defined WINNT )) &&(!(defined	KAIPU_TEST_MODE)))
        retval = self_check_start_info_save();

        if (retval != RESULT_SUCCESS)
        {
            // 只要保存自检启动信息失败，就置写装置重启报告标志
            tools_monitor_run_inf.Equ_restart_inf.Write_Equ_restart_report_flag=SWITCH_ON;		//置写装置重启报告标志
        }
	#endif
	} 	
#endif

    task_time.task_10s++;
    task_time.task_1min++;
    run_led_toggle();  // 点运行灯
#ifdef	KAIPU_TEST_MODE
	if(equ_func_define.Time_manage_run_flag==SWITCH_ON)
	{
		time_manage_1s_task();
	}
#endif

    monitor_tools_eth_check_send_report.heart_life_time++;
    if (monitor_tools_eth_check_send_report.heart_life_time >= MAX_MONITOR_HEART_LIFE_TIME_60S)
    {
        monitor_tools_eth_check_send_report.heart_life_time             = MAX_MONITOR_HEART_LIFE_TIME_60S;
        monitor_tools_eth_check_send_report.rec_tools_heart_report_flag = 0;
    }

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    check_FPGA_Can_busy_1s();
    DIO_loop_1s_task();
    if (tools_monitor_run_inf.rec_Can_all_DIO_slot != SWITCH_ON)
    {
        judge_ALL_DIO_Rec_finish_1s();
    }
#endif

#ifdef DO_SLOT_FUNC_RUN
    Do_Cpu_Logic_Relay_state_check_1s_main_prog();
#endif

#ifdef OP_SLOT_FUNC_RUN
    if (Equ_DIO_G1_cfg_inf.OP_slot_run_flag == SWITCH_ON)  // OP插件投运
    {
        Check_Hhzt_change_1s();
    }
#endif

#ifdef	GETH_SV_PUB_FUNC_RUN
    Geth_SVPub_task_1s();
#endif

#ifdef AURORA_RTDS_FUNC_RUN
    Trans_DI_To_Aurora();
#endif

    // 保留10秒任务和1min任务原始逻辑
    if (task_time.task_10s >= 10)
    {  // 10秒任务
        task_time.task_10s = 0;
        task_loop_10s_prog();
    }
    if (task_time.task_1min >= 60)
    {  // 1min任务
        task_time.task_1min = 0;
        task_loop_1min_prog();
    }
#ifdef STABILITY_TEST_FUNC_RUN
    auto_operate_DO_2h_task();
#endif
}


// Core 800MHz
// 按11个指令为1us来计时
void delay_us(uint32_t xus)
{
#ifndef	WINNT
    volatile uint32_t cycles;
    volatile uint32_t loop_i;

    cycles = SYSTEM_CORE_CLOCK / 1000000 * xus;  // Add few cycles penalty

    cycles = cycles / 15;
    for (loop_i = 0; loop_i < cycles; loop_i++)
    {

        __asm volatile("nop");
    }
#endif
}

void delay_ms(uint32_t xms)
{
    uint32_t loop_i;

    for (loop_i = 0; loop_i < 1000; loop_i++)
    {
        delay_us(1000);
    }
}

void app_intr_template(void *arg)
{
    static uint32_t time_count     = 0;
    uint32_t        time_count_max = 1000;
    uint32_t        time_start, time_end, time = 0, index;

    (void)arg;
    time_start = get_time_tick();
    time_end   = get_time_tick();

    // 该模板保留给应用层扩展中断后处理，当前仍主要用于耗时统计框架。
    for (index = 0; index < task_cfg.intr_task_number; index++)
    {
        if (task_intr_rt[index].p_task_prog == (void *)app_intr_template)
        {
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
    // 保留超时钩子，当前阶段不改变原工程处理策略。
}

static uint32_t get_time_tick()
{
#ifndef	WINNT
    // 读取自由运行定时器计数，用于任务耗时统计。
    return TimerP_getCount(gClockCtrl.timerBaseAddr);
#else
	return	TRUE;
#endif
}

// 10秒任务
void task_loop_10s_prog(void)
{
    TIME_TEST_INF_STRUCT Share_Ram_Time_test_inf;
    static uint32        read_Irigb_cfg_flag = SWITCH_ON;

    // 判断Core0的对时信息配置文件是否出错
    if (read_Irigb_cfg_flag == SWITCH_ON)
    {
        Read_ShareRam_Time_test_inf(&Share_Ram_Time_test_inf);
        read_Irigb_cfg_flag = 0;
        if ((Share_Ram_Time_test_inf.time_test_bit_state & (1 << TEST_INF_BIT_IRIGB_CFG_ERR)) != 0)
        {  // 配置文件出错
            tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_CORE0_IRIGB_CFG_ALM);
        }
    }
#ifndef WINNT
    check_cfg_file_change_10s();  // 检查配置文件是否改变
#endif
    Read_OpticalPower_main_10s();  // 读光功率

#if !((defined KAIPU_TEST_MODE) || (defined WINNT))
    self_check_all_cfg_struct_sum_main_10s();  // 检查常数和配置校验和
#endif

    tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_cost_time_us   = 0;
	tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Max_core1_hard_int_peroid_us = 0;
	tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Min_core1_hard_int_peroid_us =1000000L;

    tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_soft_int_cost_time_800M = 0;
}

// 1秒任务
void task_loop_1min_prog(void)
{
    if (task_time.start_time >= 180)
    {
        if (DevAlmState[FILE_EQU_RESTART_OK] != 0)
        {  // 判断重启标志是否还竖起
            DevAlmState[FILE_EQU_RESTART_OK]    = 0;
            DevAlmStateChg[FILE_EQU_RESTART_OK] = SWITCH_ON;
        }
    }
#ifdef RELAY_MMS_FUNC_RUN
    check_Relay_MMS_DO_state_DBlib_unsame_1min();  // 检查控保主机与Goose插件的DO状态是否一致
#endif
}

#ifdef STABILITY_TEST_FUNC_RUN
// Core0硬中断负载统计：从共享内存读取Core0硬中断执行时间，根据R0核配置的周期计算各区间阈值并累加
void check_core0_hard_int_load(void)
{
    TIME_TEST_INF_STRUCT share_ram_time_test_inf;

    Read_ShareRam_Time_test_inf(&share_ram_time_test_inf);
    tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_cost_time_us =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_HARD_INT_COST_TIME_US];

    uint32_t peak_us        = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_cost_time_us;

    // 稳态负载统计
    if (peak_us >= 10 && peak_us < 15)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level1_cnt++;
    }
    if (peak_us >= 15 && peak_us < 20)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level2_cnt++;
    }
    if (peak_us >= 20 && peak_us < 25)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level3_cnt++;
    }
    if (peak_us >= 25 && peak_us < 150)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level4_cnt++;
    }
    if (peak_us >= 150)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level5_cnt++;
    }
}

// Core1硬中断负载统计：根据R1核配置的硬中断周期计算各区间阈值并累加
void check_core1_hard_int_load(void)
{
    uint32_t peak_us        = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_cost_time_us;

    // -O2优化稳态负载统计
    if (peak_us >= 30 && peak_us < 35)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level1_cnt++;
    }
    if (peak_us >= 35 && peak_us < 40)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level2_cnt++;
    }
    if (peak_us >= 40 && peak_us < 45)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level3_cnt++;
    }
    if (peak_us >= 45 && peak_us < 50)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level4_cnt++;
    }
    if (peak_us >= 50 && peak_us < 150)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level5_cnt++;
    }
    if (peak_us >= 150 && peak_us < 200)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level6_cnt++;
    }
    if (peak_us >= 200)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level7_cnt++;
    }

}

// 2小时自动操作DO板：2小时动作一次DO板所有点位动作闭环，再收回所有DO点位
void auto_operate_DO_2h_task(void)
{
    static uint32_t set_DO_Active_2h = 0;
    set_DO_Active_2h++;
    if (set_DO_Active_2h >= (2 * 3600))  // 2小时动作一次DO开出: 2 * 3600
    {
        set_DO_Active_2h = 0;
        // 2小时触发一次DO板所有点位动作闭环，再收回所有DO点位
        uint8_t Dest_DO_ID = 0;
        for (uint32_t i = 0; i < MAX_DOCPU_NUM; ++i)
        {
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[i].cfg_flag == SWITCH_ON)
            {
                Dest_DO_ID = i;  // 找第一个DO板
                break;
            }
        }

        CSDdoQProcess_statcom(Dest_DO_ID, 0x3FFF);
        delay_ms(100);
        CSDdoQProcess_statcom(Dest_DO_ID, 0);
    }
}

#endif