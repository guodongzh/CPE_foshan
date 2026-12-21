#ifndef __OTHER_EQU_APP_PROG_H_
#define __OTHER_EQU_APP_PROG_H_                  1

#ifndef	SMARTDEV_FUNC

#define	AI_SLOT_VAL_EXEC_VLV_20MA		0.1f	//4~20mA滞区
#define AI_SLOT_VAL_EXEC_VLV_5V			0.025f  // 直流插件滞区值 5V * 0.01%=0.05


// SOE报文类型
typedef enum
{
    MCTRL_CAN_DO_SOE_REPORT_TYPE = 0,  // 1 主控发送给DO的Can出口命令
    MCTRL_CAN_DI_QD_SOE_REPORT_TYPE,   // 2 主控发送给DI的Can启动命令
    DI_CAN_SOE_REORT_TYPE,             // 3 Can网接收DI的SOE报文
    DI_QD_LOGIC_RET_SOE_REPORT_TYPE,   // 4 DI插件启动逻辑返校
    DI_QD_RELAY_RET_SOE_REPORT_TYPE,   // 5 DI插件启动接点返校
    DO_CAN_LOGIC_RET_SOE_REPORT_TYPE,  // 6 DO插件开出逻辑返校
    DO_CAN_RELAY_RET_SOE_REPORT_TYPE,  // 7 DO插件开出接点返校
    GOSUB_QD_OP_SOE_REPORT_TYPE,       // 8 GooseSub启动操作允许
    GOSUB_SOE_REPORT_TYPE,             // 9 GooseSub
    GOPUB_SOE_REPORT_TYPE,             // 10 GoosePub
	OP_CAN_SOE_REORT_TYPE,             // 11 Can网接收OP的SOE报文
    MAX_SOE_REPORT_TYPE
} SOE_REPORT_TYPE_ENUM;


// DO插件返校信息点定义
typedef enum
{
    MAIN_CTRL_DO_OUTPUT_STATE = 0,  // 主控CPU控制DO输出
    DO_SLOT_RELAY_STATE,            // DO插件继电器接点状态遥信
    DO_SLOT_LOGIC_STATE,            // DO插件逻辑状态遥信
    MAIN_CTRL_DO_GOOSESUB_STATE,    // DO插件GooseSub状态遥信
    MAX_DO_SLOT_RET_INF_NUMBER      // 个数
} DO_SLOT_RET_INF_ENUM;

// utc time
typedef struct
{
    uint32_t utc_secs;  // Number of seconds since January 1, 1970
    uint32_t fraction;  // Fraction of a second, 1秒的0x1000000等分为单位
    uint32_t uSec_100;  // 100us值
    uint32_t qflags;    // Quality flags, 8 least-significant bits only
} UTC_TIME;

typedef struct
{
	uint32_t						DI_shake_time[MAX_DICPU_NUM];
	uint32_t						voltage_level;
}OTHER_EQU_DI_SLOT_SETTING_VALUE_STRUCT;

void init_other_equ_DIO_slot_prog(void);
void DIO_choice_soe_time(uint32_t *p_sel_soc, uint32_t *p_sel_100us, uint32_t rec_soc, uint32_t rec_100us);
int8_t GoosePub_DI_Slot_SingleDiData_From(uint32_t sel_soc, uint32_t sel_100us, uint32_t cpu_ID, uint32_t road_ID, uint32_t FirstBrdRun);
void judge_DI_Slot_SOE_prog(uint32_t sel_soc, uint32_t sel_us_100, uint8_t SrcCanID, uint8_t *p_report_buff);
void judge_OP_Slot_SOE_prog(uint32_t sel_soc, uint32_t sel_us_100, uint8_t SrcCanID, uint8_t *p_report_buff);
void Mctrl_Send_Do_soe(uint8_t GrpNo, uint8_t NoInGrp_new, uint8_t NoInGrp_old, uint8_t DestCanID, uint8_t operate_flag);
void get_soc_time(uint32_t *p_soc,uint32_t *p_100us);
void input_DI_qd_Slot_SOE_prog(uint32_t Soe_Type,
                               uint32_t sel_soc,
                               uint32_t sel_100us,
                               uint8_t  SrcCanID,
                               uint8_t  qd_state_new,
                               uint8_t  qd_state_old,
                               uint8_t  operate_flag);
int8_t Send_Can1_DIO_2_tools_net_prog(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report);
void judge_DO_Slot_SOE_prog(uint32_t soe_type, uint32_t sel_soc, uint32_t sel_us_100, uint8_t SrcCanID, uint8_t *p_report_buff);
int8_t GoosePub_DO_Ret_From(UTC_TIME utc_time, uint32_t cpu_ID, uint32_t road_ID, uint32_t Item_ID, uint8_t new_value_st, uint32_t FirstBrdRun);
void handle_int_1ms_DI_slot_prog(void);
#endif

#endif
