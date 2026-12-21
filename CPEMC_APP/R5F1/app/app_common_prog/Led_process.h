#ifndef __LED_PROCESS_H__
#define __LED_PROCESS_H__        1

#define TIMMER_LED_CYCLESEND     100  // LED灯状态循环上送周期设置 10秒刷新一次,每100ms +1

// 灯的颜色定义
#define LED_COLOR_NORMAL_RED     1     // 红灯常亮
#define LED_COLOR_NORMAL_GREEN   2     // 绿灯常亮
#define LED_COLOR_NORMAL_YELLOW  3     // 黄灯常亮
#define LED_COLOR_TWINKLE_RED    0x11  // 红灯闪动
#define LED_COLOR_TWINKLE_GREEN  0x12  // 绿灯闪动
#define LED_COLOR_TWINKLE_YELLOW 0x13  // 黄灯闪动

typedef struct
{

    uint8 led_state;      // Led实时状态
    uint8 led_state_old;  // Led上次状态
} LED_RTDB_LIB_STRUCT;

typedef struct
{
    uint32 led_lock_flag;           // refresh_led_state程序执行锁
    uint32 fresh_led_not_run_time;  // refresh_led_state没有运行时间
    uint32 led_Send_task_time;      // Led发送任务计时
    uint32 led_Send_task_flag;      // Led发送任务标志
	uint32 MMI_slot_alm_state;		// MMI告警状态
} LED_MONITOR_INF_STRUCT;

extern uint8                  GooseSubCmd_Led_State[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // GooseSub开出的Led状态
extern LED_MONITOR_INF_STRUCT Led_monitor_inf;
extern LED_RTDB_LIB_STRUCT    Led_rtdb_lib[MAX_MMI_LED_NUMBER];  // 灯的实时数据库

void init_Led_mmi_prog(void);
void Can2_send_hard_int_task(void);
bool rec_can2_callback_prog(each_can_report_t *p_can_Info_src);
int8 app_rec_can2_socket_put_together_mmi_loop(void);
int8 app_handle_loop_can2_socket(void);
void mmi_led_task_100ms(void);
void refresh_led_state(uint8 int_flag);
void LedDatabaseRenew(uint8 int_flag);
void reset_clear_keep_led(void);
void check_MMI_alm_break_1s(void);
#endif