/*
 *FileName:			equ_func_define.h
 *Programmer(s):
 *Data:				2026-9-1
 *Description:
 *
 */

#ifndef _EQU_FUNC_DEFINE_H_
#define _EQU_FUNC_DEFINE_H_         1

#define MAX_EXTERN_FUNC_ITEM        32  // 扩展功能最大项数
#define MAX_EXTERN_FUNC_NAME_NUMBER 64  // 扩展功能最大字符个数

// 装置各种必须功能定义，SWITCH_ON--投运，其它不投运
typedef struct
{
    uint8 not_judge_ccd_crc_same_func;               // 1 不判CCD的CRC是否一致功能投入
    uint8 OpticPower_Alm_flag;                       // 2 光功率告警功能投入
//Goose
    uint8 appid_Mac_invalid_judge_flag;              // 3 APPID和MAC有效性判断退出，SWITCH_ON--退出
    uint8 GoosePub_Only_FiveSpace_flag;              // 4 Goose心跳发送仅5个间隔投入
    uint8 ST_GooseSub_reset_Double_OK_run_flag;      // 5 Goose订阅重启需双帧确认投入
    uint8 St_Sq_Normal_flag;                         // 6 StSq按标准(最高位为符号位)解析投入
    uint8 GooseSub_Check_not_same_only_flag;         // 7 检修不一致逻辑:发布方检修+装置不检修投入
    uint8 GooseSub_break_clear_Check_not_same_flag;  // 8  GoSub断链后清GoSub检修不一致功能投入
    uint8 GooseSub_break_clear_DO_state_flag;        // 9 GoSub断链后清经启动DO插件的状态
	uint8 GooseSub_Check_not_same_clear_DO_state_flag;	// 10 GoSub检修不一致清经启动DO插件的状态
	uint8 GooseSub_break_st_sq_double_logic_flag;		// 11 GoSub断链检修不一致风暴stsq按双网逻辑
	uint8 Net_Storm_Filter_Func_run_flag;				// 12 抗网络风暴功能投入
//DIO
    uint8 yaoxin_power_lost_lock_check_state;        // 13 遥信电源丢失瞬间保持检修状态投入 
    uint8 DO_Slot_Cmp_Mctrl_DO_State_Same_run_flag;  // 14 比较主控和DO接点状态一致投入
    uint8 Do_Slot_Logic_State_LongTime_On_run_flag;  // 15 DO插件监视长期闭合功能投入，只针对瞬动接点
//合并单元功能
    uint8   Mu_time_keep_10min_run_flag;               // 16 具有10分钟守时能力投入
	uint8	Mu_SVPUB_Monitor_FT3Sub_run_flag;		  // 17  FT3Sub监视FT3Sub订阅输入
	uint8	Time_manage_run_flag;						//18 对时管理功能
} EQU_FUNC_DEFINE_STRUCT;

// ShareCfg配置文件功能定义，SWITCH_ON--投运，其它不投运
typedef struct
{
    uint8 Scan_ACore_Inet_UnicastPkt;             // 1 扫描A核内网单播报文功能投入
    uint8 Scada_RPMessage_Func_Run;              // 2 R核与A核之间的遥调、遥控、SOE RPMessage功能总开关
    uint8 Pscode_Func_Run;                       // 3 R5F0~R5F3可视化底层功能运行期总开关
} EQU_FUNC_DEFINE_SHARE_STRUCT;


extern EQU_FUNC_DEFINE_SHARE_STRUCT sharecfg_equ_func_define;
extern EQU_FUNC_DEFINE_STRUCT equ_func_define;
extern const int8             MUST_EQU_FUNC_NAME[MAX_EXTERN_FUNC_ITEM][MAX_EXTERN_FUNC_NAME_NUMBER];
extern const int8             ShareCfg_MUST_EQU_FUNC_NAME[MAX_EXTERN_FUNC_ITEM][MAX_EXTERN_FUNC_NAME_NUMBER];



void	init_equ_special_func_define(void);
void   init_equ_func_define_main(void);

/*---------------------------------------------------------------------------*/
#endif /* _EQU_FUNC_DEFINE_H_ */
