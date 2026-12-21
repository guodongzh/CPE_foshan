#ifndef __MUST_DIO_PROG_H_
#define __MUST_DIO_PROG_H_                               1


// 特殊遥信插件定义
#define SPECIAL_DI_FUNC_SLOT                      0  // DI1定义为特殊功能的DI插件，从0开始

// 特殊遥信点定义
#define SPECIAL_DI_FUNC_ALM_RESET_DI               0	// 告警复归把手
#define SPECIAL_DI_FUNC_TEST_DI                    1	// 检修把手，从0开始
#define SPECIAL_DI_FUNC_YAOXIN_POWER_DI            2    // 遥信电源丢失
#define	SPECIAL_DI_FUNC_OTHER_EQU_ALM1_DI		   3	// 另一套IO装置告警1
#define	SPECIAL_DI_FUNC_OTHER_EQU_ALM2_DI		   4	// 另一套IO装置告警2

typedef struct
{
    // 出口继电器操作
    uint32 operate_delay_5s;       // 操作继电器延时，仅出口判
    uint32 GooseSub_operate_flag;  // GooseSub操作出口标志
    uint32 Tools_operate_flag;     // 工具操作操作出口标志
    uint32 Logic_operate_flag;     // 逻辑操作操作出口标志
    // 启动继电器操作
    uint32 operate_qd_delay_5s;       // 操作继电器延时，出口、返回都判
    uint32 GooseSub_operate_qd_flag;  // GooseSub操作出口标志
    uint32 Tools_operate_qd_flag;     // 工具操作操作出口标志
    uint32 Logic_operate_qd_flag;     // 逻辑操作操作出口标志
} OPERATE_REALY_STRUCT;


extern OPERATE_REALY_STRUCT operate_relay;

void send_Time_Can_Report(uint8 SrcCanID, uint8 DestCanID);
void yaoxin_lost_keep_Check_EnableProcess(void);
void Check_EnableProcess(void);
void reset_refresh_AI_GoosePub(void);

#endif