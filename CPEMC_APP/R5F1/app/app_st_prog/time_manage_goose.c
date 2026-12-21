#include "../app_common_prog/must_all_include.h"


#ifdef	KAIPU_TEST_MODE

GOOSEPUB_DATA_CFG_STRUCT GoosePub_TimeMange_Cfg[MAX_TIME_MANAGE_NUMBER];		// 对时管理

GOOSE_TIME_MANAGE_INF_STRUCT			Goose_Time_manage_inf;



//初始化
void Time_Manage_init(void)
{
	memset(&Goose_Time_manage_inf,0,sizeof(Goose_Time_manage_inf));
	memset(&GoosePub_TimeMange_Cfg,0,sizeof(GoosePub_TimeMange_Cfg));
//	time_enable_time_manage(TRUE);				//时间管理功能投入
//	synctime_time_follow_0x0f_src(FALSE);
}

// 填写对时管理的GoosePub信息GoosePub_TimeMange_Cfg
int8 GoosePub_data_config_Time_Manage(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_TimeMange_Cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo!=0)
    {
        sprintf(s1, "Map GoosePub_%d Time", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d!=1", BrdCpuNo + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_TIME_MANAGE_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Time", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_TIME_MANAGE_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_TimeMange_Cfg = &GoosePub_TimeMange_Cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                 = p_GoosePub_TimeMange_Cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d Time", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;

    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID = TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE;  // 逻辑点
    
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID   = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_TimeMange_Cfg->SingleGsPubData[map_ID].cfg_flag                        = SWITCH_ON;
    p_GoosePub_TimeMange_Cfg->GsPubMapNum++;
    p_GoosePub_TimeMange_Cfg->cfg_flag = SWITCH_ON;
 
    return TRUE;
}

// 对时管理GoosePub初始化
void GoosePub_Time_Manage_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;
    uint8  cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cfgNo = 0; cfgNo < MAX_TIME_MANAGE_NUMBER; cfgNo++)
    {
        p_GoosePub_data = &GoosePub_TimeMange_Cfg[cfgNo];
        if (p_GoosePub_data->GsPubMapNum == 0)
        {
            continue;
        }

        TempMapNum = p_GoosePub_data->GsPubMapNum;

        if ((TempMapNum > 0) && (TempMapNum <= MAX_GS_PUB_MAP_NUM))
        {
            for (k = 0; k < TempMapNum; k++)
            {
                pSingleGsPubData = &(p_GoosePub_data->SingleGsPubData[k]);
                if (pSingleGsPubData)
                {
                    TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
                    switch (TempDataType)
                    {
                    case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 单位置
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
                        {
                            if (pSingleGsPubData->PubGcbIndex < PII_MAX_GOOSE_PUB_NUM)
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_number[pSingleGsPubData->PubGcbIndex]++;
                            }
                            else
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_index_err_number++;
                            }
                        }

                        break;
                 
                    case TP_TIMESTAMP_E_DATA_TYPE:
                        if (asn1_writeUtcTimen(RtUtcTime, pSingleGsPubData->p, TRUE) == FALSE)
                        {
                            if (pSingleGsPubData->PubGcbIndex < PII_MAX_GOOSE_PUB_NUM)
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_number[pSingleGsPubData->PubGcbIndex]++;
                            }
                            else
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_index_err_number++;
                            }
                        }

                        break;

                    default:
                        break;
                    }
                }
            }
        }
    }

}


//收到时间同步输入时刻
int RTSocRrcToUtc(UTC_TIME* pDestUtcTime,uint32 time_Soc,int32 time_us)
{
	int64 time_ms;
	int64 MsClock;
	int64 data_tmp;


	if(!time_Soc){
		return FALSE;
	}
	pDestUtcTime->utc_secs = time_Soc;
	MsClock = time_us;
	time_ms = MsClock;
	if(MsClock >= 1000000){
		time_ms = time_ms%1000000;
		pDestUtcTime->utc_secs += MsClock/1000000;
	}
	data_tmp = time_ms * 0x10000; 
    data_tmp = ((data_tmp/1000000)*0x100); 
      
	pDestUtcTime->fraction=data_tmp;

	pDestUtcTime->qflags=get_time_quitity();				//时间品质位
	
	if ((gps_sync_inf.Irigb_Clk_Time_Edge.nLeapSecond & 0x04)==0x04){				//闰秒

		pDestUtcTime->qflags |= 0x80;
	}

	return TRUE;
}


//时间管理GooseSub接收处理
void handle_GooseSub_Time_Manage_Bool(uint8 tempbool, uint32 PortNo,tGooseDataSub *pGooseDataSub, NET_RAW_PKG_INFO *pInfo)
{
uint32		rec_ok_flag;
int32		delta_time;
EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
uint32		 First_Run=SWITCH_ON;

    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[PortNo];
	rec_ok_flag=SWITCH_ON;	
	if(pGooseDataSub->GooseSub_sAddr.B_Slot_ID!=0)
	{
		rec_ok_flag=0;
	}
	if(pGooseDataSub->GooseSub_sAddr.C_Road_ID!=TIME_MANAGE_GOOSESUB_STATE)			
	{
		rec_ok_flag=0;
	}
	if(pGooseDataSub->GooseSub_sAddr.D_member_ID!=VAL_D_MEMBER)	
	{
		rec_ok_flag=0;
	}
	if(pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
	{
		rec_ok_flag=0;
	}

	if(rec_ok_flag==0)
	{
		p_each_comm_state_monitor_inf_port->rec_err_locate = 60;
		p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
		return;
	}
	if((Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_GOOSESUB_STATE] == tempbool) &&(First_Run!=SWITCH_ON)){				//��������û�б仯�Ҳ����״�
		return;
	}			
//时间管理GooseSub变位次数
	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_GOOSESUB_CHANGE_NUMBER]++;

	Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_GOOSESUB_STATE] = tempbool;

	Goose_Time_manage_inf.Rec_TimeSoc = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
	Goose_Time_manage_inf.Rec_Timeus = gps_sync_inf.Irigb_Clk_Time_Edge.nFrc * g_share_samp_runtime_cfg.hard_int_period_us;					//变us
					
	delta_time=(int32)(g_share_samp_runtime_cfg.hard_int_period_us *FPGA_FREQ_MHZ) + gps_sync_inf.Irigb_Clk_Time_Edge.Hard_Int_CLkTag-pInfo->nTimeTag;				//上次250us中断上升沿时刻的计数值
//转换为125us中断个数	

	delta_time=delta_time/(int32)FPGA_FREQ_MHZ;									//FPGA的时钟数转换为us数，1us=125	
	Goose_Time_manage_inf.Rec_Timeus=Goose_Time_manage_inf.Rec_Timeus-delta_time;

	if(Goose_Time_manage_inf.Rec_Timeus<0)
	{
		Goose_Time_manage_inf.Rec_Timeus=Goose_Time_manage_inf.Rec_Timeus+1000000;
		Goose_Time_manage_inf.Rec_TimeSoc=Goose_Time_manage_inf.Rec_TimeSoc-1;
	}
	else if(Goose_Time_manage_inf.Rec_Timeus>=1000000){
		Goose_Time_manage_inf.Rec_Timeus=Goose_Time_manage_inf.Rec_Timeus-1000000;
		Goose_Time_manage_inf.Rec_TimeSoc=Goose_Time_manage_inf.Rec_TimeSoc+1;
	}

	Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_GOOSEPUB_REC_SOE]=Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_GOOSESUB_STATE];
	GoosePub_TimeManager_bool_time_From(Goose_Time_manage_inf.Rec_TimeSoc, Goose_Time_manage_inf.Rec_Timeus, TIME_MANAGE_GOOSEPUB_REC_SOE, First_Run);	
	Goose_Time_manage_inf.Send_TimeSoc = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
	Goose_Time_manage_inf.Send_Timeus = (gps_sync_inf.Irigb_Clk_Time_Edge.nFrc*g_share_samp_runtime_cfg.hard_int_period_us) + g_share_samp_runtime_cfg.hard_int_period_us;					//变us 
	if(Goose_Time_manage_inf.Send_Timeus>=1000000){
		Goose_Time_manage_inf.Send_Timeus=Goose_Time_manage_inf.Send_Timeus -1000000;
		Goose_Time_manage_inf.Send_TimeSoc =Goose_Time_manage_inf.Send_TimeSoc  +1;
	}

//发送对时管理SOE报文
	Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_GOOSEPUB_SEND_SOE]=Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_GOOSESUB_STATE];
	GoosePub_TimeManager_bool_time_From(Goose_Time_manage_inf.Send_TimeSoc, Goose_Time_manage_inf.Send_Timeus, TIME_MANAGE_GOOSEPUB_SEND_SOE, First_Run);

//接收时间管理SOE的SOC
	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_REC_SOE_UTC]=Goose_Time_manage_inf.Rec_TimeSoc;
//接收时间管理SOE的us数
	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_REC_SOE_1US]=Goose_Time_manage_inf.Rec_Timeus;
//发送时间管理SOE的SOC
	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_SEND_SOE_UTC]=Goose_Time_manage_inf.Send_TimeSoc;
//发送时间管理SOE的us数	
	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_SEND_SOE_1US]=Goose_Time_manage_inf.Send_Timeus;	

	First_Run =0;
}
			  

//1秒任务
void time_manage_1s_task(void)
{
uint32	Bit_map;
uint32	loop_i;
uint32	temp_uint32;


	if(task_time.start_time<ALARM_DELAY_LONG_60){
		return;
	}
	
//对时信号异常
	Goose_Time_manage_inf.Core0_Rec_irigb_state=gps_sync_inf.Irigb_Clk_Time_Edge.time_manage_rec_irigb_inf;		// 对时信号状态(IRIG-B信号状态)	
	Bit_map =(1<<TIME_MANAGE_IRIG_B_NO_SIGNAL) | (1<<TIME_MANAGE_IRIG_B_ERR_CODEELE) | (1<<TIME_MANAGE_IRIG_B_ERR_CHECKSUM) ; //无信号 |校验错-码元错|校验错-校验和错
	Bit_map |= (1<<TIME_MANAGE_IRIG_B_ERR_LEAPSEC) | (1<<TIME_MANAGE_IRIG_B_ERR_TQ);		//校验错-闰秒标志非法 | 时间质量无效
	if((Goose_Time_manage_inf.Core0_Rec_irigb_state & Bit_map )!=0){				//对时信号异常	
		if(DevAlmState[TIME_MANAGE_SYNC_SINGLE_ERR_ALM]==0)
		{		
			Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_SRC_ERR]=SWITCH_ON;
			GoosePub_TimeManager_bool_From(TIME_MANAGE_SRC_ERR, 0);
			DevAlmState[TIME_MANAGE_SYNC_SINGLE_ERR_ALM]=SWITCH_ON;
			input_no_param_alarm_report(TIME_MANAGE_SYNC_SINGLE_ERR_ALM, 1);
						
		}		
	}
	else{
		if(DevAlmState[TIME_MANAGE_SYNC_SINGLE_ERR_ALM]!=0){
			Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_SRC_ERR]=0;
			GoosePub_TimeManager_bool_From(TIME_MANAGE_SRC_ERR, 0);
			DevAlmState[TIME_MANAGE_SYNC_SINGLE_ERR_ALM]=0;
			input_no_param_alarm_report(TIME_MANAGE_SYNC_SINGLE_ERR_ALM, 0);		//信号恢复
		}		
	}


//时间服务状态。置1表示同步异常;0表示正常同步中
	Bit_map=( 1<<TIME_MANAGE_IRIG_B_LOSS_SEVICE ) |(1<<TIME_MANAGE_IRIG_B_ERR_JUMP_1S) |(1<<TIME_MANAGE_IRIG_B_ERR_JUMP_3600S);
	if((Goose_Time_manage_inf.Core0_Rec_irigb_state & Bit_map)!=0)			//对时服务出错
	{
		if(DevAlmState[TIME_MANAGE_SERVICE_ERR_ALM]==0){
			Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_SERVICE_ERR]=SWITCH_ON;
			GoosePub_TimeManager_bool_From(TIME_MANAGE_SERVICE_ERR, 0);
			DevAlmState[TIME_MANAGE_SERVICE_ERR_ALM]=SWITCH_ON;
			input_no_param_alarm_report(TIME_MANAGE_SERVICE_ERR_ALM, 1);			
		}
	}
	else
	{
		if(DevAlmState[TIME_MANAGE_SERVICE_ERR_ALM]==SWITCH_ON){
			Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_SERVICE_ERR]=0;
			GoosePub_TimeManager_bool_From(TIME_MANAGE_SERVICE_ERR, 0);
			DevAlmState[TIME_MANAGE_SERVICE_ERR_ALM]=0;			
			input_no_param_alarm_report(TIME_MANAGE_SERVICE_ERR_ALM, 0);	
		}
	}


//时间跳变 当年，月、日、时、分、秒跳变大于+-1秒时置1;与本机时间恢复一致时清0;时间管理退出时清0。
	if(Goose_Time_manage_inf.Core0_Rec_irigb_state & (1<<TIME_MANAGE_IRIG_B_ERR_JUMP_1S)){		
		if(DevAlmState[TIME_MANAGE_PPS_JUMP_ALM]==0){
			Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_PPS_JUMP_FLAG]=SWITCH_ON;
			GoosePub_TimeManager_bool_From(TIME_MANAGE_PPS_JUMP_FLAG, 0);
			DevAlmState[TIME_MANAGE_PPS_JUMP_ALM]=SWITCH_ON;
			input_no_param_alarm_report(TIME_MANAGE_PPS_JUMP_ALM, 1);				
		}
	}
	else{
		if(DevAlmState[TIME_MANAGE_PPS_JUMP_ALM]==SWITCH_ON){
			Goose_Time_manage_inf.Time_manage_Goose_state[TIME_MANAGE_PPS_JUMP_FLAG]=0;
			GoosePub_TimeManager_bool_From(TIME_MANAGE_PPS_JUMP_FLAG, 0);
			DevAlmState[TIME_MANAGE_PPS_JUMP_ALM]=0;
			input_no_param_alarm_report(TIME_MANAGE_PPS_JUMP_ALM, 0);
		}
	}

	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_CORE0_STATE]=Goose_Time_manage_inf.Core0_Rec_irigb_state;	

//Goose对时管理状态信息
	temp_uint32 =0;
	Bit_map =0x01;
	for(loop_i=0;loop_i<MAX_TIME_MANAGE_NUMBER;loop_i++)
	{
		if(Goose_Time_manage_inf.Time_manage_Goose_state[loop_i]==SWITCH_ON)
		{
			temp_uint32 |=Bit_map;
		}
		Bit_map = Bit_map * 2;
	}
	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_GOOSE_STATE]=temp_uint32;	

	Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_CORE0_TEST_INF]=gps_sync_inf.Irigb_Clk_Time_Edge.Core0_test_inf;

}


//时间同步管理功能状态单点带时间戳
int8 GoosePub_TimeManager_bool_time_From(uint32 sel_soc, uint32 sel_1us, uint32 road_ID, uint32 FirstBrdRun)
{
    GOOSEPUB_DATA_CFG_STRUCT			*pGsPubData;
	TSINGLEGSPUBDATA_STRUCT				*pSingleGsPubData;
	EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
	uint32								Time_Manage_ValueChg = 0;
	uint32								loop_k;
	uint8								TempMapNum;
	uint8								data_type;
	uint8								DiValue;
	UTC_TIME                            TempUtcTime;

    pGsPubData = &GoosePub_TimeMange_Cfg[road_ID];

	TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {							// 该点没有GoosePub
        return TRUE;
    }
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(32);
        return FALSE;
    }

   Time_Manage_ValueChg = 0;
    // 检查是否有变位
    for (loop_k = 0; loop_k < TempMapNum; loop_k++)
    {  // 该遥信有TempMapNum个GoosePub
        if (Time_Manage_ValueChg == SWITCH_ON)
        {
            break;
        }
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[loop_k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(33);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(34);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(35);
            return FALSE;
        }
        data_type = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
        switch (data_type)
        {
			case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:				
				if (Goose_Time_manage_inf.Time_manage_Goose_state[road_ID] == SWITCH_ON)
				{  // On
					DiValue = 2;
				}
				else
				{  // Off
					DiValue = 1;
				}
				if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
				{
					Time_Manage_ValueChg = SWITCH_ON;
				}
				break;
	       
			default:
				break;
        }
        if (Time_Manage_ValueChg == SWITCH_ON)
        {
            break;
        }
    }
    if (Time_Manage_ValueChg != SWITCH_ON)
    {  // 没有变位
        return TRUE;
    }

   // 有变位标志，则填写GoosePub报文
    for (loop_k = 0; loop_k < TempMapNum; loop_k++)
    {  // 该遥信有TempMapNum个GoosePub
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[loop_k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(37);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(38);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(39);
            return FALSE;
        }
        p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];

        data_type         = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;						// 数据类型
        switch (data_type)
        {
			case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
				if (Goose_Time_manage_inf.Time_manage_Goose_state[road_ID] == SWITCH_ON)
				{								// On
					DiValue = 2;
				}
				else
				{								// Off
					DiValue = 1;
				}
				if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
				{
					if (asn1_writeBooln(DiValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
					{
						pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
					}
					else
					{  // 写GoosePub报文出错
						p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
						p_GoosePub_comm_state_monitor_inf->send_err_locate = 25;
						return FALSE;
					}
				}
				break;
	        
			case TP_TIMESTAMP_E_DATA_TYPE:
				RTSocCntUtc_2_GooseUtc_1us(sel_soc, sel_1us, &TempUtcTime);
				if (asn1_writeUtcTimen(&TempUtcTime, pSingleGsPubData->p, TRUE) == TRUE)
				{
					pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
				}
				else
				{
					p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
					p_GoosePub_comm_state_monitor_inf->send_err_locate = 27;
					return FALSE;
				}
				break;

			default:
				input_GoosePub_Common_err_prog(41);
				DiValue = 0;
				return FALSE;
        }
    }
    input_GoosePub_Common_change_prog();
    return TRUE;
}


//时间同步管理功能状态单点
int8 GoosePub_TimeManager_bool_From(uint32 road_ID, uint32 FirstBrdRun)
{
    GOOSEPUB_DATA_CFG_STRUCT			*pGsPubData;
	TSINGLEGSPUBDATA_STRUCT				*pSingleGsPubData;
	EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
	uint32								loop_k;
	uint8								TempMapNum;
	uint8								data_type;
	uint8								DiValue;

    pGsPubData = &GoosePub_TimeMange_Cfg[road_ID];

	TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {							// 该点没有GoosePub
        return TRUE;
    }
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(32);
        return FALSE;
    }

   // 有变位标志，则填写GoosePub报文
    for (loop_k = 0; loop_k < TempMapNum; loop_k++)
    {  // 该遥信有TempMapNum个GoosePub
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[loop_k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(37);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(38);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(39);
            return FALSE;
        }
        p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];

        data_type         = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;						// 数据类型
        switch (data_type)
        {
			case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
				if (Goose_Time_manage_inf.Time_manage_Goose_state[road_ID] == SWITCH_ON)
				{								// On
					DiValue = 2;
				}
				else
				{								// Off
					DiValue = 1;
				}
				if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
				{
					if (asn1_writeBooln(DiValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
					{
						pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
					}
					else
					{  // 写GoosePub报文出错
						p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
						p_GoosePub_comm_state_monitor_inf->send_err_locate = 25;
						return FALSE;
					}
				}
				break;
			default:
				input_GoosePub_Common_err_prog(41);
				DiValue = 0;
				return FALSE;
        }
    }
    input_GoosePub_Common_change_prog();
    return TRUE;
}

#endif
