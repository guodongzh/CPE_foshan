/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_ft3.h
 *@author     jinyangh
 *@date       2026.03.04
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.03.04  1.0       jinyangh    example
 ******************************************************************************/
#ifndef PLATFORM_COMM_FT3_H
#define PLATFORM_COMM_FT3_H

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
#define CFG_INIT_VAL     (0x0u)
#define CFG_PASS         (0x1u)
#define CFG_FAIL         (0x2u)
#define ERR_CH_NUM       (0x3u)
#define ERR_BLK_NUM      (0x4u)
#define ERR_LAST_BLK_LEN (0x5u)

#define FT3_FRAME_HEAD   (0x0564)

#define FT3_RX_CFG_FLAG  (0x5A)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct {
    uint8_t polset : 2;
    uint8_t unlock_com_err_dis : 1;
    uint8_t resv2 : 5;
} pol_commdis_bits_t;

typedef union {
    uint8_t value;
    pol_commdis_bits_t bits;
} pol_commdis_t;

#pragma pack(push, 1)
// FT3配置寄存器（Cfg_type=0x01/0x51<背板FT3发送>）
typedef struct _spi_ft3_cfg
{
    uint8_t  train_id;
    uint8_t  FT3Type;
    uint8_t  blk_num;
    uint8_t  last_blk_len;
    uint16_t frm_data_len;
    uint16_t max_time_out;
    uint16_t comm_t_set;
    uint8_t  bps_div;
    pol_commdis_t pol_commdis;
    uint8_t  monitor_mode;             // 监视模式
    uint8_t  monitor_samp_slow_mode;   // 监视采样降速模式
    uint8_t  monitor_samp_slow_point;  // 监视采样降速点
    uint8_t  DevName;                  //FT3接收逻辑设备名
    uint8_t  resv3[16];
} spi_ft3_cfg_t;

typedef struct _spi_ft3_cfg_chk
{
    uint32_t  cfg_state;
    spi_ft3_cfg_t cfg_data;
    spi_ft3_cfg_t cfg_data_bak;
} spi_ft3_cfg_chk_t;

typedef struct _ft3_cfg_use
{
    uint8_t  FT3Type;	               // FT3接收报文类型（合并单元接收端）1：单通道，2：三通道
    uint8_t  blk_num;                  // FT3的块个数（1-5）
    uint8_t  last_blk_len;             // 最后一个块的长度（包含CRC）
    uint16_t max_time_out;             // 超时时间
    uint16_t comm_t_set;               // FT3帧发送周期
    uint8_t  bps_div;                  // 线速率分频系数，实际线速率由200Mhz分频产生：线速率=200Mhz/ FT3BpsDiv。
                                       // 光口最大支持线速率：50M，所以分频系数设置范围为4~200（对应频率范围1~50M）。
    uint8_t  polset : 2;               // 光口极性设置，0：不取反，1：取反
    uint8_t  unlock_com_err_dis : 1;   // 通信故障屏蔽位
    uint8_t  monitor_mode;             // 监视模式
    uint8_t  monitor_samp_slow_mode;   // 监视采样降速模式
    uint8_t  monitor_samp_slow_point;  // 监视采样降速点
    uint8_t  DevName;                  //FT3接收逻辑设备名
} ft3_cfg_use_t;

#pragma pack(pop)

// 辅助结构体
typedef struct _ft3_tx_ctrl
{
    uint8_t  port_num;                      // 配置的发送端口数量
    uint8_t  port_id[FT3_TX_PORT_NUM];      // 端口号
    uint16_t car_len[FT3_TX_PORT_NUM];      // 每个端口对应的发送车厢的16字节对齐后的长度
    uint16_t payload_len[FT3_TX_PORT_NUM];  // 每个端口对应的发送车厢的有效数据长度
    uint8_t  last_blk_len[FT3_TX_PORT_NUM];
    uint8_t  diff_car_len[FT3_TX_PORT_NUM];  // 每个端口对应的发送车厢的16字节对齐所需补零的长度
    uint32_t ft3_ch_bit_map;
} ft3_tx_ctrl_t;

typedef struct _ft3_rx_ctrl
{
    uint8_t  port_num;                      // TODO 配置的接收端口数量(debug使用,后续移除)
    uint8_t  port_id[FT3_RX_PORT_NUM];      // TODO 端口号(debug使用,后续移除)
    uint16_t car_len[FT3_RX_PORT_NUM];      // TODO 每个端口对应的发送车厢的16字节对齐后的长度(debug使用,后续移除)
    uint16_t payload_len[FT3_RX_PORT_NUM];  // 每个端口对应的发送车厢的有效数据长度
    uint8_t  last_blk_len[FT3_RX_PORT_NUM];
    uint32_t ft3_ch_bit_map;
} ft3_rx_ctrl_t;

typedef struct _ft3_rx_shm_cfg
{
    uint8_t       cfg_state;
    ft3_rx_ctrl_t ft3_rx_cfg;
} ft3_rx_shm_cfg_t;

typedef bool    (*callback_recvfrom_ft3)(uint8_t *p_car_ft3);
typedef bool    (*callback_sendto_ft3)(uint8_t *p_car_ft3, uint8_t *mode);
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
#ifdef CORE_R5F1
extern ft3_tx_ctrl_t           ft3_tx_cfg_ctrl;
extern spi_ft3_cfg_chk_t spi_ft3_tx_cfg_all[FT3_TX_PORT_NUM];
extern spi_ft3_cfg_chk_t spi_ft3_rx_cfg_all[FT3_RX_PORT_NUM];
extern uint32_t                 spi_ft3_tx_ch_bit_map;
extern uint32_t                 spi_ft3_rx_ch_bit_map;
#endif
extern ft3_rx_ctrl_t            ft3_rx_cfg_ctrl;

uint8_t      platform_comm_ft3_get_true_portid(uint8_t src_port);
void         platform_comm_ft3_spi_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg);
uint8_t      platform_comm_ft3_spi_get_cfg(uint8_t is_tx, uint8_t src_port, ft3_cfg_use_t *p_ft3_app_cfg, uint32_t *frm_data_len);
car_rx_t    *platform_comm_ft3_recv_data(uint8_t port, train_rx_t **train_cfg);
diag_info_t *platform_comm_ft3_get_diag_info(uint8_t port_num);
int32_t  ft3_rxfifo_to_app(callback_recvfrom_ft3 pCallback, uint32_t nCount);
void     spi_send_ft3_config(void);
void     spi_ft3_port_default_cfg(void);
void     reset_ft3_diag_processing_flags(void);
void     ft3_build_tx_car(train_tx_t *tx_cfg, uint8_t tx_irq_num, pcie_cmd_ptr_t *pPcieCmdPtr);
void     ft3_calc_checksum(pcie_cmd_ptr_t *pPcieCmdPtr);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* PLATFORM_COMM_FT3_H */
