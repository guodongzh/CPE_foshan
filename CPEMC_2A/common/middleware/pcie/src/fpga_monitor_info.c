/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       fpga_monitor_info.c
 *@author     wenjunf
 *@date       2026.01.12
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.01.12  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "fpga_monitor_info.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
fpga_monitor_inf_t all_fpga_monitor_inf __attribute__((section(".fpga_monitor_shm_section")));

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void fpga_monitor_info_init(void)
{
    memset(&all_fpga_monitor_inf, 0, sizeof(all_fpga_monitor_inf));
}

void fpga_monitor_info_update(train_header_rx_t *header)
{
    fpga_monitor_inf_t *fpga_monitor_inf = &all_fpga_monitor_inf;

	uint8_t	temp_uint8;
    uint8_t slot_num = header->fbk_slot_num;
    uint16_t data_id = header->fbk_data[0];
	static uint32_t	refresh_cache_time=0;
	uint16_t temp_uint16;
    

    // 与端口无关的监视信息
	refresh_cache_time++;
    if(data_id <(MAX_FPGA_GEN_MONITOR_NUMBER /2))						//FPGA的1#非端口状态信息
    {
        fpga_monitor_inf->fpga_gen_monitor[2*data_id].slot_ID = slot_num;
		fpga_monitor_inf->fpga_gen_monitor[2*data_id].fpga_err_locate = header->fbk_data[1];
		temp_uint16= header->fbk_data[2] - fpga_monitor_inf->fpga_gen_monitor[2*data_id].old_fpga_err_cnt;
		fpga_monitor_inf->fpga_gen_monitor[2*data_id].fpga_err_cnt += temp_uint16;
		fpga_monitor_inf->fpga_gen_monitor[2*data_id].old_fpga_err_cnt =header->fbk_data[2];

        fpga_monitor_inf->fpga_gen_monitor[2*data_id +1].slot_ID = slot_num;
		fpga_monitor_inf->fpga_gen_monitor[2*data_id +1].fpga_err_locate = header->fbk_data[3];
		temp_uint16=header->fbk_data[4] - fpga_monitor_inf->fpga_gen_monitor[2*data_id +1].old_fpga_err_cnt;
		fpga_monitor_inf->fpga_gen_monitor[2*data_id +1].fpga_err_cnt += temp_uint16;
		fpga_monitor_inf->fpga_gen_monitor[2*data_id +1].old_fpga_err_cnt =header->fbk_data[4];
    }
	else if((data_id>=64)&&(data_id <(64 + (2 * MAX_FPGA_FT3Sub_MONITOR_NUMBER))))		//FPGA的2#FT3插值状态计数
	{
		if((data_id & 0x01)==0)					//偶数dada_id
		{
//丢点但是插值正常
			temp_uint16 = header->fbk_data[1]-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_lost_interpolate_ok_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_lost_interpolate_ok_number+= temp_uint16;			
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_lost_interpolate_ok_number_old = header->fbk_data[1];
//丢点导致无法插值
			temp_uint16 = header->fbk_data[2]-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_lost_interpolate_err_number;	
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_lost_interpolate_err_number+= temp_uint16;	
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_lost_interpolate_err_number_old = header->fbk_data[2];
//接收正常插值正常计数值
			temp_uint16 = header->fbk_data[3]-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_OK_interpolate_OK_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_OK_interpolate_OK_number+= temp_uint16;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -64)/2].samp_OK_interpolate_OK_number_old = header->fbk_data[3];
//接收逻辑设备名及错误计数
			// 接收的逻辑设备名，bit0~7
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id - 64)/2].logic_name_id = (header->fbk_data[4] & 0xff);
			// 接收的逻辑设备名错误计数，bit8~15
			temp_uint8 = (header->fbk_data[4] >> 8) & 0xff;
			temp_uint8 = temp_uint8 - fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id - 64)/2].logic_name_err_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id - 64)/2].logic_name_err_number += temp_uint8;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id - 64)/2].logic_name_err_number_old = (header->fbk_data[4] >> 8) & 0xff;
		}
		else								//奇数dada_id
		{
			temp_uint8 = header->fbk_data[1] & 0xff;
			temp_uint8 = temp_uint8-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -1 -64)/2].ch0_q_err_interpolate_err_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch0_q_err_interpolate_err_number+= temp_uint8;			
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch0_q_err_interpolate_err_number_old =  header->fbk_data[1] & 0xff;

			temp_uint8 = (header->fbk_data[1]>>8) & 0xff;
			temp_uint8 = temp_uint8-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -1 -64)/2].ch1_q_err_interpolate_err_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch1_q_err_interpolate_err_number+= temp_uint8;			
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch1_q_err_interpolate_err_number_old = (header->fbk_data[1]>>8) & 0xff;

			temp_uint8 = (header->fbk_data[2]) & 0xff;
			temp_uint8 = temp_uint8-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -1 -64)/2].ch2_q_err_interpolate_err_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch2_q_err_interpolate_err_number+= temp_uint8;			
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch2_q_err_interpolate_err_number_old = (header->fbk_data[2]) & 0xff;

			temp_uint8 = (header->fbk_data[2] >>8) & 0xff;
			temp_uint8 = temp_uint8-fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id -1 -64)/2].ch3_q_err_interpolate_err_number_old;
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch3_q_err_interpolate_err_number+= temp_uint8;			
			fpga_monitor_inf->fpga_FT3Sub_monitor[(data_id-1 -64)/2].ch3_q_err_interpolate_err_number_old = (header->fbk_data[2] >>8) & 0xff;;
		}
	}
	else if((data_id>=128)&&(data_id <(128 +(2 *MAX_FPGA_COM_MONITOR_NUMBER))))		//FPGA的3#端口上送信息
	{
		if((data_id & 0x01)==0)			//data_id 为偶数
		{
			fpga_monitor_inf->fpga_port_monitor[(data_id -128)/2].slot_ID = slot_num;
			fpga_monitor_inf->fpga_port_monitor[(data_id -128)/2].fpga_err_locate = header->fbk_data[1];
			temp_uint16=header->fbk_data[2] - fpga_monitor_inf->fpga_port_monitor[(data_id -128)/2].old_fpga_err_cnt;
			fpga_monitor_inf->fpga_port_monitor[(data_id -128)/2].fpga_err_cnt += temp_uint16;
			fpga_monitor_inf->fpga_port_monitor[(data_id -128)/2].old_fpga_err_cnt =header->fbk_data[2];
		}
	}
	else if(data_id==256)				//FPGA的3#模拟量信息
	{
		fpga_monitor_inf->fpga_anolog_monitor.fpga_XADC_temperature = header->fbk_data[1];
		fpga_monitor_inf->fpga_anolog_monitor.fpga_ver = header->fbk_data[2];
		fpga_monitor_inf->fpga_anolog_monitor.fpga_func = header->fbk_data[3];
		fpga_monitor_inf->fpga_anolog_monitor.fpga_anolog_bak[0] = header->fbk_data[4];
	}
	else
	{
		return;
	}

	if(refresh_cache_time>=300)
	{
		refresh_cache_time=0;
		cache_wb_com(&all_fpga_monitor_inf, sizeof(fpga_monitor_inf_t), CacheP_TYPE_ALL);
	}
}
