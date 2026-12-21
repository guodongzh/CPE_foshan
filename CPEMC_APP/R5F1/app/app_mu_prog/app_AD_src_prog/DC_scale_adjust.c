#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../../app_common_prog/must_all_include.h"


#ifdef	AD_SAMP_FUNC_RUN
void input_DC_auto_scale_road_inf(uint8 *p_buff);
void auto_DC_scale_cal_monitor_RT_Value(void);
void hand_DC_scale_0_5V_1V_prog(uint8 *pMsg);
void hand_DC_scale_0_5V_4V_prog(uint8 *pMsg);

void input_auto_DC_scale_road_inf(uint8 *p_buff);
void fetch_DC_0_5V_samp_road_inf(void);

// ##########################################################################
//	手动直流调整刻度系数区
// ##########################################################################
//接收手动调整命令处理主程序
//返回：FALSE--不用发送报文
//		TRUE -- 需要发送后续报文
int32 mu_rec_tools_Hand_Set_DC_Scale_main(uint8 *pMsg)
{
uint8	scale_code;

	scale_code = pMsg[6];			//命令类型
	switch(scale_code)
	{
	case	DC_DOWN_MONITOR_HAND_AUTO_ASK_0_5V_CFG_CODE:					//调取0~5V通道配置		
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_AUTO_ASK_0_5V_CFG_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;

	case	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE1_CODE:					//调取0~5V施加值1命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE1_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN1_CODE:					//调取0~5V采样码值1命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN1_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE2_CODE:					//调取0~5V施加值2命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE2_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN2_CODE:					//调取0~5V采样码值2命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN2_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_FIRST_RATED_VALUE:					//调取0~5V额定一次值
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_FIRST_RATED_VALUE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
/*
//4~20mA
	case DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE1_CODE:		//调取4~20mA施加值1命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE1_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;

		break;
	case DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_BIAOBIAN1_CODE:		//调取4~20mA采样码值1命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE1_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE2_CODE:		//调取4~20mA施加值2命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE1_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;

		break;
	case DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_BIAOBIAN2_CODE:		//调取4~20mA采样码值2命令
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE1_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;

	case	DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_FIRST_RATED_VALUE:					//调取4~20mA额定一次值
		monitor_hand_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_FIRST_RATED_VALUE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
*/
	case	0xA1:							//下送调整0~5V采样码值1命令
		hand_DC_adj_scale_prog(pMsg,DC_0_5V_1V_VALUE_TYPE);
		return FALSE;
	case	0xA3:							//下送调整0_5V通道4V校标变命令
		hand_DC_adj_scale_prog(pMsg,DC_0_5V_4V_VALUE_TYPE);
		return FALSE;
	default:
		return FALSE;
	}
	return TRUE;
}


//直流手动或自动调整刻度时，填写直流量0~5V各通道信息
//返回：TRUE --为最后一帧，FALSE--不是最后一帧
int8	hand_auto_DC_scale_input_road_inf(uint8 *p_buff, uint32 *p_report_len)
{
	uint32	loop_road;
	uint8	*p_uint8_buff;
	uint8	send_road_ID;
	EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
	EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
	int8	ret_val;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取各通道信息
		fetch_DC_0_5V_samp_road_inf();
	}
	ret_val = FALSE;
	p_uint8_buff = p_buff;
	*p_uint8_buff=monitor_tools_eth_check_send_report.send_report_seq;		//帧序号
	p_uint8_buff++;
	send_road_ID = monitor_tools_eth_check_send_report.send_report_seq * 18;
	monitor_tools_eth_check_send_report.send_report_seq ++;
	if(monitor_tools_eth_check_send_report.send_report_seq * 18 >=all_biaobian_road_cfg.road_num){
		p_buff[0] |= 0x80;
		ret_val =TRUE;
	}
	*p_uint8_buff = 0x01;										//命令码--上送通道配置
	p_uint8_buff++;
	*p_uint8_buff = all_biaobian_road_cfg.road_num;				//上送通道总个数
	p_uint8_buff++;

	for(loop_road=0;loop_road<18;loop_road++){					//每帧发送18个通道
		if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
			break;
		}
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[send_road_ID+loop_road];
		p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[p_each_road_config->sv_ID].AD_samp_peizhi[p_each_road_config->road_ID];
		*p_uint8_buff = send_road_ID + loop_road + 1;			//通道序号，从1开始
		p_uint8_buff++;
		*p_uint8_buff = p_each_samp_config->road_name_code;		//通道名称
		p_uint8_buff++;
		*p_uint8_buff = (0x10 | ((p_each_road_config->sv_ID +1) & 0x0F));			//高4位—采样类型 +低4位—组号,从1开始
		p_uint8_buff++;
		*p_uint8_buff = p_each_road_config->road_ID +1;					//通道序号 ，从1开始
		p_uint8_buff++;
		if(p_each_samp_config->road_property==DC_0_5V_VOLTAGE_TYPE){			//0~5V直流电压
			*p_uint8_buff = 0x08;
		}
		else{		//0~5V直流电流
			*p_uint8_buff = 0x09;
		}
	
		p_uint8_buff++;
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}

//手动调取1V、4V刻度码值
//scale_type--校正类型
//返回：TRUE --为最后一帧，FALSE--不是最后一帧
int8	hand_DC_0_5V_scale_value_input_report(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type)
{
uint32	loop_road;
	uint8	*p_uint8_buff;
	uint8	send_road_ID;
	EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
	EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
	int8	ret_val;
	uint32	temp_uint32;
	float32	*p_float32;
	uint32	*p_uint32;
	float32	temp_float32;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取各通道信息
		fetch_DC_0_5V_samp_road_inf();
	}
	ret_val = FALSE;
	p_uint8_buff = p_buff;
	*p_uint8_buff=monitor_tools_eth_check_send_report.send_report_seq;		//帧序号
	p_uint8_buff++;
	send_road_ID = monitor_tools_eth_check_send_report.send_report_seq * 18;
	monitor_tools_eth_check_send_report.send_report_seq ++;
	if(monitor_tools_eth_check_send_report.send_report_seq * 18 >=all_biaobian_road_cfg.road_num){
		p_buff[0] |= 0x80;
		ret_val =TRUE;
	}
	*p_uint8_buff = scale_type;										//命令码--上送零漂值
	p_uint8_buff++;

	*p_uint8_buff = all_biaobian_road_cfg.road_num;				//上送通道总个数
	p_uint8_buff++;

	for(loop_road=0;loop_road<18;loop_road++){					//每帧发送18个通道
		if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
			break;
		}
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[send_road_ID+loop_road];
		p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[p_each_road_config->sv_ID].AD_samp_peizhi[p_each_road_config->road_ID];
		*p_uint8_buff = send_road_ID + loop_road + 1;						//通道序号，从1开始
		p_uint8_buff++;
		if(scale_type ==DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE1_CODE){					//调取施加值时
			temp_float32 = 1.0f;
		}
		else if(scale_type ==DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE2_CODE){					//调取施加值时
			temp_float32 = 4.0f;
		}
		else if(scale_type==DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN1_CODE){			//调取0~5V刻度码值1命令
			temp_float32 = p_each_samp_config->DC_samp_1V_code;										
		}
		else if(scale_type==DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN2_CODE){			//调取0~5V刻度码值2命令
			temp_float32 = p_each_samp_config->DC_samp_4V_code;										
		}		
		else {																				//调取额定一次值命令
			temp_float32 = p_each_samp_config->first_rated_value;										
		}
		p_float32 = &temp_float32;
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		*p_uint8_buff = (temp_uint32 & 0xff);			//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;				
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;		//高位
		p_uint8_buff++;
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}



//直流量手动调整1V、4V、4mA、16mA刻度码值
void hand_DC_adj_scale_prog(uint8 *pMsg,uint32 biaobian_flag)
{
	uint32	temp_uint32;
	uint32	road_num;
	uint32	loop_road;
	int8    res_content[30] = {0};
    int8    res_para[42]    = {0};
	int8	ret_val;
	uint32	sv_type;
	uint32	sv_ID;
	uint32	road_ID;
	uint32	err_location;
	uint32	*p_uint32;
	float32	*p_float32;
	INPUT_OPERATE_REPORT_INF_STRUCT	Operate_Report_inf;


	ret_val = TRUE;
	if(biaobian_flag==DC_0_5V_1V_VALUE_TYPE){			//校正1V
		sprintf(&res_content[0], "直流1V手动标变"); 
		Operate_Report_inf.Operate_ID	=	OPERATE_FIRE_DC_KEDU_LOW_COEFF;
	}
	else if(biaobian_flag==DC_0_5V_4V_VALUE_TYPE){			//校正4V
		sprintf(&res_content[0], "直流4V手动标变"); 
		Operate_Report_inf.Operate_ID	=	OPERATE_FIRE_DC_KEDU_HI_COEFF;
	}
	else{
		ret_val =FALSE;
		Operate_Report_inf.Operate_ID	=	OPERATE_TYPE_ERR;
	}
	

	road_num=pMsg[7];

//检查类型和组号、通道号是否正确
	for(loop_road=0;loop_road<road_num;loop_road++)
	{
		sv_type=pMsg[8 + 7*loop_road];
		if(sv_type!=SV_AD_FLAG){
			sprintf(&res_para[0], "ID=%d 类型出错",loop_road + 1 );
			ret_val = FALSE;
			break;
		}
		sv_ID=pMsg[9 + 7*loop_road];
		if((sv_ID==0)||(sv_ID>AD7606_CHIP_NUMBER)){
			sprintf(&res_para[0], "ID=%d G=%d 组数出错",loop_road + 1, sv_ID);
			ret_val = FALSE;
			break;
		}
		sv_ID = sv_ID -1;

		road_ID = pMsg[10 + 7*loop_road];
		if((road_ID==0)||(road_ID>AD7606_ROAD_NUMBER_EACHCHIP)){
			sprintf(&res_para[0], "ID=%d R=%d 通道出错",loop_road + 1, road_ID);
			ret_val = FALSE;
			break;
		}
		road_ID = road_ID -1;
		
		temp_uint32 = pMsg[14 + 7*loop_road];
		temp_uint32 = temp_uint32 * 0x100 + pMsg[13 + 7*loop_road];
		temp_uint32 = temp_uint32 * 0x100 + pMsg[12 + 7*loop_road];
		temp_uint32 = temp_uint32 * 0x100 + pMsg[11 + 7*loop_road];
		p_uint32 =&temp_uint32;
		p_float32 =(float32 *)p_uint32;	
		if(biaobian_flag==DC_0_5V_1V_VALUE_TYPE){			//校正1V
			all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].DC_samp_1V_code=*p_float32;
		}
		else if(biaobian_flag==DC_0_5V_4V_VALUE_TYPE){			//校正4V
			all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].DC_samp_4V_code=*p_float32;
		}
	}

	if(ret_val == FALSE){
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数	
		Operate_Report_inf.Operate_result = 0;				//操作失败
		Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);	
		return;
	}
	if((pMsg[5] & 0x80)==0x80){				//如为最后一帧，将刻度系数存到flash中
		if(write_biaobian_to_flash(&err_location)==FALSE){
			sprintf(&res_para[0], "调整固化出错,定位=%d",err_location);
			Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
			Operate_Report_inf.Operate_result = 0;				//操作失败
			Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);	
		}
		else{
			DevAlmState[RUN_PARAM_CONFIGURATION]=SWITCH_ON;			//置参数更新
			DevAlmStateChg[RUN_PARAM_CONFIGURATION]=SWITCH_ON;	
			sprintf(&res_para[0], "调整正确");
			Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数	
			Operate_Report_inf.Operate_result = 1;				//操作正确
			Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);	
		}
	}
}


// ############################################################################
//	自动直流调整刻度系数程序区
// ############################################################################
//返回：FALSE--不用发送报文
//		TRUE -- 需要发送后续报文
int32 mu_rec_tools_Auto_Set_DC_Scale_main(uint8 *pMsg)
{
uint8	scale_code;
uint8	ret_val;

	ret_val = FALSE;
	scale_code = pMsg[6];			//命令类型

	switch(scale_code)
	{
	case	0x01:					//调取0~5V通道配置		
		monitor_auto_scale.monitor_scale_code	= DC_DOWN_MONITOR_HAND_AUTO_ASK_0_5V_CFG_CODE;
		monitor_auto_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		ret_val	=	TRUE;
		break;
	case	0x02:					//调取0~5V通道实时码值和调整值命令
		monitor_auto_scale.monitor_scale_code	= DC_DOWN_MONITOR_AUTO_0_5V_ASK_RT_VALUE_CODE;
		monitor_auto_scale.monitor_scale_done_step = MONITOR_SCALE_CAL_STEP;
		ret_val =TRUE;
		break;

	case	0x10:					//0~5V通道1V校标变命令
		monitor_auto_scale.monitor_scale_code	= DC_DOWN_MONITOR_AUTO_0_5V_1V_SCALE_BIAOBIAN_CODE;
		monitor_auto_scale.monitor_scale_done_step = MONITOR_SCALE_CAL_STEP;
		input_auto_DC_scale_road_inf(pMsg);
		ret_val =TRUE;
		break;
	case	0x11:					//0~5V通道4V校标变命令
		monitor_auto_scale.monitor_scale_code	=DC_DOWN_MONITOR_AUTO_0_5V_4V_SCALE_BIAOBIAN_CODE;
		monitor_auto_scale.monitor_scale_done_step=MONITOR_SCALE_CAL_STEP;
		input_auto_DC_scale_road_inf(pMsg);
		ret_val =TRUE;
		break;

	default:
		ret_val =FALSE;
		break;

	}

	return ret_val;
}

//填写自动校正通道信息
void input_auto_DC_scale_road_inf(uint8 *p_buff)
{
	EACH_ROAD_CONFIG_STRUCT	*p_each_road_config;
	uint32	loop_road;

	memset(&all_biaobian_road_cfg , 0,sizeof(all_biaobian_road_cfg));

	all_biaobian_road_cfg.road_num= p_buff[7];			//需调整通道个数

	if(all_biaobian_road_cfg.road_num>MAX_AUTO_ROAD_NUMBER){
		all_biaobian_road_cfg.road_num = MAX_AUTO_ROAD_NUMBER;
	}
	for(loop_road =0;loop_road <all_biaobian_road_cfg.road_num; loop_road++){
		p_each_road_config =&all_biaobian_road_cfg.road_cfg[loop_road];
		p_each_road_config->sv_type = p_buff[8 +4 + 3*loop_road];			//4个Byte施加值通道类型
		p_each_road_config->sv_ID	= p_buff[8 +4 + 3*loop_road + 1];		//组号
		p_each_road_config->road_ID = p_buff[8 +4 + 3*loop_road + 2];		//通道号
	}
}


//填写采样码值和刻度调整后的值
int8	auto_DC_scale_input_RT_Value(uint8 *p_buff, uint32 *p_report_len)
{
	uint32	loop_road;
	uint8	*p_uint8_buff;
	uint8	send_road_ID;
	REAL_IM_STRUCT				*p_Real_Im_value;
	EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
	int8	ret_val;
	uint32	temp_uint32;
	float32	*p_float32;
	uint32	*p_uint32;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取各通道信息
		fetch_DC_0_5V_samp_road_inf();
		auto_DC_scale_cal_monitor_RT_Value();					//计算各通道有效值
	}
	ret_val = FALSE;
	p_uint8_buff = p_buff;
	*p_uint8_buff=monitor_tools_eth_check_send_report.send_report_seq;		//帧序号
	p_uint8_buff++;
	send_road_ID = monitor_tools_eth_check_send_report.send_report_seq * 10;
	monitor_tools_eth_check_send_report.send_report_seq ++;
	if(monitor_tools_eth_check_send_report.send_report_seq * 10 >=all_biaobian_road_cfg.road_num){
		p_buff[0] |= 0x80;
		ret_val =TRUE;
	}
	*p_uint8_buff = 0x02;										//命令码--上送向量
	p_uint8_buff++;
	*p_uint8_buff = all_biaobian_road_cfg.road_num;				//上送通道总个数
	p_uint8_buff++;

	for(loop_road=0;loop_road<10;loop_road++){					//每帧发送10个通道
		if((send_road_ID+loop_road)>=all_biaobian_road_cfg.road_num){			//到通道个数
			break;
		}
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[send_road_ID+loop_road];		
//原始码值	
		p_Real_Im_value =&monitor_val_buff.src_AD_value[p_each_road_config->sv_ID][p_each_road_config->road_ID];
		*p_uint8_buff = send_road_ID + loop_road + 1;			//通道序号，从1开始
		p_uint8_buff++;
		p_float32 = &p_Real_Im_value->val;						//幅值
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
//0~5V的值
		p_Real_Im_value =&monitor_val_buff.adj_AD_value[p_each_road_config->sv_ID][p_each_road_config->road_ID];	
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
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}


//填写直流校正结果
//biaobian_flag --校正标变标志	1-1V 4-4V 
void auto_DC_scale_deal_biaobian_result(uint8 *p_buff, uint32 *p_report_len,uint32 biaobian_flag)
{
	uint16					loop_road=0;
	EACH_ROAD_CONFIG_STRUCT	*p_each_road_config;
	uint32					sv_ID=0;
	uint32					road_ID=0;
	uint8					ret_val = TRUE;
	uint32					err_locate=0;					//出错定位
    int8                   res_content[30] = {0};
    int8                   res_para[42]    = {0};
	float32					min_code_value;
	float32					max_code_value;
	INPUT_OPERATE_REPORT_INF_STRUCT	Operate_Report_inf;


	auto_DC_scale_cal_monitor_RT_Value();					//计算各通道有值

	if(biaobian_flag==DC_0_5V_1V_VALUE_TYPE){			//校正1V
		sprintf(&res_content[0], "直流2V自动标变"); 
		min_code_value=DC_MIN_RATED_1V_CODE;
		max_code_value=DC_MAX_RATED_1V_CODE;
		Operate_Report_inf.Operate_ID	=	OPERATE_FIRE_DC_KEDU_LOW_COEFF;
	}
	else if(biaobian_flag==DC_0_5V_4V_VALUE_TYPE){			//校正4V
		sprintf(&res_content[0], "直流8V自动标变"); 
		min_code_value=DC_MIN_RATED_4V_CODE;
		max_code_value=DC_MAX_RATED_4V_CODE;
		Operate_Report_inf.Operate_ID	=	OPERATE_FIRE_DC_KEDU_HI_COEFF;
	}
	else{
		min_code_value=0.0f;
		ret_val =FALSE;
		err_locate = 1;
		return;
	}
	if(all_biaobian_road_cfg.road_num<1){
		min_code_value=0.0f;
		ret_val =FALSE;
		err_locate = 2;
		return;
	}

//第0个通道为基准通道
//检查刻度是否正确
	if(all_biaobian_road_cfg.road_num>MAX_AUTO_ROAD_NUMBER){
		all_biaobian_road_cfg.road_num = MAX_AUTO_ROAD_NUMBER;
	}
	for(loop_road =0 ; loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
		if(p_each_road_config->sv_type !=SV_AD_FLAG){
			ret_val =FALSE;
			err_locate = 3;
			break;
		}
		sv_ID=p_each_road_config->sv_ID;
		road_ID=p_each_road_config->road_ID;
		if((sv_ID <1)||(sv_ID>AD7606_CHIP_NUMBER)){
			ret_val =FALSE;
			err_locate = 4;
			break;
		}

		if((road_ID <1)||(road_ID>AD7606_ROAD_NUMBER_EACHCHIP)){
			ret_val =FALSE;
			err_locate = 5;
			break;
		}
		sv_ID = sv_ID - 1;
		road_ID = road_ID - 1;
		if((monitor_val_buff.src_AD_value[sv_ID][road_ID].val<min_code_value)||(monitor_val_buff.src_AD_value[sv_ID][road_ID].val>max_code_value)){
			ret_val =FALSE;
			err_locate = 6;

			break;
		}
	}

	if(ret_val==TRUE){
		for(loop_road =0;loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
			p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
			sv_ID=p_each_road_config->sv_ID;
			road_ID=p_each_road_config->road_ID;
			sv_ID = sv_ID - 1;
			road_ID = road_ID - 1;
			if(biaobian_flag==DC_0_5V_1V_VALUE_TYPE){			//校正1V
				all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].DC_samp_1V_code = monitor_val_buff.src_AD_value[sv_ID][road_ID].val;
			}
			else if(biaobian_flag==DC_0_5V_4V_VALUE_TYPE){			//校正4V
				all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].DC_samp_4V_code = monitor_val_buff.src_AD_value[sv_ID][road_ID].val;
			}
			else{
				ret_val =FALSE;
				err_locate = 7;
				break;
			}
		}
		if(ret_val==TRUE){
			if(write_biaobian_to_flash(&err_locate)==FALSE){
				ret_val =FALSE;
			}
		}
	}

	if(ret_val ==TRUE){
		DevAlmState[RUN_PARAM_CONFIGURATION]=SWITCH_ON;			//置参数更新
		DevAlmStateChg[RUN_PARAM_CONFIGURATION]=SWITCH_ON;	
		tools_monitor_run_inf.base.Equ_alarm_state_flag |=(1<<EQU_ALARM_EXCHANGE_PARAMETER_ALM);			//改变参数
        sprintf(&res_para[0], "正确");
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 1;				//操作正确
        Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);		
	}
	else if(err_locate == 6){					//施加信号的码值小于最小值
		sprintf(&res_para[0], "出错,CHIP=%d,road=%d code Over",sv_ID+1,road_ID+1);
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 0;				//操作失败
        Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);	
	}
	else{
        sprintf(&res_para[0], "出错,定位=%d,CHIP=%d,road=%d",err_locate,sv_ID+1,road_ID+1);
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数	
		Operate_Report_inf.Operate_result = 0;				//操作失败
        Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);			
	}		
}

// ############################################################################################
//			各功能程序
// ############################################################################################
//获取0~5V直流各通道配置信息
void fetch_DC_0_5V_samp_road_inf(void)
{
EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
uint32	loop_chip;
uint32	loop_road;

//填写AD采样的通道信息
	memset(&all_biaobian_road_cfg,0,sizeof(all_biaobian_road_cfg));
	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++){
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_samp_config->samp_config_flag!=SWITCH_ON){			//没有配置
				continue;
			}
			if((p_each_samp_config->road_property!=DC_0_5V_VOLTAGE_TYPE)&&(p_each_samp_config->road_property!=DC_0_5V_CURRENT_TYPE)){			//直流信号0~5V
				continue;
			}			
			p_each_road_config=&all_biaobian_road_cfg.road_cfg[all_biaobian_road_cfg.road_num];
			all_biaobian_road_cfg.road_num++;
			if(all_biaobian_road_cfg.road_num>=MAX_AUTO_ROAD_NUMBER){
				all_biaobian_road_cfg.road_num=all_biaobian_road_cfg.road_num-1;
			}
			p_each_road_config->sv_type=SV_AD_FLAG;			//来源为AD
			p_each_road_config->sv_ID=loop_chip;
			p_each_road_config->road_ID=loop_road;
		}
	}
}


//1个直流0~5V的AD通道计算有效值
//sv_ID --SV序号
//road_ID --通道序号
void DC_cal_monitor_each_AD(uint32 sv_ID,uint32 road_ID)
{
float32	sum_temp;
uint16	loop_k;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
uint32	AD_fetch_p;
EACH_TIME_SAMP_AD_DATA_LIB_STRUCT	*p_each_time_samp_AD_data_lib_src;

	sum_temp = 0.0f;
	AD_fetch_p=all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr - FETH_SVPUB_SAMP_RATE_PERIOD;
	AD_fetch_p &=MAX_SAMP_BUFF_NUMBER;

	for(loop_k=0;loop_k<FETH_SVPUB_SAMP_RATE_PERIOD;loop_k++){
		p_each_time_samp_AD_data_lib_src =&all_SV_samp_src_lib.all_AD_samp_src_lib.AD_sv_lib_data[AD_fetch_p];
		AD_fetch_p++;
		AD_fetch_p &=MAX_SAMP_BUFF_NUMBER;

		sum_temp=sum_temp+p_each_time_samp_AD_data_lib_src->SV_data[sv_ID][road_ID].val;
	}
	sum_temp=sum_temp/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;

	p_each_samp_config = &all_Src_SV_cfg.AD_SvFrameCfg[sv_ID].AD_samp_peizhi[road_ID];
	monitor_val_buff.src_AD_value[sv_ID][road_ID].val = sum_temp;
	sum_temp =sum_temp+p_each_samp_config->second_value_zero_coeff_b;
//转换为0~5或4~20mA的值
	monitor_val_buff.adj_AD_value[sv_ID][road_ID].val=sum_temp * p_each_samp_config->second_value_rated_coeff_K;	
}

//计算直流信号的有效值
void auto_DC_scale_cal_monitor_RT_Value(void)
{
uint32	loop_chip;
uint32	loop_road;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;

//AD采样
	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++){		
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_samp_config->samp_config_flag!=SWITCH_ON){			//没有配置
				continue;
			}
			if((p_each_samp_config->road_property!=DC_0_5V_VOLTAGE_TYPE)&&(p_each_samp_config->road_property!=DC_0_5V_CURRENT_TYPE)){			//直流信号
				continue;
			}
			DC_cal_monitor_each_AD(loop_chip,loop_road);						//计算一个AD通道的码值有效值
			
		}
	}
}


#endif
