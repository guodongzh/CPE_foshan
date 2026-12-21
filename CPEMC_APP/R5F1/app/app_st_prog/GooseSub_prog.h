#ifndef __GOOSESUB_PROG_H_
#define __GOOSESUB_PROG_H_           1

#define MAX_GOOSESUB_DELAY_TIME_COLD 15000  // 冷启动为15s后收GOOSE
#define MAX_GOOSESUB_DELAY_TIME_HOT  1000   // 热启动为1s后收GOOSE


#define PII_MAX_GOOSE_SUB_NUMBER 39  // 支持不同配置的GOOSE接收帧数目
#define MAX_MERGE_NUM            30  // 每个继电器最多支持的GOOSESUB或输入个数
#define MAX_NUM_IN_F6F7          8   // 开出没有组通道个数

// 遥信品质位定义
#define ST_RT_DI_QUILITY_BAK2                0x04  // 备用2
#define ST_RT_DI_QUILITY_BAK3                0x08  // 备用3
#define ST_RT_DI_QUILITY_VALID               0x10  // 有效状态 1-无效
#define ST_RT_DI_QUILITY_TEST                0x20  // 检修状态 1-检修
#define ST_RT_DI_QUILITY_BREAK               0x40  // 断链状态 1-断链
#define ST_RT_DI_QUILITY_DBPOS               0x80  // 单双位置  1-双位置

// GooseSub单双网配置
#define FT3_TYPE_NET			 0   // FT3
#define GOOSESUB_SINGLE_NET      1   // 单网
#define GOOSESUB_DOUBLE_NET      2   // 双网
#define GOOSESUB_2SOURCE_NET     3  // 异源双网



typedef struct
{
    uint8 DO_report_len;  // 报文长度
    uint8 Report_type;    // 报文类型
    uint8 DO_slot_ID;     // DO插件序号，从0开始
    uint8 DO_Group_ID;    // 组序号
    uint8 DO_state;       // DO输出状态
    uint8 sum;            // 校验和
} DO_CAN_CONTROL_QUEUE_REPORT_STRUCT;


// GOOSESUB_DO_DATA_STRUCT重要参数备份
typedef struct
{
    int32 D_member_ID;  // 存储所有订阅到本开出的GOOSE点的最后一个SubCfgNo，以最后一个为准
    int32 mapValueNum;  // 已映射开出的数据的个数
} GOOSESUB_DO_DATA_PARAM_BAK_STRUCT;

// ALL_RT_GOOSESUB_DATA_LIB_STRUCTT重要参数备份
typedef struct
{
	GOOSESUB_DO_DATA_PARAM_BAK_STRUCT GooseSub_Comm_Virtual_Do_dataBuffer_bak[MAX_VIRTUAL_DO_NUM_IN_BORAD];  // GOOSE订阅公用虚拟开出数据库

    GOOSESUB_DO_DATA_PARAM_BAK_STRUCT GooseSub_Do_dataBuffer_bak[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // GOOSE订阅开出插件数据库
} ALL_RT_GOOSESUB_DATA_LIB_PARAM_BAK_STRUCT;

// judge on subcfgno when store
typedef struct
{
    uint8 t[8];
    int32 q;
    union
    {
        int32   StVal;  // int8 int bit all inside, use double format to simplify process
        float32 f;
    } value;
    uint16 change_flag;  // 该点变化标志
} DIDATABUFFER;

typedef struct
{
    uint32       recValueBak;                   // 开出当前状态
    uint32       recBufferChg;                  // 开出缓存有部分变位
    uint32       D_member_ID;                   // 存储所有订阅到本开出的GOOSE点的最后一个SubCfgNo，以最后一个为准
    uint32       mapValueNum;                   // 已映射开出的数据的个数
    uint32       recValueValid[MAX_MERGE_NUM];  // 开出的有效状态
    DIDATABUFFER recDataBuf[MAX_MERGE_NUM];     // 开出数据缓存
} GOOSESUB_DO_DATA_STRUCT;

//GooseSub置位DO的APPID
typedef struct
{
	uint32					DO_Set_GooseSub_appid[PII_MAX_GOOSE_SUB_NUM];
}EACH_DO_GOOSESUB_APPID_STRUCT;

// 实时数据区
typedef struct
{
    GOOSESUB_DO_DATA_STRUCT GooseSub_Comm_Virtual_Do_dataBuffer[MAX_VIRTUAL_DO_NUM_IN_BORAD];  // GooseSub订阅公用虚拟开出数据库
    uint32                  GooseSub_Comm_Virtual_Do_Datachg_flag;                     // GooseSub订阅公用虚拟开出数据变化标志

    GOOSESUB_DO_DATA_STRUCT GooseSub_Do_dataBuffer[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // GooseSub订阅开出插件数据库
    uint32                  GooseSub_Do_Datachg_flag[MAX_DOCPU_NUM];                     // GooseSub订阅数据变化标志

	EACH_DO_GOOSESUB_APPID_STRUCT	GooseSub_DO_appid[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];	//置位该DO的GooseSub的APPID
} ALL_RT_GOOSESUB_DATA_LIB_STRUCT;

// Goose检修不一致
typedef struct
{
    uint8 goose_TestValid_double[PII_MAX_GOOSE_SUB_NUMBER][2];  // 各GOOSE订阅的检修状态双网
    uint8 check_unsame_flag[PII_MAX_GOOSE_SUB_NUMBER][2];       // 检修不一致标志  SWITCH_ON--检修不一致
    uint8 check_unsame_flag_bak[PII_MAX_GOOSE_SUB_NUMBER][2];   // 检修不一致标志  SWITCH_ON--检修不一致
    uint8 check_Equ_TestEna_flag[PII_MAX_GOOSE_SUB_NUMBER][2];  // 本装置检修状态改变后，检修一致标志
    uint8 Equ_TestEna;                                          // 装置当前检修状态

    uint8 GooseSub_unsame_ChgDef;  // GooseSub检修不一致处理

    uint8 Equ_TestEnaChgDef;                             // 检修压板变位处处理
    uint8 Goose_Test_Flag[PII_MAX_GOOSE_SUB_NUMBER][2];  // GOOSE订阅报文断链检修标志
    uint8 Goose_Test_Flag_All;                           // GOOSE订阅报文断链检修总标志

    uint32 yaoxin_lost_time_100ms;   // 遥信电源丢失计时
    uint8  real_Equ_TestEna;         // 装置实时检修状态
    uint8  yaoxin_lost_power_state;  // 遥信电源状态

} GOOSESUB_TESTUNSAME_STRUCT;

// Goose录波结构
typedef struct
{
    uint32           soc_time;  // 时间戳
    uint32           uSec_100;  // 100us值
    uint32           st_Num;
    uint32           sq_Num;
    uint32           st_Num_old;
    uint32           sq_Num_old;
    uint8            cpuAddr;     // CPU地址
    uint8            gcbId;       // Goose控制块序号
    uint8            DataSet_ID;  // 数据集序号
    uint8            ethPort;     // 网口号
    uint32           stVal_new;   // 接收的值
    uint32           stVal_old;   // 接收的值
    uint16           appId;       // 设备号
    CCD_SARRD_STRUCT ccd_sAddr;       // 短地址
} StruGsCmdRply;

typedef struct StruRcvAsn1Val
{
    int32 StVal;
} StruRcvAsn1Val;

// GooseSub订阅录波信息
typedef struct
{
    uint8 g_u8GsCmdOnState[PII_MAX_GOOSE_SUB_NUM];  // GoosePub处在置位状态标志
                                                    // ,GooseSub状态变化后，发送填写GooseSub控制命令报文，5ms后发送清除状态变化报文 在1ms中断执行
    StruRcvAsn1Val g_RcvAsn1Val[PII_MAX_GOOSE_SUB_NUM][PII_MAX_GOOSE_SUBDATA];  // Goose 变位录波实时值
    StruGsCmdRply  GsCmdRply[PII_MAX_GOOSE_SUB_NUM];                            // GooseSub录波信息
} GOOSESUB_RECORD_INF_STRUCT;

// GooseSub 压栈结构体
typedef struct
{
//    CCD_SARRD_STRUCT ccd_sAddr;
    uint8            current_value;  // 状态
    StruGsCmdRply    GsCmdRply;      // 当前订阅的信息
} EACH_STACK_STRUCT;

#define GOOSESUB_STACK_NUMBER 256

typedef struct
{
    uint32            TimeConvertFlag;                    // 记录时间戳标志
    uint16            stack_ID;                           // 压栈序号
    UTC_TIME          GooseSub_locate_utc;                // 本地时间戳
    UTC_TIME          GooseSub_utc;                       // GooseSub整个报文的发布时间戳
    EACH_STACK_STRUCT stack_buff[GOOSESUB_STACK_NUMBER];  // 压栈内容
} ALL_GOOSESUB_STACK_STRUCT;


typedef struct
{
	uint32	Net_CRC_Equ_Storm_flag;			//SWITCH_ON--CRC相等风暴标志
    uint32  Net_Stream_Storm_flag;			//SWITCH_ON--流控风暴标志
    uint32  Rec_NetStorm_Number_100ms;		//100ms接收风暴报文帧数
	uint32	Rec_GooseSub_NetStorm_Cnt;		//连续接收风暴帧数
	uint32	Rec_GooseSub_No_NetStorm_Cnt;		//连续接收无风暴帧数
} GOOSESUB_STORM_STRUCT;

typedef struct
{
    uint32 GooseSub_ID;
    uint32 tempSt;
    uint32 tempSq;
    uint32 tempSt_old;
    uint32 tempSq_old;
    uint32 Dataset_ID;         // 数据集序号
    uint32 Rec_Eth_Port_ID;    // 接收以太网端口
    uint32 GooseSub_Appid;     // 接收的Appid
    uint32 temptestmode;       // GooseSub检修模式
    uint32 refresh_data_flag;  // 数据刷新标志
} GOOSESUB_DATASET_INF_STRUCT;

// ########################################################################
//			GooseSub告警结构区域
// ########################################################################

typedef enum
{
    EACH_GOOSESUB_ALL_NET_BREAK_ALM = 0,   //1 GooseSub断链标志
    EACH_GOOSESUB_REC_CFG_ERR_ALM,         //2 GooseSub接收配置异常
    EACH_GOOSESUB_DATA_ERR_ALM,            //3 GooseSub接收数据错标志
    EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM,  //4 GooseSubSTSQ长期异常标志
    EACH_GOOSESUB_NET_STORM_ALM,           //5 GooseSub网络风暴标志
    EACH_GOOSESUB_ALL_ALM,                 //6 GooseSub模块告警总
    EACH_GOOSESUB_TEST_NOT_SAME,           //7 GooseSub检修不一致
    EACH_GOOSESUB_QD_BREAK_ALM,            //8 GooseSub启动模块通信中断
    EACH_GOOSESUB_QD_TEST_NOT_SAME,        //9 GooseSub启动模块通信中断
    GOOSESUB_ALM_COUNT
} GOOSESUB_ALM_ENUM;

// 考虑双网
typedef struct
{
    uint32 dataset_check_flag;  // 检查数据集的数据标志，异源检测标志 SWITCH_ON--判检测
    uint32 alm_flag_new[2];     // 新告警标志
    uint32 alm_flag_old[2];     // 旧告警标志
    uint32 alm_no_err_time[2];  // 告警延时
    uint32 err_number[2];
    uint32 err_ID[2];			// 出错序号
} EACH_GOOSESUB_ALM_INF_STRUCT;

// GooseSub的历史值
typedef struct
{
    uint32	Compare_error_flag;                 // GooseSub数据集比较出错结果 SWITCH_ON--出错
	uint32	Compare_error_rec_err_locate;		//出错定位信息
    uint32 data_value[PII_MAX_GOOSE_SUBDATA];  // GooseSub订阅的数据
} GOOSESUB_DATASET_HIS_VALUE_STRUCT;

// GooseSub告警状态
typedef struct
{
    uint8 GooseSub_Alm_Flag[GOOSESUB_ALM_COUNT];         // GooseSub告警
    uint8 GooseSub_Alm_Change_Flag[GOOSESUB_ALM_COUNT];  // GooseSub告警变化标志
} GOOSESUB_ALM_STATE_STRUCT;

typedef struct
{
    EACH_GOOSESUB_ALM_INF_STRUCT GooseSub_DataSet_alm_inf;      // GooseSub数据集出错告警信息
    EACH_GOOSESUB_ALM_INF_STRUCT GooseSub_St_Sq_Alm_inf;        // GooseSub的St和Sq异常
    EACH_GOOSESUB_ALM_INF_STRUCT GooseSub_St_Alm_inf;           // GooseSub的St异常
    EACH_GOOSESUB_ALM_INF_STRUCT GooseSub_Net_Storm_Alm_inf;    // GooseSub网络风暴异常
    EACH_GOOSESUB_ALM_INF_STRUCT GooseSub_RcvCfg_err_inf;       // GooseSub配置文件错
    EACH_GOOSESUB_ALM_INF_STRUCT GooseSub_test_unsame_alm_inf;  // GooseSub检修不一致
    // GooseSub启动程序
    EACH_GOOSESUB_ALM_INF_STRUCT qd_GooseSub_test_unsame_alm_inf;  // 启动程序GooseSub检修不一致

    GOOSESUB_ALM_STATE_STRUCT GooseSub_Alm_state;  // GooseSub告警状态
    GOOSESUB_ALM_STATE_STRUCT GooseSub_Alm_Bit;    // Bit0-A网 Bit1-B网 GooseSub告警信息
} GOOSESUB_ALL_ALM_INF_STRUCT;

extern GOOSESUB_TESTUNSAME_STRUCT                GooseSub_testunsame;       // 检修不一致
extern ALL_RT_GOOSESUB_DATA_LIB_STRUCT           all_rt_GooseSub_data_lib;  // 实时数据区
extern ALL_RT_GOOSESUB_DATA_LIB_PARAM_BAK_STRUCT all_rt_GooseSub_data_lib_param_bak;
extern GOOSESUB_STORM_STRUCT                     GooseSub_Storm[PII_MAX_GOOSE_SUB_NUM][2];
extern GOOSESUB_RECORD_INF_STRUCT                GooseSub_record_inf;
extern ALL_GOOSESUB_STACK_STRUCT                 all_GooseSub_stack;
extern GOOSESUB_DOUBLE_NET_STRUCT                goosesub_double_net;
extern tGooseSubCfg                              pii_gooseSub[PII_MAX_GOOSE_SUB_NUM];
extern tGOOSESUB_STSQ_STRUCT                     gooseSub_stsq[PII_MAX_GOOSE_SUB_NUM];
extern GOOSESUB_ALL_ALM_INF_STRUCT               GooseSub_All_Alm_inf[PII_MAX_GOOSE_SUB_NUM];  // 检查数据值是否一致
extern GOOSESUB_DATASET_HIS_VALUE_STRUCT         GooseSub_DataSet_His_Value[PII_MAX_GOOSE_SUB_NUM];

void init_GooseSub_param_prog(void);
void GooseSub_to_app_config(void);
void input_GooseSub_ini_from_ccd_main(void);

void Judge_Equ_TestEna_Change_1ms_int(void);
void pii_GooseSub_Break_Cnt_1ms_int(void);
bool pii_EthDecode_Go_main(NET_RAW_PKG_INFO *pInfo);
void pii_DoCmdfillCanBuf_int(void);
void CSDdoQProcess(void);
void pii_Virtual_Do_Comm_CanBuf(void);
void GooseSub_Break_Alm_prog_100ms(void);
void GooseSub_dataSet_Alm_prog(void);
void GooseSub_st_sq_Alm_prog(void);
void GooseSub_net_storm_Alm_prog(void);
void GooseSub_RcvCfgErr_Alm_prog(void);
void GooseSub_Test_unsame_Alm_prog_1s(void);
void add_judge_repeat_GooseSub_delay_1ms(void);
uint8 judge_stsq_logic(uint32                 GooseSub_ID,
                       uint32                 tempSt,
                       uint32                 tempSq,
                       tGooseSubCfg          *Goosesub_cfg,
                       tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq,
                       uint8                  net_port_2,
                       uint8                  tNetNo);

int8 judge_testunsame(uint32                 GooseSub_ID,
                      uint32                 tempSt,
                      uint32                 tempSq,
                      tGooseSubCfg          *Goosesub_cfg,
                      tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq,
                      uint8                  net_port_2);

#endif