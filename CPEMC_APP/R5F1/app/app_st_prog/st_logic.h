#ifndef _ST_LOGIC_H_
#define _ST_LOGIC_H_   1



#define	LOGIC_ACK_LONG_TIME_MS		500			//逻辑状态长确认时间
#define	LOGIC_ACK_SHORT_TIME_MS		100			//逻辑状态短确认时间


#define	MAX_ST_LOGIC_GROUP_NUMBER			MAX_OPCPU_NUM			//智能终端逻辑组数，即为OP插件数


//DI，DO逻辑点来源定义
//DO点定义，从0开始
//DO1输出定义
#ifdef	KAIPU_TEST_MODE
#define	DO_LOGIC_HAND_OPEN_OUT					0		//手分继电器点定义	输出给另一套
#define	DO_LOGIC_HAND_CLOSE_OUT					1		//手合继电器点定义	输出给另一套
#define	DO_LOGIC_REMOTE_OPEN_OUT				2		//遥分继电器点定义
#define	DO_LOGIC_REMOTE_CLOSE_OUT				3		//遥合继电器点定义
#else
#define	DO_LOGIC_HAND_OPEN_OUT					0		//手分继电器点定义	输出给另一套
#define	DO_LOGIC_HAND_CLOSE_OUT					1		//手合继电器点定义	输出给另一套
#define	DO_PERMIT_DONE_OUT						2		//允许操作
#define	DO_LOGIC_REMOTE_OPEN_OUT				3		//遥分继电器点定义
#define	DO_LOGIC_REMOTE_CLOSE_OUT				4		//遥合继电器点定义
#endif


//DI输入定义，从0开始
//DI2
#define		DI_LOGIC_ST_YAOXIN			0			// 手跳开入(接另一套智能终端的手跳输出)
#define		DI_LOGIC_SH_YAOXIN			1			// 手合开入(接另一套智能终端的手合输出)
#define		DI_LOGIC_TABC_YAOXIN		2		   	// 断路器位置分位总
#define		DI_LOGIC_HABC_YAOXIN		3		   	// 断路器位置合位总


//OP插件遥信位置定义，从0开始
//操作插件遥信定义
//参与逻辑遥信定义
#define		OP_LOGIC_CZX_TJR_DI						0			// 电缆直跳TJR
#define		OP_LOGIC_CZX_ST_DI						1			// 操作箱手跳入口开入
#define		OP_LOGIC_CZX_SH_DI						2			// 操作箱手合入口开入
#define		OP_MONITOR_TBJ_DI						3			//跳保继TBJ
#define		OP_MONITOR_HBJ_DI						4			//合保继HBJ
#define		OP_LOGIC_CZX_CZDY_POWER_LOST_DI			5			// 操作电源丢失
#define		OP_LOGIC_CZX_JS_TWJ_DI					6			// 操作箱跳闸监视 TWJ
#define		OP_LOGIC_CZX_JS_HWJ_DI					7			// 操作箱合闸监视 HWJ
#define		OP_MONITOR_24V_DI						8			//24V监视


// 智能终端逻辑点g_LogicResult序号定义，用于GoosePub发送
typedef enum
{
	ST_LOGIC_RESULT_SINGLE_ST	=0		,	// 1  手跳逻辑
	ST_LOGIC_RESULT_SINGLE_SH	  ,			// 2 手合逻辑

	ST_LOGIC_RESULT_SINGLE_KZHLDX	,	// 3 控制回路断线
	ST_LOGIC_RESULT_SINGLE_HHZT		,	// 4 KKJ合后状态
	ST_LOGIC_RESULT_SINGLE_WZBDY    ,	// 5 事故总
	ST_LOGIC_RESULT_SINGLE_CZDY_LOST	,	//6 操作电源丢失

	MAX_ST_LOGIC_RESULT_NUMBER				//逻辑点数
}ST_LOGIC_DEF_ENUM;

// #####################################################################
// 逻辑结果结构体
typedef struct
{
    uint32 LogicState;		// 逻辑状态
} G_LOGICRESULT_STRUCT;

//逻辑DO、OP插件序号定义
typedef struct
{
	uint32	DI_slot_ID;				//DI插件槽位序号从0开始
	uint32	DO_slot_ID;				//DO插件槽位序号从0开始
	uint32	OP_slot_ID;				//操作插件槽位序号从0开始
}EACH_LOGIC_SLOT_DEF_STRUCT;


// ####################################################################
//					逻辑延时
// #####################################################################
typedef struct
{
	uint32	Ack_Delay_Timer;					//确认时间
	uint32	Ack_state;						//确认状态
	uint32	RT_state;						//实时状态
}LOGIC_ACK_STATE_STRUCT;

typedef struct
{
	LOGIC_ACK_STATE_STRUCT		Logic_Ack_state[MAX_ST_LOGIC_RESULT_NUMBER];				//逻辑确认状态
	G_LOGICRESULT_STRUCT		g_LogicResult[MAX_ST_LOGIC_RESULT_NUMBER];				// 智能中断逻辑结果
}EACH_GROUP_LOGIC_RESULT_STRUCT;

// #################################################################################
//		EEPROM合后存盘结构体
// #################################################################################
#define HHZT_EEPROM_OFFSET_1        128          //合后EEPORM偏移1
#define HHZT_EEPROM_OFFSET_2        256          //合后EEPORM偏移2

#pragma pack(push, 1)
typedef struct
{	
	uint8	Hhzt;
	uint8	Hhzt_Reverse;
}EACH_HHZT_STATE_STRUCT;

typedef struct
{
	uint16	Hhzt_flag;				//合后状态标志1234
	EACH_HHZT_STATE_STRUCT	Hhzt_state[MAX_ST_LOGIC_GROUP_NUMBER];
	uint16	Hhzt_crc;
}HHZT_EEPROM_SAVE_STRUCT;
#pragma pack(pop)

extern EACH_GROUP_LOGIC_RESULT_STRUCT	Group_Logic_result[MAX_ST_LOGIC_GROUP_NUMBER];

extern G_LOGICRESULT_STRUCT		g_LogicResult_Total[MAX_ST_LOGIC_RESULT_NUMBER];			// 智能中断逻辑结果总
extern G_LOGICRESULT_STRUCT		g_LogicResult_Total_last[MAX_ST_LOGIC_RESULT_NUMBER];			// 智能中断逻辑结果总
extern	uint32					LogicFirstRun[MAX_ST_LOGIC_RESULT_NUMBER];
extern	const EACH_LOGIC_SLOT_DEF_STRUCT	Logic_Slot_def[MAX_ST_LOGIC_GROUP_NUMBER];

void init_Logic_param_prog(void);
void ST_Gap_Logic_main_INT_1ms(void);
void Check_Hhzt_change_1s(void);
void set_HHZT_LAST_for_replace_cpu(void);
int8 LogicResult_Send_GoosePub_main_1ms_int(void);

#endif
