#include "../../app_common_prog/must_all_include.h"

#ifdef	AD_SAMP_FUNC_RUN

#ifndef	WINNT


//处理AD采集报文程序
//p_car_ad--AD采集缓存区
//hard_int_frc--硬中断计数值
bool handle_AD_samp_report_prog_5000(uint8 *p_car_ad)
{
uint32	*p_temp_uint32;
int16	*p_temp_int16;
uint32	loop_chip;
uint32	loop_road;
uint32	loop_i;
uint32	cal_sum;
EACH_TIME_SAMP_AD_DATA_LIB_STRUCT	*p_each_time_samp_AD_data_lib_dest;
static uint16	FrameCnt_expect=0;

	p_temp_int16=(int16 *)(p_car_ad + 2);
	if((uint16)(*p_temp_int16)!=FrameCnt_expect){				//CNT不连续,CNT从0~65536
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_rec_lost_number++;
	}

	FrameCnt_expect=(uint16)(*p_temp_int16);
	FrameCnt_expect ++;

	p_temp_uint32 = (uint32 *)(p_car_ad + 16);
	p_temp_int16 = (int16 *)(p_car_ad + 16);
	cal_sum =0;
	for(loop_i=0;loop_i<26;loop_i++)
	{
		cal_sum = cal_sum + (*p_temp_uint32);
		p_temp_uint32++;
	}
	if(cal_sum !=(*p_temp_uint32))
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_location  = 1;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_number++;
		return FALSE;
	}
	if((*p_temp_int16)!=ADX_CHANL_NUM)
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_location  = 2;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_number++;
		return FALSE;
	}


	all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr ++;
	all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr &=MAX_SAMP_BUFF_NUMBER;			//当前写指针

	p_each_time_samp_AD_data_lib_dest =&all_SV_samp_src_lib.all_AD_samp_src_lib.AD_sv_lib_data[all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr];
//判断品质位是否有无效的
	for(loop_i=0;loop_i<3;loop_i++)
	{
		if((uint16)p_temp_int16[1+loop_i]!=0)
		{
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_location  = 3;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_number++;
			for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++)
			{
				for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++)
				{
					p_each_time_samp_AD_data_lib_dest->SV_data[loop_chip][loop_road].val = 0;
					p_each_time_samp_AD_data_lib_dest->SV_data[loop_chip][loop_road].quility =IEC61850_SV_QUITITY_INVALID;
				}
			}
			return FALSE;			
		}
	}

	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++)
	{
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++)
		{
			p_each_time_samp_AD_data_lib_dest->SV_data[loop_chip][loop_road].val = p_temp_int16[(loop_chip * AD7606_ROAD_NUMBER_EACHCHIP) + loop_road + 4];
			p_each_time_samp_AD_data_lib_dest->SV_data[loop_chip][loop_road].quility =0;
		}
	}

	p_each_time_samp_AD_data_lib_dest->rec_flag=SWITCH_ON;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_REC_AD_SAMP_OK_NUM]++;					//AD接收正确个数
	tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_AD_SAMP_ERROR]=0;			//清AD出错计数
	return TRUE;
}
#endif

//判断AD故障程序
void judge_AD_Err_Alm_prog_100ms(void)
{
    INPUT_ALM_REPORT_INF_STRUCT         Alm_Report_inf;
    int8                                param[50];

	tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_AD_SAMP_ERROR]++;
	if(tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_AD_SAMP_ERROR]>=10){
		tools_monitor_run_inf.base.mu_alarm_state_flag_number[MU_RUN_ALARM_AD_SAMP_ERROR] =10;
		tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_AD_SAMP_ERROR);
		if (DevAlmState[EQU_AD_ERR_ALM] != SWITCH_ON)
        {
            DevAlmState[EQU_AD_ERR_ALM]    = SWITCH_ON;  // AD故障告警
            DevAlmStateChg[EQU_AD_ERR_ALM] = SWITCH_ON;
			Alm_Report_inf.Alm_ID        = EQU_AD_ERR_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
            sprintf(&param[0], "AD Err locate=%d",tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_location);
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
        }
	}
	else{
		tools_monitor_run_inf.base.mu_alarm_state_flag &=~(1<<MU_RUN_ALARM_AD_SAMP_ERROR);
		if (DevAlmState[EQU_AD_ERR_ALM] == SWITCH_ON)
        {
            DevAlmState[EQU_AD_ERR_ALM]    = 0;			// AD故障告警恢复
            DevAlmStateChg[EQU_AD_ERR_ALM] = SWITCH_ON;			
			Alm_Report_inf.Alm_ID        = EQU_AD_ERR_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
            sprintf(&param[0], "AD OK locate=%d",tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_location);
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
        }
	}
}

#endif
