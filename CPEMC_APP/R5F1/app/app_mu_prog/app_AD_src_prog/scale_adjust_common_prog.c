#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../../app_common_prog/must_all_include.h"


#ifdef	AD_SAMP_FUNC_RUN
MONITOR_VAL_BUFF_STRUCT			monitor_val_buff;
ALL_SAVE_BIAOBIAN_STRUCT		all_save_biaobian;

int8	check_biaobian_ok(void);
void	set_biaobian_default_prog(void);

// ##################################################################
//				刻度系数程序区
// ###################################################################

//计算交流通道 FPGA的2点插值系数,按100K采样速率插值，每个采样点10us
void cal_AC_FPGA_revise_angle_coff_AD_100K(uint32 sv_ID,uint32 road_ID,float32 revise_angle)
{
float32 temp_float32;
int32	move_angle;
int32	move_point;
int32	samp_point_angle;		//1个采样间隙的角度	
float32	scale_coeff;
float32	tmp_value;
float32	x0,x1;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config_dest;

	p_each_samp_config_dest = &all_Src_SV_cfg.AD_SvFrameCfg[sv_ID].AD_samp_peizhi[road_ID];
	scale_coeff =(p_each_samp_config_dest->first_rated_value * 1000.0f)/p_each_samp_config_dest->lsb_val;		//转换为输出码值
	scale_coeff =scale_coeff/p_each_samp_config_dest->rated_code;

	samp_point_angle=36000000.0f/(float32)FPGA_SAMP_RATED_PERIOD;		//每点之间的角度0.01°为单位
	move_angle =revise_angle * 100000.0f;					//补偿角单位为°
	move_angle = -move_angle;
    move_point =move_angle/samp_point_angle;
	move_point = -move_point;
	if(move_angle>0)
	{
	    move_point = move_point -1;
	    move_angle = move_angle % samp_point_angle;      //去除移动点的角度
		move_angle = samp_point_angle - move_angle;		 //点与点之间反向调角度

		move_angle = -move_angle;
		
	}
	else
	{
	    move_angle = move_angle % samp_point_angle;		//去除移动点的角度
		
	}
	p_each_samp_config_dest->FPGA_move_point_number = -move_point;
	
	p_each_samp_config_dest->FPGA_zero_code=p_each_samp_config_dest->zero_code;		//零漂采样码值

//X0--为当前点，X1--以前点
	x0=0;
	x1=-samp_point_angle;		//一点的角度
//无坏点
//k1=(X1 - X)/(X1 - X0)
	temp_float32 = (float32)move_angle;
	tmp_value=x1-temp_float32;
	tmp_value=tmp_value/(x1-x0);
	tmp_value=tmp_value * FPGA_SV_COEFF_ENLARGE_TIME * scale_coeff;		//扩大FPGA_SV_COEFF_ENLARGE_TIME倍后 *刻度系数
	p_each_samp_config_dest->FPGA_coeff1=(int32)tmp_value;

//k2=(X - X0)/(X1 - X0 )
	temp_float32 = (float32)move_angle;
	tmp_value=temp_float32 - x0;
	tmp_value=tmp_value/(x1 - x0);
	tmp_value=tmp_value * FPGA_SV_COEFF_ENLARGE_TIME * scale_coeff;		//扩大FPGA_SV_COEFF_ENLARGE_TIME倍后 *刻度系数
	p_each_samp_config_dest->FPGA_coeff2=(int32)tmp_value;

}

//计算交流通道 FPGA的2点插值系数,按100K采样速率插值，每个采样点10us
void cal_DC_FPGA_coff_AD_100K(uint32 sv_ID,uint32 road_ID)
{
float32	scale_coeff;
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config_dest;

	p_each_samp_config_dest = &all_Src_SV_cfg.AD_SvFrameCfg[sv_ID].AD_samp_peizhi[road_ID];

	p_each_samp_config_dest->FPGA_zero_code=p_each_samp_config_dest->zero_code;		//零漂采样码值

	scale_coeff =p_each_samp_config_dest->first_value_rated_coeff_K * FPGA_SV_COEFF_ENLARGE_TIME;		//转换为输出码值
	p_each_samp_config_dest->FPGA_coeff1=(int32)scale_coeff;

	p_each_samp_config_dest->FPGA_coeff2=0;				//直流不用插值了

	p_each_samp_config_dest->FPGA_zero_code = (int32)p_each_samp_config_dest->first_value_zero_coeff_b;

}

void input_biaobian_2_samp_cfg(void)
{
	uint32	loop_chip;
	uint32	loop_road;
	EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config_dest;
	EACH_BIAOBIAN_STRUCT		*p_each_AD_biaobian_src;
	float32	temp_float32;


	for(loop_chip = 0; loop_chip<AD7606_CHIP_NUMBER; loop_chip++){
		for(loop_road =0; loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config_dest = &all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_samp_config_dest->samp_config_flag!=SWITCH_ON){
				continue;
			}
			p_each_AD_biaobian_src = &all_save_biaobian.AD_comm_biaobian[loop_chip].biaobian[loop_road];
			p_each_samp_config_dest->rated_code = p_each_AD_biaobian_src->rated_code ;		//额定码值
			p_each_samp_config_dest->revise_angle =	p_each_AD_biaobian_src->revise_angle ;		//角度补偿值
			p_each_samp_config_dest->zero_code = p_each_AD_biaobian_src->zero_code;				//零漂码值
						
			p_each_samp_config_dest->DC_samp_1V_code=p_each_AD_biaobian_src->DC_samp_1V_code;
			p_each_samp_config_dest->DC_samp_4V_code=p_each_AD_biaobian_src->DC_samp_4V_code;
//计算斜率和截距y=kx+b
//交流电压和电流
			if((p_each_samp_config_dest->road_property==AC_VOLTAGE_TYPE)||(p_each_samp_config_dest->road_property==0x02)){			//交流电压和电流
				p_each_samp_config_dest->first_value_rated_coeff_K =  p_each_samp_config_dest->first_rated_value /(p_each_samp_config_dest->lsb_val * p_each_samp_config_dest->rated_code);
				p_each_samp_config_dest->first_value_rated_coeff_K = p_each_samp_config_dest->first_value_rated_coeff_K *1000.0f;				
				p_each_samp_config_dest->first_value_zero_coeff_b= p_each_samp_config_dest->zero_code;
//交流二次值输出为一次值（V，A)
				p_each_samp_config_dest->second_value_rated_coeff_K = p_each_samp_config_dest->first_rated_value /p_each_samp_config_dest->rated_code;
				p_each_samp_config_dest->second_value_zero_coeff_b =  p_each_samp_config_dest->zero_code;
//填写拉格朗日插值系数
//				cal_LagangeEx_revise_angle_coff_AD(loop_chip,loop_road,p_each_AD_biaobian_src->revise_angle);
//填写FPGA的2点插值系数，包含刻度系数	
				cal_AC_FPGA_revise_angle_coff_AD_100K(loop_chip,loop_road,p_each_AD_biaobian_src->revise_angle);
			}
//直流0~5V
			else if((p_each_samp_config_dest->road_property==DC_0_5V_VOLTAGE_TYPE)||(p_each_samp_config_dest->road_property==DC_0_5V_CURRENT_TYPE)){
//0~5V直流二次输出为0~5V
				p_each_samp_config_dest->second_value_rated_coeff_K =  (8.0f-2.0f)/(p_each_samp_config_dest->DC_samp_4V_code-p_each_samp_config_dest->DC_samp_1V_code);
				temp_float32 = 2.0f -(p_each_samp_config_dest->second_value_rated_coeff_K * p_each_samp_config_dest->DC_samp_1V_code );
				p_each_samp_config_dest->second_value_zero_coeff_b = temp_float32 /	p_each_samp_config_dest->second_value_rated_coeff_K ;			
//一次值系数	
				temp_float32 = ((p_each_samp_config_dest->first_rated_value * 1000.0f)/p_each_samp_config_dest->lsb_val)/10.0f;			//10V
				p_each_samp_config_dest->first_value_rated_coeff_K = (p_each_samp_config_dest->second_value_rated_coeff_K * temp_float32);
//一次值零漂
				p_each_samp_config_dest->first_value_zero_coeff_b=p_each_samp_config_dest->second_value_zero_coeff_b;
//计算给FPGA的刻度系数				
				cal_DC_FPGA_coff_AD_100K(loop_chip,loop_road);

			}
			else{						//该通道没有配置
				p_each_samp_config_dest->first_value_rated_coeff_K = 0;
				p_each_samp_config_dest->first_value_zero_coeff_b= 0;

				p_each_samp_config_dest->second_value_rated_coeff_K = 0;
				p_each_samp_config_dest->second_value_zero_coeff_b =0;
				p_each_samp_config_dest->FPGA_coeff1=0;
				p_each_samp_config_dest->FPGA_coeff2=0;
				p_each_samp_config_dest->FPGA_zero_code=0;
				p_each_samp_config_dest->FPGA_move_point_number=0;

			}		
		}
	}
}


//初始化标变系数
void init_biaobian_prog(void)
{
#ifdef	WINNT
	init_simulate_samp_data();
#endif

	memset(&all_save_biaobian,0,sizeof(all_save_biaobian));

	read_param_flash(BIAOBIAN_FLASH_SECTOR_ID, (uint8 *)&all_save_biaobian, sizeof(all_save_biaobian));
	if(check_biaobian_ok()==TRUE){
		input_biaobian_2_samp_cfg();
		return;
	}

	read_param_flash(BIAOBIAN_BAK_FLASH_SECTOR_ID, (uint8 *)&all_save_biaobian, sizeof(all_save_biaobian));
	if(check_biaobian_ok()==TRUE){
		input_biaobian_2_samp_cfg();
		return;
	}
	tools_monitor_run_inf.base.mu_alarm_state_flag |= (1 << MU_RUN_ALARM_BIAOBIAN_ERROR);
	set_biaobian_default_prog();
	input_biaobian_2_samp_cfg();


}


//设置标变默认值
void	set_biaobian_default_prog(void)
{
	EACH_BIAOBIAN_STRUCT		*p_each_AD_biaobian_src;
	EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
	uint32	loop_chip;
	uint32	loop_road;
	uint32	cal_sum32;
	uint32	cal_len_uint32;
	uint32	*p_temp_uint32;

	for(loop_chip = 0; loop_chip<AD7606_CHIP_NUMBER; loop_chip++){
		for(loop_road =0; loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++){
			p_each_samp_config =&all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			p_each_AD_biaobian_src = &all_save_biaobian.AD_comm_biaobian[loop_chip].biaobian[loop_road];
			if(p_each_samp_config->road_property==AC_VOLTAGE_TYPE){
				p_each_AD_biaobian_src->rated_code =11585 ;			//额定码值
			}
			else{
				p_each_AD_biaobian_src->rated_code =463 ;			//额定码值
			}
			p_each_AD_biaobian_src->revise_angle = 0 ;		//角度补偿值
			p_each_AD_biaobian_src->zero_code = 0;				//零漂码值
			p_each_AD_biaobian_src->DC_samp_1V_code = 5000;
			p_each_AD_biaobian_src->DC_samp_4mA_code = 5000;
		
			p_each_AD_biaobian_src->DC_samp_4V_code = 20000;
			p_each_AD_biaobian_src->DC_samp_16mA_code = 20000;
		}
	}

	all_save_biaobian.biaobian_flag = BIAOBIAN_CFG_FLAG;

	cal_len_uint32 =((sizeof(all_save_biaobian) +3)/4) - 1;
	cal_sum32 = 0;
	p_temp_uint32 = (uint32 *)&all_save_biaobian;
	for(loop_chip =0; loop_chip < cal_len_uint32;loop_chip++){
		cal_sum32 = cal_sum32+ (*p_temp_uint32);
		p_temp_uint32 ++;
	}
	all_save_biaobian.sum = cal_sum32;
}

//检查标变正确性
int8	check_biaobian_ok(void)
{
uint32	cal_sum;
uint32	len_uint32;

	
	if(all_save_biaobian.biaobian_flag!=BIAOBIAN_CFG_FLAG){	
		return FALSE;
	}
	len_uint32 = ((sizeof(all_save_biaobian) + 3)/4) - 1 ;
	cal_sum	= sys_CalcCheckSum_32((uint32 *)&all_save_biaobian, len_uint32);
	if(cal_sum !=all_save_biaobian.sum){
		return FALSE;
	}
		
	return	TRUE;
}





//固化刻度系数
int8 write_biaobian_to_flash(uint32	*p_location)
{
uint32	biaobian_len_uint32;
int32	ret_val;

	tools_monitor_run_inf.base.mu_alarm_state_flag &= ~(1 << MU_RUN_ALARM_BIAOBIAN_ERROR);  // 清刻度系数出错告警
  
   // 写入Flash Start
    all_save_biaobian.biaobian_flag = BIAOBIAN_CFG_FLAG;
    biaobian_len_uint32                         = ((sizeof(all_save_biaobian)+3)/ 4) - 1;
    all_save_biaobian.sum						= sys_CalcCheckSum_32((uint32 *)&all_save_biaobian, biaobian_len_uint32);

	ret_val=write_param_flash(BIAOBIAN_FLASH_SECTOR_ID, (uint8 *)&all_save_biaobian, sizeof(all_save_biaobian));
	if(ret_val < 0){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写FLASH次数+1	
		*p_location =20;
		return FALSE;
	}
	
	// 从Flash再次读出来，校验与写入的是否一致 Start
    ret_val=read_param_flash(BIAOBIAN_FLASH_SECTOR_ID, (uint8 *)&sdam0_FileRd_Buf[0], sizeof(all_save_biaobian));
	if(ret_val < 0){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写FLASH次数+1
		*p_location =21;
		return FALSE;
	}      
    if (0 != memcmp((uint8 *)&sdam0_FileRd_Buf[0], (uint8 *)&all_save_biaobian, sizeof(all_save_biaobian)))
    {
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写FLASH次数+1
		*p_location =22;
        return FALSE;
    }

	tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number++;		 // 写FLASH次数+1

    ret_val = write_param_flash(BIAOBIAN_BAK_FLASH_SECTOR_ID, (uint8 *)&all_save_biaobian, sizeof(all_save_biaobian));
	if(ret_val < 0){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写FLASH次数+1
		*p_location =23;
		return FALSE;
	}
	
	// 从Flash再次读出来，校验与写入的是否一致 Start
    ret_val=read_param_flash(BIAOBIAN_BAK_FLASH_SECTOR_ID, (uint8 *)&sdam0_FileRd_Buf[0], sizeof(all_save_biaobian));
	if(ret_val < 0){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写FLASH次数+1
		*p_location =31;
		return FALSE;
	}      
    if (0 != memcmp((uint8 *)&sdam0_FileRd_Buf[0], (uint8 *)&all_save_biaobian, sizeof(all_save_biaobian)))
    {
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写FLASH次数+1
		*p_location =32;
        return FALSE;
    }   
	tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number++;		 // 写FLASH次数+1
	tools_monitor_run_inf.all_Src_SV_cfg_param_change_flag=SWITCH_ON;					//置all_Src_SV_cfg参数修改标志
	input_biaobian_2_samp_cfg();			//将all_save_biaobian信息填写的cfg的结构体中

	return TRUE;
}


#endif

