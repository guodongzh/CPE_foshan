#ifndef __ST_DO_STATE_RESET_H_
#define __ST_DO_STATE_RESET_H_             1

#define CPU_RESER_WITHDRAW_ALL_SLOT_TIME_S 21  // CPU复位收回所有开出插件继电器延时时间

// DO插件复位后，主控重置DO继电器的状态
typedef struct
{
    uint32_t rec_Do_reset_flag;             // 接收DO复位标志
    uint8_t  Do_Reset_Flag[MAX_DOCPU_NUM];  // DO复位重发开出置位功能 ，复位标志
} DO_RESET_ACT_STRUCT;

typedef struct
{
    uint32_t cpu_reset_withdraw_all_slot_flag;  // 主控CPU复位，收回所有开出插件继电器标志

    DO_RESET_ACT_STRUCT do_reset_act;
} ALL_DO_RESET_STRUCT;

extern ALL_DO_RESET_STRUCT all_DO_reset;
extern uint8_t   QD_seq;

void power_up_send_all_DO_slot_withdraw_1ms(void);
void init_st_DO_state_reset_prog(void);
void deal_DO_reset_report_prog_1ms(void);
void CSDdoQProcess_WithDraw_qd_relay(void);
void CSDdoQProcess_WithDraw_all_relay(void);

#endif