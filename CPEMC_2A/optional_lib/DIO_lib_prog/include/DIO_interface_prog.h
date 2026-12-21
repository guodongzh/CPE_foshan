#ifndef __DIO_INTERFACE_PROG_H_
#define __DIO_INTERFACE_PROG_H_     1


typedef struct
{
    uint8_t cfg_flag;					 // 已配置标志
	uint8_t	DI_Shake_Delay_ms;			//DI去抖延时
	uint8_t	OP_slot_quit_flag;				//该插件退出标志，
} DI_G1_CFG_INF_STRUCT;

typedef struct
{
    uint8_t cfg_flag;  // 已配置标志
} AI_G1_CFG_INF_STRUCT;

typedef struct
{
    uint8_t cfg_flag;  // 已配置标志
    uint8_t qd_flag;   // 经背板启动标志
} DO_G1_CFG_INF_STRUCT;


typedef struct
{
	uint8_t				  Yaoxin_Power_Level;				//遥信电源电压
	uint32_t			  DO_slot_qd_flag;					 // DO插件经启动标志
	uint32_t			  OP_slot_run_flag;					//OP插件投运标志
    DI_G1_CFG_INF_STRUCT  DI_G1_cfg_inf[MAX_DICPU_NUM];
    DO_G1_CFG_INF_STRUCT  DO_G1_cfg_inf[MAX_DOCPU_NUM];
    AI_G1_CFG_INF_STRUCT  AI_G1_cfg_inf[MAX_AICPU_NUM];

	DI_G1_CFG_INF_STRUCT  OP_G1_cfg_inf[MAX_OPCPU_NUM];		//操作插件

} EQU_DIO_G1_CFG_INF_STRUCT;

//DI的去抖延时设定结构体
#define MAX_DI_SPECIAL_ROAD_NUMBER 4
typedef struct
{
    uint32_t road_ID;  // 通道序号
    uint32_t shake_time;
} EACH_SPECIAL_SHAKE_TIME_STRUCT;

typedef struct
{
    uint32_t                         comm_shake_time;                                 // 通用去抖延时
    uint32_t                         special_road_number;                             // 特殊通道个数
    EACH_SPECIAL_SHAKE_TIME_STRUCT special_shake_time[MAX_DI_SPECIAL_ROAD_NUMBER];  // 特殊通道去抖延时设置
} SET_DI_SLOT_SHAKE_TIME_STRUCT;


#ifndef MAX_COMM_PORT_NUMBER
#define MAX_COMM_PORT_NUMBER 2  // 每条报文通讯口个数
#endif

// 通信中断、恢复判断
typedef struct
{
    uint32_t slot_alm_flag;                           // 插件告警标志
    uint32_t CommErr[MAX_COMM_PORT_NUMBER];           // 通讯断链标志，SWITCH_ON--通讯出错告警
    uint32_t DataValid[MAX_COMM_PORT_NUMBER];         // 断链后收第一帧标志，数据有效标志
    uint32_t CommErr_Break_All;                       // =SWITCH_ON 为双网同时断链标志
    uint32_t RcvCfgErr[MAX_COMM_PORT_NUMBER];         // 接收配置错
    uint32_t RcvCfgErr_number[MAX_COMM_PORT_NUMBER];  // 接收配置错连续出错次数
    uint32_t IdleCnt[MAX_COMM_PORT_NUMBER];           // 空闲计数器
    uint32_t storm_Flag[MAX_COMM_PORT_NUMBER];        // 风暴标志
    uint32_t TTLtime_0_flag[MAX_COMM_PORT_NUMBER];    // 生存时间=0标志
    uint32_t port_ID;
} EACH_CAN_PORT_COMM_INF_STRUCT;


// 通讯状态统计信息
typedef struct
{
    uint8_t cfg_flag;                 // 配置标志，SWITCH_ON
    uint8_t run_road_number;          // 总通道个数
    uint8_t DIO_Can_ID;               // DIO的Can_ID
    uint8_t GooseSub_First_rec_Flag;  // 每个sub的第一接收标志


	uint16_t					rec_can_flag;			   //已收到Can网标志
    uint16_t                    Goose_SV_Appid;            // Goose,SV的设备号
    uint32_t                    send_socket_ok_number;     // 发送正确帧数
    uint32_t                    send_state_change_number;  // 发送变位次数
    uint32_t                    send_socket_err_number;    // 发送错误帧数
    uint32_t                    send_err_locate;           // 发送出错定位
    uint32_t                    not_send_time_1s;          // 不能发送计时
	uint32_t					rec_socket_can_ID_ok_number[3];		//接收各Can报文次数
    uint32_t                    rec_socket_ok_number;      // 接收正确帧数
    uint32_t                    rec_state_change_number;   // 接收变位次数
    uint32_t                    rec_net_storm_number;      // 接收网络风暴计数
    uint32_t                    rec_socket_err_number;     // 接收错误帧数
    uint32_t                    rec_err_locate;            // 接收出错定位
    uint8_t                     port_ID;                   // 接收端口号
    uint32_t                    location_err_flag;         // 插槽位置异常
    EACH_CAN_PORT_COMM_INF_STRUCT each_port_comm_inf;        // 每个链路通讯状态
    uint32_t                    not_rec_time_1s;           // 没有接收时间,用于判断断链
    uint32_t                    slot_alarm_state;          // 插件告警状态
    uint32_t                    QD_state;                  // 开入、开出插件上送的启动状态
} EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT;


// 装置启动信息
typedef struct
{
    uint8_t   DI_slot_qd_logic_state;  // DI插件的启动逻辑状态
    uint8_t   DI_slot_qd_relay_state;  // DI插件的启动继电器状态
    uint32_t  st_qd_change_number;     // 智能终端启动次数
    uint32_t  DI_qd_change_number;     // DI插件启动变化次数
    float32_t DI_24V_Value;            // DI的24V电压
} QD_RELAY_STATE_STRUCT;

// 开出插件启动信息
typedef struct
{
    uint8_t  DO_slot_qd_relay_state;  // DO插件本板启动继电器返校状态，SWITCH_ON为合
    uint8_t  DO_slot_qd_logic_state;  // DO插件本板启动逻辑状态，SWITCH_ON为合
    uint8_t  DI_slot_qd_state;        // DI插件的启动状态
    uint8_t  DO_24V_state;            // DO插件24V状态
    uint32_t DO_qd_change_number;     // DO启动改变次数
} DO_SLOT_QD_RELAY_STATE_STRUCT;

typedef struct
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT can_comm_state_monitor_inf[MAX_CAN_NET_NUMBER];      // CAN网通讯监视信息

    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT DI_comm_state_monitor[MAX_DICPU_NUM];  // DI插件通讯监视
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT DO_comm_state_monitor[MAX_DOCPU_NUM];  // DO插件通讯监视
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT AI_comm_state_monitor[MAX_AICPU_NUM];  // 直流插件通讯监视
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT OP_comm_state_monitor[MAX_OPCPU_NUM];  // 操作插件通讯监视


	QD_RELAY_STATE_STRUCT          qd_relay_state;          // 装置启动继电器状态
    DO_SLOT_QD_RELAY_STATE_STRUCT  DO_slot_qd_realy_state[MAX_DOCPU_NUM];  // 开出插件启动状态

} DIO_COMM_STATE_MONITOR_INF_STRUCT;

// 工具监视信息
typedef struct
{
    uint32_t	 Equ_alarm_state_flag;      // 装置告警状态
    uint32_t	 Equ_alarm_state_flag_bak;  // 装置告警状态
    uint32_t	 Equ_alarm_state_flag_number[32];
} DIO_LIB_TOOLS_MONITOR_RUN_INF_STRUCT;

extern DIO_COMM_STATE_MONITOR_INF_STRUCT	all_DIO_comm_state_monitor_inf;
extern	EQU_DIO_G1_CFG_INF_STRUCT			Equ_DIO_G1_cfg_inf;
extern DIO_LIB_TOOLS_MONITOR_RUN_INF_STRUCT	DIO_lib_tools_monitor_run_inf;

void init_DIO_lib_param_prog(void);
void hard_int_DIO_main_task_prog(void);
void soft_int_DIO_main_task_prog(void);
void int_1ms_DIO_main_task_prog(void);
void DIO_loop_1s_task(void);
void CSDdoQProcess_statcom(uint8_t Dest_DO_ID, uint16_t Statcom_DO_state_new);
void DIO_lib_judge_slot_can_heart_break_1s(void);


#endif