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
#include "platform_comm_geth.h"
#include "must_all_include.h"
#include "ipc_scada_rpmsg.h"
#include "all_DIO_include.h"
#include "aurora_data.h"
extern core_runtime_state_t g_core_runtime_state;
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void        hard_int_function(void* arg);
static void        soft_int_function(void* arg);
static void        const_1ms_int_function(void* arg);
void               handleSmartPlcOperations_1(void);
void               handleSmartPlcOperations_2(void);
void               pscode_hard_int_function(void);
void               pscode_1ms_int_function(void);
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

#ifdef PSCODE_FUNC_RUN
    /* PSCODE库保留编译进镜像，运行期关闭时不执行算法块。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        pscode_hard_int_function(); // 执行可视化算法块
    }
#endif
    
    platform_comm_geth_clear_data_valid_flag();
    reset_ft3_diag_processing_flags();
}

// 在软中断中需要处理的事情
static void soft_int_function(void* arg)
{
    (void)arg;
#if (UDP_IP_STACK_EN == 1)
    inet_fpga_to_rxfifo();  // 以太网接收共享队列中取以太网报文队列归类
    send_to_ethernet();     // 发送到内网或外网
#endif
}

static void const_1ms_int_function(void* arg)
{
    (void)arg;
    /* RPMsg已投入并完成A核握手后才进入任务，避免中断内无效函数调用。 */
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.scada_rpmsg_ready_enable == SWITCH_ON)
    {
        soe_upload();
    }

    /* PSCODE库保留编译进镜像，运行期关闭时不执行算法块。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        pscode_1ms_int_function();
    }
#endif
}

void run_led_toggle(void)
{
    static uint32_t led_state      = 0;

    if (led_state == 0)
    {
        GPIO_pinWriteLow((uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR), SELF_CORE_LED_PIN);
        led_state = 1;
    }
    else
    {
        GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR), SELF_CORE_LED_PIN);
        led_state = 0;
    }
}
