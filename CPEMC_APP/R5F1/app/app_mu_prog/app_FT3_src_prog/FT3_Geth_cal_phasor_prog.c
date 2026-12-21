#include "../../app_common_prog/must_all_include.h"
#include <math.h>

#if ((defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))

ALL_MONITOR_GETH_FT3_SAMP_VAL_STRUCT		all_monitor_Geth_FT3_samp_val;
ALL_MONITOR_GETH_FT3_PHASOR_VAL_STRUCT		all_monitor_Geth_FT3_phasor_val;
ALL_MONITOR_GETH_FT3_ROAD_CFG_STRUCT		all_monitor_Geth_Ft3_road_cfg;

extern float32 cos_const[SVPUB_SAMP_RATE_PERIOD_MAX];
extern float32 sin_const[SVPUB_SAMP_RATE_PERIOD_MAX];

float32 fn_cal_jiao(float32 real_float,float32 im_float);

#endif

// ######################################################################################
//		千兆程序区
// ######################################################################################
#ifdef GETH_SV_PUB_FUNC_RUN

//获得千兆网各通道配置信息
void input_monitor_Geth_cfg_prog(void)
{
uint32	loop_road;
CCD_SARRD_STRUCT	*p_ccd_sAddr;
EACH_SEND_IEC61850_92_CFG_STRUCT	*p_each_send_Iec61850_92_cfg;
EACH_MONITOR_ROAD_CFG_STRUCT		*p_each_monitor_road_cfg;
EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_each_time_Geth_pub_samp_src_lib;
uint32	Port_ID;
uint32	Geth_send_port;
uint32	road_property;
uint32	road_name_code;

//获取各通道配置信息
	p_each_send_Iec61850_92_cfg = &all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[0];

	all_monitor_Geth_Ft3_road_cfg.road_number = p_each_send_Iec61850_92_cfg->send_road_number;

	Geth_send_port=Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32;
	Port_ID = 0;
	for(loop_road=0;loop_road<16;loop_road++)
	{
		if((Geth_send_port & (1<<(2 * loop_road)))!=0)
		{
			Port_ID = loop_road;
			break;
		}
	}

	all_monitor_Geth_Ft3_road_cfg.port_ID=Port_ID + 1;

	all_monitor_Geth_Ft3_road_cfg.SFP_type = ETH_SFP_GETH_SV_TYPE;		//网口类型：千兆以太网
	
	p_each_time_Geth_pub_samp_src_lib =&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.each_time_Geth_Pub_sv_lib_data[0];

//获取配置信息		
	for(loop_road = 0; loop_road<p_each_send_Iec61850_92_cfg->send_road_number;loop_road++)
	{
		p_each_monitor_road_cfg =&all_monitor_Geth_Ft3_road_cfg.road_cfg[loop_road];

//获得通道性质
		p_ccd_sAddr=&p_each_send_Iec61850_92_cfg->SVPub_send_sAddr[loop_road];		
		if(p_ccd_sAddr->A_Func_Slot_Type==AD_SAMP_A_TYPE)			//AD采集
		{
			road_property=all_Src_SV_cfg.AD_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].AD_samp_peizhi[p_ccd_sAddr->C_Road_ID].road_property;
			road_name_code =all_Src_SV_cfg.AD_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].AD_samp_peizhi[p_ccd_sAddr->C_Road_ID].road_name_code;
		}
		else if(p_ccd_sAddr->A_Func_Slot_Type==FT3_SUB_SAMP_A_TYPE)
		{
			road_property=all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].FT3_Sub_samp_peizhi[p_ccd_sAddr->C_Road_ID].road_property;
			road_name_code=all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].FT3_Sub_samp_peizhi[p_ccd_sAddr->C_Road_ID].road_name_code;
	
		}
		else
		{
			road_property =0;
			road_name_code = 0xFF;			//备用
		}
		p_each_monitor_road_cfg->road_property = road_property;
//有效标志
		if((p_each_time_Geth_pub_samp_src_lib->Invalid_flag[loop_road/32] & (1<<(loop_road %32)))!=0)
		{
			p_each_monitor_road_cfg->Invalid_flag =1;
		}
		else
		{
			p_each_monitor_road_cfg->Invalid_flag=0;
		}
		
		p_each_monitor_road_cfg->send_flag =1;
		p_each_monitor_road_cfg->road_name_code=road_name_code;
		p_each_monitor_road_cfg->input_rated_code= 1.0f;
		p_each_monitor_road_cfg->output_rated_value = 1.0f;
	}

}

//计算千兆有效值程序
int32 cal_Geth_monitor_phasor_prog(void)
{
uint32	loop_road;
uint32	loop_time;
CCD_SARRD_STRUCT	*p_ccd_sAddr;
ALL_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_all_Geth_Pub_samp_src_lib;
EACH_SEND_IEC61850_92_CFG_STRUCT	*p_each_send_Iec61850_92_cfg;
EACH_MONITOR_ROAD_CFG_STRUCT		*p_each_monitor_road_cfg;
REAL_IM_STRUCT						*p_Real_Im_value;
float32	tmp_float32;
float32	sum_cos;
float32	sum_sin;
float32	Lsb_float32;
float32 average_val;
float32 sqrt_average_val;
uint32	fetch_Geth_samp_p;
uint32	fetch_Geth_samp_p_src;


//没有收到即断链，将所有值置0
	memset((char *)&all_monitor_Geth_FT3_phasor_val,0,sizeof(all_monitor_Geth_FT3_phasor_val));

	p_each_send_Iec61850_92_cfg = &all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[0];
	
	//判断千兆网是否断链
	if((tools_monitor_run_inf.base.mu_alarm_state_flag & (1<<MU_RUN_ALARM_GETH_SV_PUB_ERROR))!=0)
	{
		all_monitor_Geth_Ft3_road_cfg.comm_state =	1;					//断链	
		return FALSE;
	}
	else
	{
		all_monitor_Geth_Ft3_road_cfg.comm_state =0;					//正常
	}
	
	p_all_Geth_Pub_samp_src_lib=&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib;

	fetch_Geth_samp_p_src=p_all_Geth_Pub_samp_src_lib->Geth_Pub_wr_p- FETH_SVPUB_SAMP_RATE_PERIOD;
	fetch_Geth_samp_p_src &=MAX_SAMP_BUFF_NUMBER;


//计算交流和直流有效值
	for(loop_road = 0; (loop_road<all_monitor_Geth_Ft3_road_cfg.road_number) &&(loop_road<MAX_MU_OUTPUT_ROAD_NUMBER);loop_road++)
	{		
		p_ccd_sAddr=&p_each_send_Iec61850_92_cfg->SVPub_send_sAddr[loop_road];	
		
		if(p_ccd_sAddr->A_Func_Slot_Type==AD_SAMP_A_TYPE)			//AD采集
		{
			Lsb_float32=all_Src_SV_cfg.AD_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].AD_samp_peizhi[p_ccd_sAddr->C_Road_ID].lsb_val;
		}
		else if(p_ccd_sAddr->A_Func_Slot_Type==FT3_SUB_SAMP_A_TYPE)
		{
			Lsb_float32=all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].FT3_Sub_samp_peizhi[p_ccd_sAddr->C_Road_ID].lsb_val;
	
		}
		else
		{
			Lsb_float32 =1;
		}

		fetch_Geth_samp_p=fetch_Geth_samp_p_src;
		p_each_monitor_road_cfg =&all_monitor_Geth_Ft3_road_cfg.road_cfg[loop_road];
		if((p_each_monitor_road_cfg->road_property==AC_VOLTAGE_TYPE)||(p_each_monitor_road_cfg->road_property==AC_CURRENT_TYPE))			//交流信号
		{
			sum_cos=0;
			sum_sin=0;
			average_val=0;
			for(loop_time=0;loop_time<FETH_SVPUB_SAMP_RATE_PERIOD;loop_time++){
				tmp_float32=p_all_Geth_Pub_samp_src_lib->each_time_Geth_Pub_sv_lib_data[fetch_Geth_samp_p].SV_data[loop_road].val;
				fetch_Geth_samp_p ++;
				fetch_Geth_samp_p &=MAX_SAMP_BUFF_NUMBER;
				sum_cos=sum_cos+tmp_float32 * cos_const[loop_time];
				sum_sin=sum_sin+tmp_float32 * sin_const[loop_time];
				average_val= average_val + tmp_float32;
			}
			sum_cos=(1.4142f *sum_cos)/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;
			sum_cos=(sum_cos* Lsb_float32)/1000.0f;

			sum_sin=(1.4142f *sum_sin)/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;
			sum_sin=(sum_sin * Lsb_float32)/1000.0f;

			p_Real_Im_value =&all_monitor_Geth_FT3_phasor_val.Geth_monitor_phasor.phasor[loop_road];
			p_Real_Im_value->real= sum_sin;
			p_Real_Im_value->Im = sum_cos;
			p_Real_Im_value->angle = fn_cal_jiao(sum_sin,sum_cos);		//计算角度
			sum_cos = sum_cos * sum_cos;
			sum_sin = sum_sin * sum_sin;
			p_Real_Im_value->val =sqrt(sum_sin + sum_cos);				//计算有效值

			average_val=average_val/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;	
			average_val =(average_val * Lsb_float32)/1000.0f;
			all_monitor_Geth_FT3_phasor_val.Geth_monitor_phasor.code_average_val[loop_road]=average_val;		//均值
		}
		else{				//直流信号
			average_val=0.0f;
			sqrt_average_val =0.0f;
			for(loop_time=0;loop_time<FETH_SVPUB_SAMP_RATE_PERIOD;loop_time++){
				tmp_float32=p_all_Geth_Pub_samp_src_lib->each_time_Geth_Pub_sv_lib_data[fetch_Geth_samp_p].SV_data[loop_road].val;
				fetch_Geth_samp_p ++;
				fetch_Geth_samp_p &=MAX_SAMP_BUFF_NUMBER;
				average_val = average_val + tmp_float32;
				sqrt_average_val = sqrt_average_val + (tmp_float32 * tmp_float32);

			}
			sqrt_average_val=sqrt(sqrt_average_val/(float32)FETH_SVPUB_SAMP_RATE_PERIOD);
			sqrt_average_val = (sqrt_average_val * Lsb_float32)/1000.0f;

			p_Real_Im_value =&all_monitor_Geth_FT3_phasor_val.Geth_monitor_phasor.phasor[loop_road];
			p_Real_Im_value->val =sqrt_average_val;
			p_Real_Im_value->real=sqrt_average_val;
			p_Real_Im_value->Im=0.0f;
			p_Real_Im_value->angle=0.0f;

			average_val = average_val/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;
			average_val =(average_val * Lsb_float32)/1000.0f;

			all_monitor_Geth_FT3_phasor_val.Geth_monitor_phasor.code_average_val[loop_road]=average_val;
		}
	}
	return TRUE;
}
#endif

// ##################################################################
//		FT3Sub程序区
// ##################################################################
#ifdef FT3_SUB_FUNC_RUN

//返回：FALSE--不用发送报文
//		TRUE -- 需要发送后续报文

int32 mu_rec_tools_FT3Sub_RT_monitor_main(uint8 *pMsg)
{
uint8	scale_code;
uint8	ret_val;

	ret_val = FALSE;
	scale_code = pMsg[6];			//命令类型

	switch(scale_code)
	{
	case	0x01:					//调取通道配置
		all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag = FT3_DOWN_MONITOR_ASK_CFG_CODE;
		all_monitor_Geth_FT3_samp_val.monitor_samp_done_step=MONITOR_SCALE_UP_CFG_STEP;
		ret_val	=	TRUE;
		break;
	case	0x10:					//调取实时向量数据
		memset(&all_monitor_Geth_FT3_phasor_val,0,sizeof(all_monitor_Geth_FT3_phasor_val));
		all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag = FT3_DOWN_MONITOR_RE_IM_CODE;
		all_monitor_Geth_FT3_samp_val.monitor_samp_done_step=MONITOR_SCALE_CAL_STEP;
		ret_val =TRUE;
		break;
	default:
		ret_val =FALSE;
		break;

	}

	return ret_val;
}


//获取FT3各通道配置信息
void fetch_FT3Sub_samp_road_inf(void)
{
EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
FT3SUB_SAMP_FRAME_CFG_STRUCT		*p_FT3Sub_samp_frame_cfg;
uint32	loop_FT3;
uint32	loop_road;

//填写AD采样的通道信息
	memset(&all_biaobian_road_cfg,0,sizeof(all_biaobian_road_cfg));
	for(loop_FT3=0;loop_FT3<MAX_FT3_PORT_NUMBER;loop_FT3++){
		p_FT3Sub_samp_frame_cfg=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_FT3];
		if(p_FT3Sub_samp_frame_cfg->cfgFlag!=SWITCH_ON)		//没有投入
		{
			continue;
		}
		for(loop_road=0;loop_road<p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num;loop_road++){						
			p_each_road_config=&all_biaobian_road_cfg.road_cfg[all_biaobian_road_cfg.road_num];
			all_biaobian_road_cfg.road_num++;
			if(all_biaobian_road_cfg.road_num>=MAX_AUTO_ROAD_NUMBER){
				all_biaobian_road_cfg.road_num=all_biaobian_road_cfg.road_num-1;
			}
			p_each_road_config->sv_type=p_FT3Sub_samp_frame_cfg->FT3_Type;			//来源类型
			p_each_road_config->sv_ID=loop_FT3;
			p_each_road_config->road_ID=loop_road;
		}
	}
}



//向工具填写FT3的配置报文
int8	input_monitor_FT3_cfg_prog(uint8 *p_buff, uint32 *p_report_len)
{
	uint32	loop_road;
	uint8	*p_uint8_buff;
	uint8	send_road_ID;
	FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg;
	EACH_FT3_SAMP_FRAME_CFG_STRUCT	*p_each_FT3_samp_frame_cfg;
	EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
	int8	ret_val;
	uint32	max_send_road_number;
	uint32	temp_uint32;
	float32	*p_float32;
	uint32	*p_uint32;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取发送各通道信息
		fetch_FT3Sub_samp_road_inf();
	}

	max_send_road_number =7;			//每次最大发送通道
	ret_val = FALSE;
	p_uint8_buff = p_buff;
	*p_uint8_buff=monitor_tools_eth_check_send_report.send_report_seq;		//帧序号
	p_uint8_buff++;
	send_road_ID = monitor_tools_eth_check_send_report.send_report_seq * max_send_road_number;			
	monitor_tools_eth_check_send_report.send_report_seq ++;
	if(monitor_tools_eth_check_send_report.send_report_seq * max_send_road_number >=all_biaobian_road_cfg.road_num){
		p_buff[0] |= 0x80;
		ret_val =TRUE;
	}
	*p_uint8_buff = 0x01;										//命令码--上送FT3配置信息
	p_uint8_buff++;
	*p_uint8_buff = all_biaobian_road_cfg.road_num;				//上送通道总个数
	p_uint8_buff++;

	for(loop_road=0;loop_road<max_send_road_number;loop_road++){					//每帧发送4个通道
		if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
			break;
		}
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[send_road_ID+loop_road];		
		p_FT3Sub_samp_frame_cfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_road_config->sv_ID];
		p_each_FT3_samp_frame_cfg =&p_FT3Sub_samp_frame_cfg->FT3_Sub_samp_peizhi[p_each_road_config->road_ID];

		*p_uint8_buff = send_road_ID + loop_road + 1;			//通道序号，从1开始
		p_uint8_buff++;
		
//通道名称		
		if(p_each_FT3_samp_frame_cfg->samp_config_flag==SWITCH_ON)
		{
			*p_uint8_buff = p_each_FT3_samp_frame_cfg->road_name_code;	
		}
		else
		{
			*p_uint8_buff =0xFF;
		}
				
		p_uint8_buff++;
//FT3Sub的端口序号，从17开始
		*p_uint8_buff =p_each_road_config->sv_ID + 17;			//从17开始
		p_uint8_buff++;
//通道序号	
		*p_uint8_buff = p_each_road_config->road_ID + 1;		//从	
		p_uint8_buff++;
//通道性质
		if(p_each_FT3_samp_frame_cfg->samp_config_flag==SWITCH_ON)
		{
			*p_uint8_buff =  p_each_FT3_samp_frame_cfg->road_property;
		}
		else
		{
			*p_uint8_buff = AC_VOLTAGE_TYPE;
		}
		p_uint8_buff++;

//输入额定码值
		p_float32 = &p_each_FT3_samp_frame_cfg->rated_code;						
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		if(p_each_FT3_samp_frame_cfg->samp_config_flag!=SWITCH_ON)
		{
			temp_uint32=0;
		}
		*p_uint8_buff = temp_uint32 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
		p_uint8_buff++;

//输出额定值
		p_float32 = &p_each_FT3_samp_frame_cfg->first_rated_value;						
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		if(p_each_FT3_samp_frame_cfg->samp_config_flag!=SWITCH_ON)
		{
			temp_uint32=0;
		}
		*p_uint8_buff = temp_uint32 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
		p_uint8_buff++;
	}

	if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
		p_buff[0] |= 0x80;
		clear_eth_life_time();  // 发送完毕
		ret_val =TRUE;
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}


//向工具填写FT3的实时向量报文
int8	input_monitor_FT3Sub_Re_Im_prog(uint8 *p_buff, uint32 *p_report_len)
{
	uint32	loop_road;
	uint8	*p_uint8_buff;
	uint8	send_road_ID;
	REAL_IM_STRUCT				*p_Real_Im_value;
	REAL_IM_STRUCT				*p_first_Real_Im_value;
	FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg;
	EACH_FT3_SAMP_FRAME_CFG_STRUCT	*p_each_FT3_samp_frame_cfg;
	EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
	FT3_MONITOR_PHASOR_STRUCT	*p_FT3_monitor_phasor;
	int8	ret_val;
	uint32	temp_uint32;
	float32	*p_float32;
	uint32	*p_uint32;
	uint32	max_send_road_number;
	uint8	send_FT3_flag;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取发送各通道信息
		fetch_FT3Sub_samp_road_inf();
	}

	max_send_road_number =7;			//每次最大发送通道
	ret_val = FALSE;
	p_uint8_buff = p_buff;
	*p_uint8_buff=monitor_tools_eth_check_send_report.send_report_seq;		//帧序号
	p_uint8_buff++;
	send_road_ID = monitor_tools_eth_check_send_report.send_report_seq * max_send_road_number;			
	monitor_tools_eth_check_send_report.send_report_seq ++;
	if(monitor_tools_eth_check_send_report.send_report_seq * max_send_road_number >=all_biaobian_road_cfg.road_num){
		p_buff[0] |= 0x80;
		ret_val =TRUE;
	}
	*p_uint8_buff = 0x10;										//命令码--上送向量
	p_uint8_buff++;
	*p_uint8_buff = all_biaobian_road_cfg.road_num;				//上送通道总个数
	p_uint8_buff++;

	for(loop_road=0;loop_road<max_send_road_number;loop_road++){					//每帧发送4个通道
		if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
			break;
		}
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[send_road_ID+loop_road];		
		p_FT3_monitor_phasor =&all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[p_each_road_config->sv_ID];
		p_Real_Im_value =&p_FT3_monitor_phasor->rec_phasor_code[p_each_road_config->road_ID];		
		p_first_Real_Im_value =&all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[p_each_road_config->sv_ID].first_val_phasor[p_each_road_config->road_ID];
		p_FT3Sub_samp_frame_cfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_road_config->sv_ID];
		p_each_FT3_samp_frame_cfg =&p_FT3Sub_samp_frame_cfg->FT3_Sub_samp_peizhi[p_each_road_config->road_ID];

		*p_uint8_buff = send_road_ID + loop_road + 1;			//通道序号，从1开始
		p_uint8_buff++;
//通道标志
		//通道标志，Bit0-配置 1-已配置，Bit1—发送标志 1-发送，0—不发送，Bit2—有效标志，1—无效，0—有效，Bit3—断链标志，1—断链，0—正常
		send_FT3_flag=0;
		if(p_each_FT3_samp_frame_cfg->samp_config_flag==SWITCH_ON)		
		{
			send_FT3_flag |=0x01;				//配置标志
		}

		if(p_each_FT3_samp_frame_cfg->out_flag==SWITCH_ON)		
		{
			send_FT3_flag |=0x02;				//发送标志
		}

		if((p_FT3_monitor_phasor->Invalid & (1<<p_each_road_config->road_ID))!=0)		//有无效标志
		{
			send_FT3_flag |=0x04;			//有效标志
		}
		if(all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[p_each_road_config->sv_ID].not_rec_time_1s>10)
		{
			send_FT3_flag |=0x08;			//断链标志
		}
		*p_uint8_buff =send_FT3_flag;
		p_uint8_buff++;

//输入有效码值
		p_float32 = &p_Real_Im_value->val;						
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		*p_uint8_buff = temp_uint32 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
		p_uint8_buff++;
//均值码值
		p_float32 = &all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[p_each_road_config->sv_ID].code_average_val[p_each_road_config->road_ID];						
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		*p_uint8_buff = temp_uint32 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
		p_uint8_buff++;

//输出有效值
		p_float32 = &p_first_Real_Im_value->val;						//幅值
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		*p_uint8_buff = temp_uint32 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
		p_uint8_buff++;
//角度
		p_float32 = &p_Real_Im_value->angle;						//角度
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		*p_uint8_buff = temp_uint32 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;						
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
		p_uint8_buff++;
	}

	if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
		p_buff[0] |= 0x80;
		clear_eth_life_time();  // 发送完毕
		ret_val =TRUE;
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}



//计算FT3Sub有效值程序
int32 cal_FT3Sub_monitor_phasor_prog(void)
{
uint32	loop_port;
uint32	loop_road;
uint32	loop_time;
FT3SUB_SAMP_FRAME_CFG_STRUCT		*p_FT3Sub_samp_frame_cfg;
EACH_FT3_SAMP_FRAME_CFG_STRUCT		*p_each_FT3Sub_samp_Frame_cfg;
FT3_MONITOR_PHASOR_STRUCT			*p_FT3_monitor_phasor;
EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_Sub_samp_src_lib;
REAL_IM_STRUCT						*p_Real_Im_value;
REAL_IM_STRUCT						*p_first_Real_Im_value;
float32	tmp_float32;
float32	sum_float32;
float32	average_float32;
float32	adj_angle;
uint32	hard_int_Timestamp;
float32	sum_cos;
float32	sum_sin;
uint32	fetch_FT3Sub_samp_p;
uint32  fetch_FT3Sub_samp_src_p[MAX_FT3_PORT_NUMBER];


	hard_int_Timestamp =gps_sync_inf.Irigb_Clk_Time_Edge.Hard_Int_CLkTag;
	memset(&fetch_FT3Sub_samp_src_p[0],0,sizeof(fetch_FT3Sub_samp_src_p));
//获得各端口指针
	for(loop_port=0;loop_port<MAX_FT3_PORT_NUMBER;loop_port++)
	{		
		p_each_port_FT3_Sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[loop_port];
		fetch_FT3Sub_samp_src_p[loop_port] =p_each_port_FT3_Sub_samp_src_lib->FT3Sub_wr_p - FETH_SVPUB_SAMP_RATE_PERIOD;
		fetch_FT3Sub_samp_src_p[loop_port] &=MAX_SAMP_BUFF_NUMBER;
	}

	for(loop_port=0;loop_port<MAX_FT3_PORT_NUMBER;loop_port++)
	{
		p_FT3Sub_samp_frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_port];
		if(p_FT3Sub_samp_frame_cfg->cfgFlag!=SWITCH_ON)			//没有投运
		{
			continue;
		}
		p_each_port_FT3_Sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[loop_port];
		p_FT3_monitor_phasor = &all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port];
		if(all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[loop_port].not_rec_time_1s>10)		//断链,所有都清0
		{
			memset(p_FT3_monitor_phasor,0,sizeof(FT3_MONITOR_PHASOR_STRUCT));
			continue;
		}
		
//计算各通道向量
		for(loop_road=0;loop_road<p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num;loop_road++)
		{
			fetch_FT3Sub_samp_p=fetch_FT3Sub_samp_src_p[loop_port];
			p_each_FT3Sub_samp_Frame_cfg=&p_FT3Sub_samp_frame_cfg->FT3_Sub_samp_peizhi[loop_road];
			if((p_each_FT3Sub_samp_Frame_cfg->road_property==AC_VOLTAGE_TYPE)||(p_each_FT3Sub_samp_Frame_cfg->road_property==AC_CURRENT_TYPE))				//如为交流量
			{
	//计算交流和直流有效值			
				sum_cos=0;
				sum_sin=0;
				average_float32=0.0f;
				for(loop_time=0;loop_time<FETH_SVPUB_SAMP_RATE_PERIOD;loop_time++){
					tmp_float32=p_each_port_FT3_Sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[fetch_FT3Sub_samp_p].SV_data[loop_road].val;
					fetch_FT3Sub_samp_p ++;
					fetch_FT3Sub_samp_p &=MAX_SAMP_BUFF_NUMBER;
					sum_cos=sum_cos+tmp_float32 * cos_const[loop_time];
					sum_sin=sum_sin+tmp_float32 * sin_const[loop_time];
					average_float32 = average_float32 + tmp_float32;
				}
				sum_cos=(1.4142f *sum_cos)/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;
				sum_sin=(1.4142f *sum_sin)/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;
				p_Real_Im_value =&all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port].rec_phasor_code[loop_road];
				p_first_Real_Im_value=&all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port].first_val_phasor[loop_road];
//根据接收时间戳和延时时间进行角度补偿
				fetch_FT3Sub_samp_p=fetch_FT3Sub_samp_src_p[loop_port];
				fetch_FT3Sub_samp_p = fetch_FT3Sub_samp_p + FETH_SVPUB_SAMP_RATE_PERIOD;			//获取当前采样值
				fetch_FT3Sub_samp_p &=MAX_SAMP_BUFF_NUMBER;
				adj_angle=(float32)(p_each_port_FT3_Sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[fetch_FT3Sub_samp_p].rec_Timestamp-hard_int_Timestamp);
				adj_angle =((adj_angle*8.0f)/1000.0f) -	p_FT3Sub_samp_frame_cfg->FT3_Sub_delay_us;		//转换为us数
				adj_angle=(adj_angle *360.0f)/(1000000.0f/SYSTEM_FRE_HZ);			//us数转换为°数
   				adj_angle =-adj_angle *3.1415926f/180.0f;							//°数转换为弧度
				adjust_angle(sum_sin,sum_cos,adj_angle,&sum_sin,&sum_cos);				//根据角度校正值，调整实部和虚部

				p_Real_Im_value->real=sum_sin;
				p_Real_Im_value->Im = sum_cos;
				p_Real_Im_value->angle = fn_cal_jiao(sum_sin,sum_cos);		//计算角度
				sum_cos = sum_cos * sum_cos;
				sum_sin = sum_sin * sum_sin;
				p_Real_Im_value->val =sqrt(sum_sin + sum_cos);				//计算有效值
				all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port].code_average_val[loop_road] = average_float32/FETH_SVPUB_SAMP_RATE_PERIOD;	//计算均码值
				if(p_each_FT3Sub_samp_Frame_cfg->samp_config_flag==SWITCH_ON)
				{
					p_first_Real_Im_value->val=p_Real_Im_value->val * p_each_FT3Sub_samp_Frame_cfg->kedu_coeff;
					p_first_Real_Im_value->val = (p_first_Real_Im_value->val * p_each_FT3Sub_samp_Frame_cfg->lsb_val)/1000.0f;

				}
				else
				{
					p_first_Real_Im_value->val =p_Real_Im_value->val;
				}
			}
			else
			{
//求均方根
				sum_float32 = 0.0f;
				average_float32 =0.0f;
				for(loop_time=0;loop_time<FETH_SVPUB_SAMP_RATE_PERIOD;loop_time++){
					tmp_float32=p_each_port_FT3_Sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[fetch_FT3Sub_samp_p].SV_data[loop_road].val;
					fetch_FT3Sub_samp_p ++;
					fetch_FT3Sub_samp_p &=MAX_SAMP_BUFF_NUMBER;					
					average_float32=average_float32  + tmp_float32;
					tmp_float32 = tmp_float32 * tmp_float32;
					sum_float32 = sum_float32 + tmp_float32;
				}
				all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port].code_average_val[loop_road] = average_float32/FETH_SVPUB_SAMP_RATE_PERIOD;	//计算均码值
//计算均方根值
				sum_float32=sum_float32/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;		
				sum_float32 =sqrt(sum_float32);
				
				p_Real_Im_value =&all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port].rec_phasor_code[loop_road];				
				p_first_Real_Im_value=&all_monitor_Geth_FT3_phasor_val.FT3Sub_src_monitor_phasor[loop_port].first_val_phasor[loop_road];				
				p_Real_Im_value->val =sum_float32;
				p_Real_Im_value->real=sum_float32;
				p_Real_Im_value->Im=0.0f;
				p_Real_Im_value->angle=0.0f;
				if(p_each_FT3Sub_samp_Frame_cfg->out_flag==SWITCH_ON)
				{
					p_first_Real_Im_value->val=p_Real_Im_value->val * p_each_FT3Sub_samp_Frame_cfg->kedu_coeff;
					p_first_Real_Im_value->val = (p_first_Real_Im_value->val * p_each_FT3Sub_samp_Frame_cfg->lsb_val)/1000.0f;

				}
				else
				{
					p_first_Real_Im_value->val =0;
				}
			}
		}
	}

	return TRUE;
}
#endif