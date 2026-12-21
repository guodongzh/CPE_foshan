#include "../../app_common_prog/must_all_include.h"

#if ((defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
GETH_SVPUB_ALM_STATE_STRUCT		Geth_SVPub_Alm_state;									//千兆以太网告警状态
FT3SUB_ALM_STATE_STRUCT			All_FT3Sub_Alm_state[MAX_FT3_PORT_NUMBER];				// FT3Sub告警状态

void init_FT3Sub_GethSVPub_alm_state(void)
{
uint32	loop_FT3;

	memset(&All_FT3Sub_Alm_state,0,sizeof(All_FT3Sub_Alm_state));
	memset(&Geth_SVPub_Alm_state,0,sizeof(Geth_SVPub_Alm_state));

	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//有FT3Sub回拉功能才有告警监视
	{
// 投运的FT3Sub均初始化为断链状态
		for (loop_FT3 = 0; loop_FT3 < MAX_FT3_PORT_NUMBER; loop_FT3++)
		{
			if(all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_FT3].cfgFlag != SWITCH_ON)		//没有配置	
			{
				continue;
			}
			all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[loop_FT3].not_rec_time_1s=1000;
		}

	}

}
#endif

#ifdef	FT3_SUB_FUNC_RUN
// ##############################################################################################################
//			FT3Sub告警程序区
// ##############################################################################################################
//判断FT3Sub断链告警
void FT3Sub_break_Alm_100ms(uint32 FT3Sub_ID)
{
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;

    FT3SUB_ALM_STATE_STRUCT						 *p_FT3Sub_Alm_state;
    EACH_FT3SUB_ALM_INF_STRUCT                   *p_FT3Sub_Alm_inf;
	INPUT_ALM_REPORT_INF_STRUCT					Alm_Report_inf;
	int8										param[50];

	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[FT3Sub_ID];
	p_FT3Sub_Alm_state = &All_FT3Sub_Alm_state[FT3Sub_ID];
//判断断链      
    p_FT3Sub_Alm_inf    = &p_FT3Sub_Alm_state->FT3Sub_Alm_Inf[EACH_FT3SUB_BREAK_ALM];

	if(p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s!=0){			//断链
		p_FT3Sub_Alm_inf->alm_err_delay_time++;
	}
	else{
		p_FT3Sub_Alm_inf->alm_err_delay_time = 0;
	}
	if(p_FT3Sub_Alm_inf->alm_err_delay_time>=10){							//置断链告警
		p_FT3Sub_Alm_inf->alm_err_delay_time=10;
		if (p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_BREAK_ALM] != SWITCH_ON)            //如以前没有告警
        {
			Alm_Report_inf.Alm_ID        = COM_MU_FT3SUB_BREAK_ALM;     // 告警序号
			Alm_Report_inf.Alm_new_state = 1;							// 告警状态
			sprintf(&param[0], "FT3Sub_%d,", FT3Sub_ID + 1);
			Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
			p_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[EACH_FT3SUB_BREAK_ALM] = SWITCH_ON;
		}
        p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_BREAK_ALM]= SWITCH_ON;		// 置告警
	}
	else{																	//正常
		if (p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_BREAK_ALM] == SWITCH_ON)            //如以前有告警
        {
			Alm_Report_inf.Alm_ID        = COM_MU_FT3SUB_BREAK_ALM;     // 告警序号
			Alm_Report_inf.Alm_new_state = 0;							// 告警状态
			sprintf(&param[0], "FT3Sub_%d,", FT3Sub_ID + 1);
			Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
			p_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[EACH_FT3SUB_BREAK_ALM] = SWITCH_ON;
		}
        p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_BREAK_ALM]= 0;		// 清告警
	}
	
	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s++;

}

//判断FT3Sub接收报文异常，（包含数据无效 和报文有告警位）
void FT3Sub_Report_Err_Alm_100ms(uint32 FT3Sub_ID)
{
	FT3SUB_SAMP_FRAME_CFG_STRUCT				*p_FT3_Sub_Pub_SvFrameCfg;
    FT3SUB_ALM_STATE_STRUCT						 *p_FT3Sub_Alm_state;
    EACH_FT3SUB_ALM_INF_STRUCT                   *p_FT3Sub_Alm_inf;
	INPUT_ALM_REPORT_INF_STRUCT					Alm_Report_inf;
	int8										param[50];
	uint32										alm_flag;
	uint32										report_Invalid;
	uint32										loop_road;

	p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[FT3Sub_ID];

	p_FT3Sub_Alm_state = &All_FT3Sub_Alm_state[FT3Sub_ID];
	p_FT3Sub_Alm_inf    = &p_FT3Sub_Alm_state->FT3Sub_Alm_Inf[EACH_FT3SUB_REPORT_ERR];

	alm_flag =0;
//判断无效标志
//判断时间断面0
	report_Invalid=all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[0].each_time_FT3_Sub_sv_lib_data[FT3Sub_ID].Invalid_flag;
	for(loop_road=0;loop_road<p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_road_Num;loop_road++)
	{
		if(p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_samp_peizhi[loop_road].samp_config_flag!=SWITCH_ON)
		{
			continue;
		}
		if(p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_samp_peizhi[loop_road].out_flag!=SWITCH_ON)
		{
			continue;
		}
		if((report_Invalid & (1<<loop_road))!=0){			//为无效
			alm_flag = SWITCH_ON;
			break;
		}
	}

//判断告警标志

	if(alm_flag==0){							//无告警
		p_FT3Sub_Alm_inf->alm_err_delay_time = 0;
	}
	else{
		p_FT3Sub_Alm_inf->alm_err_delay_time ++;
	}
	if(p_FT3Sub_Alm_inf->alm_err_delay_time>=10){				//有告警
		p_FT3Sub_Alm_inf->alm_err_delay_time=10;
		if (p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_REPORT_ERR] != SWITCH_ON)            //如以前没有告警
		{
			Alm_Report_inf.Alm_ID        = COM_MU_FT3SUB_REPORT_ERR_ALM;     // 告警序号
			Alm_Report_inf.Alm_new_state = 1;								// 告警状态
			sprintf(&param[0], "FT3Sub_%d,", FT3Sub_ID + 1);
			Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
			p_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[EACH_FT3SUB_REPORT_ERR] = SWITCH_ON;
		}
		p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_REPORT_ERR]= SWITCH_ON;		// 置告警
	}
	else{																	//正常
		if (p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_REPORT_ERR] == SWITCH_ON)            //如以前有告警
		{
			Alm_Report_inf.Alm_ID        = COM_MU_FT3SUB_REPORT_ERR_ALM;     // 告警序号
			Alm_Report_inf.Alm_new_state = 0;							// 告警状态
			sprintf(&param[0], "FT3Sub_%d,", FT3Sub_ID + 1);
			Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
			p_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[EACH_FT3SUB_REPORT_ERR] = SWITCH_ON;
		}
		p_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_REPORT_ERR]= 0;		// 清告警
	}		
}


// 判断FT3Sub告警
void judge_FT3Sub_Alm_main_prog_100ms(void)
{
    uint32										loop_FT3;
	FT3SUB_SAMP_FRAME_CFG_STRUCT                *p_FT3Sub_samp_Frame_cfg;
	FT3SUB_ALM_STATE_STRUCT						*p_All_FT3Sub_Alm_state;
	uint32										FT3Sub_break_alm_total;
	uint32										FT3Sub_report_err_total;
	uint32										FT3Sub_all_alm;
	uint32										each_FT3Sub_all_alm;

    for (loop_FT3 = 0; loop_FT3 < MAX_FT3_PORT_NUMBER; loop_FT3++)
    {
        p_FT3Sub_samp_Frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_FT3];
        if (p_FT3Sub_samp_Frame_cfg->cfgFlag != SWITCH_ON)		//没有配置
        {
            continue;
        }
//判断FT3Sub断链告警
		FT3Sub_break_Alm_100ms(loop_FT3);

//判断FT3Sub接收报文异常，（包含数据无效 和报文有告警位）
		FT3Sub_Report_Err_Alm_100ms(loop_FT3);
    }

//填写告警总信号
	FT3Sub_break_alm_total = 0;
	FT3Sub_report_err_total=0;
	FT3Sub_all_alm=0;
    for (loop_FT3 = 0; loop_FT3 < MAX_FT3_PORT_NUMBER; loop_FT3++)
    {
		each_FT3Sub_all_alm=0;
        p_FT3Sub_samp_Frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_FT3];
        if (p_FT3Sub_samp_Frame_cfg->cfgFlag != SWITCH_ON)		//没有配置
        {
            continue;
        }
		p_All_FT3Sub_Alm_state=&All_FT3Sub_Alm_state[loop_FT3];
		if(p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_BREAK_ALM]!=0){
			FT3Sub_break_alm_total=SWITCH_ON;
			FT3Sub_all_alm=SWITCH_ON;
			each_FT3Sub_all_alm=SWITCH_ON;
		}



		if(p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_REPORT_ERR]!=0){
			FT3Sub_report_err_total=SWITCH_ON;
			FT3Sub_all_alm=SWITCH_ON;
			each_FT3Sub_all_alm=SWITCH_ON;
		}

		if(each_FT3Sub_all_alm==SWITCH_ON){
			if(p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_ALL_ALM]!=SWITCH_ON){
				p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_ALL_ALM]=SWITCH_ON;
				p_All_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[EACH_FT3SUB_ALL_ALM]=SWITCH_ON;
			}
		}
		else{
			if(p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_ALL_ALM]==SWITCH_ON){
				p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[EACH_FT3SUB_ALL_ALM]=0;
				p_All_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[EACH_FT3SUB_ALL_ALM]=SWITCH_ON;
			}
		}

	}

//FT3Sub断链
	if(FT3Sub_break_alm_total==SWITCH_ON){
		if (DevAlmState[COM_MU_FT3SUB_BREAK_ALM] != SWITCH_ON){
			DevAlmState[COM_MU_FT3SUB_BREAK_ALM]    = SWITCH_ON;
			DevAlmStateChg[COM_MU_FT3SUB_BREAK_ALM] = SWITCH_ON;
		}
	}
	else{
		if (DevAlmState[COM_MU_FT3SUB_BREAK_ALM] == SWITCH_ON){
			DevAlmState[COM_MU_FT3SUB_BREAK_ALM]    = 0;
			DevAlmStateChg[COM_MU_FT3SUB_BREAK_ALM] = SWITCH_ON;
		}
	}

//FT3SUB报文异常告警总
	if(FT3Sub_report_err_total==SWITCH_ON){
		if (DevAlmState[COM_MU_FT3SUB_REPORT_ERR_ALM] != SWITCH_ON){
			DevAlmState[COM_MU_FT3SUB_REPORT_ERR_ALM]    = SWITCH_ON;
			DevAlmStateChg[COM_MU_FT3SUB_REPORT_ERR_ALM] = SWITCH_ON;
		}
	}
	else{
		if (DevAlmState[COM_MU_FT3SUB_REPORT_ERR_ALM] == SWITCH_ON){
			DevAlmState[COM_MU_FT3SUB_REPORT_ERR_ALM]    = 0;
			DevAlmStateChg[COM_MU_FT3SUB_REPORT_ERR_ALM] = SWITCH_ON;
		}
	}	

//FT3_SUB告警总
	if(FT3Sub_all_alm==SWITCH_ON){
		tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_FT3_SUB_ERROR);
		if (DevAlmState[COM_MU_FT3SUB_ALL_ALM] != SWITCH_ON){
			DevAlmState[COM_MU_FT3SUB_ALL_ALM]    = SWITCH_ON;
			DevAlmStateChg[COM_MU_FT3SUB_ALL_ALM] = SWITCH_ON;
		}
	}
	else{
		tools_monitor_run_inf.base.mu_alarm_state_flag &=~(1<<MU_RUN_ALARM_FT3_SUB_ERROR);
		if (DevAlmState[COM_MU_FT3SUB_ALL_ALM] == SWITCH_ON){
			DevAlmState[COM_MU_FT3SUB_ALL_ALM]    = 0;
			DevAlmStateChg[COM_MU_FT3SUB_ALL_ALM] = SWITCH_ON;
		}
	}

//FT3告警总
	if((DevAlmState[COM_MU_FT3SUB_ALL_ALM] == SWITCH_ON)||(DevAlmState[COM_MU_FT3PUB_ALM] == SWITCH_ON)){
		if (DevAlmState[COM_MU_FT3_ALL_ALM] != SWITCH_ON){
			DevAlmState[COM_MU_FT3_ALL_ALM]    = SWITCH_ON;
			DevAlmStateChg[COM_MU_FT3_ALL_ALM] = SWITCH_ON;
		}
	}
	else{
		if (DevAlmState[COM_MU_FT3_ALL_ALM] == SWITCH_ON){
			DevAlmState[COM_MU_FT3_ALL_ALM]    = 0;
			DevAlmStateChg[COM_MU_FT3_ALL_ALM] = SWITCH_ON;
		}
	}

}

#endif

#ifdef	GETH_SV_PUB_FUNC_RUN
//千兆以太网SVPub
void judge_Geth_SVPub_Alm_prog_100ms(void)
{
EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT	*p_each_eth_comm_state_monitor_inf;
uint32	port_ID;


	port_ID = all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.Geth_Port_ID;
	if((port_ID==0) ||(port_ID>MAX_ETH_NETPORT_NUMBER)){
		Geth_SVPub_Alm_state.Geth_SVPub_Alm_Inf.rec_err_number++;
		tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_GETH_SV_PUB_ERROR);
		return;
	}

	p_each_eth_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[port_ID];
	if(p_each_eth_comm_state_monitor_inf->not_rec_time_1s==0){			//收到
		tools_monitor_run_inf.base.mu_alarm_state_flag &=~(1<<MU_RUN_ALARM_GETH_SV_PUB_ERROR);
		Geth_SVPub_Alm_state.Geth_SVPub_Alm_Inf.rec_err_number=0;
		if(DevAlmState[COM_MU_GETH_SVPUB_ALL_ALM]==SWITCH_ON){			
			DevAlmStateChg[COM_MU_GETH_SVPUB_ALL_ALM]= SWITCH_ON;
		}
        DevAlmState[COM_MU_GETH_SVPUB_ALL_ALM]= 0;		// 清告警

	}
	else{
		Geth_SVPub_Alm_state.Geth_SVPub_Alm_Inf.rec_err_number++;
		if(Geth_SVPub_Alm_state.Geth_SVPub_Alm_Inf.rec_err_number>=10){
			Geth_SVPub_Alm_state.Geth_SVPub_Alm_Inf.rec_err_number=10;
			tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_GETH_SV_PUB_ERROR);
			if(DevAlmState[COM_MU_GETH_SVPUB_ALL_ALM]!=SWITCH_ON){			
				DevAlmStateChg[COM_MU_GETH_SVPUB_ALL_ALM]= SWITCH_ON;
			}
			DevAlmState[COM_MU_GETH_SVPUB_ALL_ALM]= SWITCH_ON;		// 置告警
		}
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag=0;
	}
	p_each_eth_comm_state_monitor_inf->not_rec_time_1s++;
//判断SV9-2报文发送是否正常
	tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_SV_92_PUB_ERROR]++;
	if(tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_SV_92_PUB_ERROR]>=10){		//SV9-2不能发送
		tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_SV_92_PUB_ERROR);
	}
	else{
		tools_monitor_run_inf.base.mu_alarm_state_flag &=~(1<<MU_RUN_ALARM_SV_92_PUB_ERROR);
	}
}

//判断SVPub发送失步告警
void judge_SVPub_no_Sync_alm_100ms(void)
{
EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_each_time_Geth_pub_samp_src_lib;
uint32	send_sync_flag;

	send_sync_flag=0;

	p_each_time_Geth_pub_samp_src_lib =&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.each_time_Geth_Pub_sv_lib_data[0];

	if(p_each_time_Geth_pub_samp_src_lib->Alm_State & GETH_PUB_ALM_STATE_SYNC_BIT){
		send_sync_flag = SWITCH_ON;
	}
	else{
		send_sync_flag = 0;
	}

	if(send_sync_flag == 0)				//SVPub发送失步标志
	{
		tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_SVPUB_SEND_NO_SYNC_ERR);
	}
	else
	{
		tools_monitor_run_inf.base.mu_alarm_state_flag &=~(1<<MU_RUN_ALARM_SVPUB_SEND_NO_SYNC_ERR);
	}
}
#endif
