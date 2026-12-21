/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       adx_data.h
 *@author     wenjunf
 *@date       2024.07.09
 *@brief      adx接口
 *@par        History
 *Date        Version   Author     Description
 *2024.07.09  1.0       wenjunf    初始版本
 *2025.03.18  3.0       wenjunf    重命名文件，改为R0核访问AD数据
 ******************************************************************************/

#ifndef _ADX_DATA_H
#define _ADX_DATA_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "basedefine.h"
#include "pcie_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/* Max size in bytes */
#define ADX_CHANL_NUM (48U)

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct _ad_fbk
{
    uint16_t channel_num;
    uint8_t  ad_Q_val1;
    uint8_t  ad_Q_val2;
    uint8_t  ad_Q_val3;
    uint8_t  ad_Q_val4;
    uint8_t  ad_Q_val5;
    uint8_t  ad_Q_val6;
    uint16_t ad_data[ADX_CHANL_NUM];
    uint32_t ad_addsum;
} __attribute__((packed)) ad_fbk_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/

uint8_t *adx_rd(void);
diag_info_t* get_ad_diag_info(void);
#ifdef __cplusplus
}
#endif
#endif
