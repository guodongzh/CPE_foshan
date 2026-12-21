/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       sfp_pwr.h
 *@author     wenjunf
 *@date       2026.01.05
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.01.05  1.0       wenjunf    example
 ******************************************************************************/
#ifndef _SFP_PWR_H
#define _SFP_PWR_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "analog_data_samp.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
// 单位转换完成后的模拟数据
typedef struct _sfp_pwr_data_convert_t
{
    float    csa_sfp_avg_pwr[16];   //发送、接收的平均光功率：是按照子板光笼子顺序（单位：dBm）
    float    mc_sfp_avg_pwr[16];   //发送、接收的平均光功率：是按照主控板光笼子顺序（单位：dBm）
}sfp_pwr_data_convert_t;

typedef struct _temp_voltage_data_convert_t
{
    float    temperature;                           //温度值（单位：摄氏度）
    float    voltage_data[APP_ADC_NUM_CH];          //电压值（单位：V）
    float    cpu_temp[2];                           //核温
}temp_voltage_data_convert_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
void get_sfp_pwr_data(sfp_pwr_data_convert_t *p_sfp_pwr_data);
void get_temp_voltage_data(temp_voltage_data_convert_t *p_temp_voltage_data);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _SFP_PWR_H */