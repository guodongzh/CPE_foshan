#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../../app_common_prog/must_all_include.h"


float32 cos_const[SVPUB_SAMP_RATE_PERIOD_MAX];
float32 sin_const[SVPUB_SAMP_RATE_PERIOD_MAX];


#ifdef	AD_SAMP_FUNC_RUN
MONITOR_SCALE_STRUCT	monitor_auto_scale;
MONITOR_SCALE_STRUCT	monitor_hand_scale;



void	up_monitor_re_im_adj_angle(void);
void	fetch_AC_samp_road_inf(void);
void	AC_auto_scale_cal_monitor_zero_val(void);
int8	write_biaobian_to_flash(uint32	*p_location);
float32 fn_cal_jiao(float32 real_float,float32 im_float);
void hand_AC_scale_value_prog(uint8 *pMsg,uint32 scale_type);




// ##########################################################################
//	手动交流调整刻度系数区
// ##########################################################################
//接收手动调整命令处理主程序
//返回：FALSE--不用发送报文
//		TRUE -- 需要发送后续报文
int32 mu_rec_tools_Hand_Set_AC_Scale_main(uint8 *pMsg)
{
uint8	scale_code;

	scale_code = pMsg[6];			//命令类型
	switch(scale_code)
	{
	case	0x01:					//调取通道配置
		monitor_hand_scale.monitor_scale_code	= AC_DOWN_MONITOR_HAND_AUTO_ASK_CFG_CODE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case	0x10:					//调取零漂值
		monitor_hand_scale.monitor_scale_code	= AC_DOWN_MONITOR_HAND_SCALE_ASK_ZERO;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;
	case	0x11:					//调取刻度值
		monitor_hand_scale.monitor_scale_code	= AC_DOWN_MONITOR_HAND_SCALE_ASK_KEDU;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;

		break;
	case	0x12:					//调取角度值
		monitor_hand_scale.monitor_scale_code	= AC_DOWN_MONITOR_HAND_SCALE_ASK_ANGLE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;

		break;
	case	0x13:					//调取一次值
		monitor_hand_scale.monitor_scale_code	= AC_DOWN_MONITOR_HAND_SCALE_ASK_FIRST_RATED_VALUE;
		monitor_hand_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		break;

	case	0xA0:					//调整零漂命令
		hand_AC_scale_value_prog(pMsg,AC_ZERO_SCALE_TYPE);
		return FALSE;

	case	0xA1:					//调整刻度命令
		hand_AC_scale_value_prog(pMsg,AC_RATED_CODE_SCALE_TYPE);
		return FALSE;

	case	0xA2:					//调整角度命令
		hand_AC_scale_value_prog(pMsg,AC_ANGLE_SCALE_TYPE);
		return FALSE;
	default:

		return FALSE;

	}

	return TRUE;
}

//手动调整零漂、刻度、角度
void hand_AC_scale_value_prog(uint8 *pMsg,uint32 scale_type)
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

	road_num=pMsg[7];
	ret_val = TRUE;

	if(scale_type==AC_ZERO_SCALE_TYPE){						//零漂
		sprintf(&res_content[0], "交流量手动零漂");
		Operate_Report_inf.Operate_ID        = OPERATE_FIRE_AC_ZERO;     // 操作序号
	}
	else if(scale_type==AC_RATED_CODE_SCALE_TYPE){
		sprintf(&res_content[0], "交流量手动刻度");
		Operate_Report_inf.Operate_ID        = OPERATE_FIRE_AC_KEDU_COEFF;     // 操作序号
	}
	else if(scale_type==AC_ANGLE_SCALE_TYPE){
		sprintf(&res_content[0], "交流量手动角度");
		Operate_Report_inf.Operate_ID        = OPERATE_FIRE_AC_ANGLE;     // 操作序号
	}
	else{
		sprintf(&res_content[0], "scale_type出错");
		Operate_Report_inf.Operate_ID        = OPERATE_TYPE_ERR;
		ret_val =FALSE;
	}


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
		if(scale_type==AC_ZERO_SCALE_TYPE){						//零漂
			if(fabs(*p_float32)>MAX_ZERO_VALUE)					//零漂过大
			{
				sprintf(&res_para[0], "ID=%d R=%d =%3.1f,零漂过大",loop_road + 1, road_ID,*p_float32);
				ret_val = FALSE;
				break;
			}
			all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].zero_code=-(*p_float32);		//取反
		}
		else if(scale_type==AC_RATED_CODE_SCALE_TYPE){
			if(fabs(*p_float32)<AC_MIN_RATED_CODE)					//零漂过大
			{
				sprintf(&res_para[0], "ID=%d R=%d =%3.1f,刻度过小",loop_road + 1, road_ID,*p_float32);
				ret_val = FALSE;
				break;
			}
			all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].rated_code=*p_float32;
		}
		else if(scale_type==AC_ANGLE_SCALE_TYPE){
			if(fabs(*p_float32)>MAX_ANGLE_VALUE)					//角度过大
			{
				sprintf(&res_para[0], "ID=%d R=%d =%3.1f,角度过大",loop_road + 1, road_ID,*p_float32);
				ret_val = FALSE;
				break;
			}
			all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].revise_angle=-(*p_float32);		//取反
		}
		else{
			sprintf(&res_content[0], "scale_type出错");
			Operate_Report_inf.Operate_ID        = OPERATE_TYPE_ERR;
			ret_val = FALSE;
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

//手动调取零漂、刻度、角度时，填写交流量零漂、刻度、角度信息
//scale_type--校正类型
//返回：TRUE --为最后一帧，FALSE--不是最后一帧
int8	hand_AC_scale_input_report(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type)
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
		fetch_AC_samp_road_inf();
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
	if(scale_type==AC_ZERO_SCALE_TYPE){
		*p_uint8_buff = 0x10;										//命令码--上送零漂值
	}
	else if(scale_type==AC_RATED_CODE_SCALE_TYPE){						//上送额定码值
		*p_uint8_buff = 0x11;
	}
	else if(scale_type==AC_ANGLE_SCALE_TYPE){																//上送角度
		*p_uint8_buff = 0x12;
	}
	else{																	//一次额定值
		*p_uint8_buff = 0x13;
	}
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
		if(scale_type==AC_ZERO_SCALE_TYPE){
			temp_float32 = -p_each_samp_config->zero_code;					//命令码--上送零漂值,取反
		}
		else if(scale_type==AC_RATED_CODE_SCALE_TYPE){						//上送额定码值
			temp_float32 = p_each_samp_config->rated_code;
		}
		else if(scale_type==AC_ANGLE_SCALE_TYPE){								//上送角度取反
			temp_float32 = -p_each_samp_config->revise_angle;
		}
		else{																	//一次额定值
			temp_float32 = p_each_samp_config->first_rated_value;
		}
		p_float32 = &temp_float32;
		p_uint32 =(uint32 *)p_float32;
		temp_uint32 = *p_uint32;
		*p_uint8_buff = (temp_uint32 & 0xff);			//零漂低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>8) & 0xff;
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>16) & 0xff;
		p_uint8_buff++;
		*p_uint8_buff = (temp_uint32>>24) & 0xff;		//零漂高位
		p_uint8_buff++;
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}



// ############################################################################
//	自动交流调整刻度系数程序区
// ############################################################################
//返回：FALSE--不用发送报文
//		TRUE -- 需要发送后续报文
int32 mu_rec_tools_Auto_Set_AC_Scale_main(uint8 *pMsg)
{
uint8	scale_code;
uint8	ret_val;

	ret_val = FALSE;
	scale_code = pMsg[6];			//命令类型

	switch(scale_code)
	{
	case	0x01:					//调取通道配置
		monitor_auto_scale.monitor_scale_code	= AC_DOWN_MONITOR_HAND_AUTO_ASK_CFG_CODE;
		monitor_auto_scale.monitor_scale_done_step = MONITOR_SCALE_UP_CFG_STEP;
		ret_val	=	TRUE;
		break;
	case	0x02:					//调取实时向量数据
		monitor_auto_scale.monitor_scale_code	= AC_DOWN_MONITOR_AUTO_SCALE_RE_IM_CODE;
		monitor_auto_scale.monitor_scale_done_step = MONITOR_SCALE_CAL_STEP;
		ret_val =TRUE;
		break;
	case	0xA0:					//调整零漂命令
		monitor_auto_scale.monitor_scale_code	= AC_DOWN_MONITOR_AUTO_SCALE_ZERO_CODE;
		monitor_auto_scale.monitor_scale_done_step = MONITOR_SCALE_CAL_STEP;
		input_AC_auto_scale_road_inf(pMsg);
		ret_val =TRUE;
		break;

	case	0xA1:					//调整刻度命令
		monitor_auto_scale.monitor_scale_code	=AC_DOWN_MONITOR_AUTO_SCALE_BIAOBIAN_CODE;
		monitor_auto_scale.monitor_scale_done_step=MONITOR_SCALE_CAL_STEP;
		input_AC_auto_scale_road_inf(pMsg);
		ret_val =TRUE;
		break;

	case	0xA2:					//调整角度命令
		monitor_auto_scale.monitor_scale_code	=AC_DOWN_MONITOR_AUTO_SCALE_PHASE_CODE;
		monitor_auto_scale.monitor_scale_done_step=MONITOR_SCALE_CAL_STEP;
		input_AC_auto_scale_road_inf(pMsg);
		ret_val =TRUE;
		break;
	default:
		ret_val =FALSE;
		break;

	}

	return ret_val;
}

//手动或自动调整刻度时，填写交流量各通道信息
//返回：TRUE --为最后一帧，FALSE--不是最后一帧
int8	hand_auto_AC_scale_input_road_inf(uint8 *p_buff, uint32 *p_report_len)
{
	uint32	loop_road;
	uint8	*p_uint8_buff;
	uint8	send_road_ID;
	EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
	EACH_ROAD_CONFIG_STRUCT		*p_each_road_config;
	int8	ret_val;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取各通道信息
		fetch_AC_samp_road_inf();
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
		if(p_each_samp_config->road_property==AC_VOLTAGE_TYPE){			//交流电压
			*p_uint8_buff = 1;
		}
		else{ 															//交流电流
			*p_uint8_buff = 2;
		}
		p_uint8_buff++;
	}

	*p_report_len = p_uint8_buff - p_buff;

	return ret_val;
}

//填写交流量实时向量
int8	auto_AC_scale_input_Re_Im(uint8 *p_buff, uint32 *p_report_len)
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
	int16	temp_int16;

	if(monitor_tools_eth_check_send_report.send_report_seq==0){			//第0帧，获取各通道信息
		fetch_AC_samp_road_inf();
		auto_AC_scale_cal_monitor_Re_Im();					//计算各通道向量
		up_monitor_re_im_adj_angle();						//上送向量时，各通道角度校正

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
		p_Real_Im_value =&monitor_val_buff.adj_AD_value[p_each_road_config->sv_ID][p_each_road_config->road_ID];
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
//填写零漂
		temp_int16 = (int16)monitor_val_buff.src_AD_zero[p_each_road_config->sv_ID][p_each_road_config->road_ID];
		*p_uint8_buff = temp_int16 & 0xff;						//低位
		p_uint8_buff++;
		*p_uint8_buff = (temp_int16>>8) & 0xff;					//高位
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

//零漂、刻度自动调整
//scale_type--调整信号类型
void auto_AC_scale_deal_result(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type)
{
	uint16					loop_road;
	EACH_ROAD_CONFIG_STRUCT	*p_each_road_config;
	uint32					sv_ID;
	uint32					road_ID;
	uint8					ret_val = TRUE;
	uint32					err_locate = 0;					//出错定位
	int32					err_zero_value = 0;				//零漂出错时的实际码值
	float32					err_rated_value = 0.0f;			//额定码值出错时的实际有效值
	uint32					err_sv_id = 0;
	uint32					err_road_id = 0;
    int8                   res_content[30] = {0};
    int8                   res_para[42]    = {0};
	uint32				   err_location;
	INPUT_OPERATE_REPORT_INF_STRUCT	Operate_Report_inf;

	if(scale_type==AC_ZERO_SCALE_TYPE){						//零漂
		sprintf(&res_content[0], "交流量自动零漂");
		Operate_Report_inf.Operate_ID        = OPERATE_FIRE_AC_ZERO;     // 操作序号
	}
	else if(scale_type==AC_RATED_CODE_SCALE_TYPE){
		sprintf(&res_content[0], "交流量自动刻度");
		Operate_Report_inf.Operate_ID        = OPERATE_FIRE_AC_KEDU_COEFF;     // 操作序号

	}
	else{
		ret_val =FALSE;
		err_locate = 10;
		Operate_Report_inf.Operate_ID        = OPERATE_TYPE_ERR;     // 操作序号
	}

	AC_auto_scale_cal_monitor_zero_val();						//计算零漂
//第0个通道为基准通道
//检查零漂是否正确
	if(all_biaobian_road_cfg.road_num>MAX_AUTO_ROAD_NUMBER){
		all_biaobian_road_cfg.road_num = MAX_AUTO_ROAD_NUMBER;
		ret_val =FALSE;
		err_locate = 1;
	}
	if(all_biaobian_road_cfg.road_num<=1){
	    ret_val =FALSE;
	    err_locate = 2;
	}
	if(ret_val==TRUE){
		for(loop_road =1 ; loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
			p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
			if(p_each_road_config->sv_type !=SV_AD_FLAG){
				ret_val =FALSE;
				err_locate = 11;
				break;
			}
			sv_ID=p_each_road_config->sv_ID;
			road_ID=p_each_road_config->road_ID;
			if((sv_ID <1)||(sv_ID>AD7606_CHIP_NUMBER)){
				ret_val =FALSE;
				err_locate = 12;
				break;
			}

			if((road_ID <1)||(road_ID>AD7606_ROAD_NUMBER_EACHCHIP)){
				ret_val =FALSE;
				err_locate = 13;
				break;
			}
			sv_ID = sv_ID - 1;
			road_ID = road_ID - 1;
			if(scale_type==AC_ZERO_SCALE_TYPE){						//零漂
				if(abs(monitor_val_buff.src_AD_zero[sv_ID][road_ID])>MAX_ZERO_VALUE){
					ret_val =FALSE;
					err_locate = 21;
					err_zero_value = monitor_val_buff.src_AD_zero[sv_ID][road_ID];
					err_sv_id = sv_ID + 1;
					err_road_id = road_ID + 1;
					break;
				}
			}
			else if(scale_type==AC_RATED_CODE_SCALE_TYPE){			//额定码值
				if(monitor_val_buff.src_AD_value[sv_ID][road_ID].val<AC_MIN_RATED_CODE){
					ret_val =FALSE;
					err_locate = 22;
					err_rated_value = monitor_val_buff.src_AD_value[sv_ID][road_ID].val;
					err_sv_id = sv_ID + 1;
					err_road_id = road_ID + 1;
					break;
				}
			}
			else{
				ret_val =FALSE;
				err_locate = 23;
				break;
			}
		}
	}

	if(ret_val==TRUE){
		for(loop_road =1;loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
			p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
			sv_ID=p_each_road_config->sv_ID;
			road_ID=p_each_road_config->road_ID;
			sv_ID = sv_ID - 1;
			road_ID = road_ID - 1;
			if(scale_type==AC_ZERO_SCALE_TYPE){						//零漂
				all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].zero_code = monitor_val_buff.src_AD_zero[sv_ID][road_ID];
			}
			else{													//额定码值
				all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].rated_code = monitor_val_buff.src_AD_value[sv_ID][road_ID].val;
			}
		}
		if(write_biaobian_to_flash(&err_location)==FALSE){
			ret_val =FALSE;
			err_locate = 30;
		}
	}

	if(ret_val ==TRUE){
		DevAlmState[RUN_PARAM_CONFIGURATION]=SWITCH_ON;			//置参数更新
		DevAlmStateChg[RUN_PARAM_CONFIGURATION]=SWITCH_ON;
		tools_monitor_run_inf.base.Equ_alarm_state_flag |=(1<<EQU_ALARM_EXCHANGE_PARAMETER_ALM);			//改变参数
        sprintf(&res_para[0], "调整正确");
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 0;				//操作失败
		Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);
	}
	else{
		if(err_locate==21){
			/* 报告参数区固定为42字节，保持内容简短并带出实际值。 */
			sprintf(&res_para[0], "零漂超限,C%dR%d,V%d,L%.1f",
					err_sv_id,err_road_id,err_zero_value,MAX_ZERO_VALUE);
		}
		else if(err_locate==22){
			sprintf(&res_para[0], "额定码值低,C%dR%d,V%.3f,L%.1f",
					err_sv_id,err_road_id,err_rated_value,AC_MIN_RATED_CODE);
		}
		else if(err_locate==30){
			sprintf(&res_para[0], "写入参数失败,E%d",err_location);
		}
		else if(err_locate==1){
			sprintf(&res_para[0], "通道数超限,N%d,L%d",
					all_biaobian_road_cfg.road_num,MAX_AUTO_ROAD_NUMBER);
		}
		else if(err_locate==2){
			sprintf(&res_para[0], "通道数不足,N%d",all_biaobian_road_cfg.road_num);
		}
		else{
			sprintf(&res_para[0], "调整出错,定位=%d",err_locate);
		}
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 0;				//操作失败
		Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);
	}
}


//相位自动调整
void auto_AC_scale_deal_phase_result(uint8 *p_buff, uint32 *p_report_len)
{
	uint16					loop_road;
	EACH_ROAD_CONFIG_STRUCT	*p_each_road_config;
	uint32					sv_ID;
	uint32					road_ID;
	uint8					ret_val = TRUE;
	uint32					err_locate;					//出错定位
    int8                   res_content[30] = {0};
    int8                   res_para[42]    = {0};
	float32				   angle_base;
	INPUT_OPERATE_REPORT_INF_STRUCT	Operate_Report_inf;

	auto_AC_scale_cal_monitor_Re_Im();					//计算各通道向量
//第0个通道为基准通道
//检查刻度是否正确
	if(all_biaobian_road_cfg.road_num>MAX_AUTO_ROAD_NUMBER){
		all_biaobian_road_cfg.road_num = MAX_AUTO_ROAD_NUMBER;
	}

	for(loop_road =0 ; loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
		if(p_each_road_config->sv_type !=SV_AD_FLAG){
			ret_val =FALSE;
			err_locate = 1;
			break;
		}
		sv_ID=p_each_road_config->sv_ID;
		road_ID=p_each_road_config->road_ID;
		if((sv_ID <1)||(sv_ID>AD7606_CHIP_NUMBER)){
			ret_val =FALSE;
			err_locate = 2;
			break;
		}

		if((road_ID <1)||(road_ID>AD7606_ROAD_NUMBER_EACHCHIP)){
			ret_val =FALSE;
			err_locate = 3;
			break;
		}
	}

	if(ret_val==TRUE){
//基准通道角度
		p_each_road_config = &all_biaobian_road_cfg.road_cfg[0];
		sv_ID=p_each_road_config->sv_ID - 1;
		road_ID=p_each_road_config->road_ID - 1;
		angle_base = monitor_val_buff.src_AD_value[sv_ID][road_ID].angle;
		angle_base = angle_base - all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].revise_angle;

		for(loop_road =1 ; loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
			p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
			sv_ID=p_each_road_config->sv_ID-1;
			road_ID=p_each_road_config->road_ID-1;
			monitor_val_buff.src_AD_value[sv_ID][road_ID].angle=monitor_val_buff.src_AD_value[sv_ID][road_ID].angle - angle_base;
			if(fabs(monitor_val_buff.src_AD_value[sv_ID][road_ID].angle)>MAX_ANGLE_VALUE){
				ret_val =FALSE;
				err_locate = 4;
				break;
			}
		}
	}

	if(ret_val==TRUE){
//校正通道角度
		for(loop_road =1;loop_road<all_biaobian_road_cfg.road_num; loop_road ++){
			p_each_road_config = &all_biaobian_road_cfg.road_cfg[loop_road];
			sv_ID=p_each_road_config->sv_ID-1;
			road_ID=p_each_road_config->road_ID-1;
			all_save_biaobian.AD_comm_biaobian[sv_ID].biaobian[road_ID].revise_angle = monitor_val_buff.src_AD_value[sv_ID][road_ID].angle;
		}
		if(write_biaobian_to_flash(&err_locate)==FALSE){
			ret_val =FALSE;
		}
	}

	if(ret_val ==TRUE){
		DevAlmState[RUN_PARAM_CONFIGURATION]=SWITCH_ON;			//置参数更新
		DevAlmStateChg[RUN_PARAM_CONFIGURATION]=SWITCH_ON;
		tools_monitor_run_inf.base.Equ_alarm_state_flag |=(1<<EQU_ALARM_EXCHANGE_PARAMETER_ALM);			//改变参数
		sprintf(&res_content[0], "交流量自动角度");
        sprintf(&res_para[0], "调整正确");
		Operate_Report_inf.Operate_ID	=	OPERATE_FIRE_AC_ANGLE;
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 1;				//操作正确
		Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);
	}
	else{
		sprintf(&res_content[0], "交流量自动角度");
        sprintf(&res_para[0], "调整出错,定位=%d",err_locate);
        Operate_Report_inf.Operate_ID	=	OPERATE_FIRE_AC_ANGLE;
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 0;				//操作失败
		Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);
	}
}

// ############################################################################################
//			各功能程序
// ############################################################################################

//获取交流各通道配置信息
void fetch_AC_samp_road_inf(void)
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
			if((p_each_samp_config->road_property!=AC_VOLTAGE_TYPE)&&(p_each_samp_config->road_property!=AC_CURRENT_TYPE)){			//直流信号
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

//填写自动校正通道信息
void input_AC_auto_scale_road_inf(uint8 *p_buff)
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
		p_each_road_config->sv_type = p_buff[8 + 3*loop_road];		//通道类型
		p_each_road_config->sv_ID	= p_buff[8 + 3*loop_road + 1];		//组号
		p_each_road_config->road_ID = p_buff[8 + 3*loop_road + 2];		//通道号
	}
}

//计算AD采集各通道零漂
void AC_auto_scale_cal_monitor_zero_val(void)
{
EACH_TIME_SAMP_AD_DATA_LIB_STRUCT	*p_each_time_samp_AD_data_lib_src;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
uint32	loop_chip;
uint32	loop_road;
uint32	loop_i;
int32	temp_int32;
uint32	AD_fetch_p;

	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++){
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_samp_config->samp_config_flag!=SWITCH_ON){			//没有配置
				continue;
			}
			if(p_each_samp_config->out_flag!=SWITCH_ON){					//不输出
				continue;
			}
			if((p_each_samp_config->road_property!=AC_VOLTAGE_TYPE)&&(p_each_samp_config->road_property!=AC_CURRENT_TYPE)){			//直流信号
				continue;
			}
			temp_int32=0;
			AD_fetch_p=all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr - FETH_SVPUB_SAMP_RATE_PERIOD;
			AD_fetch_p &=MAX_SAMP_BUFF_NUMBER;

			for(loop_i=0;loop_i<FETH_SVPUB_SAMP_RATE_PERIOD;loop_i++){
				p_each_time_samp_AD_data_lib_src =&all_SV_samp_src_lib.all_AD_samp_src_lib.AD_sv_lib_data[AD_fetch_p];
				AD_fetch_p++;
				AD_fetch_p &=MAX_SAMP_BUFF_NUMBER;

				temp_int32=temp_int32+p_each_time_samp_AD_data_lib_src->SV_data[loop_chip][loop_road].val;
			}
//FPGA为+零漂，需要取负数
			monitor_val_buff.src_AD_zero[loop_chip][loop_road]=-temp_int32 / (int32_t)FETH_SVPUB_SAMP_RATE_PERIOD; // fix by wenjunf 26.9.24: 除法操作int32_t / uint32_t需要强制类型转换为int32_t
		}
	}
}



//1个AD通道计算有效值
//sv_ID --SV序号
//road_ID --通道序号
void AC_cal_monitor_each_AD_Phasor(uint32 sv_ID,uint32 road_ID,uint32 AD_fetch_p_src)
{
EACH_TIME_SAMP_AD_DATA_LIB_STRUCT	*p_each_time_samp_AD_data_lib_src;
float32	tmp_float32,sum_cos,sum_sin;
uint16	loop_k;
uint32	AD_fetch_p;
int32	zero_code;

	AD_fetch_p=AD_fetch_p_src;
	sum_cos=0;
	sum_sin=0;
	zero_code =0;
	for(loop_k=0;loop_k<FETH_SVPUB_SAMP_RATE_PERIOD;loop_k++){
		p_each_time_samp_AD_data_lib_src =&all_SV_samp_src_lib.all_AD_samp_src_lib.AD_sv_lib_data[AD_fetch_p];
		AD_fetch_p++;
		AD_fetch_p &=MAX_SAMP_BUFF_NUMBER;
		tmp_float32=p_each_time_samp_AD_data_lib_src->SV_data[sv_ID][road_ID].val;
		zero_code = zero_code + p_each_time_samp_AD_data_lib_src->SV_data[sv_ID][road_ID].val;
		sum_cos=sum_cos+tmp_float32 * cos_const[loop_k];
		sum_sin=sum_sin+tmp_float32 * sin_const[loop_k];
	}
	sum_cos=(1.4142f *sum_cos)/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;
	sum_sin=(1.4142f *sum_sin)/(float32)FETH_SVPUB_SAMP_RATE_PERIOD;

	monitor_val_buff.src_AD_value[sv_ID][road_ID].real = sum_sin;
	monitor_val_buff.src_AD_value[sv_ID][road_ID].Im = sum_cos;

	monitor_val_buff.src_AD_value[sv_ID][road_ID].angle = fn_cal_jiao(sum_sin,sum_cos);		//计算角度

	sum_cos = sum_cos * sum_cos;
	sum_sin = sum_sin * sum_sin;
	monitor_val_buff.src_AD_value[sv_ID][road_ID].val =sqrt(sum_sin + sum_cos);				//计算有效值
	monitor_val_buff.src_AD_zero[sv_ID][road_ID]=zero_code/(int32)FETH_SVPUB_SAMP_RATE_PERIOD;
}



//计算交流信号的向量
void auto_AC_scale_cal_monitor_Re_Im(void)
{
uint32	loop_chip;
uint32	loop_road;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
uint32	AD_fetch_p;

	AD_fetch_p=all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr - FETH_SVPUB_SAMP_RATE_PERIOD;
	AD_fetch_p &=MAX_SAMP_BUFF_NUMBER;

//AD采样
	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++){
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_samp_config->samp_config_flag!=SWITCH_ON){			//没有配置
				continue;
			}
			if((p_each_samp_config->road_property!=AC_VOLTAGE_TYPE)&&(p_each_samp_config->road_property!=AC_CURRENT_TYPE)){			//直流信号
				continue;
			}
			AC_cal_monitor_each_AD_Phasor(loop_chip,loop_road,AD_fetch_p);						//计算一个AD通道的码值有效值
		}
	}
}




//上送向量时，各通道角度校正
void	up_monitor_re_im_adj_angle(void)
{
uint32	loop_chip;
uint32	loop_road;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
float32		real;
float32		Im;
float32		angle;


//AD采样的向量
	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++){
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_samp_config->samp_config_flag!=SWITCH_ON){			//没有配置
				continue;
			}
			if((p_each_samp_config->road_property!=AC_VOLTAGE_TYPE)&&(p_each_samp_config->road_property!=AC_CURRENT_TYPE)){			//直流信号
				continue;
			}

			real=monitor_val_buff.src_AD_value[loop_chip][loop_road].real;
			Im=monitor_val_buff.src_AD_value[loop_chip][loop_road].Im;

//移动角度
 			angle=p_each_samp_config->revise_angle;			//角度校正值 °
   			angle =-angle *3.1415926f/180.0f;
			adjust_angle(real,Im,angle,&real,&Im);			//根据角度校正值，调整实部和虚部

			real=real* p_each_samp_config->second_value_rated_coeff_K;
			Im=Im* p_each_samp_config->second_value_rated_coeff_K;

			monitor_val_buff.adj_AD_value[loop_chip][loop_road].real=real;
			monitor_val_buff.adj_AD_value[loop_chip][loop_road].Im=Im;
			monitor_val_buff.adj_AD_value[loop_chip][loop_road].val=sqrt((real * real)+(Im * Im));

			monitor_val_buff.adj_AD_value[loop_chip][loop_road].angle=fn_cal_jiao(real,Im);		//校正后的角度
		}
	}
}


#endif

#ifdef GETH_SV_PUB_FUNC_RUN

//用函数计算
//计算付氏系数
void create_sin_cos_tab(void)
{
float32	coeff;
uint32	loop_i;

//计算sin和cos 常数
	for(loop_i=0;loop_i<FETH_SVPUB_SAMP_RATE_PERIOD;loop_i++)
	{
		coeff=loop_i;
		cos_const[loop_i]= cos(2.0f * PI * coeff / (float32)FETH_SVPUB_SAMP_RATE_PERIOD);
		sin_const[loop_i] = sin(2.0f * PI * coeff / (float32)FETH_SVPUB_SAMP_RATE_PERIOD);
	}
}


//用函数计算
//real_float--实部，im_float--虚部
//返回：角度*100
float32 fn_cal_jiao(float32 real_float,float32 im_float)
{
uint32		xiangxian=1;					//象限
float32		jiao;
float32		div_abs;
float32		abs_real_float,abs_im_float;



    	if(real_float >=0)
    	{
    		if(im_float >=0)
    		{
    			xiangxian = 1;						//确定象限 I
    		}
    		else
    		{
    			xiangxian = 4;						//IV

    		}
    	}
    	else if(real_float <0)
    	{
    		if(im_float < 0)
    		{
    			xiangxian = 3;							//确定象限 III
    		}
    		else
    		{
    			xiangxian = 2;						//II
    		}
    	}
    	abs_real_float =fabs(real_float);
    	abs_im_float=fabs(im_float);
    	if((abs_real_float <50)&& (abs_im_float<50)){			// 输出0度,
			return 0;
    	}

    	if(abs_im_float >= abs_real_float)						//虚部大,则(实部<<7)/虚部
    	{
            if(abs_im_float<50){
                    return 0;
            }
    		div_abs = abs_real_float/abs_im_float;		//计算反正切值,real_int/im_int
    		div_abs = atan(div_abs);							//计算角度
    		div_abs =div_abs *180.0f/PI;
    		jiao=div_abs;
    		switch(xiangxian)							//确定象限计算角度
    		{
    			case 1:	jiao = 90.0f - jiao;		break;
    			case 2:	jiao = 90.0f + jiao;		break;
    			case 3:	jiao = 0 - 90.0f - jiao;	break;
    			case 4:	jiao = jiao -90.0f;		break;
    			default : jiao=0;				break;
    		}
    	}
    	else											//实部大,则(虚部<<7)/实部
    	{
           if(abs_real_float<50){
               return 0;
           }
    		div_abs= abs_im_float/abs_real_float;		//计算反正切值
    		div_abs = atan(div_abs);					//计算角度
    		div_abs =div_abs *180.0f/PI;
    		jiao=div_abs;
    		switch(xiangxian)							//确定象限计算角度
    		{
    			case 1:						break;
    			case 2:	jiao = 180 - jiao;	break;
    			case 3:	jiao = jiao -180;	break;
    			case 4:	jiao = 0 - jiao;	break;
    			default : jiao=0;				break;
    		}
    	}
    	return jiao;
}

#endif

//各路向量的角度校正
//re_before，Im_before--补偿前角度
//re_after ，Im_after --补偿后角度
//angle--补偿角
void  adjust_angle(float32 re_before,float32 Im_before,float32 angle,float32 *re_after,float32 *Im_after)
{
	*Im_after= Im_before*(float32)cos(angle)+re_before*(float32)sin(angle);
	*re_after =re_before *(float32)cos(angle)- Im_before*(float32)sin(angle);
}
