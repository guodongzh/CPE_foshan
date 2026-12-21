/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       can_ipc.h
 *@author     wenjunf
 *@date       2025.04.01
 *@brief      CAN网核间通信底层接口
 *@par        History
 *Date        Version   Author     Description
 *2025.04.01  1.0       wenjunf    CAN网核间通信底层接口
 ******************************************************************************/
// #if defined(CORE_R5F0) || defined(CORE_R5F1)
#ifndef _CAN_IPC_H
#define _CAN_IPC_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "platform.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define CHK_CAN_SUM       0

#define CAN_NUM        (3u)
#define CAN_B_CAR_NUM  (64u)
#define CAN_QUEUE_MASK (0x3F)
#define CAN_S_CAR_NUM  (2u)
#define CAN_REG_NUM    (32u)

#define CAN0_APP_ID    0
#define CAN1_APP_ID    1
#define CAN2_APP_ID    2

// 短整型大小端互换
#define Enet_htons(A) ((((uint16_t)(A) & 0xff00) >> 8) | (((uint16_t)(A) & 0x00ff) << 8))

// 长整型大小端互换
#define Enet_htonl(A)                                                                                                  \
    ((((uint32_t)(A) & 0xff000000) >> 24) | (((uint32_t)(A) & 0x00ff0000) >> 8) |                                      \
     (((uint32_t)(A) & 0x0000ff00) << 8) | (((uint32_t)(A) & 0x000000ff) << 24))

#define htons(s) Enet_htons(s)
#define htonl(l) Enet_htonl(l)

#define ntohs(s) Enet_htons(s)
#define ntohl(l) Enet_htonl(l)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct _each_can_report
{
    uint32_t can_efid;     // 扩展CAN的ID
    uint32_t can_dlen;     // Can数据长度
    uint8_t  can_data[8];  // Can的数据
} each_can_report_t;

typedef struct _can_reg
{
    uint8_t  can_perip;
    uint8_t  reg_id;
    uint32_t can_reg;
} __attribute__((packed)) can_reg_t;

typedef struct _can_car_tx
{
    uint32_t          ipc_frame_cnt;     // 核间通信帧计数
    uint16_t          fream_head;        // 帧头: 0x1234：CPU->FPGA
    uint16_t          port_frame_cnt;    // 对应端口帧计数
    uint8_t           msg_type;          // 报文类型 (1：FT3,2：百兆口,3：千兆口,4：CAN口)
    uint8_t           send_mode1 : 4;    // 发送模式1 (0:中断沿发送; 1:立即发送; 2-15:其他)
    uint8_t           send_mode2 : 4;    // 发送模式2
    uint16_t          length;            // payload有效数据长度
    uint32_t          dstport_en_slot1;  // 槽位1目的端口标识
    uint32_t          dstport_en_slot2;  // 槽位2目的端口标识
    uint32_t          dstport_en_slot3;  // 槽位3目的端口标识
    uint32_t          dstport_en_slot4;  // 槽位4目的端口标识
    uint16_t          irq_num : 4;       // 中断号
    uint16_t          resv1 : 12;        // 保留
    uint8_t           frame_pri;         // 核间报文优先级(1:高优先级,0:低优先级)
    uint8_t           resv3[5];          // 保留
    each_can_report_t payload;           // can发送应用报文
    uint8_t           resv4[12];         // 16字节对齐
    uint32_t          sum_check;
} __attribute__((packed)) can_car_tx_t;

typedef struct _can_car_rx
{
    uint16_t          fream_head;       // 帧头: 0x4321：FPGA->CPU
    uint16_t          port_frame_cnt;   // 对应端口帧计数
    uint8_t           src_slot;         // 槽位
    uint8_t           src_port;         // 端口号
    uint8_t           port_type;        // 端口类型(1：FT3,2：百兆口,3：千兆口,4：CAN口)
    uint8_t           resv1;            // 保留
    uint16_t          length;           // payload有效数据长度
    uint32_t          time_stamp;       // 数据帧时间戳，刻度8ns
    uint8_t           resv2[2];         // 保留
    uint16_t          ethtype;          // 以太网类型
    uint16_t          appid;            // 装置地址
    uint16_t          net_storm_state;  // 网络风暴状态信息
    uint8_t           dstmacaddr[6];    // 以太网目的地址
    uint8_t           resv3[4];         // 保留
    each_can_report_t payload;          // can发送应用报文
    uint8_t           resv4[12];        // 16字节对齐
    uint32_t          sum_check;
} __attribute__((packed)) can_car_rx_t;

typedef struct _pcie_can_tx_queue
{
    can_car_tx_t     packets[CAN_B_CAR_NUM];
    volatile uint8_t head;
    volatile uint8_t tail;
} pcie_can_tx_queue_t;

typedef struct _pcie_can_rx_queue
{
    can_car_rx_t    *packets[CAN_B_CAR_NUM];
    volatile uint8_t head;
    volatile uint8_t tail;
} pcie_can_rx_queue_t;

// 核间通讯共享内存监视
typedef struct
{
    // Can接收监视
    uint32_t Can_rec_Pcie_2_Core1_number[CAN_NUM];   // Can网Pcie到Core1的个数
    uint32_t Can_rec_Core0_2_shram_number;  // Can网Can0向共享内存到发送帧数
    uint32_t Can_rec_callback_number;       // Can网接收回调函数次数
    uint32_t Can_rec_err_number;            // Can接收PCIe的Can网接收出错帧数
    uint32_t Can_rec_err_location;          // Can接收PCIe接收出错定位

    // Can发送监视
    uint32_t Can_send_Core1_2_FPGA_OK_number[CAN_NUM];  // 从PCIe的队列中发送给FPGA的Can帧数
    uint32_t Can_send_Corex_2_Core1_number;    // 其它Core向Core1发送Can的报文帧数
    uint32_t Can_send_Core1_Rec_Corex_number;  // Can1接收其它Core的帧数
    uint32_t Can_send_err_number[CAN_NUM];              // Can网发送出错次数
    uint32_t Can_send_err_location[CAN_NUM];            // Can网发送出错定位

    // Can发送满错误监视
    uint32_t Can0_fifo_full_number;             // Can网发送满次数
    uint32_t Can1_fifo_full_number;             // Can网发送满次数
    uint32_t Can2_fifo_full_number;             // Can网发送满次数
} CORE_CAN_QUEUE_MONITOR_INF_STRUCT;

extern CORE_CAN_QUEUE_MONITOR_INF_STRUCT Core_Can_queue_monitor_inf;
extern uint8_t core1_can_tx_fifo_full;
typedef bool (*callback_recvfrom_can)(each_can_report_t *p_can_Info);
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
#ifdef CORE_R5F1
void pcie_to_can_rxque(uint8_t *car_addr, uint8_t car_idx, uint8_t effect_car_num);
void pcie_to_can_reg_rxque(void *LoopFbkData);
void ipc_scan_can_txque_to_pcie(void);
void pull_can_frm_to_pcie(train_tx_t *tx_cfg);
bool is_core1_pcie_can_tx_fifo_full(uint8_t can_idx);
#endif

extern can_car_rx_t can_rx_shm[CAN_NUM][CAN_B_CAR_NUM];
extern uint32_t     can_reg_rx_shm[CAN_NUM][CAN_REG_NUM];
extern can_car_tx_t r0_tx_r1_canque[CAN_NUM][CAN_S_CAR_NUM];
extern can_car_tx_t r2_tx_r1_canque[CAN_NUM][CAN_S_CAR_NUM];
extern can_car_tx_t r3_tx_r1_canque[CAN_NUM][CAN_S_CAR_NUM];

void tx_convert_byte_order(each_can_report_t *p_can_report);
void rx_convert_byte_order(each_can_report_t *p_can_report);
void get_Can_stateReg_prog(uint8_t can_perip, uint8_t reg_ID, uint32_t *p_can_Regstate);

#ifdef CORE_R5F0
void ipc_prog_pkg_to_can_txque(uint32_t can_perip, can_car_tx_t *packet);
#endif

bool               can_txfifo_to_fpga(uint32_t can_perip);
int8_t             Can_send_app(uint32_t can_perip, each_can_report_t *p_can_report);
each_can_report_t *ipc_scan_can_rxque(uint32_t can_perip);
int32_t            can_rxfifo_to_app(uint32_t can_perip, callback_recvfrom_can pCallback, uint32_t nCount, void *pEnv);
uint8_t            calc_master_canid(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _CAN_IPC_H */
// #endif