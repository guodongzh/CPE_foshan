/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_aurora.h
 *@author     wenjunf
 *@date       2026.05.12
 *@brief      Aurora RTDS 接口
 ******************************************************************************/
#ifndef PLATFORM_COMM_AURORA_H
#define PLATFORM_COMM_AURORA_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "pcie_fpga.h"

/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define AURORA_MAX_LEN            512

#define AURORA_TX_QUEUE_SIZE      0x0F
#define AURORA_RX_QUEUE_SIZE      0x0F

#define AURORA_QUE_EMPTY          (-(int32_t)(1))
#define AURORA_QUE_FULL           (-(int32_t)(2))
#define AURORA_PARA_ERR           (-(int32_t)(3))
#define AURORA_CFG_ERR            (-(int32_t)(4))
#define AURORA_LENGTH_ERR         (-(int32_t)(5))
#define AURORA_FRAME_ERR          (-(int32_t)(6))

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
#pragma pack(1)

typedef struct _aurora_rx_frame
{
    uint16_t fream_head;                // 帧头: 0x4321：FPGA->CPU
    uint16_t port_frame_cnt;            // 对应端口帧计数
    uint8_t  src_slot;                  // 槽位
    uint8_t  src_port;                  // 端口号
    uint8_t  port_type;                 // 端口类型
    uint8_t  resv1;                     // 保留
    uint16_t length;                    // payload有效数据长度
    uint32_t time_stamp;                // 数据帧时间戳，刻度8ns
    uint8_t  resv2[2];                  // 保留
    uint16_t ethtype;                   // 以太网类型
    uint16_t appid;                     // 装置地址
    uint16_t net_storm_state;           // 网络风暴状态信息
    uint8_t  dstmacaddr[6];             // 以太网目的地址
    uint8_t  resv3[4];                  // 保留
    uint8_t payload[AURORA_MAX_LEN];
} aurora_rx_frame_t;

typedef struct _aurora_tx_frame
{
    uint16_t fream_head;        // 帧头: 0x1234：CPU->FPGA
    uint16_t port_frame_cnt;    // 对应端口帧计数
    uint8_t  msg_type;          // 报文类型：0x05-Aurora
    uint8_t  send_mode1 : 4;    // 发送模式1
    uint8_t  send_mode2 : 4;    // 发送模式2
    uint16_t length;            // payload有效数据长度
    uint32_t dstport_en_slot1;
    uint32_t dstport_en_slot2;
    uint32_t dstport_en_slot3;
    uint32_t dstport_en_slot4;
    uint16_t irq_num : 4;
    uint16_t resv1 : 12;
    uint8_t  resv2[6];
    uint8_t payload[AURORA_MAX_LEN+12]; // 发送帧需补齐16字节对齐最大长度
} aurora_tx_frame_t;

#pragma pack()

typedef struct
{
    uint16_t       nLength;
    const uint8_t *pRawPkg;
    uint32_t       nTimeTag;
    uint32_t       PortType;
    uint32_t       Src_Slot_ID;
    uint32_t       Src_Port_ID;
} AURORA_RAW_PKG_INFO;

typedef struct
{
    aurora_tx_frame_t packets[AURORA_TX_QUEUE_SIZE + 1];
    uint32_t          packets_length[AURORA_TX_QUEUE_SIZE + 1];
    uint32_t          rd_point;
    uint32_t          wr_point;
} AURORA_TX_QUEUE_STRUCT;

typedef struct
{
    aurora_rx_frame_t packets[AURORA_RX_QUEUE_SIZE + 1];
    uint32_t          rd_point;
    uint32_t          wr_point;
} AURORA_RX_QUEUE_STRUCT;

typedef struct
{
    uint16_t cfg_flag;
    AURORA_TX_QUEUE_STRUCT tx_queue;
    AURORA_RX_QUEUE_STRUCT rx_queue;
} AURORA_MANAGER_STRUCT;

typedef struct
{
    uint32_t Aurora_sendraw_ok_number;
    uint32_t Aurora_send_int_ok_number;
    uint32_t Aurora_sendraw_err_number;
    uint32_t Aurora_sendraw_err_location;
    uint32_t Aurora_send_int_err_number;
    uint32_t Aurora_send_int_err_location;

    uint32_t Aurora_recv_ok_number;
    uint32_t Aurora_recv_err_number;
    uint32_t Aurora_recv_err_location;

    uint32_t Aurora_tx_queue_full_number;
    uint32_t Aurora_rx_queue_full_number;

    uint32_t Aurora_frame_err_number;
    uint32_t Aurora_length_err_number;

} AURORA_MONITOR_INFO_STRUCT;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
typedef bool (*callback_recvfrom_aurora)(AURORA_RAW_PKG_INFO *pInfo);

extern AURORA_MANAGER_STRUCT Aurora_Manager;

// app接口
void init_aurora(void);
int32_t sendto_raw_aurora(const uint8_t *pRawPkg,
                          uint32_t       nLength,
                          uint8_t        send_mode,
                          uint32_t       dstport_en_slot1);
int32_t aurora_rxfifo_to_app(callback_recvfrom_aurora pCallback, int32_t nCount);

// 底层接口
void pull_aurora_frm_to_pcie(train_tx_t *tx_cfg);
void parse_aurora_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
bool dequeue_aurora_tx_packet(aurora_tx_frame_t **pFrame, uint16_t *pLength);
int32_t enqueue_aurora_rx_packet(const aurora_rx_frame_t *pFrame);
int32_t dequeue_aurora_rx_packet(aurora_rx_frame_t **pFrame);
uint32_t cal_aurora_send_checksum_prog(aurora_tx_frame_t *tx_frame);
#ifdef __cplusplus
}
#endif

#endif /* PLATFORM_COMM_AURORA_H */
