/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       fw_can_io.h
 *@author     xuesen
 *@date       2025.04.02
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.04.02  1.0       xuesen     Initial version
 ******************************************************************************/
#ifndef _FW_CAN_IO_H
#define _FW_CAN_IO_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "all_DIO_include.h"

/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define MAX_NODE_ID    11   // 定义最大节点ID常量
#define DI_CHANNEL_NUM 27   // 定义通道数常量
#define DT_CHANNEL_NUM 14   // 定义通道数常量

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
void fw_di_rx_27b(uint8_t  node_id,
                  uint8_t *b0,
                  uint8_t *b1,
                  uint8_t *b2,
                  uint8_t *b3,
                  uint8_t *b4,
                  uint8_t *b5,
                  uint8_t *b6,
                  uint8_t *b7,
                  uint8_t *b8,
                  uint8_t *b9,
                  uint8_t *b10,
                  uint8_t *b11,
                  uint8_t *b12,
                  uint8_t *b13,
                  uint8_t *b14,
                  uint8_t *b15,
                  uint8_t *b16,
                  uint8_t *b17,
                  uint8_t *b18,
                  uint8_t *b19,
                  uint8_t *b20,
                  uint8_t *b21,
                  uint8_t *b22,
                  uint8_t *b23,
                  uint8_t *b24,
                  uint8_t *b25,
                  uint8_t *b26);

void fw_dt_rx_14b(uint8_t node_id,
                  float  *ch0,
                  float  *ch1,
                  float  *ch2,
                  float  *ch3,
                  float  *ch4,
                  float  *ch5,
                  float  *ch6,
                  float  *ch7,
                  float  *ch8,
                  float  *ch9,
                  float  *ch10,
                  float  *ch11,
                  float  *ch12,
                  float  *ch13);
#ifdef CORE_R5F1
uint8_t fw_do_tx14b(uint8_t  node_id,
                    uint8_t  with_start_relay,
                    uint8_t *b0,
                    uint8_t *b1,
                    uint8_t *b2,
                    uint8_t *b3,
                    uint8_t *b4,
                    uint8_t *b5,
                    uint8_t *b6,
                    uint8_t *b7,
                    uint8_t *b8,
                    uint8_t *b9,
                    uint8_t *b10,
                    uint8_t *b11,
                    uint8_t *b12,
                    uint8_t *b13);
void get_can_comm_stat(uint8_t *can_lost_1, uint8_t *can_lost_2, uint8_t *dio_all_alm, uint8_t *dio_locate_alm);
#endif
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _CPEMC_2A_R1_DEBUG_KP_FW_CAN_IO_H */