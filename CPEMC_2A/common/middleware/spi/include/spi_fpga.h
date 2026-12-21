/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       spi_fpga.h
 *@author     wenjunf
 *@date       2025.09.12
 *@brief      cpu配置fpga接口程序
 *@par        History
 *Date        Version   Author     Description
 *2025.09.12  1.0       wenjunf    初版
 ******************************************************************************/
#ifndef _SPI_FPGA_H
#define _SPI_FPGA_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define MAX_PAYLOAD_SIZE          2048  // 根据实际最大有效载荷大小调整

#define MU_RESAMP_CFG_TYPE        0xFC
#define MU_SEND_PORT_CFG_TYPE     0xFD
#define INIT_STA_CFG_TYPE         0xFE
#define SYS_CFG_TYPE              0xFF
#define NET_STORM_FILTER_CFG_TYPE 0xFB

#define NON_PORT_SLOT_NR          (0x0)
#define NON_PORT_PORT_NR          (0xFF)

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
#define SPI_CFG_MONITOR_ITEM_MAX  32

typedef struct _spi_cfg_item_monitor
{
    uint8_t  cfg_type;
    uint8_t  port_num;
    uint8_t  slot_num;
    uint8_t  reserved;
    uint32_t ok_count;
    uint32_t err_count;
    uint32_t err_location;
} spi_cfg_item_monitor_t;

typedef struct _SPI_Cfg_Fpga_Monitor_Inf_Struct
{
    uint32_t               total_ok_count;
    uint32_t               total_err_count;
    uint8_t                item_count;
    uint8_t                reserved[3];
    spi_cfg_item_monitor_t items[SPI_CFG_MONITOR_ITEM_MAX];
} SPI_Cfg_Fpga_Monitor_Inf_Struct;

#pragma pack(push, 1)
typedef struct _spi_cfg_status_monitor
{
    uint32_t channel_num;
    uint32_t sys_cfg_status;
    uint32_t init_cfg_status;
    uint32_t feth_lan_cfg_status;
    uint32_t cfg_file_status;
    uint32_t netstorm_cfg_enable;
    uint32_t netstorm_cfg_status;
    uint32_t mu_resamp_cfg_enable;
    uint32_t mu_resamp_cfg_status;
    uint32_t mu_send_port_cfg_enable;
    uint32_t mu_send_port_cfg_status;

    uint32_t feth_cfg_num;
    uint32_t feth_ok_count;
    uint32_t feth_err_port_bit;
    uint32_t geth_cfg_num;
    uint32_t geth_ok_count;
    uint32_t geth_err_port_bit;
    uint32_t aurora_cfg_num;
    uint32_t aurora_ok_count;
    uint32_t aurora_err_port_bit;
    uint32_t ft3_cfg_num;
    uint32_t ft3_ok_count;
    uint32_t ft3_err_port_bit;
} spi_cfg_status_monitor_t;

// #pragma pack(push, 1)

typedef struct _spi_fpga_cfg
{
    uint16_t FrameHead;  // 0x1234: CPU->FPGA; 0x4321: FPGA->CPU
    uint8_t  Cfg_type;   // 0xFE：初始化状态配置, 0xFF：系统配置
    uint8_t  Cfg_port_num;
    uint8_t  Cfg_slot_num;
    uint8_t  Recvd;
    uint16_t Cfg_payload_length;  // 配置有效数据内容的长度
    uint16_t Cfg_payload_data;    // 各类型配置数据，为长度可变结构
} spi_fpga_cfg_t;

// 初始化状态寄存器（Cfg_type=0xFE）
typedef struct _spi_init_sta_reg
{
    uint16_t arm_init_ok;
    uint16_t resv0[5];
    uint16_t soft_ver;   // CPU只读,fpga内部软件版本
    uint8_t  fun_ver;    // CPU只读,与实际的硬件装置接口有关
    uint8_t  pcie_ver;   // CPU只读,同一硬件装置的不同pcie列车分布
    uint32_t soft_code;  // CPU只读,FPGA软件校验码
    uint16_t resv1[2];   // CPU只读,保留字段
} spi_init_sta_reg_t;

typedef struct _train_info
{
    uint8_t irq_num;
} train_info_t;

/**
 * intr period(us)
 */
typedef struct _train_samp_point_irq
{
    uint32_t samp_point_irq1;  // 中断1的采样率相对于AD的采样倍数
    uint32_t samp_point_irq2;
    uint32_t samp_point_irq3;
    uint32_t samp_point_irq4;
    uint32_t samp_point_irq5;
    uint32_t samp_point_irq6;
    uint32_t samp_point_irq7;
    uint32_t samp_point_irq8;
} train_samp_point_irq_t;

/* 软件错误使能位域结构 */
typedef struct
{
    uint8_t soft_err_en : 1;  // Bit0：软件错误使能
    uint8_t reserved1 : 7;    // Bit1~7：备用
} soft_err_en_bits_t;
/* 核电压保护使能位域结构 */
typedef struct
{
    uint8_t vcc_fp_en_bit0 : 1;  // Bit0：FPGA的1.0V核电压保护使能
    uint8_t reserved2 : 7;       // Bit1~7：备用
} vcc_fp_en_bits_t;

typedef union
{
    uint8_t            val;
    soft_err_en_bits_t bits;
} soft_err_en_u;

typedef union
{
    uint8_t          val;
    vcc_fp_en_bits_t bits;
} vcc_fp_en_u;

// 系统配置寄存器（Cfg_type=0xFF）
typedef struct _spi_sys_cfg
{
    uint8_t                tx_squ_mod_port[4];
    uint8_t                rx_squ_mod_port[4];
    uint8_t                rx_squ_filt_time;
    uint8_t                slot_addr;      // 仅CPHCSB使用
    uint32_t               ad_samp_ratio;  // AD采样率:2K采样率=2000
    train_samp_point_irq_t samp_point_irq;
    train_info_t           tx_car[10];
    train_info_t           rx_car[4];
    uint16_t               send_move_time;
    soft_err_en_u          soft_err_en;
    vcc_fp_en_u            vcc_fp_en;
} spi_sys_cfg_t;

#pragma pack(pop)

typedef struct _spi_init_param_t
{
    uint32_t cfg_state;

    uint32_t ad_samp_ratio;
    uint32_t core0_samp_ratio; // R核相对于AD的采样倍数
    uint32_t core1_samp_ratio; // R核相对于AD的采样倍数
    uint32_t core2_samp_ratio; // R核相对于AD的采样倍数
    uint32_t core3_samp_ratio; // R核相对于AD的采样倍数
    uint32_t core0_main_intr_time;
    uint32_t core1_main_intr_time;
    uint32_t core2_main_intr_time;
    uint32_t core3_main_intr_time;
    uint32_t core0_swi_time_interval;
    uint32_t core1_swi_time_interval;
    uint32_t core2_swi_time_interval;
    uint32_t core3_swi_time_interval;

    struct
    {
        uint8_t a53;
        uint8_t r0;
        uint8_t r1;
        uint8_t r2;
        uint8_t r3;
    } core_irq_num;

    uint8_t tx_exp_irq_num;
    uint8_t tx_fast1_irq_num;
    uint8_t tx_fast2_irq_num;
    uint8_t tx_fast3_irq_num;
    uint8_t tx_fast4_irq_num;
    uint8_t tx_fast5_irq_num;
    uint8_t tx_fast6_irq_num;
    uint8_t tx_fast7_irq_num;
    uint8_t tx_fast8_irq_num;
    uint8_t tx_slow_irq_num;

    uint16_t tx_train_move_time;

    uint8_t rx_exp_irq;
    uint8_t rx_fast_irq_s;
    uint8_t rx_fast_irq_b;
    uint8_t rx_slow_irq;
} spi_init_param_t;  // 平台暴露给应用层的可配置参数结构体

#pragma pack(push, 1)

// 百兆光网口配置寄存器（Cfg_type=0x02）
typedef struct _spi_feth_cfg
{
    uint8_t train_id;
    uint8_t forcelink_mode;  // 百兆phy强制发送模式:0xFF：phy设置Forcelink模式; 0x0：phy禁用Forcelink
    uint8_t data[30];        // 备用
} spi_feth_cfg_t;

typedef struct
{
    uint8_t unlock_com_err_dis : 1;
    uint8_t resv2 : 7;
} geth_commdis_bits_t;

typedef union
{
    uint8_t             value;
    geth_commdis_bits_t bits;
} geth_commdis_t;

// 千兆光网口配置寄存器（Cfg_type=0x03）
typedef struct _spi_geth_cfg
{
    uint8_t        train_id;
    geth_commdis_t commdis;
    uint16_t       max_timeout;
    uint16_t       comm_t_set;
    uint8_t        monitor_mode;
    uint8_t        Monitor_Samp_Slow_Mode;
    uint8_t        Monitor_Samp_Slow_Point;
    uint8_t        data[23];  // 备用
} spi_geth_cfg_t;

typedef struct _spi_aurora_cfg
{
    uint8_t train_id;
    uint8_t monitor_mode;
    uint8_t Monitor_Samp_Slow_Mode;
    uint8_t Monitor_Samp_Slow_Point;
    uint8_t data[28];
} spi_aurora_cfg_t;

#pragma pack(pop)

typedef struct _feth_cfg_entry
{
    uint8_t port_num;
    uint8_t train_id;
    uint8_t feth_src_port;  // 百兆端口号SrcPort
    uint8_t feth_dst_port;  // 百兆端口号DstPortEn_slot1的bit权重，使用时要左移权重位
} feth_cfg_entry_t;

typedef struct _geth_port_cfg_entry
{
    uint8_t        port_num;                  /* 配置周期发送端口号 */
    uint8_t        sv_geth_src_port;          /* 控制周期SV接收端口号 */
    geth_commdis_t commdis;
    uint16_t       max_timeout;
    uint16_t       comm_t_set;
    uint8_t        monitor_mode;
    uint8_t        Monitor_Samp_Slow_Mode;
    uint8_t        Monitor_Samp_Slow_Point;
} geth_cfg_entry_t;

typedef struct _aurora_cfg_entry
{
    uint8_t port_num;
    uint8_t monitor_mode;
    uint8_t Monitor_Samp_Slow_Mode;
    uint8_t Monitor_Samp_Slow_Point;
} aurora_cfg_entry_t;

typedef struct _spi_app_cfg_table
{
    feth_cfg_entry_t   feth_entries[16];
    uint8_t            feth_count; // 总的百兆端口数量，用于给FPGA配置
    feth_cfg_entry_t   r5f_feth_entries[16];
    uint8_t            r5f_feth_count; // R5F1核底层网络协议栈/调试工具控制使用的百兆端口数量
    feth_cfg_entry_t   pscode_feth_entries[16];
    uint8_t            pscode_feth_count;// PSCODE运行可视化的百兆通信端口数量，用于可视化发送接收数据，底层软件不使用
    geth_cfg_entry_t   geth_entries[16];
    uint8_t            geth_count; // 总的千兆端口数量，用于给FPGA配置
    geth_cfg_entry_t   sv_geth_entries[16];
    uint8_t            sv_geth_count;
    aurora_cfg_entry_t aurora_entries[16];
    uint8_t            aurora_count;
    uint8_t            ft3_cfg_func_enable;
    uint8_t            net_storm_filter_enable;
    uint8_t            mu_resamp_cfg_enable;
    uint8_t            mu_send_port_cfg_enable;
} spi_app_cfg_table_t;

typedef enum
{
    ETH_SFP_GETH_SV_TYPE  = 2,			   //千兆发送SV以太网
    ETH_SFP_AURORA_TYPE   = 3,			   //Aurora-RTDS
    ETH_SFP_MC_TYPE	  = 4,			   //脉冲板
    ETH_SFP_GETH_TYPE	  = 5,			   //千兆以太网
    ETH_SFP_METH_A_TYPE	  = 6,			   //百兆A核
    ETH_SFP_METH_R_TYPE	  = 7,			   //百兆R核
    ETH_SFP_METH_PSCODE_TYPE = 8,		   //百兆PSCODE控制
    FT3_SFP_S_R_TYPE	  = 0x10,		   //FT3发收
    FT3_SFP_R_R_TYPE	  = 0x11,		   //FT3双收
    FT3_SFP_S_S_TYPE	  = 0x12,		   //FT3双发
    IRIGB_SFP_TYPE        = 0x20,		   //对外IRIGB对时模块,内部对应百兆以太网发送给点对点板
    ETH_SFP_METH_TYPE     = ETH_SFP_METH_R_TYPE,   // 百兆以太网
} sfp_type_t; //以太网光模块类型

typedef enum
{
    R1_CFG_PRASE_SFP_TYPE = 0x01,
} r1_cfg_prase_info_flag_t;

typedef struct
{
    uint32_t flag;
    uint32_t sfp_type[16]; // SFP的类型
} r1_cfg_prase_info_t; // R1核配置文件解析出的信息
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern spi_app_cfg_table_t app_port_cfg_table;
extern r1_cfg_prase_info_t r1_cfg_info;
extern r1_cfg_prase_info_t r1_cfg_info_shm;
extern spi_cfg_status_monitor_t spi_cfg_status_monitor;

void spi_send_all_cfg(spi_app_cfg_table_t *app_cfg);

int32_t spi_send_config_to_fpga(uint8_t     cfg_type,
                                uint8_t     port_num,
                                uint8_t     slot_num,
                                const void *send_payload_data,
                                void       *recv_payload_data,
                                uint16_t    payload_length);

uint8_t spi_get_init_param_cfg_state(void);
uint8_t get_r1_cfg_info(void);

void __attribute__((weak)) ft3_spi_send_cfg(void);

void __attribute__((weak)) sw_spi_send_cfg(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _SPI_FPGA_H */
