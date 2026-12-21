#include <stdio.h>
#include <string.h>
#include "../../app_common_prog/must_all_include.h"



#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN

IEC61850_SV_SEND_STRUCT		all_send_IEC92_buff;
SEND_ADJ_CNT_STRUCT			send_adj_cnt;

void input_SVPub_real_data(uint8 sv_send_ID);
int8 send_sv_to_fpga(uint8 send_sv_ID,uint8 send_sv_number);
int8 send_all_sv_to_fpga(void);



void refresh_pps_cnt_Hard_Int(void)
{
uint32	bit_map;

	bit_map =IRIGB_SYNC_FPGA_FOLLOW_STATE | IRIGB_SYNC_CPU_FOLLOW_STATE;

//在同步状态下
	if ((gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState & bit_map) == bit_map)			//FPGA和CPU都置同步时，置同步状态
	{
		send_adj_cnt.slave_sync_flag=TRUE;	
	}
	else if ((gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState &  IRIGB_SYNC_KEEP_STATE) == IRIGB_SYNC_KEEP_STATE)		//守时，置同步状态
	{
		send_adj_cnt.slave_sync_flag=TRUE;	
	}
	else
	{
		send_adj_cnt.slave_sync_flag=FALSE;
	}

}


// #################################################################
//		SV-9-2 发送程序
// #################################################################
//填写SVPub9-2报文实时数据
void input_SVPub_realdata(void)
{
CLK_TIME_EDGE	*p_Clk_Time_Edge;
uint32	SVPub_Cnt;
uint16	loop_i;
uint8   sv_send_number;
static uint32 nfrc_expect=0;
static uint32 nFrc_old=0;

    /* 采样配置非法时禁止SV业务出口，避免其他调用路径绕过中断层门控。 */
    if (g_share_samp_runtime_cfg.valid == SWITCH_OFF)
    {
        return;
    }


	p_Clk_Time_Edge=&gps_sync_inf.Irigb_Clk_Time_Edge;
	if(p_Clk_Time_Edge->nFrc==nFrc_old)
	{
		tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_FRC_ERR_NUMBER]+=10000;
	}
	if(p_Clk_Time_Edge->nFrc!=nfrc_expect)
	{
		tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_FRC_ERR_NUMBER]+=1;		

	}
	nFrc_old =p_Clk_Time_Edge->nFrc;
	nfrc_expect =p_Clk_Time_Edge->nFrc+1;
	if(nfrc_expect>=SAMP_RATED_DOT_1SEC)
	{
		nfrc_expect =0;
	}
	SVPub_Cnt =p_Clk_Time_Edge->nFrc;	

	if((p_Clk_Time_Edge->nTimeState & IRIGB_SYNC_FPGA_FOLLOW_STATE)==IRIGB_SYNC_FPGA_FOLLOW_STATE){				//外部同步状态下，frc异常 则置失步
		if(SVPub_Cnt >=SAMP_RATED_DOT_1SEC){		
			SVPub_Cnt =SVPub_Cnt % SAMP_RATED_DOT_1SEC;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_cnt_err_number++;
			
			send_adj_cnt.send_cnt_err_not_sync_delay =3*SAMP_RATED_DOT_1SEC;					//持续3秒发送失步标志 5000*3
		}
		if(send_adj_cnt.send_cnt_err_not_sync_delay>0){				//CNT出错置失步标志
			send_adj_cnt.send_cnt_err_not_sync_delay--;
		}
	}
	else{													//外部失步状态下
		if(SVPub_Cnt >=SAMP_RATED_DOT_1SEC){		
			SVPub_Cnt =SVPub_Cnt % SAMP_RATED_DOT_1SEC;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_cnt_err_number++;			
		}
		send_adj_cnt.send_cnt_err_not_sync_delay=0;
	}

//SV_Pub 在CCD没有定义
	if(all_ccd_SVPub_inf.SVPub_ccd_define_flag!=SWITCH_ON){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 2;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return ;
	}


	if((tools_monitor_run_inf.base.Equ_alarm_state_flag &(1<<EQU_ALARM_ST_FILE_CCD_ERROR))!=0){	//CCD出错
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 3;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}
	//CCD的CRC与计算的CRC不一致
	if((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1<<EQU_ALARM_CCD_NOT_SAME_ERROR))!=0){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 4;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}
	if((tools_monitor_run_inf.base.Equ_alarm_state_flag &(1<<EQU_ALARM_ST_FILE_CFG_ERROR))!=0){	//CFG出错
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 5;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}

	if((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1<<EQU_ALARM_ST_SETTING_ERR_ALM))!=0){	//定值出错
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 6;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}

	if((tools_monitor_run_inf.base.mu_alarm_state_flag &(1<<MU_RUN_ALARM_BIAOBIAN_ERROR))!=0){		//标变出错
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 7;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}

	if(all_send_IEC61850_92_cfg.send_uniform_delay_point_bak!=all_send_IEC61850_92_cfg.send_uniform_delay_point){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 8;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}
	if(all_send_IEC61850_92_cfg.send_uniform_delay_point>8){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 9;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}


//配置文件出错
	if(all_send_IEC61850_92_cfg.cfgFlag!=SWITCH_ON){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 10;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}

#ifdef	KAIPU_TEST_MODE	
	if(get_5v_state()==TRUE){						//5V电压低闭锁SV发送	
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 11;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}

//DI1插件收到后，即检修状态收到后，再发送SVPub
	if((task_time.start_time < 35)&&(all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[0].rec_can_flag!=SWITCH_ON))
	{
		send_adj_cnt.sv_send_cnt =(int16) (SVPub_Cnt-all_send_IEC61850_92_cfg.send_uniform_delay_point);
		if(send_adj_cnt.sv_send_cnt<0)
		{
			send_adj_cnt.sv_send_cnt=send_adj_cnt.sv_send_cnt+SAMP_RATED_DOT_1SEC;
		}
		send_adj_cnt.not_sync_cnt=	send_adj_cnt.sv_send_cnt;
		return;
	}
#endif


	if(task_time.start_time<15)			//对时逻辑为10秒，15秒后再发送SvPub
	{
		send_adj_cnt.sv_send_cnt =(int16) (SVPub_Cnt-all_send_IEC61850_92_cfg.send_uniform_delay_point);
		if(send_adj_cnt.sv_send_cnt<0)
		{
			send_adj_cnt.sv_send_cnt=send_adj_cnt.sv_send_cnt+SAMP_RATED_DOT_1SEC;
		}
		send_adj_cnt.not_sync_cnt=	send_adj_cnt.sv_send_cnt;
		return;
	}

	refresh_pps_cnt_Hard_Int();		//SV发送同步管理

//取数据库	
	if((send_adj_cnt.send_cnt_err_not_sync_delay>10)){			//外部同步状态下，frc异常 则置失步
		send_adj_cnt.not_sync_cnt++;
		if(send_adj_cnt.not_sync_cnt>=SAMP_RATED_DOT_1SEC){
			send_adj_cnt.not_sync_cnt=0;
		}
		send_adj_cnt.sv_send_cnt=send_adj_cnt.not_sync_cnt;
		send_adj_cnt.sync_delay=0;
		send_adj_cnt.sync_flag=0;					//SV同步发送标志置失步
	}
	else{
//获取同步标志和CNT
//都没有同步
		if((send_adj_cnt.slave_sync_flag==FALSE) &&(send_adj_cnt.sync_flag==0)){
			send_adj_cnt.sync_2_nosync_delay=0;
			send_adj_cnt.not_sync_cnt++;
			if(send_adj_cnt.not_sync_cnt>=SAMP_RATED_DOT_1SEC){
				send_adj_cnt.not_sync_cnt=0;
			}
			send_adj_cnt.sv_send_cnt=send_adj_cnt.not_sync_cnt;
			send_adj_cnt.sync_delay=0;
		}
//读到的同步,发送没有同步
		else if((send_adj_cnt.slave_sync_flag==TRUE) &&(send_adj_cnt.sync_flag==0)){
			send_adj_cnt.sync_2_nosync_delay=0;
			send_adj_cnt.sync_delay++;
			if(((SVPub_Cnt-all_send_IEC61850_92_cfg.send_uniform_delay_point)==0)&&(send_adj_cnt.sync_delay>=1000))
			{
				send_adj_cnt.sv_send_cnt = 0;
				send_adj_cnt.not_sync_cnt=0;
				send_adj_cnt.sync_flag=1;
			}
			else{
				send_adj_cnt.not_sync_cnt++;
				if(send_adj_cnt.not_sync_cnt>=SAMP_RATED_DOT_1SEC){
					send_adj_cnt.not_sync_cnt=0;
				}
				send_adj_cnt.sv_send_cnt =send_adj_cnt.not_sync_cnt;
				send_adj_cnt.sync_flag=0;
			}
		}
//读到的没有同步,发送同步
		else if((send_adj_cnt.slave_sync_flag==FALSE) &&(send_adj_cnt.sync_flag==1)){
			send_adj_cnt.sync_2_nosync_delay++;
			
			send_adj_cnt.not_sync_cnt++;
			if(send_adj_cnt.not_sync_cnt>=SAMP_RATED_DOT_1SEC){
				send_adj_cnt.not_sync_cnt=0;
			}
			send_adj_cnt.sv_send_cnt=send_adj_cnt.not_sync_cnt;
			send_adj_cnt.sync_delay=0;
			send_adj_cnt.sync_flag=0;
		}

	//都同步
		else if((send_adj_cnt.slave_sync_flag==TRUE) &&(send_adj_cnt.sync_flag==1)){
			send_adj_cnt.sync_2_nosync_delay=0;
			send_adj_cnt.sv_send_cnt =(int16) (SVPub_Cnt-all_send_IEC61850_92_cfg.send_uniform_delay_point);
			if(send_adj_cnt.sv_send_cnt<0)
			{
				send_adj_cnt.sv_send_cnt=send_adj_cnt.sv_send_cnt+SAMP_RATED_DOT_1SEC;
			}
			send_adj_cnt.not_sync_cnt=	send_adj_cnt.sv_send_cnt;
			send_adj_cnt.sync_delay=0;
		}
	}

	sv_send_number =0;
// ######################	填写SV发送数据 ###############################################
	if(task_time.start_time > ALARM_DELAY_LONG_60){
		if(send_adj_cnt.slave_sync_flag == FALSE){
			if(send_adj_cnt.slave_sync_flag_bak == TRUE){
				tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_sync_change_number++;		//SVpub同步改变次数
				send_adj_cnt.slave_sync_flag_bak = FALSE;
			}
		}
	}

	for(loop_i=0;loop_i<PII_MAX_SVPUB_NUM;loop_i++){
		if(all_send_IEC92_buff.each_iec61850_sv_send[loop_i].frame_flag!=SWITCH_ON){
			continue;
		}
		sv_send_number++;
		input_SVPub_real_data(loop_i);			//填写SVPub的实时数据
	}
	
	if(sv_send_number==0){							//SV报文一帧也没有发送
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 20;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
	}
}

//send_frame_ID--发送IEC的序号
//data_buff--输出缓存区,一个32位为数据, 第2个为状态
//返回：通道个数
//填写偶数的点号
int16	fetch_data_from_lib_Geth_Pub(const uint8 send_frame_ID,uint32 *p_data_buff)
{
ALL_GETH_PUB_SAMP_SRC_LIB_STRUCT		*p_all_Geth_Pub_samp_src_lib;
EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_each_time_Geth_pub_samp_src_lib;
REAL_SV_DATA_STRUCT		*p_real_sv_out_data;
uint32	SV_send_number;
uint32	loop_road;

	p_all_Geth_Pub_samp_src_lib=&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib;
    p_each_time_Geth_pub_samp_src_lib =&p_all_Geth_Pub_samp_src_lib->each_time_Geth_Pub_sv_lib_data[p_all_Geth_Pub_samp_src_lib->Geth_Pub_wr_p];

	SV_send_number =all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[send_frame_ID].send_road_number;
	
	for(loop_road=0;loop_road<SV_send_number; loop_road++)
	{

		p_real_sv_out_data = &p_each_time_Geth_pub_samp_src_lib->SV_data[loop_road];
		*p_data_buff=Enet_htonl(p_real_sv_out_data->val);				//数值
		p_data_buff++;

		*p_data_buff=Enet_htonl(p_real_sv_out_data->quility);			//品质位
		p_data_buff++;
		if((p_real_sv_out_data->quility & IEC61850_SV_QUITITY_ALL)!=0){
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_Data_Invalid_location=10;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_Data_Invalid_number++;
		}
	}

	return TRUE;
}


//扩展9-2LE 填写SV发送数据
void input_SVPub_real_data(uint8 sv_send_ID)
{
EACH_SEND_IEC61850_92_CFG_STRUCT *p_each_iec61850_92_cfg;
EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_each_time_Geth_pub_samp_src_lib;
uint32	*p_uint32;
uint16	*p_uint16;
uint8	*p_uint8;
uint8 	*p_send_iec61850_report_uint8;
static uint16 sv_send_cnt_expect=0;
uint32	sv_send_cnt;


//总配置没有
	if(all_send_IEC61850_92_cfg.cfgFlag != SWITCH_ON){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 31;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}
//所在配置没有配置
	p_each_iec61850_92_cfg= &all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[sv_send_ID];
	if(p_each_iec61850_92_cfg->cfgFlag !=SWITCH_ON){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 32;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}


	p_send_iec61850_report_uint8 = (uint8 *)p_each_iec61850_92_cfg->iec_92_log_addr.iec92_address;
//从数据库中数据,填以太网
	p_uint32 =(uint32 *)(p_send_iec61850_report_uint8+p_each_iec61850_92_cfg->iec_92_log_addr.samp_dat);
	if(p_each_iec61850_92_cfg->iec_92_log_addr.samp_dat_address!=(uint32)p_uint32){			//地址不对
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 33;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return;
	}

	fetch_data_from_lib_Geth_Pub(sv_send_ID,p_uint32);					//p_int32 --采样数据地址 填写数据缓存区
	
    p_each_time_Geth_pub_samp_src_lib =&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.each_time_Geth_Pub_sv_lib_data[all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.Geth_Pub_wr_p];


	sv_send_cnt = p_each_time_Geth_pub_samp_src_lib->samp_cnt + 6;
	
#ifndef	WINNT
	if(sv_send_cnt>=spi_init_param_shm.ad_samp_ratio)
	{
		sv_send_cnt = sv_send_cnt -spi_init_param_shm.ad_samp_ratio;
	}	
	sv_send_cnt = sv_send_cnt /(spi_init_param_shm.ad_samp_ratio/SAMP_RATED_DOT_1SEC);			//100K转5K
#endif
	send_adj_cnt.sv_send_cnt = sv_send_cnt;

//同步标志
	if(p_each_time_Geth_pub_samp_src_lib->Alm_State & GETH_PUB_ALM_STATE_SYNC_BIT){
		send_adj_cnt.sync_flag = 1;
	}
	else{
		send_adj_cnt.sync_flag = 0;
	}


	if(send_adj_cnt.sv_send_cnt==0)									//SV发送CNT=0时刻
	{
		send_adj_cnt.SV_92_Cnt0_send_TimeStamp =gps_sync_inf.Irigb_Clk_Time_Edge.Hard_Int_CLkTag + 3 * HARD_INT_PERIOD_US *FPGA_FREQ_MHZ;			//延时3个中断沿
		send_adj_cnt.PPS_TimeStamp= gps_sync_inf.Irigb_Clk_Time_Edge.nHwClkTag;			//PPS的时间戳
	}
//填CNT值
	p_uint16=(uint16 *)(p_send_iec61850_report_uint8+p_each_iec61850_92_cfg->iec_92_log_addr.samp_cnt);
	*p_uint16= htons_86(send_adj_cnt.sv_send_cnt);
	if((send_adj_cnt.sv_send_cnt!=sv_send_cnt_expect)&&(task_time.start_time>36))
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_cnt_jump_number++;
		if(send_adj_cnt.sv_send_cnt!=0)					//跳变时不是0
		{
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_cnt_err_number++;
		}
		tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_SVPUB_SEND_LOST_NUMBER]++;
	}

	sv_send_cnt_expect=send_adj_cnt.sv_send_cnt +1;
	if(sv_send_cnt_expect>=SAMP_RATED_DOT_1SEC)
	{
		sv_send_cnt_expect = 0;
	}
//同步标志
	p_uint8=(uint8  *)(p_send_iec61850_report_uint8+p_each_iec61850_92_cfg->iec_92_log_addr.samp_syn);
	*p_uint8= send_adj_cnt.sync_flag;
	if(task_time.start_time > ALARM_DELAY_LONG_60){
		if(send_adj_cnt.sync_flag == 0){
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_lost_sync_number++;		//SVpub发送失步计数
		}
	}
	send_all_sv_to_fpga();
}


int8 send_all_sv_to_fpga(void)
{
uint8	loop_i;
uint8	ret_val=TRUE;
uint8	send_sv_number;

	
	send_sv_number =0;
	for(loop_i=0;loop_i<PII_MAX_SVPUB_NUM;loop_i++){
		if(all_send_IEC92_buff.each_iec61850_sv_send[loop_i].frame_flag!=SWITCH_ON){
			continue;
		}
		if(send_sv_to_fpga(loop_i,send_sv_number)==FALSE){
			ret_val =FALSE;
		}
		send_sv_number++;
	}
	if(send_sv_number==0){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 34;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		ret_val =FALSE;
	}
	
	return ret_val;
}



//SV报文发送
int8 send_sv_to_fpga(uint8 send_sv_ID,uint8 send_sv_number)
{
uint8	*p_sv_start_address;
IEC61850_Frame_STRUCT	*p_sv_frame;
uint32 vlan_ID;
uint32 *p_uint32;
ENET_SEND_PORT_DEF_STRUCT           enet_send_port_def;


//从数据库中数据,填以太网
	p_sv_frame =&all_send_IEC92_buff.each_iec61850_sv_send[send_sv_ID];
//判断点对点是否发送SV报文
	if(p_sv_frame->frame_flag != SWITCH_ON){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 35;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
		return FALSE;
	}

	p_uint32 =(uint32 *)&p_sv_frame->tci;
	vlan_ID = *p_uint32;
	p_sv_start_address =(uint8 *) &p_sv_frame->apdu[0];
    memset(&enet_send_port_def, 0, sizeof(enet_send_port_def));
    enet_send_port_def.enet_send_Port_type = OUTSIDE_HECTO_METH_TYPE;  // 发送以太网类型，内网0x41，外网0x02
    enet_send_port_def.nEthMask[0]         = p_sv_frame->eth_send_mask;
    statistics_eth_send_number(&enet_send_port_def);

    if (sendto_raw_socket(1,                                              // 发送优先级
                              ETH_SEND_SVPUB_SOCKET_ID,                       // Socket序号，填写到队列
                              p_sv_start_address,                             // 报文类型后面的内容
                              p_sv_frame->apduLength,                                    // 报文长度
                              0,                                              // 发送标志
                              enet_send_port_def,                             // 发送的端口
                              &p_sv_frame->mac_dest_addr[0],					// 目的MAC地址
                              htons_86(ETHTYPE_SV),								// 报文类型
							  htonl_86(vlan_ID)) == TRUE){

		tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_SVPUB_SEND_NUMBER]++;			//SV发送帧数


		tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_SV_92_SEND_OK_NUMBER]++;
		tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_SV_92_PUB_ERROR]=0;
	}
	else
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location = 36;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number++;
	}
	
	return TRUE;
}

#endif