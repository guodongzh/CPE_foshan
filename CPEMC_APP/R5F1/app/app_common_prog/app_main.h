#ifndef __APP_MAIN_H_
#define __APP_MAIN_H_ 1
#ifndef		WINNT
#include "spi_fpga.h"
#endif
#include "must_all_include.h"
typedef struct
{
    uint32 task_10s;
    uint32 task_1min;
    uint32 task_12h;
    uint32 task_24h;
    uint32 start_time;
    uint32 GoosePub_hard_int_cnt;
    uint32 prog_init_over_flag;   // 程序初始化完成标志
    uint32 PowerOnWaitTime_int_1ms;
    uint32 DI_slot_qd_relay_operate_1ms;  // DI插件启动继电器操作延时
} TASK_TIME_STRUCT;

extern TASK_TIME_STRUCT task_time;
#ifndef WINNT
#ifdef CPU_PLATFORM_TI6442
extern spi_init_param_t spi_init_param_shm;
extern spi_init_param_t spi_init_param_private;
#endif
#endif

void app_main(void);
void app_init(void);
void run_led_toggle(void);
void loop_task_prog(void);
void app_register_init(void);
#ifdef STABILITY_TEST_FUNC_RUN
void             auto_operate_DO_2h_task(void);
void             check_core0_hard_int_load(void);
void             check_core1_hard_int_load(void);
#endif
#endif