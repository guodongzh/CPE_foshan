#ifndef __ST_RT_DATA_LIB_H
#define __ST_RT_DATA_LIB_H                  1


// 开出逻辑的种类序号
typedef enum
{
    ETH_OR_SEQ = 0,  // GooseSub报文
    TOOL_OR_SEQ,     // 工具
	LOGIC_OR_SEQ,	  //逻辑
    MAX_OR_SEQ_NUM,  // Eth PC logic
} DO_STATE_TYPE_ENUM;


#define DO_LONGTIME_ON_ALM_DELAY_10MIN       600  // 长期闭合延时告警10min
#define DO_LOGIC_ALM_DELAY_2MIN              120  // 延时告警2min
#define JUDGE_DO_STATE_ALM_PERIOD_S          5    // 判断DO状态执行周期

// 开出逻辑监视定义
#define DO_STATE_LOGIC_ERR_INF               0  // 开出逻辑状态出错信息，出错次数*104+插件序号*102+定位
#define DO_STATE_QDJ_ALM                     1  // CPU插件启动告警,bit1-长期闭合告警
#define DO_STATE_CPU_LOGIC_NOT_SAME_ALM      2  // DO输出CPU插件和逻辑不一致告警,1bit--1个插件
#define DO_STATE_RELAY_LOGIC_NOT_SAME_ALM    3  // DO输出继电器和逻辑不一致告警,1bit--1个插件
#define DO_STATE_RELAY_LONGTIME_ON_ALM       4  // 继电器逻辑长期闭合告警,1bit--1个插件
#define DO_STATE_QDJ_STATE                   5  // 启动继电器状态,bit1-CPU启动状态 bit2-DI1的启动继电器
#define DO_LONGTIME_RUN_INF                  6  // 继电器逻辑长期闭合计时*102+DO序号

// 每个开出插件的状态
#define EACH_DO_STATE_CPU_DO1_OUT_STATE      0  // CPU插件的DO1出口状态
#define EACH_DO_STATE_CPU_DO1_QD_STATE       1  // CPU插件的DO1启动状态
#define EACH_DO_STATE_LOGIC_DO1_STATE        2  // DO1的逻辑状态,Bit32-DO1断链 Bit31-DO1没投运
#define EACH_DO_STATE_RELAY_DO1_STATE        3  // DO1的继电器接点状态,Bit32-DO1断链 Bit31-DO1没投运
#define EACH_DO_STATE_DO1_NOT_SAME_NUMBER    4  // DO1的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑

#define EACH_DO_STATE_CPU_DO2_OUT_STATE      5  // CPU插件的DO2出口状态
#define EACH_DO_STATE_CPU_DO2_QD_STATE       6  // CPU插件的DO2启动状态
#define EACH_DO_STATE_LOGIC_DO2_STATE        7  // DO2的逻辑状态,Bit32-DO2断链 Bit31-DO2没投运
#define EACH_DO_STATE_RELAY_DO2_STATE        8  // DO2的继电器接点状态,Bit32-DO2断链 Bit31-DO1没投运
#define EACH_DO_STATE_DO2_NOT_SAME_NUMBER    9  // DO2的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑

#define EACH_DO_STATE_CPU_DO3_OUT_STATE      10  // CPU插件的DO3出口状态
#define EACH_DO_STATE_CPU_DO3_QD_STATE       11  // CPU插件的DO3启动状态
#define EACH_DO_STATE_LOGIC_DO3_STATE        12  // DO3的逻辑状态,Bit32-DO3断链 Bit31-DO3没投运
#define EACH_DO_STATE_RELAY_DO3_STATE        13  // DO3的继电器接点状态,Bit32-DO3断链 Bit31-DO1没投运
#define EACH_DO_STATE_DO3_NOT_SAME_NUMBER    14  // DO3的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑

#define EACH_DO_STATE_CPU_DO4_OUT_STATE      15  // CPU插件的DO4出口状态
#define EACH_DO_STATE_CPU_DO4_QD_STATE       16  // CPU插件的DO4启动状态
#define EACH_DO_STATE_LOGIC_DO4_STATE        17  // DO4的逻辑状态,Bit32-DO3断链 Bit31-DO3没投运
#define EACH_DO_STATE_RELAY_DO4_STATE        18  // DO4的继电器接点状态,Bit32-DO3断链 Bit31-DO1没投运
#define EACH_DO_STATE_DO4_NOT_SAME_NUMBER    19  // DO4的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑

#define EACH_DO_STATE_RT_QD_NOT_SAME_NUMBER  20  // recDataBuf实时与启动不一致计数
#define EACH_DO_STATE_RT_BAK_NOT_SAME_NUMBER 21  // g_RTDataBase与备份不一致计数
#define EACH_DO_STATE_RT_QD_NOT_SAME_INF     22  // 不一致信息,类型*106+104*插件+102*通道+map

typedef struct
{
    uint8_t  val;  // 应用数据 ,SWITCH_ON-合 SWITCH_OFF-分
    uint16_t q;    // 数据品质
} EACH_DIO_LIB_STRUCT;

// 直流插件的实时数据库
typedef struct
{
    float	 val_float;      // 应用数据
    uint16_t  q;              // 数据品质
    uint16_t  Exec_vlv_flag;  // 超过滞区标志
} EACH_ANA_LIB_STRUCT;

typedef struct
{
    uint8_t  slot_alm_state;           // 插件告警状态
    uint16_t AI_Slot_Datachg_flag;     // AI插件数据变化标志
    uint16_t AI_Slot_Rec_Road_Number;  // AI插件接收通道个数
} EACH_AI_SLOT_REC_INF_STRUCT;

typedef struct
{
    uint8_t slot_alm_state;  // 插件告警状态
    uint8_t state[4];        // 1组8个状态，按Bit表示
    uint8_t Voltage_24V;     // 开入插件采集24V值，放大5倍
} EACH_GROUP_STATE_STRUCT;

// DIO实时数据库
typedef struct
{
	uint32_t					RT_data_lib_flag;
#ifdef DI_SLOT_FUNC_RUN
    uint8_t               	Statcom_DI_state[MAX_DICPU_NUM][MAX_DI_NUM_IN_BOARD];
    EACH_DIO_LIB_STRUCT     Di_Slot_Data_state[MAX_DICPU_NUM][MAX_DI_NUM_IN_BOARD];  // 应用实时开入插件数据库，每个点一个结构体
    EACH_GROUP_STATE_STRUCT DI_Slot_Group[MAX_DICPU_NUM];                            // 遥信组状态及DI插件的告警状态
    // Goose发布报文DI状态中的状态，在GoosePub时，比较该遥信是否变位
    uint32_t GoosePub_DI_Slot_GrpDataBak[MAX_DICPU_NUM];  // 按Bit，
    uint8_t  Received_check_Di_slot_Flag;                 // 收到检修的DI插件报文后标志
#endif

#ifdef	OP_SLOT_FUNC_RUN
    EACH_DIO_LIB_STRUCT     OP_Slot_Data_state[MAX_OPCPU_NUM][MAX_OP_NUM_IN_BOARD];  // 应用实时操作插件数据库，每个点一个结构体
    EACH_GROUP_STATE_STRUCT OP_Slot_Group[MAX_OPCPU_NUM];                            // 遥信组状态及OP插件的告警状态
#endif

#ifdef DO_SLOT_FUNC_RUN
    EACH_DIO_LIB_STRUCT Do_Slot_Data_logic_state[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // 应用实时开出插件开出逻辑状态，每个点一个结构体
    EACH_DIO_LIB_STRUCT Do_Slot_Data_Relay_state[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // 应用实时开出插件继电器状态，每个点一个结构体

    EACH_GROUP_STATE_STRUCT DO_Slot_Logic_Group[MAX_DOCPU_NUM];  // DO逻辑组状态及DO插件的告警状态
    EACH_GROUP_STATE_STRUCT DO_Slot_Relay_Group[MAX_DOCPU_NUM];  // DO继电器组状态
    uint8_t                   doStateCSD[MAX_OR_SEQ_NUM][MAX_DOCPU_NUM]
                    [MAX_DO_GROUP_CAN_RPT];  // 按bit定义，工具和GOOSESUB、逻辑的开出状态数据库,MAX_DO_GROUP_CAN_RPT =4-组数，1组有8个开入
    uint8_t total_doStateCSD[MAX_DOCPU_NUM][MAX_DO_GROUP_CAN_RPT];  // 合成状态，开出总状态数据库,MAX_DO_GROUP_CAN_RPT =4-组数，1组有8个开入
#endif
	uint8_t cpu_qd_Relay_state;  // cpu的启动状态

#ifdef AI_SLOT_FUNC_RUN
    EACH_ANA_LIB_STRUCT         AI_Slot_Data_Value[MAX_AICPU_NUM][MAX_AI_NUM_IN_BOARD];  // 应用实时直流插件数据库，每个点一个结构体
	float32_t						GoosePub_AI_Slot_Data_Value[MAX_AICPU_NUM][MAX_AI_NUM_IN_BOARD];			//GoosePub发布值
    EACH_AI_SLOT_REC_INF_STRUCT AI_Slot_Rec_Inf[MAX_AICPU_NUM];                          // 接收信息
    uint32_t                      GoosePub_DO_Slot_GrpDataBak[MAX_DOCPU_NUM];              // 按Bit，
#endif


} ST_DIO_RT_DATA_LIB_STRUCT;


// DO插件返校统计信息
typedef struct
{
    uint32_t Do_Slot_Logic_Data_ret_state[MAX_DOCPU_NUM];  // 开出插件逻辑返校最新状态
    uint32_t Do_Slot_Relay_Data_ret_state[MAX_DOCPU_NUM];  // 开出插件继电器接点返校最新状态
    uint32_t cpu_Do_Real_state[MAX_DOCPU_NUM];             // CPU插件开出实时状态 出口的GooseSub解析的状态

    uint32_t cpu_Do_logic_or_state[MAX_DOCPU_NUM];  // all_rt_goose_data_lib.GooseSub_Do_dataBuffer逻辑或结果

    uint32_t cpu_Do_Real_state_qd[MAX_DOCPU_NUM];  // CPU插件开出实时状态 启动的GooseSub解析的状态

    uint32_t dis_total_logic_relay_state_not_same_number[MAX_DOCPU_NUM];         // 逻辑和继电器状态不一致计数
    uint32_t dis_total_cpu_Relay_state_not_same_number[MAX_DOCPU_NUM];           // CPU和逻辑状态不一致计数
    uint32_t dis_total_cpu_out_qd_state_not_same_number[MAX_DOCPU_NUM];          // CPU出口和启动不一致计数
    uint32_t dis_total_cpu_out_real_logic_state_not_same_number[MAX_DOCPU_NUM];  // CPU出口和逻辑运算不一致计数

    uint32_t dis_total_qd_not_same_number;  // 启动状态不一致计数

    uint32_t Do_state_Cpu_Relay_not_same_number[MAX_DOCPU_NUM];           // DO的逻辑和CPU状态不一致计数
    uint32_t Do_state_Logic_Relay_not_same_number[MAX_DOCPU_NUM];         // DO的逻辑和继电器状态不一致计数
    uint32_t Do_state_Cpu_out_qd_not_same_number[MAX_DOCPU_NUM];          // CPU出口和启动不一致计数
    uint32_t Do_state_Cpu_out_real_logic_not_same_number[MAX_DOCPU_NUM];  // CPU出口和逻辑运算不一致计数
    uint32_t Do_state_Logic_LongTime_On_Time_1s[MAX_DOCPU_NUM];           // Do逻辑长期闭合计时

    uint32_t Qd_state_not_same_number;      // 启动启动继电器状态不一致计数
    uint32_t Qd_state_LongTime_On_Time_1s;  // 启动继电器长期闭合计数

    uint16_t all_alm_location;           // 告警定位
    uint16_t alm_slot_ID;                // 告警的CPU序号
    uint32_t all_alm_number;             // 告警计数
    uint32_t all_longtime_on_number;     // 长期闭合计数
    uint32_t all_longtime_on_slot;       // 长期闭合插件
    uint32_t Do_alm_monitor[24];         // 开出逻辑监视
    uint32_t each_Do_Logic_monitor[24];  // 每个开出插件状态

    uint32_t DO_alm_can_addr;
} DO_LOGIC_STATE_RET_STRUCT;

typedef struct
{
    uint8_t  alm_src;
    uint8_t  cpu_ID;     // CPU序号
    uint8_t  param_num;  // 参数个数
    uint8_t  bak;
    uint32_t param[4];  // 参数
} DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT;

// 各DIO插件的版本信息
typedef struct
{
    uint8_t  rec_flag;             // 已接收标志
    uint8_t  Restart_src;          // 重启原因
    uint8_t  Restart_ID;           // 重启序号
    uint32_t Restart_param;        // 重启参数
    uint8_t  Prog_Ver_High;        // 大版本号
    uint8_t  Prog_Ver_Low;         // 小版本号
    uint8_t  Prog_Ver_Ascii;       // 非标版本号，不是非标版本 为0
    uint8_t  Prog_year;            // 程序创建年低
    uint8_t  Prog_mon;             // 程序创建月
    uint8_t  Prog_date;            // 程序创建日
    uint16_t Prog_sum;             // 程序校验和
    uint16_t cfg_sum;              // 配置校验和
    uint8_t  Yaoxin_Volage_Level;  // 遥信电压，除DI外其它插件均为0，24-24V、48-48V、110-110V、220-220V
} EQU_EACH_SLOT_VER_INF_STRUCT;

typedef struct
{
    uint8_t rec_flag;   // 已接收标志
    uint8_t slot_type;  // 插件类型	0x10-DI、0x20-DO、0x30-AI
} EACH_SLOT_TYPE_STRUCT;

typedef struct
{
    uint32_t send_ask_slot_ver_flag;       // 发送召唤各插件版本标志
    uint32_t send_ask_slot_restart_delay;  // 发送召唤各插件延时

    uint32_t send_setting_shake_time_flag;   // 发送DI插件去抖延时标志
    uint32_t send_setting_shake_time_delay;  // 发送DI插件去抖延时延时

    EACH_SLOT_TYPE_STRUCT        Equ_Slot_type[MAX_DICPU_NUM];    // 按槽位分各插件类型
    EQU_EACH_SLOT_VER_INF_STRUCT DI_Slot_ver_inf[MAX_DICPU_NUM];  // DI插件的启动和版本信息
    EQU_EACH_SLOT_VER_INF_STRUCT DO_Slot_ver_inf[MAX_DOCPU_NUM];  // DO插件的启动和版本信息
    EQU_EACH_SLOT_VER_INF_STRUCT AI_Slot_ver_inf[MAX_AICPU_NUM];  // AI插件的启动和版本信息
    EQU_EACH_SLOT_VER_INF_STRUCT OP_Slot_ver_inf[MAX_OPCPU_NUM];  // OP插件的启动和版本信息
	EQU_EACH_SLOT_VER_INF_STRUCT MMI_Ver_inf;					  // MMI面板版本信息
	EQU_EACH_SLOT_VER_INF_STRUCT	DIO_lib_ver_inf;				//DIO插件库版本
} EQU_ALL_SLOT_VER_INF_STRUCT;

extern EQU_ALL_SLOT_VER_INF_STRUCT Equ_all_slot_ver_inf;

extern DO_LOGIC_STATE_RET_STRUCT Do_Logic_state_Ret;

extern ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib;      // 智能终端实时数据库
extern ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib_bak;  // 智能终端实时数据库备份
extern ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib_qd;
extern ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib_qd_bak;

void init_ST_RT_data_lib_prog(void);
void Do_Cpu_Logic_Relay_state_check_1s_main_prog(void);
void get_each_DO_State_Logic_err_inf(void);
void get_alm_DO_State_Logic_err_inf(void);
void init_st_DIO_RT_data_lib_prog(void);

#endif
