#include "../include/all_DIO_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
DIO_COMM_STATE_MONITOR_INF_STRUCT all_DIO_comm_state_monitor_inf;
EQU_DIO_G1_CFG_INF_STRUCT         Equ_DIO_G1_cfg_inf;

void handle_int_1ms_DI_slot_prog(void);

// 初始化DIO插件参数
void init_DIO_lib_param_prog(void)
{
    init_CAN_app_param_prog();
    input_prog_ver();
#ifdef DO_SLOT_FUNC_RUN
    init_st_DO_state_reset_prog();
#endif
	init_st_DIO_RT_data_lib_prog();
	DIO_task_time.DO_Register_task_20s = 19000;  // 上电1秒后向DO发送注册报文
	DIO_task_time.DO_send_Register_first_flag=SWITCH_ON;
#ifndef	SMARTDEV_FUNC
	init_other_equ_DIO_slot_prog();
#endif
}

void DIO_loop_1s_task(void)
{
    DIO_task_time.start_time++;
    if (DIO_task_time.start_time >= 10000)
    {
        DIO_task_time.start_time = 10000;
    }
}

// DIO插件软中断处理任务
void soft_int_DIO_main_task_prog(void)
{
    uint8_t  DIO_Src_Can_ID;
    uint32_t loop_i;

    if (can_rxfifo_to_app(CAN0_APP_ID, rec_can0_callback_prog, 10, NULL) > 0)
    {
        for (loop_i = 0; loop_i < 12; loop_i++)
        {  // Can0网有报文接收
            if (app_rec_can_socket_put_together_int(CAN0_INT_REC_QUEUE_FLAG, &DIO_Src_Can_ID) ==
                false)  // 没有接收到末尾帧，则退出
            {
                break;
            }
            if (app_handle_int_can_socket(CAN0_APP_ID, DIO_Src_Can_ID) == true)
            {
                handle_DIO_Can_MsInttask_main();  // 处理DIO的Can报文
            }
        }
    }
    if (can_rxfifo_to_app(CAN1_APP_ID, rec_can1_callback_prog, 10, NULL) > 0)
    {
        for (loop_i = 0; loop_i < 12; loop_i++)
        {  // Can1网有报文接收
            if (app_rec_can_socket_put_together_int(CAN1_INT_REC_QUEUE_FLAG, &DIO_Src_Can_ID) ==
                false)  // 没有接收到末尾帧，则退出
            {
                break;
            }
            if (app_handle_int_can_socket(CAN1_APP_ID, DIO_Src_Can_ID) == true)
            {
                handle_DIO_Can_MsInttask_main();  // 处理DIO的Can报文
            }
        }
    }
}

// DIO插件硬中断处理任务
void hard_int_DIO_main_task_prog(void)
{
    Can0_1_send_hard_int_task();
    can_txfifo_to_fpga(CAN0_APP_ID);
    can_txfifo_to_fpga(CAN1_APP_ID);
}

// 1ms中断处理程序
void int_1ms_DIO_main_task_prog(void)
{
#ifdef DI_SLOT_FUNC_RUN
    handle_int_1ms_DI_slot_prog();
#endif

#ifdef DO_SLOT_FUNC_RUN
    DIO_task_time.DO_Register_task_20s++;
    if (DIO_task_time.DO_Register_task_20s >= 20000)
    {

        Send_Do_Slot_Register(ST_MAIN_CTRL_CORE1_CAN_ID, CPU_2_DIO_CAN_GROUP_ID);  // 向DO插件发送注册报文，20秒发送一次

        if (all_DO_reset.do_reset_act.rec_Do_reset_flag == SWITCH_ON)
        {
            deal_DO_reset_report_prog_1ms();  // 向DO发送置位命令
        }
        memset(&all_DO_reset.do_reset_act, 0, sizeof(all_DO_reset.do_reset_act));

        DIO_task_time.DO_Register_task_20s = 0;
    }
#endif

    add_can_repeat_time_1ms();
}

#endif