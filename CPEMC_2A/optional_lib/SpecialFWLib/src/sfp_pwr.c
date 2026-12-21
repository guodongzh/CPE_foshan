/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       sfp_pwr.c
 *@author     wenjunf
 *@date       2026.01.05
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.01.05  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "sfp_pwr.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/********算法库调用接口*********/
void get_sfp_pwr_data(sfp_pwr_data_convert_t *p_sfp_pwr_data)
{
#ifndef CORE_R5F0
    cache_inv_com(&g_analog_data, sizeof(g_analog_data), CacheP_TYPE_ALL);
#endif

    for (uint8_t i = 0; i < 2; i++)
    {
        // 把PCA9546通道顺序转换成子板光笼子顺序
        p_sfp_pwr_data->csa_sfp_avg_pwr[0 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[2 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[1 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[3 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[2 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[0 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[3 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[1 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[4 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[6 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[5 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[7 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[6 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[4 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->csa_sfp_avg_pwr[7 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[5 + i * 8]) * 0.0001) * 10);
    }

    for (uint8_t i = 0; i < 2; i++)
    {
        // 把PCA9546通道顺序转换成主控板光笼子顺序
        p_sfp_pwr_data->mc_sfp_avg_pwr[0 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[0 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[1 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[1 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[2 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[2 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[3 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[3 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[4 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[6 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[5 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[7 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[6 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[4 + i * 8]) * 0.0001) * 10);
        p_sfp_pwr_data->mc_sfp_avg_pwr[7 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[5 + i * 8]) * 0.0001) * 10);
    }

#if 0
    temp_data->temperature = g_analog_data.temperature;

    // 因为ADC测的电压值是经过电阻分压的，所以最后的结果需要乘以倍数还原回去
    temp_data->voltage_data[0] = (((float)g_analog_data.voltage_data[0]) * 3.49) / 1000.0f;
    temp_data->voltage_data[1] = (((float)g_analog_data.voltage_data[1]) * 2)    / 1000.0f;
    temp_data->voltage_data[2] = (((float)g_analog_data.voltage_data[2]) * 1.5)  / 1000.0f;
    temp_data->voltage_data[3] = (((float)g_analog_data.voltage_data[3]) * 1.26) / 1000.0f;
    temp_data->voltage_data[4] = (((float)g_analog_data.voltage_data[4]) * 1.26) / 1000.0f;
    temp_data->voltage_data[5] = (((float)g_analog_data.voltage_data[5]) * 1) / 1000.0f;
    temp_data->voltage_data[6] = (((float)g_analog_data.voltage_data[6]) * 1) / 1000.0f;
    temp_data->voltage_data[7] = (((float)g_analog_data.voltage_data[7]) * 1) / 1000.0f;

    memcpy(&temp_data->rtc_time_data, &g_analog_data.rtc_time_data, sizeof(temp_data->rtc_time_data));
#endif
}
/********算法库调用接口*********/

void get_temp_voltage_data(temp_voltage_data_convert_t *p_temp_voltage_data)
{
#ifndef CORE_R5F0
    cache_inv_com(&g_analog_data, sizeof(g_analog_data), CacheP_TYPE_ALL);
#endif
    p_temp_voltage_data->temperature = g_analog_data.temperature;
    p_temp_voltage_data->cpu_temp[0] = g_analog_data.cpu_temp[0];
    p_temp_voltage_data->cpu_temp[1] = g_analog_data.cpu_temp[1];

    // 因为ADC测的电压值是经过电阻分压的，所以最后的结果需要乘以倍数还原回去
    p_temp_voltage_data->voltage_data[0] = (float )((((float)g_analog_data.voltage_data[0]) * 3.49) / 1000.0f);
    p_temp_voltage_data->voltage_data[1] = (float )((((float)g_analog_data.voltage_data[1]) * 2)    / 1000.0f);
    p_temp_voltage_data->voltage_data[2] = (float )((((float)g_analog_data.voltage_data[2]) * 1.5)  / 1000.0f);
    p_temp_voltage_data->voltage_data[3] = (float )((((float)g_analog_data.voltage_data[3]) * 1.26) / 1000.0f);
    p_temp_voltage_data->voltage_data[4] = (float )((((float)g_analog_data.voltage_data[4]) * 1.26) / 1000.0f);
    p_temp_voltage_data->voltage_data[5] = (float )((((float)g_analog_data.voltage_data[5]) * 1) / 1000.0f);
    p_temp_voltage_data->voltage_data[6] = (float )((((float)g_analog_data.voltage_data[6]) * 1) / 1000.0f);
    p_temp_voltage_data->voltage_data[7] = (float )((((float)g_analog_data.voltage_data[7]) * 1) / 1000.0f);
}