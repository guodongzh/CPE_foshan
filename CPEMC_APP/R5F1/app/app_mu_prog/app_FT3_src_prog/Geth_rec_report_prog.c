#include "../../app_common_prog/must_all_include.h"


#ifdef	GETH_SV_PUB_FUNC_RUN
void app_set_sys_cmd_data(tx_syscmddata_t *cmd_data, uint32_t nCount);

REC_GETH_REPORT_INF_STRUCT	rec_geth_report_inf;

void geth_monitor_cfg_init(void)
{
	memset(&rec_geth_report_inf,0,sizeof(rec_geth_report_inf));
    
}


//统计MU同步延时时间
void static_Irigb_sync_delay_1s(void)
{
EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_each_time_Geth_pub_samp_src_lib;
static uint32 nTimeState_old=0;
uint32	send_sync_flag;

	if(gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState !=nTimeState_old)		//对时状态没有变化
	{
	//对时源从无到有
		if(((gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState & IRIGB_SYNC_SRC_OK)!=0)&&((nTimeState_old & IRIGB_SYNC_SRC_OK)==0))
		{
			tools_monitor_run_inf.Irigb_sync_delay_time_s=0;
		}
	}
//千兆网监视投入
	send_sync_flag=0;

	p_each_time_Geth_pub_samp_src_lib =&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.each_time_Geth_Pub_sv_lib_data[0];


	if(p_each_time_Geth_pub_samp_src_lib->Alm_State & GETH_PUB_ALM_STATE_SYNC_BIT){
		send_sync_flag = SWITCH_ON;				//置同步标志
	}

//IRIGB有源，SV没有发送同步标志，+1
	if(((gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState & IRIGB_SYNC_SRC_OK)!=0)&&(send_sync_flag==0))
	{
		tools_monitor_run_inf.Irigb_sync_delay_time_s ++;
	}

	nTimeState_old = gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState;
}

void Geth_SVPub_task_1s(void)
{
static uint32 Geth_SVPub_test_state=0;

	static_Irigb_sync_delay_1s();

//向FPGA发送检修状态
	if(Geth_SVPub_test_state!= GooseSub_testunsame.Equ_TestEna)
	{
		Geth_SVPub_test_state = GooseSub_testunsame.Equ_TestEna;
		input_FPGA_Equ_test_state(GooseSub_testunsame.Equ_TestEna);
	}

	if(tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag==SWITCH_ON)		//千兆同步
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_sync_continue_time_s++;
	}
	if(tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag==SWITCH_OFF)		//千兆失步
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_lost_continue_time_s++;
	}
	

}


//向FPGA发送检修状态
//test_state-- MAINTENANCE_ENABLE = 0xAA--为检修状态 
//其它为非检修
void input_FPGA_Equ_test_state(uint8  test_state)
{
tx_syscmddata_t		FPGA_tx_syscmddata;

	
	FPGA_tx_syscmddata.CmdID=CMD_ID_MAINTENANCE;	//检修命令码
	FPGA_tx_syscmddata.Data = test_state;
	app_set_sys_cmd_data(&FPGA_tx_syscmddata,1);			//写一条报文
}

int8 check_Geth_Report_sum(CTRL_LAN_NET_HEAD_INF_STRUCT	*p_Ctrl_Lan_Net_head_Inf,EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT	*p_each_eth_comm_state_monitor_inf)
{
uint32	report_len;
uint32	*p_uint32;
uint32	loop_i;
uint32	cal_sum;
uint32	report_sum;

	report_len = p_Ctrl_Lan_Net_head_Inf->App_Len;

	p_uint32 = (uint32 *)&p_Ctrl_Lan_Net_head_Inf->App_Head;

	cal_sum = 0;
	for(loop_i=0;loop_i< report_len ;loop_i++){
		cal_sum =cal_sum + (*p_uint32);
		p_uint32 ++;
	}
	report_sum = *p_uint32;
	if(report_sum!=cal_sum){
		return FALSE;
	}

	return TRUE;
}

void get_geth_data_valid_mask(uint32 road_number)
{
uint32	bit_map;
uint32	temp_uint32;
uint32	loop_road;
	
	
	if(road_number<=32)
	{
		bit_map =1;
		temp_uint32=0;
		for(loop_road=0;loop_road<road_number;loop_road++)
		{
			temp_uint32 |=bit_map;
			bit_map = bit_map *2;
		}
		rec_geth_report_inf.Geth_valid_flag[0]=temp_uint32;
		return;
	}
	else if(road_number<=64)
	{
		rec_geth_report_inf.Geth_valid_flag[0]=0xFFFFFFFF;

		bit_map =1;
		temp_uint32=0;
		for(loop_road=0;loop_road<road_number-32;loop_road++)
		{
			temp_uint32 |=bit_map;
			bit_map = bit_map *2;

		}
		rec_geth_report_inf.Geth_valid_flag[1]=temp_uint32;
		return;
	}
	else
	{
		rec_geth_report_inf.Geth_valid_flag[0]=0xFFFFFFFF;
		rec_geth_report_inf.Geth_valid_flag[1]=0xFFFFFFFF;

		bit_map =1;
		temp_uint32=0;
		for(loop_road=0;loop_road<road_number-64;loop_road++)
		{
			temp_uint32 |=bit_map;
			bit_map = bit_map *2;

		}
		rec_geth_report_inf.Geth_valid_flag[2]=temp_uint32;
		return;
	}

}


bool app_recvfrom_geth(uint8_t *p_car_geth)
{

	ALL_CTRL_LAN_NET_REPORT_STRUCT	*p_All_Ctrl_Lan_Net_Report;
	CTRL_LAN_NET_HEAD_INF_STRUCT	*p_Ctrl_Lan_Net_head_Inf;
	CTRL_LAN_NET_YC_DATA_STRUCT		*p_Ctrl_Lan_Net_YC_Data;
	EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT	*p_each_eth_comm_state_monitor_inf;
	ALL_GETH_PUB_SAMP_SRC_LIB_STRUCT		*p_all_Geth_Pub_samp_src_lib;
	EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT		*p_each_time_Geth_Pub_samp_src_lib;
	REAL_SV_DATA_STRUCT							*p_real_SV_data;
	uint32	port_ID;
    car_rx_t *p_car         = (car_rx_t *)p_car_geth;
	uint32	loop_i;
	uint32	road_number;
	uint32	bit_map;

#ifndef	WINNT	
	uint32	hard_int_AD_samp_fre_coeff;			//硬中断与AD采样的分频比
#endif

	p_each_eth_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[0];
	if(p_car->src_port>32){
		p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=1;
	}


	port_ID= p_car->src_port / 2;
	p_each_eth_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[port_ID];

    // 检查端口号错误：遍历GETH_SV配置表，校验src_port是否在有效范围内
    {
        uint8 i;
        bool valid_sv_src_port = FALSE;
        for (i = 0; i < app_port_cfg_table.sv_geth_count; i++)
        {
            if (app_port_cfg_table.sv_geth_entries[i].sv_geth_src_port == p_car->src_port)
            {
                valid_sv_src_port = TRUE;
                break;
            }
        }
        if (!valid_sv_src_port)
        {
            p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_eth_comm_state_monitor_inf->rec_err_locate=2;
            return FALSE;
        }
    }


    // 检查帧头错误
    if (p_car->fream_head != FPGA_TO_CPU)
    {
        p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=3;
		return FALSE;
    }

    // 检查帧类型错误
    if (p_car->port_type != FRAME_TYPE_GETH)
    {
        p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=4;
		return FALSE;
    }

	p_All_Ctrl_Lan_Net_Report =(ALL_CTRL_LAN_NET_REPORT_STRUCT	*) &p_car->payload;
	p_Ctrl_Lan_Net_head_Inf =&p_All_Ctrl_Lan_Net_Report->Ctrl_Lan_Net_Head_inf;
	p_Ctrl_Lan_Net_YC_Data =(CTRL_LAN_NET_YC_DATA_STRUCT *) &p_All_Ctrl_Lan_Net_Report->Tag_Flag;

	if(p_All_Ctrl_Lan_Net_Report->Eth_Type!=Enet_htons(ETHTYPE_CTRL_LAN_GETH))
	{
        p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=10;
		return FALSE;		
	}

	if(p_Ctrl_Lan_Net_head_Inf->App_Head!=0x0564){
		p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=11;
		return FALSE;
	}
	 
//检查校验和
	if(check_Geth_Report_sum(p_Ctrl_Lan_Net_head_Inf,p_each_eth_comm_state_monitor_inf)==FALSE){
		p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=12;
		return FALSE;
	}

	if(p_Ctrl_Lan_Net_head_Inf->Tag_Number !=1){									//区域个数为1
		p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=13;
		return FALSE;
	}
	if(p_All_Ctrl_Lan_Net_Report->Tag_Flag!=CTRL_NET_LAN_INT32_TAG){					//不是有符号32Bit
		p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=14;
		return FALSE;			
	}

	road_number=p_Ctrl_Lan_Net_YC_Data->YC_Data_Num;
	if(road_number>MAX_GETH_PUB_ROAD_NUMBER)
	{
		p_each_eth_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_eth_comm_state_monitor_inf->rec_err_locate=15;
		return FALSE;	
	}

	if(rec_geth_report_inf.first_run_flag!=SWITCH_ON)
	{
		get_geth_data_valid_mask(road_number);
		rec_geth_report_inf.first_run_flag=SWITCH_ON;
	}

    p_each_eth_comm_state_monitor_inf->rec_socket_ok_number++;          //接收正确个数
    p_each_eth_comm_state_monitor_inf->not_rec_time_1s=0;

	p_all_Geth_Pub_samp_src_lib=&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib;
	p_all_Geth_Pub_samp_src_lib->Geth_Pub_wr_p++;
	p_all_Geth_Pub_samp_src_lib->Geth_Pub_wr_p &=MAX_SAMP_BUFF_NUMBER;

	p_all_Geth_Pub_samp_src_lib->Geth_Pub_clear_p=p_all_Geth_Pub_samp_src_lib->Geth_Pub_wr_p+2;
	p_all_Geth_Pub_samp_src_lib->Geth_Pub_clear_p &=MAX_SAMP_BUFF_NUMBER;

    p_all_Geth_Pub_samp_src_lib->Geth_Port_ID   =   port_ID;                    //网口序号
    p_all_Geth_Pub_samp_src_lib->Appid=p_car->appid;
    p_all_Geth_Pub_samp_src_lib->StNum=p_Ctrl_Lan_Net_head_Inf->StNum;
    p_all_Geth_Pub_samp_src_lib->SqNum=p_Ctrl_Lan_Net_head_Inf->SqNum;
    p_all_Geth_Pub_samp_src_lib->T_Delay_Rated_us=p_Ctrl_Lan_Net_head_Inf->T_Dly_Rated;


	p_each_time_Geth_Pub_samp_src_lib =&p_all_Geth_Pub_samp_src_lib->each_time_Geth_Pub_sv_lib_data[p_all_Geth_Pub_samp_src_lib->Geth_Pub_clear_p];
	p_each_time_Geth_Pub_samp_src_lib->rec_flag =0;			//清接收标志
    p_each_time_Geth_Pub_samp_src_lib =&p_all_Geth_Pub_samp_src_lib->each_time_Geth_Pub_sv_lib_data[p_all_Geth_Pub_samp_src_lib->Geth_Pub_wr_p];
	p_each_time_Geth_Pub_samp_src_lib->rec_flag =SWITCH_ON;		//置接收标志
	p_each_time_Geth_Pub_samp_src_lib->samp_cnt=p_Ctrl_Lan_Net_head_Inf->Samp_Cnt;
    p_each_time_Geth_Pub_samp_src_lib->Alm_State=p_Ctrl_Lan_Net_head_Inf->Alm_State;

	if((p_each_time_Geth_Pub_samp_src_lib->Alm_State & GETH_REPORT_ALARM_SYNC_BIT)==GETH_REPORT_ALARM_SYNC_BIT)		//同步状态
	{
		if(tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag!=SWITCH_ON)		//千兆同步
		{
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag=SWITCH_ON;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_sync_continue_time_s = 0;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_lost_2_sync_number++;		//千兆失步到同步次数
		}
	}
	else            //失步状态
	{
		if(tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag!=SWITCH_OFF)		//千兆失步
		{
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.rec_Geth_sync_flag=SWITCH_OFF;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_lost_continue_time_s = 0;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_sync_2_lost_number++;		//千兆同步到失步次数
		}
	}

	if(p_each_time_Geth_Pub_samp_src_lib->samp_cnt==0)
	{
		p_all_Geth_Pub_samp_src_lib->Geth_send_TimeStamp=p_car->time_cnt;		//千兆网发送的时间戳
		p_all_Geth_Pub_samp_src_lib->PPS_TimeStamp=	gps_sync_inf.Irigb_Clk_Time_Edge.nHwClkTag;			//PPS的时间戳
	}


	if((p_each_eth_comm_state_monitor_inf->expect_rec_cnt!=p_each_time_Geth_Pub_samp_src_lib->samp_cnt)&&(p_each_time_Geth_Pub_samp_src_lib->samp_cnt!=0))
	{
		if(task_time.start_time>10)						//10秒后统计
		{
			p_each_eth_comm_state_monitor_inf->rec_lost_number++;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_rec_lost_number ++;	
			tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_GETH_LOST_NUMBER]++;
		}
	}


#ifndef	WINNT	
	hard_int_AD_samp_fre_coeff = spi_init_param_shm.ad_samp_ratio/SAMP_RATED_DOT_1SEC;
	p_each_eth_comm_state_monitor_inf->expect_rec_cnt=p_each_time_Geth_Pub_samp_src_lib->samp_cnt + hard_int_AD_samp_fre_coeff;
	if(p_each_eth_comm_state_monitor_inf->expect_rec_cnt >= spi_init_param_shm.ad_samp_ratio)
	{
		p_each_eth_comm_state_monitor_inf->expect_rec_cnt = 0;
	}

	if((p_each_time_Geth_Pub_samp_src_lib->samp_cnt % hard_int_AD_samp_fre_coeff)!=0)				
	{
		if(task_time.start_time>10)						//10秒后统计
		{
			p_each_eth_comm_state_monitor_inf->rec_lost_number++;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_rec_lost_number ++;	
			tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_GETH_LOST_NUMBER]++;
		}
	}
#endif
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_REC_OK_NUMBER]++;

	for(loop_i=0;loop_i<4;loop_i++)
	{
		p_each_time_Geth_Pub_samp_src_lib->Invalid_flag[loop_i]=p_Ctrl_Lan_Net_YC_Data->Channel_Valid_flag[loop_i];
		if((p_each_time_Geth_Pub_samp_src_lib->Invalid_flag[loop_i] & rec_geth_report_inf.Geth_valid_flag[loop_i])!=0)
		{
			tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_REC_INVALID_NUMBER]++;
		}
	}
//填写实时数据
	bit_map = 1;

	for(loop_i=0;loop_i<road_number;loop_i++)
	{
		p_real_SV_data =&p_each_time_Geth_Pub_samp_src_lib->SV_data[loop_i];
		p_real_SV_data->val=p_Ctrl_Lan_Net_YC_Data->Value[loop_i];

		if((loop_i % 32)==0){					//从Bit1开始
			bit_map = 1;
		}
		p_real_SV_data->quility=0;

		if((p_each_time_Geth_Pub_samp_src_lib->Invalid_flag[loop_i/32] & bit_map)!=0)					//该通道无效
		{	
			p_real_SV_data->quility=IEC61850_SV_QUITITY_INVALID;		//置无效标志
		}
		if((p_each_time_Geth_Pub_samp_src_lib->Alm_State & GETH_PUB_ALM_STATE_AD_ERR_BIT)!=0){		//AD故障
			p_real_SV_data->quility =IEC61850_SV_QUITITY_INVALID;
		}	

		if((p_each_time_Geth_Pub_samp_src_lib->Alm_State & GETH_PUB_ALM_STATE_CHECK_BIT)!=0){			//检修状态
			p_real_SV_data->quility |=IEC61850_SV_QUITITY_CHECK;
		}


		bit_map = bit_map * 2;
	}

	return TRUE;
}


#endif