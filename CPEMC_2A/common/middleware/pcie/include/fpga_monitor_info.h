/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       fpga_monitor_info.h
 *@author     wenjunf
 *@date       2026.01.12
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.01.12  1.0       wenjunf    example
 ******************************************************************************/
#ifndef _FPGA_MONITOR_INFO_H
#define _FPGA_MONITOR_INFO_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "pcie_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define MAX_FPGA_GEN_MONITOR_NUMBER			68
#define MAX_FPGA_FT3Sub_MONITOR_NUMBER		16
#define MAX_FPGA_COM_MONITOR_NUMBER			32
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

// FPGA监视信息
typedef struct _fpga_gen_com_monitor_info
{
    uint16_t  slot_ID;                    // 插件序号
    uint16_t  fpga_err_locate;			  // 出错定位
    uint32_t  fpga_err_cnt;  			  // FPGA通用故障计数,若发生故障则计数器+1
    uint16_t  old_fpga_err_cnt;           // FPGA通用故障计数,上一次的值
} fpga_gen_com_monitor_inf_t;

//FT3插值状态计数
typedef struct _fpga_FT3Sub_monitor_info
{
	uint32_t	samp_lost_interpolate_ok_number;			//丢点但插值正常计数值
	uint32_t	samp_lost_interpolate_err_number;			//丢点导致无法插值计数值
	uint32_t	samp_OK_interpolate_OK_number;				//接收正常插值正常计数值
	uint32_t	ch0_q_err_interpolate_err_number;			//通道0品质异常导致未插值计数
	uint32_t	ch1_q_err_interpolate_err_number;			//通道1品质异常导致未插值计数
	uint32_t	ch2_q_err_interpolate_err_number;			//通道2品质异常导致未插值计数
	uint32_t	ch3_q_err_interpolate_err_number;			//通道3品质异常导致未插值计数
	uint32_t    logic_name_err_number;						//逻辑设备名错误计数

	uint16_t	samp_lost_interpolate_ok_number_old;			//丢点但插值正常计数值
	uint16_t	samp_lost_interpolate_err_number_old;			//丢点导致无法插值计数值
	uint16_t	samp_OK_interpolate_OK_number_old;				//接收正常插值正常计数值
	uint8_t		ch0_q_err_interpolate_err_number_old;			//通道0品质异常导致未插值计数
	uint8_t		ch1_q_err_interpolate_err_number_old;			//通道1品质异常导致未插值计数
	uint8_t		ch2_q_err_interpolate_err_number_old;			//通道2品质异常导致未插值计数
	uint8_t		ch3_q_err_interpolate_err_number_old;			//通道3品质异常导致未插值计数

	uint8_t     logic_name_id;									//逻辑设备名
	uint8_t     logic_name_err_number_old;						//逻辑设备名错误计数
}fpga_FT3Sub_monitor_info_t;

typedef struct _fpga_anolog_monitor_info
{
	uint16_t	fpga_XADC_temperature;				//XADC温度
	uint16_t	fpga_ver;							//FPGA版本
	uint16_t	fpga_func;							//FPGA功能码
	uint16_t	fpga_anolog_bak[5];					//备用
}fpga_anolog_monitor_info_t;

typedef struct _fpga_monitor_inf
{
    fpga_gen_com_monitor_inf_t	fpga_gen_monitor[MAX_FPGA_GEN_MONITOR_NUMBER];     // 1#非端口状态信息(与端口无关)
	fpga_FT3Sub_monitor_info_t	fpga_FT3Sub_monitor[MAX_FPGA_FT3Sub_MONITOR_NUMBER];	//2#FT3插值状态计数  
	fpga_gen_com_monitor_inf_t	fpga_port_monitor[MAX_FPGA_COM_MONITOR_NUMBER];	//3#端口上送信息
	fpga_anolog_monitor_info_t	fpga_anolog_monitor;							//FPGA模拟量信息
} fpga_monitor_inf_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
// 所有FPGA监视信息
extern fpga_monitor_inf_t all_fpga_monitor_inf;

void fpga_monitor_info_init(void);
void fpga_monitor_info_update(train_header_rx_t *header);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _FPGA_MONITOR_INFO_H */