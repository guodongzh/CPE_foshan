#include "must_all_include.h"

EQU_FUNC_DEFINE_SHARE_STRUCT sharecfg_equ_func_define;
const int8 ShareCfg_MUST_EQU_FUNC_NAME[MAX_EXTERN_FUNC_ITEM][MAX_EXTERN_FUNC_NAME_NUMBER] = {
    "Scan_ACore_Inet_UnicastPkt",                 //1 扫描A核内网单播报文
    "Scada_RPMessage_Func_Run",                  //2 R核与A核之间的遥调、遥控、SOE RPMessage功能总开关
    "Pscode_Func_Run",                            //3 R5F0~R5F3可视化底层功能运行期总开关
};

EQU_FUNC_DEFINE_STRUCT equ_func_define;

const int8 MUST_EQU_FUNC_NAME[MAX_EXTERN_FUNC_ITEM][MAX_EXTERN_FUNC_NAME_NUMBER] = {

    "not_judge_ccd_crc_same_func",               // 1 不判CCD的CRC是否一致功能
    "OpticPower_Alm_flag",                       // 2 光功率告警功能
//智能终端
//Goose
    "appid_Mac_invalid_judge_flag",              // 3 APPID和MAC有效性判断退出
    "GoosePub_Only_FiveSpace_flag",              // 4 Goose心跳发送仅5个间隔
    "ST_GooseSub_reset_Double_OK_run_flag",      // 5 Goose订阅重启，需双帧确认
    "St_Sq_Normal_flag",                         // 6 StSq按标准(最高位为符号位)解析
    "GooseSub_Check_not_same_only_flag",         // 7 Goose检修不一致逻辑:发布方检修+装置不检修 用于保护装置的检修不一致逻辑
   
	"GooseSub_break_clear_Check_not_same_flag",		// 8 Goose断链后清Goose检修不一致功能
    "GooseSub_break_clear_DO_state_flag" ,			// 9 Goose断链后清经启动DO插件的状态
	"GooseSub_Check_not_same_clear_DO_state_flag" , // 10 Goose检修不一致清经启动DO插件的状态
	"GooseSub_break_st_sq_double_logic_flag"	,	// 11 GoSub断链、检修不一致、风暴STSQ按双网逻辑
	"Net_Storm_Filter_Func_run_flag",				// 12 抗网络风暴功能投入
//DIO    
    "yaoxin_power_lost_lock_check_state",        // 13 遥信电源丢失瞬间保持检修状态
    "DO_Slot_Cmp_Mctrl_DO_State_Same_run_flag",  // 14 比较主控和DO接点状态一致投入
    "Do_Slot_Logic_State_LongTime_On_run_flag",  // 15 DO插件监视长期闭合功能投入，只针对瞬动接点
//MU
	"Mu_time_keep_10min_run_flag",               // 16 具有10分钟守时能力
	"Mu_SVPUB_Monitor_FT3Sub_run_flag",			 //17 VPub监视FT3Sub订阅输入
	"Time_manage_run_flag",						 //18 对时管理功能投入
};

void equ_func_define_RXHK601(void)
{
    equ_func_define.GoosePub_Only_FiveSpace_flag = SWITCH_ON;			// 4 发送时间为2，2，4，8，16，5000，5000
	equ_func_define.GooseSub_break_clear_Check_not_same_flag = SWITCH_ON;	//8 断链后清Goose检修不一致功能
	equ_func_define.GooseSub_break_clear_DO_state_flag=SWITCH_ON;        // 9 断链后清经启动DO插件的状态
	equ_func_define.GooseSub_Check_not_same_clear_DO_state_flag=SWITCH_ON;		// 10 GoSub检修不一致清经启动DO插件的状态
	equ_func_define.Net_Storm_Filter_Func_run_flag = SWITCH_ON;			// 12 抗网络风暴功能投入

#ifdef	KAIPU_TEST_MODE
	equ_func_define.St_Sq_Normal_flag =SWITCH_ON;						 // 6 StSq按标准(最高位为符号位)解析投入
	equ_func_define.Time_manage_run_flag=SWITCH_ON;
#else
    equ_func_define.DO_Slot_Cmp_Mctrl_DO_State_Same_run_flag=SWITCH_ON;     // 14 比较主控和DO接点状态一致投入
    equ_func_define.Do_Slot_Logic_State_LongTime_On_run_flag=SWITCH_ON;  // 15 DO插件监视长期闭合功能投入，只针对瞬动接点
#endif

#ifdef	GETH_SV_PUB_FUNC_RUN
	equ_func_define.Mu_time_keep_10min_run_flag = SWITCH_ON;               // 16 具有10分钟守时能力
#endif

#ifdef	FT3_SUB_FUNC_RUN
	equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag = SWITCH_ON;			//17 FT3Sub监视FT3Sub订阅输入
#endif

}

// 根据G1.cfg的特殊功能配置，初始化本装置的特殊定义功能
void init_equ_func_define_main(void)
{
    if (Equ_G1_cfg_inf.DevType_Code == 1)
    {
        equ_func_define_RXHK601();
    }
}
