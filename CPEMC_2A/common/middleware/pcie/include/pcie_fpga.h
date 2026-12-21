/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pcie_fpga.h
 *@author     wenjunf
 *@date       2025.03.17
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.17  1.0       wenjunf    example
 ******************************************************************************/
#ifndef _PCIE_FPGA_H
#define _PCIE_FPGA_H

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
#define FRAME_TYPE_FT3            0x01
#define FRAME_TYPE_ETH            0x02
#define FRAME_TYPE_GETH           0x03
#define FRAME_TYPE_SW             0x04  // 扩展千兆光口,接脉冲箱
#define FRAME_TYPE_AURORA         0x05  // Aurora接口

#define FRAME_TYPE_CAN            0x11
#define FRAME_TYPE_AD             0x21
#define FRAME_TYPE_LVDS           0x31
#define FRAME_TYPE_LAN            0x41  // 内网
#define FRAME_TYPE_BK_FT3         0x51  // 背板FT3发送-FR板

#define TRAIN_HEADER_LEN          128   // train header length
#define CAR_HEADER_LEN            32    // car header length
#define CAR_LEN_S                 128   // car max length
#define CAR_LEN_B                 2048  // car max length
#define ALIGNED_SIZE              16
#define CHECK_SUM_LEN             4
#define CAR_NUM                   16  // the number of car
#define FAST_CAR_NUM              1   // the number of car

/**
 * car type flag
 */
#define CAR_TYPE_S                0x00
#define CAR_TYPE_B                0xff

#define TX_TRAIN_CFG_NUM          (10U)
#define RX_TRAIN_CFG_NUM          (4U)

// 32MB
#define IB_SPACE_SIZE             (0x2000000)
// 256KB
#define IB_SRAM_SIZE              (0x40000)
// 16MB
#define ALIGN_SIZE                (0x1000000)
/**
 *data dir
 */
#define CPU_TO_FPGA               0x1234
#define FPGA_TO_CPU               0x4321

/**
 * train_id
 */
#define EXP_TRAIN                 (1u)
#define FAST_S_TRAIN              (2u)
#define FAST_B_TRAIN              (3u)
#define SLOW_TRAIN                (4u)

#define INIT_PARAM_OK_VAL         (0x55)

/**
 * cfg addr
 */
#define PCIE_IB_LO_ADDR_RC        0xac000000u

#define PCIE_XDMA_MEM_BASE        (CSL_PCIE0_DAT0_BASE + 0x02000000U)
#define PCIE_XDMA_MASK            0x000FFFFU

#define PCIE_XDMA_BYPASS_BASE     (CSL_PCIE0_DAT0_BASE + 0x03000000U)
#define PCIE_XDMA_BYPASS_MASK     0x000FFFFU

#define SYS_INIT_ADDR             (PCIE_XDMA_BYPASS_BASE)           // 初始化状态寄存器
#define SYS_CFG_ADDR              (PCIE_XDMA_BYPASS_BASE + 0x1000)  // 系统配置寄存器
#define SW1_CFG_ADDR              (PCIE_XDMA_BYPASS_BASE + 0x3000)  // 扩展功能高速光口1

#define NET_STORM_FILTER_CFG_ADDR (PCIE_XDMA_BYPASS_BASE + 0x7000)  // 网络风暴

#define MU_RESAMP_CFG_ADDR (PCIE_XDMA_BYPASS_BASE + 0x9000)  // 合并单元重采样配置寄存器地址
#define MU_SEND_PORT_CFG_ADDR (PCIE_XDMA_BYPASS_BASE + 0xA000)  // 合并单元发送端口配置寄存器地址

// 外网-百兆口
#define FETH_NUM (4U)
#define FETH0_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x300000)
#define FETH1_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x301000)
#define FETH2_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x302000)
#define FETH3_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x303000)
#define FETH4_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x304000)
#define FETH5_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x305000)
#define FETH6_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x306000)
#define FETH7_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x307000)
#define FETH8_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x308000)
#define FETH9_CFG_ADDR     (PCIE_XDMA_BYPASS_BASE + 0x309000)
#define FETH10_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x30A000)
#define FETH11_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x30B000)
#define FETH12_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x30C000)
#define FETH13_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x30D000)
#define FETH14_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x30E000)
#define FETH15_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x30F000)

// 内网-百兆口
#define FETH0_LAN_CFG_ADDR (PCIE_XDMA_BYPASS_BASE + 0x330000)

// AURORA接口
#define AURORA_NUM (2U)
#define AURORA0_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x500000)
#define AURORA1_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x501000)
#define AURORA2_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x502000)
#define AURORA3_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x503000)
#define AURORA4_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x504000)
#define AURORA5_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x505000)
#define AURORA6_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x506000)
#define AURORA7_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x507000)
#define AURORA8_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x508000)
#define AURORA9_CFG_ADDR         (PCIE_XDMA_BYPASS_BASE + 0x509000)
#define AURORA10_CFG_ADDR        (PCIE_XDMA_BYPASS_BASE + 0x50A000)
#define AURORA11_CFG_ADDR        (PCIE_XDMA_BYPASS_BASE + 0x50B000)
#define AURORA12_CFG_ADDR        (PCIE_XDMA_BYPASS_BASE + 0x50C000)
#define AURORA13_CFG_ADDR        (PCIE_XDMA_BYPASS_BASE + 0x50D000)
#define AURORA14_CFG_ADDR        (PCIE_XDMA_BYPASS_BASE + 0x50E000)
#define AURORA15_CFG_ADDR        (PCIE_XDMA_BYPASS_BASE + 0x50F000)

// 外网-千兆光口
#define ETH_SFP_CFG_PORT_NUM     (16U)  // 平台SFP配置表容量，不表示实际启用千兆口数量
#define GETH_NUM                 (ETH_SFP_CFG_PORT_NUM)  // 仅作为底层缓存容量，实际普通Geth口由G1.cfg注册
#define GETH0_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x100000)
#define GETH1_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x101000)
#define GETH2_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x102000)
#define GETH3_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x103000)
#define GETH4_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x104000)
#define GETH5_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x105000)
#define GETH6_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x106000)
#define GETH7_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x107000)
#define GETH8_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x108000)
#define GETH9_CFG_ADDR           (PCIE_XDMA_BYPASS_BASE + 0x109000)
#define GETH10_CFG_ADDR          (PCIE_XDMA_BYPASS_BASE + 0x10A000)
#define GETH11_CFG_ADDR          (PCIE_XDMA_BYPASS_BASE + 0x10B000)
#define GETH12_CFG_ADDR          (PCIE_XDMA_BYPASS_BASE + 0x10C000)
#define GETH13_CFG_ADDR          (PCIE_XDMA_BYPASS_BASE + 0x10D000)
#define GETH14_CFG_ADDR          (PCIE_XDMA_BYPASS_BASE + 0x10E000)
#define GETH15_CFG_ADDR          (PCIE_XDMA_BYPASS_BASE + 0x10F000)

#define FT3_RX_PORT_NUM          (32U)
#define FT3_TX_PORT_NUM          (32U)

#define FT3_TX_CH1_CFG_ADDR      (PCIE_XDMA_BYPASS_BASE + 0x200000)
#define BK_FT3_TX_CH_CFG_ADDR    (PCIE_XDMA_BYPASS_BASE + 0x220000)
#define FT3_RX_CH1_CFG_ADDR      (PCIE_XDMA_BYPASS_BASE + 0x280000)
#define FT3_CH_CFG_OFFSET        (0x1000)


/*
 * Ring parameters
 */
/** \brief Number of ring0 entries - we can prime this much memcpy operations */
#define UDMA_RING_ENTRIES        (1U)  // pcie cfg fpga

/** \brief Size (in bytes) of each ring entry (Size of pointer - 64-bit) */
#define UDMA_RING_ENTRY_SIZE     (sizeof(uint64_t))

/** \brief Total ring0 memory */
#define UDMA_RING_MEM_SIZE       (UDMA_RING_ENTRIES * UDMA_RING_ENTRY_SIZE)

/** \brief This ensures every channel memory is aligned */
#define UDMA_RING_MEM_SIZE_ALIGN ((UDMA_RING_MEM_SIZE + UDMA_CACHELINE_ALIGNMENT) & ~(UDMA_CACHELINE_ALIGNMENT - 1U))

/* UDMA TR packet descriptor memory size - with one TR */
#define UDMA_TRPD_SIZE           (UDMA_GET_TRPD_TR15_SIZE(1U))

#define MAINTENANCE_ENABLE    0xAA   // 检修使能值
#define CMD_ID_MAINTENANCE    0x01   // 检修命令码
#define SYS_CMD_QUEUE_SIZE    32
#define SYS_CMD_QUEUE_MASK    (SYS_CMD_QUEUE_SIZE - 1)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct _sys_init
{
    uint16_t fream_head;
    uint16_t arm_init_ok;
    uint16_t resv0[6];
    uint16_t soft_ver;
    uint16_t fun_ver;
    uint32_t soft_code;
    uint16_t resv1[2];
    uint32_t check_sum;
} __attribute__((packed)) sys_init_t;

/**
 * intr period(us)
 */
typedef struct _train_ratio_irq
{
    uint32_t t_ratio_irq1;  // 中断1的采样率 * t_clk_det(底层设成定值)
    uint32_t t_ratio_irq2;
    uint32_t t_ratio_irq3;
    uint32_t t_ratio_irq4;
    uint32_t t_ratio_irq5;
    uint32_t t_ratio_irq6;
    uint32_t t_ratio_irq7;
    uint32_t t_ratio_irq8;
} __attribute__((packed)) train_ratio_irq_t;

/**
 * 列车配置信息:32Byte
 */
typedef struct _train_car_info
{
    uint8_t  irq_num;
    uint8_t  resv0;
    uint16_t move_time;
    uint32_t header_addr;
    uint32_t car_addr_s0;
    uint32_t car_addr_s1;
    uint32_t car_addr_b0;
    uint32_t car_addr_b1;
    uint32_t resv1;
    uint32_t resv2;
} __attribute__((packed)) train_car_info_t;

/**
 * sys cfg:512Byte(AM6442)
 */
typedef struct _sys_config
{
    uint16_t          fream_head;
    uint8_t           tx_squ_mod_port[4];
    uint8_t           rx_squ_mod_port[4];
    uint8_t           rx_squ_filt_time;
    uint8_t           resv0;
    uint32_t          ad_samp_ratio;  // AD采样率:2K采样率=2000
    train_ratio_irq_t ratio_irq;

    /* CPU->FPGA */
    train_car_info_t tx_car[10];

    /* FPGA->CPU */
    train_car_info_t rx_car[4];

    uint32_t resv1[3];
    uint32_t sum_check;
} __attribute__((packed)) sys_config_t;

typedef struct _train_header_rx
{
    uint16_t fream_head;
    uint16_t heart_beat_cnt;
    uint8_t  train_num;
    uint8_t  car_num;
    uint8_t  can_txfifo_full;
    uint8_t  vcc_flt_real : 1;
    uint8_t  resv1 : 6;
    uint8_t  effect_car_num_alarm : 1;
    uint32_t pcie_addr;
    uint32_t irq_time_stamp;
    uint8_t  fbk_slot_num;  // 槽位号
    uint8_t  fbk_port_num;  // 端口号
    uint16_t fbk_data[7];   // 端口状态循环上传字段
    uint64_t solt1_port_state;
    uint64_t solt2_port_state;
    uint64_t solt3_port_state;
    uint64_t solt4_port_state;
    uint8_t sys_status_data[32];
    uint32_t Samp_Hard_Int_Cnt;         // 采样中断计数器
    uint8_t  resv4[24];
    uint32_t check_sum;
} train_header_rx_t;

typedef struct _train_header_tx
{
    uint16_t fream_head;
    uint16_t heart_beat_cnt;
    uint8_t  train_num;
    uint8_t  car_num_s;
    uint8_t  car_num_b;
    uint8_t  resv1;
    uint8_t  resv2[8];
    uint16_t car_len_s[16];
    uint16_t car_len_b[16];
    uint8_t  resv3[16];
    uint8_t cmd[28];
    uint32_t check_sum;
} __attribute__((packed)) train_header_tx_t;

typedef struct _car_tx
{
    uint16_t fream_head;
    uint16_t port_frame_cnt;
    uint8_t  msg_type;
    uint8_t  send_mode1 : 4;
    uint8_t  send_mode2 : 4;
    uint16_t length;
    uint32_t solt1_port_bit_map;
    uint32_t solt2_port_bit_map;
    uint32_t solt3_port_bit_map;
    uint32_t solt4_port_bit_map;
    uint16_t irq_num : 4;
    uint16_t resv1 : 12;
    uint8_t  resv2[6];
    uint8_t  payload;
} __attribute__((packed)) car_tx_t;

typedef struct _car_rx
{
    uint16_t fream_head;
    uint16_t port_frame_cnt;
    uint8_t  src_slot;
    uint8_t  src_port;
    uint8_t  port_type;
    uint8_t  resv0;
    uint16_t length;
    uint32_t time_cnt;
    uint8_t  resv1[2];
    uint16_t eth_type;
    uint16_t appid;
    uint16_t net_storm_state;
    uint8_t  dst_mac_addr[6];
    uint8_t  resv2[4];
    uint8_t  payload;
} __attribute__((packed)) car_rx_t;

typedef struct _slot_port_fast_state_bits
{
    uint64_t sfp1_0_state : 2;
    uint64_t sfp1_1_state : 2;
    uint64_t sfp2_0_state : 2;
    uint64_t sfp2_1_state : 2;
    uint64_t sfp3_0_state : 2;
    uint64_t sfp3_1_state : 2;
    uint64_t sfp4_0_state : 2;
    uint64_t sfp4_1_state : 2;
    uint64_t sfp5_0_state : 2;
    uint64_t sfp5_1_state : 2;
    uint64_t sfp6_0_state : 2;
    uint64_t sfp6_1_state : 2;
    uint64_t sfp7_0_state : 2;
    uint64_t sfp7_1_state : 2;
    uint64_t sfp8_0_state : 2;
    uint64_t sfp8_1_state : 2;
    uint64_t sfp9_0_state : 2;
    uint64_t sfp9_1_state : 2;
    uint64_t sfp10_0_state : 2;
    uint64_t sfp10_1_state : 2;
    uint64_t sfp11_0_state : 2;
    uint64_t sfp11_1_state : 2;
    uint64_t sfp12_0_state : 2;
    uint64_t sfp12_1_state : 2;
    uint64_t sfp13_0_state : 2;
    uint64_t sfp13_1_state : 2;
    uint64_t sfp14_0_state : 2;
    uint64_t sfp14_1_state : 2;
    uint64_t sfp15_0_state : 2;
    uint64_t sfp15_1_state : 2;
    uint64_t sfp16_0_state : 2;
    uint64_t sfp16_1_state : 2;
} slot_port_fast_state_bits_t;


typedef union _slot_port_fast_state
{
    uint64_t           value_64;
    slot_port_fast_state_bits_t bits;
} slot_port_fast_state_t;

typedef struct _slot_port_fast_state_monitor
{
    uint16_t sfp1_0_state_err_cnts;
    uint16_t sfp1_1_state_err_cnts;
    uint16_t sfp2_0_state_err_cnts;
    uint16_t sfp2_1_state_err_cnts;
    uint16_t sfp3_0_state_err_cnts;
    uint16_t sfp3_1_state_err_cnts;
    uint16_t sfp4_0_state_err_cnts;
    uint16_t sfp4_1_state_err_cnts;
    uint16_t sfp5_0_state_err_cnts;
    uint16_t sfp5_1_state_err_cnts;
    uint16_t sfp6_0_state_err_cnts;
    uint16_t sfp6_1_state_err_cnts;
    uint16_t sfp7_0_state_err_cnts;
    uint16_t sfp7_1_state_err_cnts;
    uint16_t sfp8_0_state_err_cnts;
    uint16_t sfp8_1_state_err_cnts;
    uint16_t sfp9_0_state_err_cnts;
    uint16_t sfp9_1_state_err_cnts;
    uint16_t sfp10_0_state_err_cnts;
    uint16_t sfp10_1_state_err_cnts;
    uint16_t sfp11_0_state_err_cnts;
    uint16_t sfp11_1_state_err_cnts;
    uint16_t sfp12_0_state_err_cnts;
    uint16_t sfp12_1_state_err_cnts;
    uint16_t sfp13_0_state_err_cnts;
    uint16_t sfp13_1_state_err_cnts;
    uint16_t sfp14_0_state_err_cnts;
    uint16_t sfp14_1_state_err_cnts;
    uint16_t sfp15_0_state_err_cnts;
    uint16_t sfp15_1_state_err_cnts;
    uint16_t sfp16_0_state_err_cnts;
    uint16_t sfp16_1_state_err_cnts;
} slot_port_fast_state_monitor_t;

typedef struct _train_rx
{
    train_header_rx_t *header;
    car_rx_t          *car0[CAR_NUM]; /*app do not touch this*/
    car_rx_t          *car1[CAR_NUM]; /*app do not touch this*/
    slot_port_fast_state_t solt1_port_fast_state;
    uint16_t           header_heart_beat_cnt_last;
    uint16_t           pre_port_frame_cnt[CAR_NUM];
    uint16_t           pre_port_lan_frame_cnt;
    uint16_t           pre_ad_frame_cnt;
    uint16_t           pre_q_pro_frame_cnt;
    uint16_t           pre_sw_frame_cnt;
    uint16_t           pre_ft3_frame_cnt[FT3_RX_PORT_NUM];
    uint16_t           pre_geth_frame_cnt[GETH_NUM]; // 千兆按SFP_ID-1保存上一帧计数
    uint16_t           pre_aurora_frame_cnt[AURORA_NUM];
    uint32_t           sum_err_cnt_header;
    uint32_t           sum_err_cnt_car;
    uint32_t           heart_beat_sotp_errs;
    uint32_t           car_num_over_errs;
    uint32_t           fpga_core_vcc_alarm_errs;
    uint32_t           car_len_errs;
    uint32_t           eth_port_errs;
    uint32_t           can_port_errs;
    uint32_t           eth_lan_lost_errs;
    uint32_t           eth_lost_errs[4]; // 4个百兆以太网丢失错误计数器
    const uint16_t     car_size;              /*app do not touch this*/
    const uint8_t      car_num;               /*app do not touch this*/
} train_rx_t;

typedef struct _train_tx
{
    train_header_tx_t *header;
    uint16_t           car_len_s[16];     /*app must update this*/
    uint16_t           car_len_b[16];     /*app must update this*/
    car_tx_t          *car_s[2][CAR_NUM]; /*app do not touch this*/
    car_tx_t          *car_b[2][CAR_NUM]; /*app do not touch this*/
    const uint16_t     car_size_s;        /*app do not touch this*/
    const uint16_t     car_size_b;        /*app do not touch this*/
    const uint8_t      car_num_s;         /*app do not touch this*/
    const uint8_t      car_num_b;         /*app do not touch this*/
    uint8_t            write_index_s;     /*app do not touch this*/
    uint8_t            write_index_b;     /*app do not touch this*/
} train_tx_t;

typedef struct _gps_info
{
    uint16_t Year;
    uint16_t Day;
    uint8_t  Hour;
    uint8_t  Min;
    uint32_t Sec : 8;
    uint32_t us_Sec : 24;
} __attribute__((packed)) gps_info_t;

typedef struct _eth_cfg
{
    uint16_t fream_head;
    uint8_t  train_id;
    uint8_t  monitor_mode;
    uint8_t  monitor_samp_slow;
    uint8_t  resv[23];
    uint32_t check_sum;
} __attribute__((packed)) eth_cfg_t;

typedef struct _aurora_cfg
{
    uint16_t fream_head;
    uint8_t  train_id;
    uint8_t  resv[25];
    uint32_t check_sum;
} __attribute__((packed)) aurora_cfg_t;

typedef struct _car_ctrl
{
    uint8_t  frame_cnt;
    uint8_t *car[CAR_NUM];
} car_ctrl_t;

/**
 * 自诊断信息结构体
 */
typedef struct _diag_info
{
    uint32_t time_tag;       // 接收数据的时间戳
    uint8_t  data_valid;     // 接收数据有效标志
    uint32_t data_oks;       // 接收成功计数器
    uint32_t head_sum_errs;  // 接收索引车加和错误计数器
    uint32_t car_sum_errs;   // 接收车厢加和错误计数器
    uint32_t app_sum_errs;   // 接收车厢应用负载加和错误计数器
    uint32_t lost_frm_cnt;   // 丢帧计数器
} diag_info_t;

typedef struct _pcie_fbk_ptr
{
    // 上行数据: AD/SW/FT3
    uint8_t    *ad_payload;                    // ad数据仅1个端口
    uint8_t    *sw_payload;                    // 脉冲箱数据仅1个高速端口
    uint8_t    *ft3_car[FT3_RX_PORT_NUM];      // TODO FT3接收最多16个端口，可配置
    uint8_t    *ft3_monitor_car[FT3_RX_PORT_NUM];      // FT3监视模式接收数据
    uint8_t    *geth_payload[GETH_NUM];        // 普通千兆接收数据指针，数组位置=SFP_ID-1
    uint8_t    *geth_monitor_car[CAR_NUM];     // 千兆监视模式接收数据
    diag_info_t ad_diag_info;
    diag_info_t sw_diag_info;
    diag_info_t ft3_diag_info[FT3_RX_PORT_NUM];
    diag_info_t ft3_monitor_diag_info;     // FT3监视
    diag_info_t geth_diag_info[GETH_NUM];  // 普通千兆诊断信息，数组位置=SFP_ID-1
    diag_info_t feth_diag_info[GETH_NUM];  // PSCODE百兆冗余口诊断信息，数组位置=SFP_ID-1
    diag_info_t geth_monitor_diag_info;    // 千兆监视
} pcie_fbk_ptr_t;

typedef struct _pcie_cmd_ptr
{
    // 下行数据: FT3/SW
    uint8_t    *ft3_payload[FT3_TX_PORT_NUM];  // TODO FT3发送最多16个端口，可配置
    uint8_t    *ft3_monitor_car[FT3_TX_PORT_NUM];      // FT3监视模式接收数据
    uint8_t    *bk_ft3_payload;
    uint8_t    *sw_payload;
    uint32_t    ft3_car_head_sum[FT3_TX_PORT_NUM];
    uint32_t    ft3_monitor_car_head_sum[FT3_TX_PORT_NUM];
    uint32_t    bk_ft3_car_head_sum;
    uint32_t    sw_car_head_sum;
} pcie_cmd_ptr_t;

#pragma pack(push, 1)
typedef struct {
    uint8_t CmdID;           /* 命令码 0x01表示检修 */
    uint16_t UpdataCnt;      /* 当前命令码数据更新计数器: 以检修功能为例，检测到检修状态时计数器累加 */
    uint8_t Data;            /* 若为检修命令则表示：检修状态 0xAA: 检修使能 ,其他值: 检修关闭 */
} tx_syscmddata_t;


typedef struct {
    tx_syscmddata_t buffer[SYS_CMD_QUEUE_SIZE];
    volatile uint32_t rd_point;   // 只在中断中修改
    volatile uint32_t wr_point;   // 只在任务中修改
} sys_cmd_queue_t;
#pragma pack(pop)
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern train_tx_t   g_train_tx[10];
extern train_rx_t   g_train_rx[4];
extern sys_config_t sys_cfg;
extern slot_port_fast_state_monitor_t g_slot_port_fast_state_monitor;

extern uint8_t ib_space[IB_SPACE_SIZE];
extern uint8_t ib_sram_space[IB_SRAM_SIZE];

extern pcie_fbk_ptr_t g_pcie_fbk_ptr;
extern pcie_cmd_ptr_t g_pcie_cmd_ptr;

/**
 * CPU->FPGA 列车对应的中断号
 * @param exp_irq 特快列车中断号
 * @param fast1_irq 快速列车1号中断号
 * @param fast2_irq 快速列车2号中断号
 * @param slow_irq 慢速列车中断号
 */
void train_tx_irq_num_cfg(uint8_t exp_irq,
                          uint8_t fast1_irq,
                          uint8_t fast2_irq,
                          uint8_t fast3_irq,
                          uint8_t fast4_irq,
                          uint8_t fast5_irq,
                          uint8_t fast6_irq,
                          uint8_t fast7_irq,
                          uint8_t fast8_irq,
                          uint8_t slow_irq);

/**
 * xdma 读取时间配置
 * @param time1 特快列车搬移数据时间
 * @param time2 快速列车1搬移数据时间
 * @param time3 快速列车2搬移数据时间
 */
void train_tx_xdma_time_cfg(uint16_t move_time1,
                            uint16_t move_time2,
                            uint16_t move_time3,
                            uint16_t move_time4,
                            uint16_t move_time5,
                            uint16_t move_time6,
                            uint16_t move_time7,
                            uint16_t move_time8,
                            uint16_t move_time9,
                            uint16_t move_time10);

/**
 * FPGA->CPU 列车对应的中断号
 * @param exp_irq 特快列车中断号
 * @param fast_irq_s 快速小列车中断号
 * @param fast_irq_b 快速大列车中断号
 * @param slow_irq 慢列车中断号
 */
void train_rx_irq_cfg(uint8_t exp_irq, uint8_t fast_irq_s, uint8_t fast_irq_b, uint8_t slow_irq);

/**
 * pcie fpga内存地址范围分配始化
 */
int32_t pcie_addr_init(void);
/**
 * 根据列车编号处理接收数据包
 * @param train_cfg
 * @param train_id
 * @return 0：接收数据无误
 *         -1：接收数据错误
 */
int pcie_recv(train_rx_t *train_cfg, uint8_t train_id);
int pcie_recv_rx_fastb_train(uint32_t index_car_chk_status);
void irigb_train_header_check(uint32_t *index_car_check_status);
/**
 * 获取一个发送缓冲区指针
 * @param tx_cfg
 * @param car_type 车厢类型
 * @param buff 保存缓存区的指针
 * @return -1：获取失败
 *          0：获取成功
 */
int32_t train_tx_get_buff(train_tx_t *tx_cfg, uint8_t car_type, car_tx_t **buff);

/**
 * 更新发送索引列车
 * @param tx_cfg
 * @return -1：更新失败
 *          0：更新成功
 */
int32_t train_tx_update_header(train_tx_t *tx_cfg);
void intr_set_sys_cmd(train_tx_t *tx_cfg);
int32_t pcie_send_cfg_use_cpu(const void *cfg, void *cfg_bak, uint32_t pcie_addr, uint32_t len);
#ifdef CORE_R5F1
void ad_irq_ratio_config(uint32_t ad_samp_ratio,
                         uint32_t t_ratio_irq1,
                         uint32_t t_ratio_irq2,
                         uint32_t t_ratio_irq3,
                         uint32_t t_ratio_irq4);
#endif
#ifndef CORE_R5F1
uint8_t get_ft3_cfg_state(void);
#endif
uint8_t platform_comm_geth_share(uint8_t type);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _PCIE_FPGA_H */
