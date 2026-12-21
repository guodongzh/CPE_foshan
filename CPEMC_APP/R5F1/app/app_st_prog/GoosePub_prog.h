#ifndef __GOOSEPUB_PROG_H_
#define __GOOSEPUB_PROG_H_ 1

#define MAX_GS_PUB_MAP_NUM 3  // 同一个点可以由3个GoosePub发布Val、Q、t

// DO插件返校信息点定义
typedef enum
{
    MAIN_CTRL_DO_OUTPUT_STATE = 0,  // 主控CPU控制DO输出
    DO_SLOT_RELAY_STATE,            // DO插件继电器接点状态遥信
    DO_SLOT_LOGIC_STATE,            // DO插件逻辑状态遥信
    MAIN_CTRL_DO_GOOSESUB_STATE,    // DO插件GooseSub状态遥信
    MAX_DO_SLOT_RET_INF_NUMBER      // 个数
} DO_SLOT_RET_INF_ENUM;

// #define MAX_WAIT_DISTATE_TIME			70000				//等待DI插件的信息收集
#define MAX_WAIT_DISTATE_TIME   30000  // 等待DI插件的信息收集

// GoosePub的装置运行信息滞区值
#define AI_SLOT_VAL_EXEC_VLV_20MA    0.02f  // 直流插件滞区值 20mA * 0.1%=0.02
#define AI_SLOT_VAL_EXEC_VLV_5V	    0.005f  // 直流插件滞区值 5V * 0.1%=0.005
#define VALUE_5V_VAL_EXEC_VLV   0.2f  // 主控CPU的5V值
#define VALUE_33V_VAL_EXEC_VLV  0.2f  // 主控CPU的3.3V值
#define VALUE_25V_VAL_EXEC_VLV  0.1f  // 主控CPU的2.5V值
#define VALUE_18V_VAL_EXEC_VLV  0.1f  // 主控CPU的1.8V值
#define VALUE_24V_VAL_EXEC_VLV  0.5f  // 开出的24V值
#define VALUE_TEMP_VAL_EXEC_VLV 1.0f   // 主控CPU的温度值

// GoosePub数据接口
typedef struct
{
    uint16           cfg_flag;
    int32            PubGcbIndex;   // 发布的GoosePub序号
    int32            DatasetIndex;  // 发布的虚端子序号
    tAsn1Datan      *p;
    CCD_SARRD_STRUCT GoosePub_ccd_sAddr;
} TSINGLEGSPUBDATA_STRUCT;

typedef struct
{
    uint16                  cfg_flag;
    uint16                  GsPubMapNum;  // 发布同一个点的序号
    TSINGLEGSPUBDATA_STRUCT SingleGsPubData[MAX_GS_PUB_MAP_NUM];
} GOOSEPUB_DATA_CFG_STRUCT;

#ifdef DI_SLOT_FUNC_RUN
// GoosePub信息
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_DI_Slot_Cfg[MAX_DICPU_NUM][MAX_DI_NUM_IN_BOARD];  // DI遥信插件
#endif

#ifdef OP_SLOT_FUNC_RUN
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_OP_Slot_Cfg[MAX_OPCPU_NUM][MAX_OP_NUM_IN_BOARD];		// OP操作插件
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_ST_Logic_Slot_Cfg[MAX_ST_LOGIC_GROUP_NUMBER][MAX_ST_LOGIC_RESULT_NUMBER];		// 智能终端每个操作插件的逻辑
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_ST_Logic_Total_Slot_Cfg[MAX_ST_LOGIC_RESULT_NUMBER];		// 智能终端合成逻辑
#endif

#ifdef DO_SLOT_FUNC_RUN
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_DO_Slot_Relay_Ret_Cfg[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD]
                                                              [MAX_DO_SLOT_RET_INF_NUMBER];  // DO插件继电器接点返校
#endif
#ifdef AI_SLOT_FUNC_RUN
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_AI_Slot_Cfg[MAX_AICPU_NUM][MAX_AI_NUM_IN_BOARD];  // AI直流输入插件
#endif


extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Gen_Logic_State_Cfg[MAX_EQU_LOGIC_NUMBER];      //装置普通逻辑点
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Gen_Alm_Cfg[MAX_ALARM_ITEM_NUMBER];           // 主控CPU告警
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Run_Ana_inf_Cfg[MAX_EQU_RUN_INF_NUMBER];      // 主控CPU运行信息
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Ver_crc_cfg[MAX_EQU_VER_CRC_NUMBER];          // 主控CPU版本和CCD的CRC
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Optiacl_Power_Inf_cfg[MAX_ETH_NETPORT_NUMBER][MAX_OPTICAL_POWER_ITEM];  // 光功率信息
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Rec_GooseSub_Alm_cfg[PII_MAX_GOOSE_SUB_NUM][GOOSESUB_ALM_COUNT];        // GooseSub告警信息信息
#ifdef	FT3_SUB_FUNC_RUN
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Rec_FT3Sub_Alm_cfg[MAX_FT3_PORT_NUMBER][FT3SUB_ALM_COUNT];  // FT3Sub告警信息信息
#endif
extern GOOSEPUB_DATA_CFG_STRUCT GoosePub_Relay_mms_Virtual_DO_Slot_Cfg[MAX_VIRTUAL_DOCPU_NUMBER][MAX_VIRTUAL_DO_NUM_IN_BORAD];
void init_GoosePub_inf(void);

void input_GoosePub_ini_from_ccd_main(void);
int8 GoosePub_DI_Slot_SingleDiData_From(uint32 sel_soc, uint32 sel_100us, uint32 cpu_ID, uint32 road_ID, uint32 FirstBrdRun);
int8 GoosePub_OP_Slot_SingleDiData_From(uint32 sel_soc, uint32 sel_100us, uint32 cpu_ID, uint32 road_ID, uint32 FirstBrdRun);
int8 GoosePub_Send_int_prog(void);
int8 GoosePub_DO_Ret_From(UTC_TIME utc_time, uint32 cpu_ID, uint32 road_ID, uint32 Item_ID, uint8 new_value_st, uint32 FirstBrdRun);
void input_GoosePub_Common_err_prog(uint32 err_ID);
int8 input_AI_Slot_GoosePub_int_100ms(void);
int8 input_Equ_inf_Run_GoosePub_int_100ms(void);
int8 input_Eth_Optical_Power_GoosePub_int_100ms(uint8 FirstBrdRun);
int8 input_GooseSub_Alm_GoosePub_int_100ms(uint8 FirstBrdRun);
int8 input_FT3Sub_Alm_GoosePub_int_100ms(uint8 FirstBrdRun);
int8 GoosePub_Equ_Alm_From(uint32 CfgNo, uint32 FirstRun);
int8 GoosePub_data_config_Virtual_DO_Relay_Slot(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID);
int8 GoosePub_Relay_MMS_Virtual_DO_SLot_From(uint32 cpu_ID, uint32 road_ID, uint8 new_value_st, uint32 FirstBrdRun);
int8 GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(GOOSEPUB_DATA_CFG_STRUCT *pGsPubData, uint8 value_uint8, uint8 FirstBrdRun);
void judge_ALL_DIO_Rec_finish_1s(void);
int8 GoosePub_Equ_Logic_state_From(uint32 CfgNo, uint32 FirstRun);
void input_GoosePub_Common_change_prog(void);
#endif