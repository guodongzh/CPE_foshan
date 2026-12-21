/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       analog_data_samp.h
 *@author     jinyangh
 *@date       2025.07.29
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.07.29  1.0       jinyangh    example
 ******************************************************************************/
#ifndef _ANALOG_DATA_SAMP_H
#define _ANALOG_DATA_SAMP_H

#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "platform.h"
#include <sdl/sdl_vtm.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define SFP_PWR_SPINK_LOCK_ID (0x03)

// 读模拟数据的任务
#define ANALOG_DATA_NUM             (18) //模拟数据个数：8个CSA子板光模块功率 + 1个温度传感器 + 1个ADC数据采集 + 8个MC主控板光模块功率
#define ANALOG_DATA_SFP_PWR0        (0)  //CSA子板光模块0的光功率
#define ANALOG_DATA_SFP_PWR1        (1)  //CSA子板光模块1的光功率
#define ANALOG_DATA_SFP_PWR2        (2)  //CSA子板光模块2的光功率
#define ANALOG_DATA_SFP_PWR3        (3)  //CSA子板光模块3的光功率
#define ANALOG_DATA_SFP_PWR4        (4)  //CSA子板光模块4的光功率
#define ANALOG_DATA_SFP_PWR5        (5)  //CSA子板光模块5的光功率
#define ANALOG_DATA_SFP_PWR6        (6)  //CSA子板光模块6的光功率
#define ANALOG_DATA_SFP_PWR7        (7)  //CSA子板光模块7的光功率
#define ANALOG_DATA_T               (8)  //温度传感器
#define ANALOG_DATA_V               (9)  //主控板电源电压
#define ANALOG_DATA_SFP_PWR0_MC     (10) //MC主控板光模块0的光功率
#define ANALOG_DATA_SFP_PWR1_MC     (11) //MC主控板光模块1的光功率
#define ANALOG_DATA_SFP_PWR2_MC     (12) //MC主控板光模块2的光功率
#define ANALOG_DATA_SFP_PWR3_MC     (13) //MC主控板光模块3的光功率
#define ANALOG_DATA_SFP_PWR4_MC     (14) //MC主控板光模块4的光功率
#define ANALOG_DATA_SFP_PWR5_MC     (15) //MC主控板光模块5的光功率
#define ANALOG_DATA_SFP_PWR6_MC     (16) //MC主控板光模块6的光功率
#define ANALOG_DATA_SFP_PWR7_MC     (17) //MC主控板光模块7的光功率

// CSA板的SFP光功率
#define AN_SFP_PWR_NUM              (8U)
#define AN_SFP_PWR_CH_CLOSE_SHIFT   (1U)
#define AN_SFP_PWR_CH_CLOSE_MASK    (0x02U)
#define AN_SFP_PWR_SW_CH_SHIFT      (2U)
#define AN_SFP_PWR_SW_CH_MASK       (0x04U)
#define AN_SFP_PWR_RD_DATA_SHIFT    (3U)
#define AN_SFP_PWR_RD_DATA_MASK     (0x08U)

// MC板的SFP光功率
#define AN_SFP_PWR_NUM_MC              (8U)
#define AN_SFP_PWR_CH_CLOSE_SHIFT_MC   (1U)
#define AN_SFP_PWR_CH_CLOSE_MASK_MC    (0x02U)
#define AN_SFP_PWR_SW_CH_SHIFT_MC      (2U)
#define AN_SFP_PWR_SW_CH_MASK_MC       (0x04U)
#define AN_SFP_PWR_RD_DATA_SHIFT_MC    (3U)
#define AN_SFP_PWR_RD_DATA_MASK_MC     (0x08U)

// 主控板的温度
#define TMP75Q1_I2C0_ADDR           (0x48)
#define TMP75Q1_RESULT_REG          (0x0000U)
#define AN_TMP_SHIFT                (0U)
#define AN_TMP_MASK                 (0x01U)

// 主控板电源电压
#define CONFIG_ADC0_BASE_ADDR       (CSL_ADC0_BASE)
#define APP_ADC_NUM_CH              (8U)    //ADC通道数
#define APP_ADC_REF_VOLTAGE         (1800U) //ADC参考电压，以mV为单位
#define CONFIG_ADC0_NUM_BITS        (12U)
#define ADC0_FSM_BUSY               (-1U)
#define ADC0_CONVERSION             (-2U)
#define ADC0_WAIT_TIMEOUT           (-3U)
#define ADC0_START_FSM_WAIT_SHIFT   (0U)
#define ADC0_START_FSM_WAIT_MASK    (0x01U)
#define ADC0_STOP_FSM_WAIT1_SHIFT   (1U)
#define ADC0_STOP_FSM_WAIT1_MASK    (0x02U)
#define ADC0_STOP_FSM_WAIT2_SHIFT   (2U)
#define ADC0_STOP_FSM_WAIT2_MASK    (0x04U)
#define ADC0_CONVERSION_SHIFT       (3U)
#define ADC0_CONVERSION_MASK        (0x08U)
#define ADC0_TIMEOUT_MAX            (100U)

// RTC时钟
#define DS1338_I2C1_ADDR            (0x68)
#define DS1338_REG_SECONDS          (0x00)
#define DS1338_REG_MINUTES          (0x01)
#define DS1338_REG_HOURS            (0x02)
#define DS1338_REG_DAY              (0x03)
#define DS1338_REG_DATE             (0x04)
#define DS1338_REG_MONTH            (0x05)
#define DS1338_REG_YEAR             (0x06)
#define DS1338_REG_CONTROL          (0x07)
#define AN_RTC_SHIFT                (0U)
#define AN_RTC_MASK                 (0x01U)
#define RTC_BLOCK_TIMEOUT_MAX       (5000U)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
// RTC: DS1338
typedef struct {
    uint8_t ucSec;      /* 范围: 0~59 */
    uint8_t ucMin;      /* 范围: 0~59 */
    uint8_t ucHour;     /* 范围: 0~23 */
    uint8_t ucDay;      /* 范围: 1~7 */
    uint8_t ucDate;     /* 范围: 1~31 */
    uint8_t ucMon;      /* 范围: 1~12 */
    uint8_t ucYear;     /* 范围: 0~99 */
}DsTime_t;

// 模拟数据
typedef struct _analog_data_t
{
    double   csa_sfp_avg_pwr[AN_SFP_PWR_NUM * 2];   //发送、接收的平均光功率：是按照PCA9546通道来的，不是按子板光笼子顺序。
    double   mc_sfp_avg_pwr[AN_SFP_PWR_NUM_MC * 2]; //发送、接收的平均光功率：是按照PCA9546通道来的，不是按主控板光笼子顺序。
    float    temperature;                           //温度值
    uint32_t voltage_data[APP_ADC_NUM_CH];          //电压值
    DsTime_t rtc_time_data;                         //RTC时间值
    float    cpu_temp[2];                           //SOC温度（A53、DDR controller）
}analog_data_t;

// 单位转换完成后的模拟数据
typedef struct _analog_data_convert_t
{
    float    csa_sfp_avg_pwr[AN_SFP_PWR_NUM * 2];   //发送、接收的平均光功率：是按照子板光笼子顺序（单位：dBm）
    float    mc_sfp_avg_pwr[AN_SFP_PWR_NUM_MC * 2]; //发送、接收的平均光功率：是按照主控板光笼子顺序（单位：dBm）
    float    temperature;                           //温度值（单位：摄氏度）
    double   voltage_data[APP_ADC_NUM_CH];          //电压值（单位：V）
    DsTime_t rtc_time_data;                         //RTC时间值
    float    cpu_temp[2];                           //SOC温度（A53、DDR controller）
}analog_data_convert_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern analog_data_t g_analog_data;

#ifdef CORE_R5F0
// 读模拟数据任务初始化
int32_t read_analog_data_init(void);
// 读模拟数据的任务
uint8_t read_analog_data_task(void);
// 判断读模拟数任务是否已经完整读出一个数据了
uint8_t read_analog_data_ok(void);
// 设置RTC时间
int32_t set_rtc_data(DsTime_t* rtc_time);
#endif

// 获取模拟数据的接口
void get_analog_data(analog_data_convert_t* temp_data);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _ANALOG_DATA_SAMP_H */