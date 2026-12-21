/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       handle_int_prog.c
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide application layer interruption templates.
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "must_all_include.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
static uint32 time_clktag_buf_1[100] = {0};  // 保存最近100次delta值
static uint32 time_clktag_buf_2[100] = {0};  // 保存最近100次delta值
static uint8  time_clktag_index      = 0;    // 当前写入位置
static uint8  time_clktag_full       = 0;    // 是否已写满标志
extern uint32 ISR_TimeValues[4];

uint32 hard_int_count=0;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void hard_int_function(void* arg);
static void soft_int_function(void* arg);
static void const_1ms_int_function(void *arg);
static bool core0_downfile_rec_can_callback_prog(each_can_report_t *p_can_Info_src);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
// 修改应用层逻辑时不可修改此函数
void handle_hard_int_prog(void* arg)
{
    // 中断周期由硬中断决定
    (void)arg;
    hard_int_function(NULL);
}

// 修改应用层逻辑时不可修改此函数
void handle_soft_int_prog(void* arg)
{
    // 中断周期由软中断决定
    (void)arg;
    soft_int_function(NULL);
}

// 修改应用层逻辑时不可修改此函数
void handle_1ms_int_prog(void* arg)
{
    // 固定为1ms的中断，由swi软中断调用
    (void)arg;
    const_1ms_int_function(NULL);

    for (uint32_t i = 0; i < task_cfg.loop_task_number; i++)
    {
        task_loop_rt[i].task_time++;
    }

    for (uint32_t i = 0; i < task_cfg.intr_task_number; i++)
    {
        task_intr_rt[i].task_time++;
    }

    // 以驱动层软中断的周期为时间片，触发应用层注册的中断
    for (uint32_t i = 0; i < task_cfg.intr_task_number; i++)
    {
        if ((task_intr_rt[i].task_time * SOFT_INT_TIME_US) >= task_cfg.intr_task_def[i].task_period_time_us)
        {
            HwiP_post(intr_num[i]);
            task_intr_rt[i].task_time = 0;
        }
    }
}

// 在硬中断中需要处理的事情
static void hard_int_function(void* arg)
{
    (void)arg;
    time_clktag_buf_1[time_clktag_index] = ISR_TimeValues[0];  // 记录本次中断执行时间
    time_clktag_buf_2[time_clktag_index] = ISR_TimeValues[2];  // 记录本次中断间隔时间


    hard_int_count ++;

    time_clktag_index++;
    if (time_clktag_index >= 100)
    {
        time_clktag_index = 0;  // 循环覆盖
        time_clktag_full  = 1;  // 标记已写满
    }
}

// 在软中断中需要处理的事情
static void soft_int_function(void* arg)
{
    (void)arg;
}

static void const_1ms_int_function(void* arg)
{
    (void)arg;
    can_rxfifo_to_app(CAN1_APP_ID, core0_downfile_rec_can_callback_prog, 10, NULL);
    can_rxfifo_to_app(CAN2_APP_ID, core0_downfile_rec_can_callback_prog, 10, NULL);
#ifndef WINNT
    down_file_Can1_send_soft_int_task();
    down_file_Can2_send_soft_int_task();
    can_txfifo_to_fpga(CAN1_APP_ID);  // Core0只处理一键下载
    can_txfifo_to_fpga(CAN2_APP_ID);  // Core0只处理一键下载
#endif
}

/**
 * @brief 判断CAN报文是否需要交给一键下载模块处理。
 * @param p_can_Info_src CAN网原始报文
 * @return false表示一键下载报文，true表示普通应用报文
 */
static bool core0_downfile_rec_can_callback_prog(each_can_report_t *p_can_Info_src)
{
    DOWN_FILE_CAN_EXTENDER_ID_STRUCT *p_can_extender_ID_src;

    p_can_extender_ID_src = (DOWN_FILE_CAN_EXTENDER_ID_STRUCT *)&p_can_Info_src->can_efid;
    // 判断是否为一键下载报文，如是的返回底层，由底层处理
    if ((p_can_extender_ID_src->order_code == DOWN_FILE_CAN_CODE_LOOP_DOWNRADE_CMD) || (p_can_extender_ID_src->order_code == DOWN_FILE_CAN_CODE_LOOP_UPGRADE_CMD))
    {
        return false;
    }
    return TRUE;
}