#ifndef _EQU_RUN_INF_PROG_H__
#define _EQU_RUN_INF_PROG_H__

// 从底层读装置运行信息的通道序号
#define RT_TX_POWER                   0  // 发送光功率 dbm
#define RT_RX_POWER                   1  // 接收光功率 dbm

#define OPTICPOWROVER_NUMBER          9  // 告警越限次数
// 100M光功率限值 (-20~-14)
#define DELTA_100M_OPTICAL_VAL        1.5
#define OPTICAL_100M_SEND_ALM_LO      -20.0f
#define OPTICAL_100M_SEND_ALM_LO_RET  -19.5f
#define OPTICAL_100M_SEND_ALM_HI      -14.0f
#define OPTICAL_100M_SEND_ALM_HI_RET  -14.5f
//(-31~-14)
#define OPTICAL_100M_REC_ALM_LO_LIMIT -41.0f  // 低限限值
#define OPTICAL_100M_REC_ALM_LO       -31.0f
#define OPTICAL_100M_REC_ALM_LO_RET   -30.0f
#define OPTICAL_100M_REC_ALM_HI       -14.0f
#define OPTICAL_100M_REC_ALM_HI_RET   -15.0f

// GoosePub发布点号
typedef enum
{
    SEND_OPTICAL_POWER_VAL_ID = 0,  // 发送光功率
    REC_OPTICAL_POWER_VAL_ID,       // 接收光功率
    SEND_OPTICAL_POWER_HIGH_ALM,    // 发送光功率越上限
    SEND_OPTICAL_POWER_LOW_ALM,     // 发送光功率越下限
    REC_OPTICAL_POWER_HIGH_ALM,     // 接收光功率越上限
    REC_OPTICAL_POWER_LOW_ALM,      // 接收光功率越下限
    MAX_OPTICAL_POWER_ITEM          // 最大光功率监视项目数
} GOOSEPUB_OPTICAL_POWER_INF_ENUM;

#define OPTICPOWROVER 1  // 3					//光功率越限告警次数

// 光功率越限序号
typedef enum
{
    OPTICAL_ALM_SEND_HI = 0,
    OPTICAL_ALM_SEND_LO,
    OPTICAL_ALM_REC_HI,
    OPTICAL_ALM_REC_LO,
} OPTICAL_POWER_ALM_ENUM;

// 装置运行信息定义
typedef enum
{
    EQU_RUN_INF_5V_VALUE = 0,       // 1主控CPU的5V值
    EQU_RUN_INF_33V_VALUE,          // 2主控CPU的3.3V值
    EQU_RUN_INF_25V_VAULE,          // 3主控CPU的2.5V值
    EQU_RUN_INF_18V_VAULE,          // 4主控CPU的1.8V值
    EQU_RUN_INF_24V_VAULE,          // 5开出的24V值
    EQU_RUN_INF_SLOT_TEMPERATURE_VALUE,  // 6主控板温度值
    EQU_RUN_INF_CORE_TEMPERATURE1_VALUE,  // 7主控CPU核的温度1值
    EQU_RUN_INF_CORE_TEMPERATURE2_VALUE,  // 8主控CPU核的温度2值
	EQU_RUN_INF_FPGA_TEMPERATURE_VALUE,		// 9主控FPGA核的温度值
    MAX_EQU_RUN_INF_NUMBER,
} EQU_RUN_INF_VALUE;
 
typedef struct
{
    uint8 Optical_power_alm_flag;         // 光功率告警标志
    uint8 Optical_power_alm_number;       // 光功率告警次数
    uint8 Optical_power_alm_change_flag;  // 光功率告警改变标志
} EACH_OPTICAL_POWER_ALM_STRUCT;

// 光功率信息
typedef struct
{
    uint8   cfg_flag;                // SWITCH_ON--一配置
    float32 send_optical_power_val;  // 发送光功率
    float32 rec_optical_power_val;   // 接收光功率
    uint8   Send_OpticPowerChg;      // 发送光功率改变标志
    uint8   Rec_OpticPowerChg;       // 接收光功率改变标志

    EACH_OPTICAL_POWER_ALM_STRUCT Optical_power_alm[4];
} EACH_OPTICAL_POWER_INF_STUCT;

// 装置运行状态实时数据库
typedef struct
{
    EACH_EQU_RUN_INF_STRUCT      Equ_run_inf[MAX_EQU_RUN_INF_NUMBER];                                  // 装置运行信息
    EACH_OPTICAL_POWER_INF_STUCT optical_power_inf[MAX_MAIN_CTRL_CPU_NUMBER][MAX_ETH_NETPORT_NUMBER];  // 光功率告警信息
} EQU_RUN_INF_DB_LIB_STRUCT;

#define SETTING_5V_START_DELTA		0.2f			//启动与闭锁的差值
#define	SETTING_5V_LOW				4.45f			//闭锁SV发送的5V定值

//电源电压低闭锁SV发送定值
typedef struct {
	uint8	sv_5v_setting_ok_flag;				//定值正确标志
	uint8	sv_5v_low_number_a;					//电压a低启动次数
	uint8	sv_5v_low_number_b;					//电压b低启动次数
	uint8	sv_5v_low_low_number_a;				//电压a低定值次数
	uint8	sv_5v_low_low_number_b;				//电压b低定值次数
	uint8	sv_12v_low_number;					//电压12V低定值次数

	uint8	sv_5v_low_return_number;			//电压a低返回次数
	uint8	voltage_low_flag;					//5V电压低标志
	float	sv_5v_setting_float_start;			//5V低启动定值
	float	sv_5v_setting_float;				//5V低闭锁定值 设为4.5

}SV_5V_JUDGE_VALUE_STRUCT;

//AD采集顺序 5-1.8V，6-3.3V，7-5V，直接接入AD，没有电阻分压
typedef struct
{
	float32		value_5va;								//A通道5V值
	float32		value_5vb;								//B通道5V值
	float32		value_33va;
	float32		value_33vb;
	float32		value_18va;
	float32		value_18vb;
}CPU_AD_SAMP_VALUE_STRUCT;



extern EQU_RUN_INF_DB_LIB_STRUCT	Equ_Run_Inf_DB_Lib;
extern CPU_AD_SAMP_VALUE_STRUCT		cpu_AD_samp_Value;

void init_Equ_Run_Inf_DB_lib_prog(void);
int8 Read_OpticalPower_main_10s(void);
void init_sv_5v_judge_value(void);
uint8 get_5v_state(void);

#endif