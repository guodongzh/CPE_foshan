#ifndef _CHECK_ALM_REPORT_H_
#define _CHECK_ALM_REPORT_H_



#define MAX_ALARM_LENGTH                     30  // 告警信息最大长度

// #################################################################################
//	GooseSub告警数据定义
// #################################################################################
#define GOOSESUB_DATA_ERR_ALM_A_NET          0x01  // A网GooseSub数据错
#define GOOSESUB_DATA_ERR_ALM_B_NET          0x02  // B网GooseSub数据错

//电源板告警继电器管理
#define		EQU_ALARM_RELAY_ID				0x01		//装置告警继电器序号
#define		RUN_ALARM_RELAY_ID				0x02		//运行异常继电器序号

//===================Alarm==========================================================
#define ALL_EQU_ALM                          0  // 装置故障告警
#define ALL_RUN_ALM                          1  // 运行异常告警
#define FILE_CCD_ERR_ALM                     2  // CCD文件出错
#define FILE_G1_CFG_ERR_ALM                  3  // 配置文件出错
#define FILE_SETTING_VALUE_ERR_ALM           4  // 装置定值出错
#define FILE_OTHER_ERR_ALM                   5  // 装置其它出错
#define FILE_CCD_NOT_SAME_ALM                6  // CCD的CRC不一致
#define FILE_EQU_RESTART_OK                  7  // 主控重启
#define FILE_SELFCHECK_ERR_RESTART_OK        8  // 自检出错申请重启


// 装置内部通讯类
#define EQU_CAN_NOT_SEND_ALM                 20  // CAN网发送中断
#define EQU_CAN0_SINGLE_BREAK_ALM            21  // CAN0单网CPU通讯中断
#define EQU_CAN1_SINGLE_BREAK_ALM            22  // CAN1单网CPU通讯中断
#define EQU_CAN01_DOUBLE_BREAK_ALM           23  // CAN01双网CPU通讯中断
#define EQU_CAN2_BREAK_ALM                   24  // CAN2单网CPU通讯中断
#define EQU_OPTICAL_POWER_ALL_ALM            25  // 光功率告警
#define	EQU_AD_ERR_ALM						 26  // AD采样故障

// 插件类(40~49)
#define SLOT_DIO_SLOT_ALM                    40  // DIO插件告警
#define SLOT_DIO_SLOT_SINGLE_CAN_BREAK       41  // DIO插件单网断链
#define SLOT_DIO_SLOT_ALL_BREAK              42  // DIO插件断链
#define SLOT_DIO_SLOT_LOCATE_ERR             43  // DIO插件位置异常,带启动DI、经启动DO
#define SLOT_IO_RESET                        44  // IO板卡重启
#define EQU_REC_RELAY_MMS_INNET_BREAK        45  // 接收控保主机和MMS断链
#define EQU_SEND_2_RELAY_MMS_INNET_BREAK     46  // 发送给控保主机和MMS报文阻塞

// DIO输入状态检查60~70
#define DO_LOGIC_RELAY_STATE_UNSAME          55  // DO的逻辑状态与继电器接点状态不一致
#define MCTL_DO_RELAY_STATE_UNSAME           56  // 主控状态与DO的继电器接点状态不一致
#define DO_WINK_RELAY_LONG_TIME_ON           57  // DO的瞬动接点长期闭合
#define QD_RELAY_LONG_TIME_ON                58  // 启动继电器长期闭合
#define GOOSESUB_QD_STATE_UNSAME             59  // GooseSub与启动GooseSub状态不一致
#define MCTL_DI_QD_LOGIC_STATE_UNSAME        60  // 主控状态与DI启动逻辑状态不一致
#define MCTL_DI_QD_RELAY_STATE_UNSAME        61  // 主控状态与DI启动接点状态不一致
#define EQU_RELAY_2_GOPUB_DO_STATE_UNSAME    62  // 控保CPU与Goose插件的DO不一致

// 运行类告警（70~99）
#define RUN_GOOSE_ALL_ALM                    70  // GOOSE总告警
#define RUN_SV_ALL_ALM                       71  // SV总告警
#define RUN_EQU_CHECK_ALM                    72  // 装置检修
#define RUN_TIMESYNC_ERR_ALM                 73  // 对时异常
#define RUN_MU_SYNC_ERR_ALM                  74  // MU同步异常
#define RUN_YAOXIN_LOST_POWER                75  // 光耦失电，遥信电源消失
#define RUN_CZDY_LOST_POWER					 76  // 操作电源消失
#define RUN_CONTROL_CIRCUIT_BREAK_ALM        77  // 控制回路断线
#define RUN_TEST_UNSAME_ALL_ALM              78  // 检修不一致总（SVSub+GooseSub)
#define RUN_PARAM_CONFIGURATION              79  // 配置参数更新
#define RUN_SELF_LOST_POWER					 80  // 本套双电源有1套失电
#define RUN_OTHER_IO_EQU_ALM				 81  // 另套IO单元告警


// 运行通讯类（100~120）
#define COM_GOOSESUB_ALL_ALM		         99   // GooseSub告警总
#define COM_GOOSESUB_ALL_BREAK_ALM           100  // GooseSub断链总
#define COM_GOOSESUB_RCVCFG_ERR_ALM          101  // GooseSub接收配置异常
#define COM_GOOSESUB_REC_DATA_ERR_ALM        102  // GooseSub接收数据出错
#define COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM 103  // GooseSub的STSQ长期异常
#define COM_GOOSESUB_NET_STORM_ALM           104  // GooseSub的网络风暴
#define COM_GOOSESUB_TEST_UNSAME_ALM         105  // GooseSub 检修不一致
#define COM_GOOSESUB_ERR_NUMBER_ALM			 106  // GooseSub出错计数异常
#define COM_GOOSEPUB_ERR_NUMBER_ALM			 107  // GoosePub出错计数异常

// GooseSub启动模块告警
#define COM_QD_GOOSESUB_BREAK_ALM            110  // GooseSub启动模块通信中断
#define COM_QD_GOOSESUB_TEST_UNSAME_ALM      111  // GooseSub启动模块检修不一致

//FT3通讯告警
#define	COM_MU_FT3_ALL_ALM						115		// FT3告警总
#define	COM_MU_FT3PUB_ALM						116		// FT3PUB异常告警

#define	COM_MU_FT3SUB_ALL_ALM					117		// FT3SUB告警总
#define	COM_MU_FT3SUB_BREAK_ALM					118		// FT3SUB断链告警总
#define	COM_MU_FT3SUB_REPORT_ERR_ALM			119		// FT3SUB报文异常告警总，包含无效和报文告警位

//GETH_SV通讯告警
#define	COM_MU_GETH_SVPUB_ALL_ALM			125		// 千兆SV发送告警总

//对时管理
#define	TIME_MANAGE_SYNC_SINGLE_ERR_ALM				130				//对时信号管理源信号错误 1--对时源异常，0-对时源正常
#define	TIME_MANAGE_SERVICE_ERR_ALM					131				//对时信号管理服务错误 1--同步异常 0--同步正常
#define	TIME_MANAGE_PPS_JUMP_ALM					132				//对时信号管理秒跳变 1-跳变  0-正常	

// 141~146为开普测试模拟故障
#define SELF_RESTART_FALSIFY_PROG_ALM         141  // 程序区模拟篡改重启
#define SELF_RESTART_FALSIFY_CONST_ALM        142  // 常数区模拟篡改重启
#define SELF_RESTART_FALSIFY_EQU_CFG_ALM      143  // G1配置区模拟篡改重启
#define SELF_RESTART_FALSIFY_GOOSE_CFG_ALM    144  // GooseSub配置区模拟篡改重启
#define SELF_RESTART_FALSIFY_SV_CFG_ALM       145  // SV配置区模拟篡改重启
#define SELF_RESTART_FALSIFY_SETTING_ALM      146  // 定值区模拟篡改重启

// 151~164为真实校验和故障及同步异常
#define SELF_RESTART_UNLOADCFG_PROG_SUM_ALM   151  // 配置初始化阶段程序校验错
#define SELF_RESTART_PROG_SUM_ALM             152  // 程序校验错
#define SELF_RESTART_CONST_SUM_ALM            153  // 常数校验错
#define SELF_RESTART_SETTING_SUM_ALM          154  // 定值校验错
#define SELF_RESTART_G1_CFG_SUM_ALM           155  // G1配置校验错
#define SELF_RESTART_SV_CFG_SUM_ALM           156  // SV配置校验错
#define SELF_RESTART_GOOSESUB_SUM_ALM         157  // GooseSub配置校验错
#define SELF_RESTART_GOOSEPUB_SUM_ALM         158  // GoosePub配置校验错
#define SELF_RESTART_FUNC_SUM_ALM             159  // 可选功能校验错
#define SELF_RESTART_SHARECFG_SUM_ALM         160  // 共享功能校验错
#define SELF_RESTART_DATA_ABORT_ALM           161  // 数据访问异常重启
#define SELF_RESTART_PREFETCH_ABORT_ALM       162  // 指令预取异常重启
#define SELF_RESTART_UNDEFINED_ALM            163  // 未定义指令异常重启
#define SELF_RESTART_SVC_ALM                  164  // SVC异常重启

// #####################################################################################

// 复归相关变量
// 复归变量0--MMI Reset,1--Goose Reset,2--Tool Reset,3--DI Reset
typedef enum
{
    MMI_RST = 0,
    GOOSESUB_RST,
    TOOL_RST,
    DI_RST,
    MAX_RST_SOURCE
} RESET_DEF_ENUM;

typedef struct
{
    int16  RestCmd_MainLoop[MAX_RST_SOURCE];     // 主循环复归命令状态
    int16  RestCmd_MainLoopBak[MAX_RST_SOURCE];  // 主循环复归命令状态
    int16  RestCmd_Int[MAX_RST_SOURCE];          // 中断复归命令状态
    int16  RestCmd_IntBak[MAX_RST_SOURCE];       // 中断复归命令状态
 
    int16  RestCmd_IntOff[MAX_RST_SOURCE];
    int16  RestCmd_MainLoopOff[MAX_RST_SOURCE];

    uint8  g_u8RstFlag_Mst[MAX_RST_SOURCE];
    uint8  g_u8RstFlagBak_Mst[MAX_RST_SOURCE];

    uint8 clear_Keep_led_state_flag;  // 按复位按钮后清除保持灯
    uint8 send_reset_delay;           // 按复位按钮后发送复位延时
    uint8 send_reset_delay_flag;      // 按复位按钮后发送复位延时标志
} ALL_RESETCMD_FLAG_STRUCT;

// ########################################################################
//		装置逻辑点定义区
// #######################################################################
#define	MAX_EQU_LOGIC_NUMBER		10
//逻辑点定义
#define	EQU_LOGIC_MMI_RST			0			//面板复归按钮
#define	EQU_LOGIC_GOOSESUB_RST		1			//GooseSub复归
#define	EQU_LOGIC_TOOLS_RST			2			//工具复归
#define	EQU_LOGIC_DI_SLOT_RST		3			//遥信复归
#define	EQU_LOGIC_ALL_RST			4			//复归总



typedef struct
{
	uint32	Equ_Logic_state[MAX_EQU_LOGIC_NUMBER];
	uint32	Equ_Logic_statechg[MAX_EQU_LOGIC_NUMBER];

	uint32	Equ_Rst_set_flag;				//装置复位置位标志
	uint32	Equ_Rst_Logic_clear_delay_100ms;	//复位逻辑延时
}ALL_EQU_LOGIC_INF_STRUCT;

extern ALL_EQU_LOGIC_INF_STRUCT	all_Equ_Logic_inf;
extern ALL_RESETCMD_FLAG_STRUCT all_resetcmd_flag;
extern const int8               Alm_Inf_String[MAX_ALARM_ITEM_NUMBER + 1][MAX_ALARM_LENGTH];

void         init_equ_alarm_prog(void);
extern uint8 DevAlmState[MAX_ALARM_ITEM_NUMBER + 1];
extern uint8 DevAlmStateChg[MAX_ALARM_ITEM_NUMBER + 1];

void pii_GooseSubWarnInf(uint32 GooseSub_ID, uint32 Alm_ID, uint32 NetNo, uint32 Alm_State);
void Reset_Alarm_Operate(uint32 reset_source);
void Tools_Reset_operate_prog(void);
void handle_Reset_Key_loop_prog(void);
void handle_Reset_Key_1ms_int_prog(void);
void Judge_Alm_GoosePub_1ms_int_prog(void);
void Judge_Equ_Logic_state_GoosePub_1ms_int_prog(void);
void Judge_All_Alm_main_100ms(void);
void input_no_param_alarm_report(uint8 alm_ID, uint8 alm_state);
void refresh_alarm_report(void);
void judge_alm_Equ_run_state(void);
void save_equ_restart_report(void);
void Operate_Power_Run_Alarm_Relay_prog(uint32	relay_state);
void Operate_Power_Equ_Alarm_Relay_prog(uint32	relay_state);
void clear_Equ_Rst_flag_int_100ms(void);

#endif