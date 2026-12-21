/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pcie_ft3.h
 *@author     wenjunf
 *@date       2025.04.18
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.31  1.0       LiuRui
 *2025.04.18  2.0       wenjunf
 ******************************************************************************/

#ifndef _FT3_DATA_H
#define _FT3_DATA_H

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "basedefine.h"
#include "pcie_fpga.h"
#include "spi_fpga.h"
#include "platform_comm_ft3.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define FT3_MAX_BLK_NUM  5
#define FT3_BLK_DATA_NUM 8

//// 包含CRC
//#define STD_FT3_BLK_LEN  (18u)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
// 算法块数据结构体
typedef struct _ft3_data
{
    uint16_t data[FT3_BLK_DATA_NUM];  // 标准FT3每个Block为8个双字节数据
    uint16_t crc;
} __attribute__((packed)) ft3_data_t;

typedef struct _std_ft3_frm
{
    uint16_t   ft3_head;  // 0x0564
    ft3_data_t blk_data[FT3_MAX_BLK_NUM];
} __attribute__((packed)) std_ft3_frm_t;

typedef struct _ext_ft3_frm
{
    uint16_t ft3_head;      // 0x0564
    uint16_t ext_data[45];  // TODO 包含crc,为可变结构,便于调试
} __attribute__((packed)) ext_ft3_frm_t;

typedef struct _ft3_blk_data
{
    ft3_data_t blk_data[FT3_MAX_BLK_NUM];
} __attribute__((packed)) ft3_blk_data_t;

typedef struct _bk_ft3_tx_ctrl
{
    uint16_t car_len;      // 每个端口对应的发送车厢的16字节对齐后的长度
    uint16_t payload_len;  // 每个端口对应的发送车厢的有效数据长度
    uint8_t  last_blk_len;
} bk_ft3_tx_ctrl_t;

// ?
typedef struct _ft3_sta
{
    uint16_t pptical_power;
    uint16_t frame_cnt;
    uint8_t  err_cnt;
    uint8_t  err_code;
} _ft3_sta_t;

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
#ifdef CORE_R5F1
void      ft3_send_data(uint8_t  port_num,
                        uint8_t  blk_num,
                        uint16_t data1,
                        uint16_t data2,
                        uint16_t data3,
                        uint16_t data4,
                        uint16_t data5,
                        uint16_t data6,
                        uint16_t data7,
                        uint16_t data8);
uint16_t *extend_ft3_send_data(uint8_t sfp_num, uint8_t port_num, uint8_t *ext_data_len);
void               ft3_build_tx_car(train_tx_t *tx_cfg, uint8_t tx_irq_num, pcie_cmd_ptr_t *pPcieCmdPtr);
void               ft3_calc_checksum(pcie_cmd_ptr_t *pPcieCmdPtr);
void     spi_ft3_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg);
uint8_t  spi_ft3_get_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg, uint32_t *frm_data_len);
#endif

#ifndef CORE_R5F0
void         parse_ft3_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void         handle_ft3_header_sum_error(void);
void         handle_ft3_car_sum_error(uint32_t car_idx);
//uint16_t    *ft3_recv_data(uint8_t sfp_num, uint8_t port_num, uint8_t blk_num);
uint16_t    *extend_ft3_recv_data(uint8_t sfp_num, uint8_t port_num, uint8_t *valid_num);
//diag_info_t *get_ft3_diag_info(uint8_t sfp_num, uint8_t port_num);
diag_info_t *get_only_ft3_diag_info(uint8_t sfp_num, uint8_t port_num);
void        reset_ft3_diag_processing_flags(void);
car_rx_t *ft3_recv_data(uint8_t port, train_rx_t **train_cfg);
diag_info_t *get_ft3_diag_info(uint8_t port_num);
#endif

#if defined(CORE_R5F2) || defined(CORE_R5F3)
uint8_t get_ft3_cfg_state(void);
#endif
#endif