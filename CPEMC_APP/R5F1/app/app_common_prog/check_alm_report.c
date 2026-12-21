#include "must_all_include.h"
#ifndef	WINNT
#include "platform_comm_pwr_stat.h"
#endif

// #####################################################################################
//			告警字符串定义
// #####################################################################################

const int8 Alm_Inf_String[MAX_ALARM_ITEM_NUMBER + 1][MAX_ALARM_LENGTH] = {
    "装置故障",        //	0 装置故障告警
    "运行异常",        // 1 运行异常告警
// 定值文件类（2~19)
    "CCD文件出错",     // 2 CCD文件出错
    "配置文件出错",    // 3 配置文件出错
    "定值出错",        // 4 定值出错
    "其它出错",        // 5 其它出错
    "CCD的CRC不一致",  // 6 CCD的CRC不一致
    "主控CPU重启",     // 7 主控CPU重启
    "自检出错重启",		// 8 自检出错申请重启
    "",                // 9 备用
    "",                // 10 备用
    "",                // 11 备用
    "",                // 12 备用
    "",                // 13 备用
    "",                // 14 备用
    "",                // 15 备用
    "",                // 16 备用
    "",                // 17 备用
    "",                // 18 备用
    "",                // 19 备用
// 装置内部告警类
    "CAN网发送阻塞",  // 20 CAN网发送阻塞
    "CAN0单网断链",     // 21 CAN0单网CPU通讯中断
    "CAN1单网断链",     // 22 CAN1单网CPU通讯中断
    "CAN01双网断链",     // 22 CAN01双网CPU通讯中断
    "CAN2网断链",     // 24 CAN2网CPU通讯中断
    "光功率告警",     // 25 光功率告警
    "装置AD故障",     // 26 装置AD故障
    "",               // 27 备用
    "",               // 28 备用
    "",               // 29 备用
    "",               // 30 备用
    "",               // 31 备用
    "",               // 32 备用
    "",               // 33 备用
    "",               // 34 备用
    "",               // 35 备用
    "",               // 36 备用
    "",               // 37 备用
    "",               // 38 备用
    "",               // 39 备用
    // 插件类(40~49)
    "DIO插件告警",      // 40 DIO插件告警
    "DIO插件单网断链",  // 41 DIO插件单网断链
    "DIO插件断链",      // 42 DIO插件断链
    "DIO槽位异常",      // 43 DIO插件位置异常,带启动DI、经启动DO
    "IO板卡重启",       // 44 IO板卡重启
    "收控保或MMS断链",  // 45 接收控保主机和MMS断链
    "发控保或MMS阻塞",  // 46 发送给控保主机和MMS报文阻塞
    "",                 // 47 备用
    "",                 // 48 备用
    "",                 // 49 备用
    "",                 // 50 备用
    "",                 // 51 备用
    "",                 // 52 备用
    "",                 // 53 备用
    "",                 // 54 备用
    "DO开出逻辑异常",   // 55 DO主控状态与DO的逻辑状态不一致
    "DO开出接点异常",   // 56 DO主控状态与DO的继电器接点状态不一致
    "DO开出闭合异常",   // 57 DO的瞬动接点长期闭合
    "QD继电器闭合异常",   // 58 QD继电器长期闭合
    "GoSub和GoSubQD不一致",   // 59 GooseSub和GooseSub启动状态不一致
    "DI启动逻辑异常",   // 60 主控状态与DI启动逻辑状态不一致
    "DI启动接点异常",                 // 61 主控状态与DI启动接点状态不一致
    "控保输出不一致",                 // 62 控保主机与GOOSEPub的DO不一致
    "",                 // 63 备用
    "",                 // 64 备用
    "",                 // 65 备用
    "",                 // 66 备用
    "",                 // 67 备用
    "",                 // 68 备用
    "",                 // 69 备用
    // 运行类告警（70~99）
    "GOOSE总告警",   // 70 GOOSE总告警
    "SV总告警",      // 71 SV总告警
    "装置检修",      // 72 装置检修
    "对时异常",      // 73 对时异常
    "MU同步异常",    // 74 MU同步异常
    "遥信失电",      // 75 遥信失电
    "操作电源消失",  // 76 操作电源消失
    "控制回路断线",  // 77 控制回路断线
    "检修不一致总",  // 78 检修不一致总（SVSub+GooseSub)
    "配置参数更新",  // 79 配置参数更新
    "本套电源失电",	 // 80 本套电源失电
    "另套IO单元告警",// 81 另套IO单元告警
    "",              // 82 备用
    "",              // 83 备用
    "",              // 84 备用
    "",              // 85 备用
    "",              // 86 备用
    "",              // 87 备用
    "",              // 88 备用
    "",              // 89 备用
    "",              // 90 备用
    "",              // 91 备用
    "",              // 92 备用
    "",              // 93 备用
    "",              // 94 备用
    "",              // 95 备用
    "",              // 96 备用
    "",              // 97 备用
    "",              // 98 备用
 // 运行通讯类（99~120）
    "GoSub告警总",              // 99 GooseSub告警总
    "GoSub断链总",          // 100 GooseSub断链总
    "GoSub接收配置异常",    // 101 GooseSub接收配置异常
    "GoSub接收数据出错",    // 102 GooseSub接收数据出错
    "GoSub的STSQ长期异常",  // 103 GooseSub的STSQ长期异常
    "GoSub的网络风暴",      // 104 GooseSub的网络风暴
    "GoSub检修不一致",      // 105 GooseSub 检修不一致
    "GoSub的出错计数异常",  // 106 GooseSub出错计数异常
    "GoPub的出错计数异常",  // 107 GoosePub出错计数异常
    "",                     // 108 备用
    "",                     // 109 备用
    "GoSub启动模块断链",    // 110 GooseSub启动模块断链
    "GoSub启动检修不一致",  // 111 GooseSub启动模块检修不一致
    "",						// 112 备用
    "",						// 113 备用
    "",							// 114 备用
    "FT3告警总",				// 115 FT3告警总
    "FT3PUB异常告警",			// 116 FT3PUB异常告警
    "FT3SUB告警总",              //117 FT3SUB告警总
    "FT3SUB断链告警总",              // 118 FT3SUB断链告警总
    "FT3SUB报文异常总",				// 119 FT3SUB报文异常总
    "",								// 120 备用
    "",								// 121 备用
    "",								// 122 备用
    "",								// 123 备用
    "",								// 124 备用
    "千兆SV发送告警总",				// 125 千兆SV发送告警总
    "",								// 126 备用
    "",								// 127 备用
    "",								// 128 备用
    "",								// 129 备用

//对时管理
	"对时管理源错误",				// 130 对时信号管理源信号错误
	"对时管理服务错误",				// 131 对时信号管理服务错误
	"对时管理秒跳变",				// 132 对时信号管理秒跳变
	"接收时标虚遥信",				//	133	接收时标虚遥信
	"发送时标虚遥信",				//134 发送时标虚遥信

    "",								// 135 备用
    "",								// 136 备用
    "",								// 137 备用
    "",								// 138 备用
    "",								// 139 备用
    "",								// 140 备用


    // 开普模拟篡改异常，编号必须与check_alm_report.h一致。
    "程序区篡改重启", // 141 开普模拟篡改重启
    "常数区篡改重启", // 142 开普模拟篡改重启
    "G1配置区篡改重启", // 143 开普模拟篡改重启
    "GoSub配置篡改重启", // 144 开普模拟篡改重启
    "SV配置区篡改重启", // 145 开普模拟篡改重启
    "定值区篡改重启", // 146 开普模拟篡改重启

    "",								// 147 备用
    "",								// 148 备用
    "",								// 149 备用
    "",								// 150 备用

    // 真实自检和CPU同步异常，编号必须与check_alm_report.h一致。
    "初始化程序校验错重启", // 151 初始化程序校验错重启
    "程序校验错重启", // 152 程序校验错重启
    "常数校验错重启", // 153 常数校验错重启
    "定值校验错重启", // 154 定值校验错重启
    "G1配置校验错重启", // 155 G1.cfg配置文件校验出错
    "SV配置校验错重启", // 156 SV来源配置校验出错
    "GoSub配置校验错重启", // 157 GooseSub配置校验错重启
    "GoPub配置校验错重启", // 158 GoosePub配置校验错重启
    "可选功能校验错重启", // 159 equ_func_define配置校验出错
    "共享功能校验错重启", // 160 sharecfg_equ_func_define配置校验出错
    "Data Abort重启", // 161 Data Abort重启
    "Prefetch Abort重启", // 162 Prefetch Abort重启
    "Undefined异常重启", // 163 Undefined异常重启
    "SVC异常重启", // 164 SVC异常重启

};



// ##########################################################################################

ALL_EQU_LOGIC_INF_STRUCT	all_Equ_Logic_inf;

ALL_RESETCMD_FLAG_STRUCT all_resetcmd_flag;


uint8 DevAlmState[MAX_ALARM_ITEM_NUMBER + 1];
uint8 DevAlmStateChg[MAX_ALARM_ITEM_NUMBER + 1];

void SmartDev_judge_slot_can_heart_break_1s(void);
void refresh_alarm_report(void);
void refresh_alarm_report_delay(void);
void set_Equ_Rst_int_prog(uint32 Equ_Rst_ID);

void init_equ_alarm_prog(void)
{
    memset(DevAlmState, 0, sizeof(DevAlmState));
    memset(DevAlmStateChg, 0, sizeof(DevAlmStateChg));
    memset(&all_resetcmd_flag, 0, sizeof(all_resetcmd_flag));
	memset(&all_Equ_Logic_inf,0,sizeof(all_Equ_Logic_inf));
}

// ######################################################
//电源板继电器操作程序区
// ########################################################
//装置异常告警继电器操作
//relay_state--继电器状态 SWITCH_ON--闭合 ，其它打开
void Operate_Power_Equ_Alarm_Relay_prog(uint32	relay_state)
{
	if(relay_state==SWITCH_ON)
	{
		pwr_warning(EQU_ALARM_RELAY_ID,1);
	}
	else
	{
		pwr_warning(EQU_ALARM_RELAY_ID,0);
	}

}

//运行告警继电器操作
//relay_state--继电器状态 SWITCH_ON--闭合 ，其它打开
void Operate_Power_Run_Alarm_Relay_prog(uint32	relay_state)
{
	if(relay_state==SWITCH_ON)
	{
		pwr_warning(RUN_ALARM_RELAY_ID,1);
	}
	else
	{
		pwr_warning(RUN_ALARM_RELAY_ID,0);
	}

}

// 根据配置文件[Alm_Cfg],判断运行异常和装置故障状态和告警总状态
void judge_alm_Equ_run_state(void)
{
    EACH_ALM_G1_CFG_INF_STRUCT *p_each_Alm_G1_cfg_inf;
    uint32                      loop_alm;
    uint32                      Equ_alm_state;
    uint32                      run_alm_state;
    uint32                      all_alm_state;

    Equ_alm_state = 0;
    run_alm_state = 0;
    all_alm_state = 0;

    for (loop_alm = 0; loop_alm < MAX_ALARM_ITEM_NUMBER; loop_alm++)
    {
        p_each_Alm_G1_cfg_inf = &Equ_G1_cfg_inf.Alm_G1_cfg_inf[loop_alm];
        if (DevAlmState[loop_alm] == SWITCH_ON)
        {
			if(FILE_EQU_RESTART_OK==loop_alm){			//装置重启不包含在内
				continue;
			}
            all_alm_state = SWITCH_ON;
            if (p_each_Alm_G1_cfg_inf->cfg_flag != SWITCH_ON)
            {  // 没有配置
                continue;
            }
            if (p_each_Alm_G1_cfg_inf->equ_err_led_flag == SWITCH_ON)
            {  // 点装置故障灯
                Equ_alm_state = SWITCH_ON;
            }
            if (p_each_Alm_G1_cfg_inf->run_alm_led_flag == SWITCH_ON)
            {  // 点运行异常灯
                run_alm_state = SWITCH_ON;
            }
        }
    }

    if (all_alm_state == SWITCH_ON)
    {  // 告警库总置位
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ALM_LIB_ALL);
    }
    else
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_ALM_LIB_ALL);
    }

    if (Equ_alm_state == SWITCH_ON)
    {  // 装置告警
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_EQU_ERROR);
		if(DevAlmState[ALL_EQU_ALM]!=SWITCH_ON){
			DevAlmStateChg[ALL_EQU_ALM]=SWITCH_ON;
			Operate_Power_Equ_Alarm_Relay_prog(SWITCH_ON);		//点装置异常灯

		}
        DevAlmState[ALL_EQU_ALM] = SWITCH_ON;
    }
    else
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_EQU_ERROR);
		if(DevAlmState[ALL_EQU_ALM]!=0){
			DevAlmStateChg[ALL_EQU_ALM]=SWITCH_ON;
			Operate_Power_Equ_Alarm_Relay_prog(0);			//灭装置异常灯

		}
        DevAlmState[ALL_EQU_ALM] = 0;
    }

    if (run_alm_state == SWITCH_ON)
    {  // 运行异常
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_RUN_ALM);
		if(DevAlmState[ALL_RUN_ALM]!=SWITCH_ON){
			DevAlmStateChg[ALL_RUN_ALM]=SWITCH_ON;
			Operate_Power_Run_Alarm_Relay_prog(SWITCH_ON);		//点运行告警继电器
		}
		DevAlmState[ALL_RUN_ALM] = SWITCH_ON;
    }
    else
    {
		if(DevAlmState[ALL_RUN_ALM]!=0){
			DevAlmStateChg[ALL_RUN_ALM]=SWITCH_ON;
			Operate_Power_Run_Alarm_Relay_prog(0);				//灭运行告警继电器
		}
        tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_RUN_ALM);
        DevAlmState[ALL_RUN_ALM] = 0;
    }
}

// 分时判所有告警主程序
void Judge_All_Alm_main_100ms(void)
{
    static uint32 Alm_task_ID = 0;
#ifdef	AD_SAMP_FUNC_RUN
	judge_AD_Err_Alm_prog_100ms();
#endif

#ifdef	FT3_SUB_FUNC_RUN
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//有FT3Sub回拉功能才有告警监视
	{
		judge_FT3Sub_Alm_main_prog_100ms();
	}
#endif

#ifdef	GETH_SV_PUB_FUNC_RUN
	judge_Geth_SVPub_Alm_prog_100ms();					//千兆以太网SVPub告警
	
#endif

#ifdef	GOOSESUB_FUNC_RUN
    GooseSub_Break_Alm_prog_100ms();  // GooseSub断链
#endif

    switch (Alm_task_ID)
    {
    case 0:
        refresh_alarm_report();
        refresh_alarm_report_delay();
        judge_alm_Equ_run_state();  // 判断总的告警状态
        break;
    case 1:
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
        SmartDev_judge_slot_can_heart_break_1s();  // 判断各插件的心跳报文是否断链
#endif

#ifdef	MMI_SLOT_FUNC_RUN
		check_MMI_alm_break_1s();				//
#endif

#ifdef RELAY_MMS_FUNC_RUN
        judge_relay_mms_net_break_1s();  // 判断控保主机和MMS断链
#endif
        break;

#ifdef GOOSESUB_FUNC_RUN
    case 2:
        GooseSub_dataSet_Alm_prog();  // 判断GooseSub数据集是否出错
        break;
    case 3:
        GooseSub_st_sq_Alm_prog();  // 判断St、Sq是否异常
        break;
    case 4:
        GooseSub_net_storm_Alm_prog();  // 判断网络风暴
        break;
    case 5:
        GooseSub_RcvCfgErr_Alm_prog();  // 判断接收配置文件错
        break;
    case 6:
        GooseSub_Test_unsame_Alm_prog_1s();  // 检修不一致
        break;
#endif

#if ((defined GOOSESUB_FUNC_RUN) && (defined DO_SLOT_FUNC_RUN))
    case 7:
        GooseSub_Test_unsame_Alm_prog_qd();  // GooseSub启动程序GooseSub检修不一致
        break;
    case 8:
        GooseSub_Break_Alm_prog_qd();  // GooseSub启动程序GooseSub断链
        break;
#endif
    default:
        break;
    }

    Alm_task_ID++;
    if (Alm_task_ID >= 10)
    {
        Alm_task_ID = 0;
    }
}

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
// 判断各插件的全遥信报文(心跳报文)没有收到
void SmartDev_judge_slot_can_heart_break_1s(void)
{

	DIO_lib_judge_slot_can_heart_break_1s();				//调取DIO插件告警
//将DIO库的告警信息填入到智能终端的Equ_alarm_state_flag中

// DIO插件告警
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_DIO_SLOT_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_DIO_SLOT_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_DIO_SLOT_ALM);
	}
//DI插件异常
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_DI_SLOT_ERR_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_DI_SLOT_ERR_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_DI_SLOT_ERR_ALM);
	}
//DO插件异常
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_DO_SLOT_ERR_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_DO_SLOT_ERR_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_DO_SLOT_ERR_ALM);
	}
//AI插件异常
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_AI_SLOT_ERR_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_AI_SLOT_ERR_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_AI_SLOT_ERR_ALM);
	}
//OP插件异常
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_OP_SLOT_ERR_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_OP_SLOT_ERR_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_OP_SLOT_ERR_ALM);
	}

// 启动DI插件位置异常
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR);
	}
// 外部启动DO插件位置异常
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR);
	}
// Can0单网断链
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM);
	}
// Can1单网断链
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM);
	}
// Can01双网断链
	if((DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag & (1<<DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM))!=0)
	{
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM);
	}
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM);
	}

//将DIO库的告警DevAlmState_DIO_lib填写DevAlmState 和DevAlmStateChg
//操作电源消失
	DevAlmState[RUN_CZDY_LOST_POWER]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER]==SWITCH_ON){
		DevAlmStateChg[RUN_CZDY_LOST_POWER]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER]=0;
	}
//控制回路断线
	DevAlmState[RUN_CONTROL_CIRCUIT_BREAK_ALM]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM]==SWITCH_ON){
		DevAlmStateChg[RUN_CONTROL_CIRCUIT_BREAK_ALM]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM]=0;
	}


// CAN0单网CPU通讯中断
	DevAlmState[EQU_CAN0_SINGLE_BREAK_ALM]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM]==SWITCH_ON){
		DevAlmStateChg[EQU_CAN0_SINGLE_BREAK_ALM]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM]=0;
	}
// CAN1单网CPU通讯中断
	DevAlmState[EQU_CAN1_SINGLE_BREAK_ALM]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM]==SWITCH_ON){
		DevAlmStateChg[EQU_CAN1_SINGLE_BREAK_ALM]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM]=0;
	}
//CAN0、CAN1双网通讯中断
	DevAlmState[EQU_CAN01_DOUBLE_BREAK_ALM]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM]==SWITCH_ON){
		DevAlmStateChg[EQU_CAN01_DOUBLE_BREAK_ALM]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM]=0;
	}
// DIO插件告警
	DevAlmState[SLOT_DIO_SLOT_ALM]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM]==SWITCH_ON){
		DevAlmStateChg[SLOT_DIO_SLOT_ALM]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM]=0;
	}
 // DIO插件单网断链
	DevAlmState[SLOT_DIO_SLOT_SINGLE_CAN_BREAK]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK]==SWITCH_ON){
		DevAlmStateChg[SLOT_DIO_SLOT_SINGLE_CAN_BREAK]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK]=0;
	}
// DIO插件断链
	DevAlmState[SLOT_DIO_SLOT_ALL_BREAK]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK]==SWITCH_ON){
		DevAlmStateChg[SLOT_DIO_SLOT_ALL_BREAK]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK]=0;
	}
// DIO插件位置异常,带启动DI、经启动DO
	DevAlmState[SLOT_DIO_SLOT_LOCATE_ERR]=DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR];
	if(DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR]==SWITCH_ON){
		DevAlmStateChg[SLOT_DIO_SLOT_LOCATE_ERR]=SWITCH_ON;
		DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR]=0;
	}


//置逻辑插件异常
	if(tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_LOGIC_FUNC_ALM]!=0){
		tools_monitor_run_inf.base.st_alarm_state_flag |= (1<<ST_RUN_ALARM_LOGIC_FUNC_ALM);
	}
	else{
		tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1<<ST_RUN_ALARM_LOGIC_FUNC_ALM);
	}
	tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_LOGIC_FUNC_ALM]=0;
}
#endif

// 填写无参数的告警报文
void input_no_param_alarm_report(uint8 alm_ID, uint8 alm_state)
{
    INPUT_ALM_REPORT_INF_STRUCT Alm_Report_inf;
    int8                        param[50];

    Alm_Report_inf.Alm_ID        = alm_ID;     // 告警序号
    Alm_Report_inf.Alm_new_state = alm_state;  // 告警状态
    param[0]                     = 0;          // 没有参数
    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
}

// 刷新告警报告
void refresh_alarm_report(void)
{

    if(all_self_check_self_sum_inf.self_check_alarm_state_flag!=0)
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |=(1<<EQU_ALARM_SELF_CHECK_ITEM_ALM);        //自检项告警
    }
    else{
        tools_monitor_run_inf.base.Equ_alarm_state_flag &=~(1<<EQU_ALARM_SELF_CHECK_ITEM_ALM);        //自检项告警
    }

    // 判断CCD文件出错告警
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_ST_FILE_CCD_ERROR)) != 0)
    {
        if (DevAlmState[FILE_CCD_ERR_ALM] != SWITCH_ON)
        {  // CCD出错以前没有告警
            DevAlmState[FILE_CCD_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[FILE_CCD_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(FILE_CCD_ERR_ALM, 1);
        }
    }

    // 判断G1.CFG文件出错告警
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_ST_FILE_CFG_ERROR)) != 0)
    {
        if (DevAlmState[FILE_G1_CFG_ERR_ALM] != SWITCH_ON)
        {  // CCD出错以前没有告警
            DevAlmState[FILE_G1_CFG_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[FILE_G1_CFG_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(FILE_G1_CFG_ERR_ALM, 1);
        }
    }
    // 定值出错
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_ST_SETTING_ERR_ALM)) != 0)
    {
        if (DevAlmState[FILE_SETTING_VALUE_ERR_ALM] != SWITCH_ON)
        {  // CCD出错以前没有告警
            DevAlmState[FILE_SETTING_VALUE_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[FILE_SETTING_VALUE_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(FILE_SETTING_VALUE_ERR_ALM, 1);
        }
    }

    // 其它出错信息
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_ST_OTHER_ERR_ALM)) != 0)
    {
        if (DevAlmState[FILE_OTHER_ERR_ALM] != SWITCH_ON)
        {  // CCD出错以前没有告警
            DevAlmState[FILE_OTHER_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[FILE_OTHER_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(FILE_OTHER_ERR_ALM, 1);
        }
    }

    // CCD的CRC不一致告警
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_CCD_NOT_SAME_ERROR)) != 0)
    {
        if (DevAlmState[FILE_CCD_NOT_SAME_ALM] != SWITCH_ON)
        {  // CCD出错以前没有告警
            DevAlmState[FILE_CCD_NOT_SAME_ALM]    = SWITCH_ON;
            DevAlmStateChg[FILE_CCD_NOT_SAME_ALM] = SWITCH_ON;
            input_no_param_alarm_report(FILE_CCD_NOT_SAME_ALM, 1);
        }
    }

   // 装置检修
    if (GooseSub_testunsame.Equ_TestEna == SWITCH_ON)
    {
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_EQU_TEST_STATE);
        if (DevAlmState[RUN_EQU_CHECK_ALM] != SWITCH_ON)
        {
            DevAlmState[RUN_EQU_CHECK_ALM]    = SWITCH_ON;
            DevAlmStateChg[RUN_EQU_CHECK_ALM] = SWITCH_ON;
            input_no_param_alarm_report(RUN_EQU_CHECK_ALM, 1);
        }
    }
    else
    {
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_EQU_TEST_STATE);
        if (DevAlmState[RUN_EQU_CHECK_ALM] == SWITCH_ON)
        {
            DevAlmState[RUN_EQU_CHECK_ALM]    = 0;
            DevAlmStateChg[RUN_EQU_CHECK_ALM] = SWITCH_ON;
            input_no_param_alarm_report(RUN_EQU_CHECK_ALM, 0);
        }
    }

	if(task_time.start_time<20)				//对时逻辑12秒，20秒后再判同步逻辑
	{
		return;
	}

//同步信号异常
   if ((gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState & (IRIGB_SYNC_FPGA_FOLLOW_STATE | IRIGB_SYNC_KEEP_STATE)) != 0)	//为同步或守时状态
   {
	    tools_monitor_run_inf.base.mu_alarm_state_flag &= (~(1 << MU_RUN_ALARM_TIME_SYNC_ERR));
        if (DevAlmState[RUN_MU_SYNC_ERR_ALM] == SWITCH_ON)
        {
            DevAlmState[RUN_MU_SYNC_ERR_ALM]    = 0;
            DevAlmStateChg[RUN_MU_SYNC_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(RUN_MU_SYNC_ERR_ALM, 0);
        }
    }
    else
    {
        tools_monitor_run_inf.base.mu_alarm_state_flag |= (1 << MU_RUN_ALARM_TIME_SYNC_ERR);
        if (DevAlmState[RUN_MU_SYNC_ERR_ALM] != SWITCH_ON)
        {
            DevAlmState[RUN_MU_SYNC_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[RUN_MU_SYNC_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(RUN_MU_SYNC_ERR_ALM, 1);
        }
    }


// 对时信号异常
    if ((gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState & IRIGB_SYNC_SRC_OK) == IRIGB_SYNC_SRC_OK)
    {  // 对时正常
        tools_monitor_run_inf.base.st_alarm_state_flag &= (~(1 << ST_RUN_ALARM_TIME_SYNC_SINGLE_ERR));
        if (DevAlmState[RUN_TIMESYNC_ERR_ALM] == SWITCH_ON)
        {
            DevAlmState[RUN_TIMESYNC_ERR_ALM]    = 0;
            DevAlmStateChg[RUN_TIMESYNC_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(RUN_TIMESYNC_ERR_ALM, 0);
        }
    }
    else
    {
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_TIME_SYNC_SINGLE_ERR);
        if (DevAlmState[RUN_TIMESYNC_ERR_ALM] != SWITCH_ON)
        {
            DevAlmState[RUN_TIMESYNC_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[RUN_TIMESYNC_ERR_ALM] = SWITCH_ON;
            input_no_param_alarm_report(RUN_TIMESYNC_ERR_ALM, 1);
        }
    }
#ifdef GETH_SV_PUB_FUNC_RUN
	judge_SVPub_no_Sync_alm_100ms();			//判断SVPub失步告警
#endif

}

// 上电延时刷新告警报告
void refresh_alarm_report_delay(void)
{
uint32	Other_Equ_alm_flag;
uint32	Power_alm_flag;
uint8	Power_state;
uint8   Power_ext;


// 遥信失电
    if ((tools_monitor_run_inf.base.st_alarm_state_flag & (1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM)) != 0)
    {
        if ((tools_monitor_run_inf.base.st_alarm_state_flag_bak & (1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM)) == 0)
        {
            tools_monitor_run_inf.base.st_alarm_state_flag_bak |= (1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM);
            DevAlmState[RUN_YAOXIN_LOST_POWER]    = SWITCH_ON;
            DevAlmStateChg[RUN_YAOXIN_LOST_POWER] = SWITCH_ON;
            input_no_param_alarm_report(RUN_YAOXIN_LOST_POWER, 1);
        }
    }
// 遥信失电返回
    if ((tools_monitor_run_inf.base.st_alarm_state_flag & (1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM)) == 0)
    {
        if ((tools_monitor_run_inf.base.st_alarm_state_flag_bak & (1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM)) != 0)
        {
            tools_monitor_run_inf.base.st_alarm_state_flag_bak &= ~(1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM);
            DevAlmState[RUN_YAOXIN_LOST_POWER]    = 0;
            DevAlmStateChg[RUN_YAOXIN_LOST_POWER] = SWITCH_ON;
            input_no_param_alarm_report(RUN_YAOXIN_LOST_POWER, 0);
        }
    }
//本套电源故障
	Power_alm_flag=0;			//本套电源故障
	Power_state=0;
// 输入：pwrNr: 电源板编号, 0: PWR0, 1: PWR1
//输出：pwrfala: 5V掉电告警状态, 0:掉电告警异常状态，1:正常得电状态

    platform_comm_get_pwrstat(0, &Power_ext, &Power_state);		//读第1槽位电源
	if(Power_state==0){
		Power_alm_flag=SWITCH_ON;
	}

    platform_comm_get_pwrstat(1, &Power_ext, &Power_state);		//读第16槽位电源
	if(Power_state==0){
		Power_alm_flag=SWITCH_ON;
	}


	if(Power_alm_flag==SWITCH_ON){
		if(DevAlmState[RUN_SELF_LOST_POWER] != SWITCH_ON){
			DevAlmState[RUN_SELF_LOST_POWER] = SWITCH_ON;
			DevAlmStateChg[RUN_SELF_LOST_POWER] = SWITCH_ON;
		}
    }
	else{
		if(DevAlmState[RUN_SELF_LOST_POWER] != 0){
			DevAlmState[RUN_SELF_LOST_POWER] = 0;
			DevAlmStateChg[RUN_SELF_LOST_POWER] = SWITCH_ON;
		}
	}

//另一套IO单元告警
	Other_Equ_alm_flag=0;
	if (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_OTHER_EQU_ALM1_DI].val == SWITCH_ON)  // 读装置的检修状态 为检修
    {
		Other_Equ_alm_flag =SWITCH_ON;
	}
	if (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_OTHER_EQU_ALM2_DI].val == SWITCH_ON)  // 读装置的检修状态 为检修
    {
		Other_Equ_alm_flag =SWITCH_ON;
	}

	if(Other_Equ_alm_flag==SWITCH_ON){
		if(DevAlmState[RUN_OTHER_IO_EQU_ALM] != SWITCH_ON){
			DevAlmState[RUN_OTHER_IO_EQU_ALM] = SWITCH_ON;
			DevAlmStateChg[RUN_OTHER_IO_EQU_ALM] = SWITCH_ON;
		}
    }
	else{
		if(DevAlmState[RUN_OTHER_IO_EQU_ALM] != 0){
			DevAlmState[RUN_OTHER_IO_EQU_ALM] = 0;
			DevAlmStateChg[RUN_OTHER_IO_EQU_ALM] = SWITCH_ON;
		}
	}


}

void clear_each_Eth_comm_state_monitor_inf(EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_Eth_comm_state_monitor_inf)
{

    p_each_Eth_comm_state_monitor_inf->send_socket_ok_number	=0;     // 发送正确帧数
    p_each_Eth_comm_state_monitor_inf->send_state_change_number=0;  // 发送变位次数
    p_each_Eth_comm_state_monitor_inf->send_socket_err_number=0;    // 发送错误帧数
    p_each_Eth_comm_state_monitor_inf->send_err_locate=0;           // 发送出错定位
    p_each_Eth_comm_state_monitor_inf->not_send_time_1s=0;          // 不能发送计时
    p_each_Eth_comm_state_monitor_inf->rec_socket_ok_number=0;     // 接收正确帧数
    p_each_Eth_comm_state_monitor_inf->rec_state_change_number=0;   // 接收变位次数
    p_each_Eth_comm_state_monitor_inf->rec_net_storm_number=0;     // 接收网络风暴计数
    p_each_Eth_comm_state_monitor_inf->rec_socket_err_number=0;     // 接收错误帧数
    p_each_Eth_comm_state_monitor_inf->rec_err_locate=0;           // 接收出错定位
	p_each_Eth_comm_state_monitor_inf->rec_lost_number=0;		 // 接收丢帧次数
}

void clear_each_FT3_comm_state_monitor_inf(EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT *p_each_FT3_comm_state_monitor_inf)
{
uint32	loop_i;

	for(loop_i=0;loop_i<24;loop_i++)
	{
		p_each_FT3_comm_state_monitor_inf->monitor_FT3_Sub_inf[loop_i]=0;
	}

}

//工具复位操作
void Tools_Reset_operate_prog(void)
{
uint32 loop_i;
EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_Eth_comm_state_monitor_inf;
EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3_comm_state_monitor_inf;

//清告警信息
	for(loop_i=0;loop_i<24;loop_i++){
		tools_monitor_run_inf.base.Equ_test_inf[loop_i]=0;
		tools_monitor_run_inf.base.St_test_inf[loop_i]=0;
		tools_monitor_run_inf.base.Mu_test_inf[loop_i]=0;
		tools_monitor_run_inf.base.other_test_inf[loop_i]=0;
	}
	tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MIN_HARD_PERIOD_TIME_US]=99999999;

//清通讯信息
//内网
	p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.base.inside_eth_comm_state_monitor_inf;
	clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
// 以太网通讯监视信息
	for(loop_i=0;loop_i<MAX_ETH_NETPORT_NUMBER;loop_i++)
	{
		p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[loop_i];
		clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
	}
// FT3通讯监视信息
	for(loop_i=0;loop_i<MAX_FT3_PORT_NUMBER;loop_i++)
	{
		p_each_FT3_comm_state_monitor_inf =&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[loop_i];
		clear_each_FT3_comm_state_monitor_inf(p_each_FT3_comm_state_monitor_inf);
	}
// 工具通讯监视信息
	p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf;
	clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
 // GooseSub通讯监视信息
#ifdef GOOSESUB_FUNC_RUN
	for(loop_i=0;loop_i<PII_MAX_GOOSE_SUB_NUM;loop_i++)
	{
		p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i];
		clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
	}
// GooseSub启动帧通讯监视信息
	#ifdef DO_SLOT_FUNC_RUN
		for(loop_i=0;loop_i<PII_MAX_GOOSE_SUB_NUM;loop_i++)
		{
			p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_i];
			clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
		}
	#endif
// GooseSub共用部分通讯监视信息
	p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_common;
	clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
#endif

#ifdef	GOOSEPUB_FUNC_RUN
// GoosePub通讯监视信息
	for(loop_i=0;loop_i<PII_MAX_GOOSE_PUB_NUM;loop_i++)
	{
		p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[loop_i];
		clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
	}
// GoosePub共用部分通讯监视信息
	p_each_Eth_comm_state_monitor_inf =&all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common;
	clear_each_Eth_comm_state_monitor_inf(p_each_Eth_comm_state_monitor_inf);
#endif

}

void clear_faisify_content(void)
{
uint32	loop_i;

	for(loop_i=SELF_CHECK_FALSIFY_PROG_RAM_ADDR_NUMBER;loop_i<=SELF_CHECK_FALSIFY_RT_DATA_RAM_ADDR_NUMBER;loop_i++)
	{
		all_self_check_self_sum_inf.self_check_test_inf[loop_i]=0;
	}
}

// 复位操作命令
void Reset_Alarm_Operate(uint32 reset_source)
{

INPUT_OPERATE_REPORT_INF_STRUCT     Operate_Report_inf;
int8                                content[30]    = {0};
int8                                param[42]      = {0};
const char                         *reset_content = "信号复归传动";

//清自恢复调试信息
	clear_faisify_content();				//清除篡改次数
	reset_refresh_AI_GoosePub();			//复位时将AI的值GoosePub更新

	// 复归总点与具体来源点同时置位，报告按具体来源区分。
	switch (reset_source)
	{
		case MMI_RST:
			reset_content = "面板复归操作";
			break;
		case GOOSESUB_RST:
			reset_content = "GooseSub复归操作";
			break;
		case TOOL_RST:
			reset_content = "调试工具复归操作";
			break;
		case DI_RST:
			reset_content = "DI开入复归操作";
			break;
		default:
			break;
	}

	Operate_Report_inf.Operate_ID	=	OPERATE_SINGLE_RESET;					//信号复归
	Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数

    sprintf(&content[0], "%s", reset_content);
    sprintf(&param[0], "触发");
    Input_Operate_Report_Save_Flash(&Operate_Report_inf,&content[0], &param[0]);
}


#ifdef	GOOSESUB_FUNC_RUN
// 参数： GooseSub_ID：GooseSub序号,从0开始
// Alm_ID：告警代码；
// NetNo：	 网口号，从1开始
// Alm_State:   Value 告警状态
void pii_GooseSubWarnInf(uint32 GooseSub_ID, uint32 Alm_ID, uint32 NetNo, uint32 Alm_State)
{
    tGooseSubCfg               *p_GooseSub_cfg;
    INPUT_ALM_REPORT_INF_STRUCT Alm_Report_inf;
    GOOSESUB_ALM_STATE_STRUCT  *p_GooseSub_Alm_state;
    GOOSESUB_ALM_STATE_STRUCT  *p_GooseSub_Alm_Bit;
    int8                        param[50];
    uint32                      send_alm_report_flag;
    uint32                      loop_i;
	uint32						GooseSub_all_alm_flag;

    if (GooseSub_ID >= PII_MAX_GOOSE_SUB_NUM)
    {
        return;
    }

    p_GooseSub_cfg = &pii_gooseSub[GooseSub_ID];
    if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
    {  // 该GooseSub没有配置
        return;
    }
    p_GooseSub_Alm_state = &GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Alm_state;
    p_GooseSub_Alm_Bit   = &GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Alm_Bit;
    send_alm_report_flag = 0;
    switch (Alm_ID)
    {
    case COM_GOOSESUB_TEST_UNSAME_ALM:  // GOOSESUB检修不一致
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // GO组网为双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] != 0)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_TEST_NOT_SAME] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] == 0)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_TEST_NOT_SAME]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_TEST_NOT_SAME] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        break;

    case COM_GOOSESUB_ALL_BREAK_ALM:  // GOOSE通信中断
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] = SWITCH_ON;
                send_alm_report_flag                                                            = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_ALL_NET_BREAK_ALM] = SWITCH_ON;
                send_alm_report_flag                                                            = SWITCH_ON;
            }
        }
        break;

        // GOOSE接收配置错
    case COM_GOOSESUB_RCVCFG_ERR_ALM:
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] = SWITCH_ON;
                send_alm_report_flag                                                          = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_REC_CFG_ERR_ALM] = SWITCH_ON;
                send_alm_report_flag                                                          = SWITCH_ON;
            }
        }
        break;
        // GOOSE数据异常
    case COM_GOOSESUB_REC_DATA_ERR_ALM:
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_DATA_ERR_ALM] = SWITCH_ON;
                send_alm_report_flag                                                       = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_DATA_ERR_ALM]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_DATA_ERR_ALM] = SWITCH_ON;
                send_alm_report_flag                                                       = SWITCH_ON;
            }
        }

        break;

        // GOOSE长期异常
    case COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM:
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] = SWITCH_ON;
                send_alm_report_flag                                                                 = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM] = SWITCH_ON;
                send_alm_report_flag                                                                 = SWITCH_ON;
            }
        }
        break;
    case COM_GOOSESUB_NET_STORM_ALM:
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_NET_STORM_ALM] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_NET_STORM_ALM]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_NET_STORM_ALM] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        break;
    case COM_QD_GOOSESUB_BREAK_ALM:
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_QD_BREAK_ALM] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_BREAK_ALM]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_QD_BREAK_ALM] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        break;
    case COM_QD_GOOSESUB_TEST_UNSAME_ALM:
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (goosesub_double_net.net_a == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] |= 0x01;  // 置 bit0-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] &= 0xFE;  // 清 bit0-A网
                }
            }
            else if (goosesub_double_net.net_b == NetNo)
            {
                if (Alm_State == 1)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] |= 0x02;  // 置 bit1-A网
                }
                else if (Alm_State == 0)
                {
                    p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] &= 0xFD;  // 清 bit1-A网
                }
            }
        }
        else
        {
            if (Alm_State == 1)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] = 0x01;  // 置 bit0-A网
            }
            else if (Alm_State == 0)
            {
                p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] = 0;  // 清 bit0-A网
            }
        }
        if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] != 0x00)
        {  // 有1个断链
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] != SWITCH_ON)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME]        = SWITCH_ON;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        else if (p_GooseSub_Alm_Bit->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] == 0x00)
        {
            if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] != 0)
            {
                p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME]        = 0;
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_QD_TEST_NOT_SAME] = SWITCH_ON;
                send_alm_report_flag                                                        = SWITCH_ON;
            }
        }
        break;
    default:
        break;
    }

    if (send_alm_report_flag == SWITCH_ON)
    {                                              // 告警状态改变
        Alm_Report_inf.Alm_ID        = Alm_ID;     // 告警序号
        Alm_Report_inf.Alm_new_state = Alm_State;  // 告警状态
        sprintf(&param[0], "GoSub_%d,Eth_%d,APPID=%XH,", GooseSub_ID + 1, NetNo, p_GooseSub_cfg->appid);
        Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
    }
    // 填写各GooseSub异常告警总

	GooseSub_all_alm_flag=0;
    for (loop_i = 0; loop_i < EACH_GOOSESUB_ALL_ALM; loop_i++)
    {
        if (p_GooseSub_Alm_state->GooseSub_Alm_Flag[loop_i] == SWITCH_ON)				//当前有一项告警
        {  // 只要有一项告警则告警总
			if(p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_ALM] != SWITCH_ON){		//总告警正常
				p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_ALL_ALM] = SWITCH_ON;
			}
			p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_ALM] = SWITCH_ON;
			GooseSub_all_alm_flag=SWITCH_ON;
            break;
        }
    }
	if(GooseSub_all_alm_flag==0){				//当前GooseSub均没有告警
		if(p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_ALM] != 0){		//总告警有告警
			p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[EACH_GOOSESUB_ALL_ALM] = SWITCH_ON;
		}
		p_GooseSub_Alm_state->GooseSub_Alm_Flag[EACH_GOOSESUB_ALL_ALM] = 0;
	}
}
#endif


// ###############################################################################################
//		复位处理
// #############################################################################################
// 在主循环中处理复归按钮
void handle_Reset_Key_loop_prog(void)
{
    uint32                        loop_ret_src;
    uint32                        loop_i;
    uint32                        Loop_port;
#ifdef	GOOSESUB_FUNC_RUN
    EACH_ETH_PORT_COMM_INF_STRUCT    *p_each_eth_port_comm_inf;
#endif
#ifdef	FT3_SUB_FUNC_RUN
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3_comm_state_monitor_inf;
#endif
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    EACH_CAN_PORT_COMM_INF_STRUCT    *p_each_can_port_comm_inf;
#endif
    EACH_OPTICAL_POWER_INF_STUCT *p_each_optical_power_inf;

    // 检查复归按钮
    for (loop_ret_src = 0; loop_ret_src < MAX_RST_SOURCE; loop_ret_src++)
    {
        if ((all_resetcmd_flag.RestCmd_IntOff[loop_ret_src] == SWITCH_ON) && (all_resetcmd_flag.RestCmd_MainLoopOff[loop_ret_src] == SWITCH_ON) &&
            (0 != all_resetcmd_flag.g_u8RstFlag_Mst[loop_ret_src]))
        {
            all_resetcmd_flag.g_u8RstFlag_Mst[loop_ret_src]     = 0;
            all_resetcmd_flag.g_u8RstFlagBak_Mst[loop_ret_src]  = all_resetcmd_flag.g_u8RstFlag_Mst[loop_ret_src];
            all_resetcmd_flag.RestCmd_MainLoopOff[loop_ret_src] = 0;
            all_resetcmd_flag.RestCmd_IntOff[loop_ret_src]      = 0;
        }

        if ((0 != all_resetcmd_flag.g_u8RstFlag_Mst[loop_ret_src]) &&
            (all_resetcmd_flag.g_u8RstFlagBak_Mst[loop_ret_src] != all_resetcmd_flag.g_u8RstFlag_Mst[loop_ret_src]))
        {
            // fix by wenjunf 26.9.23 首次接受该复归请求后记录已处理标志，避免等待中断完成期间反复置位命令。
            all_resetcmd_flag.g_u8RstFlagBak_Mst[loop_ret_src] = all_resetcmd_flag.g_u8RstFlag_Mst[loop_ret_src];
            all_resetcmd_flag.RestCmd_MainLoop[loop_ret_src] = SWITCH_ON;
            all_resetcmd_flag.RestCmd_Int[loop_ret_src]      = SWITCH_ON;
            break;
        }
    }

    for (loop_ret_src = 0; loop_ret_src < MAX_RST_SOURCE; loop_ret_src++)
    {

	    if((all_resetcmd_flag.RestCmd_MainLoopBak[loop_ret_src] != all_resetcmd_flag.RestCmd_MainLoop[loop_ret_src]) &&(all_resetcmd_flag.RestCmd_MainLoopOff[loop_ret_src] == 0))
        {
			if(all_resetcmd_flag.RestCmd_MainLoop[loop_ret_src] == SWITCH_ON)		//复归置位
			{
            // 清告警状态
				for (loop_i = 0; loop_i < MAX_ALARM_ITEM_NUMBER; loop_i++)
				{
					if (DevAlmState[loop_i] == SWITCH_ON)
					{  // 当前有告警状态且允许告警状态发送
						DevAlmState[loop_i]    = 0;
						DevAlmStateChg[loop_i] = SWITCH_ON;
					}
				}
	#ifdef	GOOSESUB_FUNC_RUN
				// 清GooseSub的告警
				memset((char *)&GooseSub_All_Alm_inf, 0, sizeof(GooseSub_All_Alm_inf));  // 清所有的告警
				for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
				{
					GooseSub_All_Alm_inf[loop_i].GooseSub_St_Sq_Alm_inf.alm_no_err_time[0]=1000; //Modify by jin-chx 避免上电告警
					GooseSub_All_Alm_inf[loop_i].GooseSub_St_Sq_Alm_inf.alm_no_err_time[1]=1000; //Modify by jin-chx 避免上电告警
					GooseSub_All_Alm_inf[loop_i].GooseSub_St_Alm_inf.alm_no_err_time[0]=1000; //Modify by jin-chx 避免上电告警
					GooseSub_All_Alm_inf[loop_i].GooseSub_St_Alm_inf.alm_no_err_time[1]=1000; //Modify by jin-chx 避免上电告警
				}
				// 清所有的断链告警
				// GooseSub断链
				for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
				{
					p_each_eth_port_comm_inf             = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i].each_port_comm_inf;
					p_each_eth_port_comm_inf->CommErr[0] = 0;
					p_each_eth_port_comm_inf->CommErr[1] = 0;
				}
				// GooseSub断链
				for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
				{
					p_each_eth_port_comm_inf             = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i].each_port_comm_inf;
					p_each_eth_port_comm_inf->CommErr[0] = 0;
					p_each_eth_port_comm_inf->CommErr[1] = 0;
					all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i].not_rec_time_1s=0;
				}

				// 启动GooseSub断链
				for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
				{
					p_each_eth_port_comm_inf             = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_i].each_port_comm_inf;
					p_each_eth_port_comm_inf->CommErr[0] = 0;
					p_each_eth_port_comm_inf->CommErr[1] = 0;
					all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_i].not_rec_time_1s=0;
				}
	#endif

	#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
				// Can网断链
				for (loop_i = 0; loop_i < MAX_CAN_NET_NUMBER; loop_i++)
				{
					p_each_can_port_comm_inf             = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[loop_i].each_port_comm_inf;
					p_each_can_port_comm_inf->CommErr[0] = 0;
					p_each_can_port_comm_inf->CommErr[1] = 0;
					all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[loop_i].not_rec_time_1s=0;
				}
	#endif

	#ifdef	DI_SLOT_FUNC_RUN
				// DI插件断链
				for (loop_i = 0; loop_i < MAX_DICPU_NUM; loop_i++)
				{
					p_each_can_port_comm_inf             = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_i].each_port_comm_inf;
					p_each_can_port_comm_inf->CommErr[0] = 0;
					p_each_can_port_comm_inf->CommErr[1] = 0;
					all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_i].not_rec_time_1s=0;
				}
	#endif

	#ifdef	DO_SLOT_FUNC_RUN
				// DO插件断链
				for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
				{
					p_each_can_port_comm_inf             = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_i].each_port_comm_inf;
					p_each_can_port_comm_inf->CommErr[0] = 0;
					p_each_can_port_comm_inf->CommErr[1] = 0;
					all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_i].not_rec_time_1s=0;
				}
	#endif

	#ifdef	AI_SLOT_FUNC_RUN
				// AI插件断链
				for (loop_i = 0; loop_i < MAX_AICPU_NUM; loop_i++)
				{
					p_each_can_port_comm_inf             = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[loop_i].each_port_comm_inf;
					p_each_can_port_comm_inf->CommErr[0] = 0;
					p_each_can_port_comm_inf->CommErr[1] = 0;
					all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[loop_i].not_rec_time_1s=0;
				}
	#endif
	// FT3断链
	#ifdef FT3_SUB_FUNC_RUN
				for (loop_i = 0; loop_i < PII_MAX_FT3_SUB_NUM; loop_i++)
				{
					p_each_FT3_comm_state_monitor_inf             = &all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[loop_i];
					if(all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_i].FT3_Type!=SV_FT3_SUB_FLAG){					//不是FT3Sub的端口不清
						continue;
					}
					p_each_FT3_comm_state_monitor_inf->not_rec_time_1s=0;
				}
	#endif

				// 清光功率告警
				for (Loop_port = 0; Loop_port <MAX_ETH_NETPORT_NUMBER; Loop_port++)
				{
					p_each_optical_power_inf = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][Loop_port];
					for (loop_i = 0; loop_i < 4; loop_i++)
					{
						p_each_optical_power_inf->Optical_power_alm[loop_i].Optical_power_alm_flag = 0;
					}
				}
			}
            all_resetcmd_flag.RestCmd_MainLoopOff[loop_ret_src] = SWITCH_ON;
            all_resetcmd_flag.RestCmd_MainLoop[loop_ret_src]    = 0;
            all_resetcmd_flag.RestCmd_MainLoopBak[loop_ret_src] = all_resetcmd_flag.RestCmd_MainLoop[loop_ret_src];
            Reset_Alarm_Operate(loop_ret_src);  // 保存带复归来源的操作报告
            break;
        }
    }
}

////在1ms中断程序处理复归按钮
void handle_Reset_Key_1ms_int_prog(void)
{
    uint32 loop_rst;
#ifdef	GOOSESUB_FUNC_RUN
    uint32 loop_goose;
    uint32 loop_net;
#endif

    // 判断所有的复位源是否复位
    for (loop_rst = 0; loop_rst < MAX_RST_SOURCE; loop_rst++)
    {
        if((all_resetcmd_flag.RestCmd_IntBak[loop_rst] != all_resetcmd_flag.RestCmd_Int[loop_rst]) &&(all_resetcmd_flag.RestCmd_IntOff[loop_rst] == 0))
        {
			if(SWITCH_ON == all_resetcmd_flag.RestCmd_Int[loop_rst])
			{
				if((loop_rst!=EQU_LOGIC_DI_SLOT_RST)&&(loop_rst!=EQU_LOGIC_GOOSESUB_RST))
				{
					set_Equ_Rst_int_prog(loop_rst);
				}				
	#ifdef GOOSESUB_FUNC_RUN
				// 复归立即清检修不一致标志
				for (loop_goose = 0; loop_goose < all_ccd_GooseSub_inf.GooseSub_number; loop_goose++)
				{
					for (loop_net = 0; loop_net < 2; loop_net++)
					{
						GooseSub_testunsame.check_unsame_flag_bak[loop_goose][loop_net] = 0;  // 清检修不一致标志，考虑双网分别判断
		#ifdef DO_SLOT_FUNC_RUN
						GooseSub_testunsame_qd.check_unsame_flag_bak[loop_goose][loop_net] = 0;  // 清检修不一致标志，考虑双网分别判断
		#endif
					}
				}
	#endif
				all_resetcmd_flag.clear_Keep_led_state_flag = SWITCH_ON;			//清保持灯
			}
            all_resetcmd_flag.RestCmd_IntOff[loop_rst]  = SWITCH_ON;
            all_resetcmd_flag.RestCmd_Int[loop_rst]     = 0;
            all_resetcmd_flag.RestCmd_IntBak[loop_rst]  = all_resetcmd_flag.RestCmd_Int[loop_rst];
            return;
        }
    }
}

// ##########################################################################
#ifdef	GOOSEPUB_FUNC_RUN
// 判断告警状态是否有变化，有则发送GoosePub
void Judge_Alm_GoosePub_1ms_int_prog(void)
{
    uint32 loop_alm;

    for (loop_alm = 0; loop_alm < MAX_ALARM_ITEM_NUMBER; loop_alm++)  // MAX_ALM_ITEM_NUM --最大告警项
    {
        if (loop_alm >= (COM_GOOSESUB_ALL_BREAK_ALM - 1))
        {  // GooseSub告警点单独GoosePub
            continue;
        }
        if (loop_alm == (EQU_OPTICAL_POWER_ALL_ALM - 1))
        {  // 光功率告警点单独GoosePub
            continue;
        }
        if (SWITCH_ON == DevAlmStateChg[loop_alm])  // 该点状态有变位
        {
            GoosePub_Equ_Alm_From(loop_alm, 0);  // 填写告警的GoosePub
            DevAlmStateChg[loop_alm] = FALSE;
        }
    }
}


// 判断装置逻辑状态是否有变化，有则发送GoosePub
void Judge_Equ_Logic_state_GoosePub_1ms_int_prog(void)
{
    uint32 loop_alm;

    for (loop_alm = 0; loop_alm < MAX_EQU_LOGIC_NUMBER; loop_alm++)  // MAX_ALM_ITEM_NUM --最大告警项
    {

        if (SWITCH_ON == all_Equ_Logic_inf.Equ_Logic_statechg[loop_alm])  // 该点状态有变位
        {
            GoosePub_Equ_Logic_state_From(loop_alm, 0);  // 填写装置逻辑状态的GoosePub
            all_Equ_Logic_inf.Equ_Logic_statechg[loop_alm] = 0;
        }
    }
}

//清复归标志
void clear_Equ_Rst_flag_int_100ms(void)
{
uint32	keep_Rst_state;

	if(all_Equ_Logic_inf.Equ_Rst_set_flag==0)
	{
		return;
	}
	if(all_Equ_Logic_inf.Equ_Rst_Logic_clear_delay_100ms>0)
	{
		all_Equ_Logic_inf.Equ_Rst_Logic_clear_delay_100ms--;
	}
	if(all_Equ_Logic_inf.Equ_Rst_Logic_clear_delay_100ms==0)
	{
		all_Equ_Logic_inf.Equ_Rst_set_flag=0;
		if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_MMI_RST]!=0)		//MMI面板复归
		{
			all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_MMI_RST]=0;
			all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_MMI_RST]=SWITCH_ON;			//状态改变
		}
		if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_TOOLS_RST]!=0)		//工具复归
		{
			all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_TOOLS_RST]=0;
			all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_TOOLS_RST]=SWITCH_ON;			//状态改变
		}
//判断总复归
		keep_Rst_state=0;
		if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_GOOSESUB_RST]==SWITCH_ON)
		{
			keep_Rst_state=SWITCH_ON;
		}
		if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_DI_SLOT_RST]==SWITCH_ON)
		{
			keep_Rst_state=SWITCH_ON;
		}
		if((keep_Rst_state==0)&&(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]==SWITCH_ON))
		{
			all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]=0;
			all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_ALL_RST]=SWITCH_ON;			//状态改变
		}
	}
}

#endif


//置复归标志
void set_Equ_Rst_int_prog(uint32 Equ_Rst_ID)
{
	if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]!=SWITCH_ON)
	{
		all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_ALL_RST]=SWITCH_ON;
	}
	all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]=SWITCH_ON;

	if(all_Equ_Logic_inf.Equ_Logic_state[Equ_Rst_ID]!=SWITCH_ON)
	{
		all_Equ_Logic_inf.Equ_Logic_statechg[Equ_Rst_ID]=SWITCH_ON;
	}
	all_Equ_Logic_inf.Equ_Logic_state[Equ_Rst_ID]=SWITCH_ON;
	all_Equ_Logic_inf.Equ_Rst_set_flag=SWITCH_ON;
	all_Equ_Logic_inf.Equ_Rst_Logic_clear_delay_100ms=100;				//10秒后清复归标志
}
