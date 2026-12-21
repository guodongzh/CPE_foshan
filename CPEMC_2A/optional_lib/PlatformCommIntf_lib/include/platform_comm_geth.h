/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_geth.h
 *@author     wenjunf
 *@date       2026.01.14
 *@brief      平台千兆接口公共层：按SFP_ID维护普通Geth收发车厢和诊断信息
 *@par        History
 *Date        Version   Author     Description
 *2026.01.14  1.0       wenjunf    初始版本
 *2026.07.09  1.1       wenjunf    按G1.cfg注册普通Geth口，排除Geth_SV口
 *2026.07.12  1.2       wenjunf    GETH发送改为算法块按需申请和提交
 ******************************************************************************/
#ifndef PLATFORM_COMM_GETH_H
#define PLATFORM_COMM_GETH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "pcie_fpga.h"

/* CPE平台只有slot0；每个SFP占用2个端口号，偶数位为发送配置位，奇数位为接收SrcPort。 */
#define PLATFORM_COMM_GETH_SRC_SLOT         (0U)
#define PLATFORM_COMM_GETH_PORTS_PER_SFP    (2U)
#define PLATFORM_COMM_GETH_MIN_SFP_ID       (1U)
#define PLATFORM_COMM_GETH_MAX_SFP_ID       (ETH_SFP_CFG_PORT_NUM)

#define PLATFORM_GETH_TABLE_SIZE     (PLATFORM_COMM_GETH_MAX_SFP_ID + 1U)
#define PLATFORM_GETH_SRC_PORT_COUNT (PLATFORM_COMM_GETH_MAX_SFP_ID * PLATFORM_COMM_GETH_PORTS_PER_SFP)
#define PLATFORM_GETH_INVALID_SFP_ID (0U)

typedef struct
{
    bool        enabled;       // true表示该SFP是G1.cfg投入的普通Geth口，可供PSCODE使用
    uint8_t     tx_bit;        // CPU->FPGA发送使用的DstPortEn_slot1 bit，固定为(SFP_ID-1)*2
    car_rx_t   *rx_car;        // 最近一次收到的普通Geth接收车厢
    train_rx_t *rx_train_cfg;  // 最近一次收到该车厢的列车配置
    car_tx_t   *tx_car;        // 当前算法块正在填写的发送车厢
    uint8_t     tx_car_pos;    // 发送车厢在B类车厢数组中的位置，用于提交时回填车厢长度
    uint32_t    tx_frame_cnt;  // 当前普通Geth口发送帧计数
} platform_geth_sfp_context_t;

typedef struct
{
    uint8_t                     enabled_sfp_count;                              // 已注册普通Geth口数量
    uint8_t                     enabled_sfp_id[PLATFORM_COMM_GETH_MAX_SFP_ID];  // 已注册SFP_ID列表，发送组帧按此表遍历
    uint8_t                    *monitor_car[CAR_NUM];                           // 完整的千兆SV发送回拉车厢，供合并单元监视回调使用
    train_tx_t                 *tx_train_cfg;                                   // 普通Geth发送使用的下行列车
    uint8_t                     tx_irq_num;                                     // 普通Geth发送车厢使用的中断号
    platform_geth_sfp_context_t sfp[PLATFORM_GETH_TABLE_SIZE];                  // 直接按SFP_ID访问，0号元素不用
} platform_geth_context_t;

/* PSCODE百兆冗余口沿用普通千兆的车厢管理方式，但使用独立上下文隔离端口和列车状态。 */
typedef platform_geth_sfp_context_t platform_feth_sfp_context_t;
typedef platform_geth_context_t     platform_feth_context_t;

typedef struct
{
    uint8_t enabled_sfp_count;                              // 已注册普通Geth口数量
    uint8_t enabled_sfp_id[PLATFORM_COMM_GETH_MAX_SFP_ID];  // 已注册SFP_ID列表，发送组帧按此表遍历
    bool    enabled[PLATFORM_GETH_TABLE_SIZE];              // true表示该SFP是G1.cfg投入的普通Geth口，可供PSCODE使用
    uint8_t tx_bit[PLATFORM_GETH_TABLE_SIZE];               // CPU->FPGA发送使用的DstPortEn_slot1 bit，固定为(SFP_ID-1)*2
} geth_register_ctrl;

typedef struct
{
    uint32_t ad_samp_ratio; // 合并单元采集AD数据的采样率系数
    uint32_t sys_clk_fre_hz;     // 系统时钟频率，单位：Hz
    uint32_t ad_samp_fre_coeff; // 合并单元采集AD数据的采样率系数
    uint32_t samp_rate_1sec_hz;       // 采样率，单位：Hz/秒 SAMP_RATED_DOT_1SEC
} sys_samp_info_t; // 系统采样信息结构体;

/* R核与A核SCADA RPMessage共享配置，发布方为R5F1。 */
typedef struct
{
    uint8_t  enable;                 // ShareCfg总开关：1投入，0关闭
    uint8_t  config_valid;           // 等待时间配置是否合法
    uint8_t  config_ready;           // 0xAB表示R5F1已完成配置发布
    uint8_t  core_state[4];          // R0~R3运行状态：0关闭，1等待，2就绪，3超时放弃
    uint32_t wait_timeout_sec;       // 握手等待时间，单位秒
} scada_rpmsg_share_cfg_t;

/* R5F1发布、各核本地缓存的运行期开关；后续新增核级开关统一扩展此结构。 */
typedef struct
{
    uint8_t pscode_func_run;                 // PSCODE可视化功能总开关
    uint8_t scan_acore_inet_unicast_pkt;     // 扫描A核内网单播报文开关
    uint8_t config_ready;                    // 0xAB表示R5F1已完成发布
} core_runtime_switch_cfg_t;

/* 各R核私有运行状态；共享结构只嵌入运行期开关配置，不共享本地状态。 */
typedef struct
{
    uint8_t pscode_func_run_enable;
    uint8_t scan_acore_inet_unicast_pkt_enable;
    uint8_t scada_rpmsg_ready_enable;
} core_runtime_state_t;

typedef struct
{
    uint32_t            share_flag;
    geth_register_ctrl  geth_register_ctrl;
    spi_app_cfg_table_t app_port_cfg_table;  // 配置table表
    sys_samp_info_t     sys_samp_info;
    scada_rpmsg_share_cfg_t scada_rpmsg_cfg;
    core_runtime_switch_cfg_t runtime_switch_cfg; // 各核运行期开关统一共享区
} comm_interface_share_t;

/**
 * @brief 由G1.cfg中的SFP_ID计算CPU->FPGA发送使用的DstPortEn_slot1 bit。
 * @param sfp_id G1.cfg中的SFP_ID，取值1~16。
 * @return 对应的发送bit，SFP1->bit0，SFP2->bit2，依次类推。
 */
static inline uint8_t platform_comm_geth_tx_bit_by_sfp_id(uint8_t sfp_id)
{
    return (uint8_t)((sfp_id - PLATFORM_COMM_GETH_MIN_SFP_ID) * PLATFORM_COMM_GETH_PORTS_PER_SFP);
}

/**
 * @brief 由G1.cfg中的SFP_ID计算FPGA->CPU接收数据使用的SrcPort。
 * @param sfp_id G1.cfg中的SFP_ID，取值1~16。
 * @return 对应的接收SrcPort，SFP1->SrcPort1，SFP2->SrcPort3，依次类推。
 */
static inline uint8_t platform_comm_geth_rx_src_port_by_sfp_id(uint8_t sfp_id)
{
    return (uint8_t)(platform_comm_geth_tx_bit_by_sfp_id(sfp_id) + 1U);
}

/* PSCODE或业务层遍历千兆监视车厢时使用的回调类型。 */
typedef bool (*callback_recvfrom_geth)(uint8_t *p_car_geth);

/**
 * @brief 清空普通Geth端口注册表。
 * @note  在解析G1.cfg并重新组织端口配置前调用；Geth_SV不应注册到本表。
 */
void platform_comm_geth_cfg_reset(void);

/**
 * @brief 注册一个可由CPU控制的普通Geth端口。
 * @param sfp_id G1.cfg中的SFP_ID，从1开始。
 * @param tx_bit CPU->FPGA发送时使用的DstPortEn_slot1 bit，必须等于(SFP_ID-1)*2。
 * @return 0表示成功，负数表示参数非法、重复或表满。
 */
int32_t platform_comm_geth_cfg_add(uint8_t sfp_id, uint8_t tx_bit);

/**
 * @brief 解析一节上行千兆车厢，维护PSCODE可读缓存和合并单元监视回调缓存。
 * @param car 当前列车中的车厢指针数组。
 * @param train_cfg 当前接收列车配置。
 * @param car_index 当前车厢索引。
 */
void parse_geth_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t car_index);

/**
 * @brief 绑定普通Geth发送使用的PCIe下行列车。
 * @param tx_cfg 下行列车配置，当前R5F1使用快速1号列车。
 * @param tx_irq_num 下行车厢使用的中断号。
 * @note  控制周期入口调用一次；算法块随后通过g_eth_send_data/g_eth_send_done完成具体端口发送。
 */
void platform_comm_geth_bind_tx_train(train_tx_t *tx_cfg, uint8_t tx_irq_num);

/**
 * @brief 绑定PSCODE百兆冗余口发送使用的PCIe下行列车。
 * @param tx_cfg R5F2专用下行列车，当前使用g_train_tx[3]。
 * @param tx_irq_num 快速3号列车对应的FPGA中断号。
 */
void platform_comm_feth_bind_tx_train(train_tx_t *tx_cfg, uint8_t tx_irq_num);

/**
 * @brief 处理千兆索引车校验错误。
 */
void platform_comm_geth_handle_header_sum_error(void);

/**
 * @brief 处理千兆数据车厢校验错误。
 * @param src_port FPGA上报的源端口号。
 */
void platform_comm_geth_handle_car_sum_error(uint32_t src_port);

/**
 * @brief 清除GETH类型数据的有效标志位
 * @param 无
 * @return 无
 */
void platform_comm_geth_clear_data_valid_flag(void);

/**
 * @brief 千兆配置
 * @param sfp_num 光口号
 * @param geth_cfg_data 配置数据
 * @return 无
 */
void platform_comm_geth_spi_cfg(uint8_t sfp_num, geth_cfg_entry_t* geth_cfg_data);

/**
 * @brief 获取千兆配置
 * @param sfp_num 光口号
 * @return 配置后的数据
 */
spi_geth_cfg_t *platform_comm_geth_spi_get_cfg(uint8_t sfp_num);

/**
 * @brief 将千兆监视车厢逐帧回调给业务层。
 * @param pCallback 业务层处理函数。
 * @param nCount 本次最多处理的车厢数。
 * @return 成功处理的车厢数；参数非法时返回-1。
 */
int32_t platform_comm_geth_rxfifo_to_app(callback_recvfrom_geth pCallback, uint32_t nCount);

/**
 * @brief 获取指定SFP普通Geth口的下行发送车厢。
 * @param sfp_id G1.cfg中的SFP_ID，从1开始。
 * @return 可写发送车厢指针；未注册、未绑定发送列车或列车满时返回NULL。
 */
car_tx_t *platform_comm_geth_get_tx_car(uint8_t sfp_id);

/**
 * @brief 提交指定SFP普通Geth发送车厢。
 * @param sfp_id G1.cfg中的SFP_ID，从1开始。
 * @return 0表示提交成功，负数表示端口未注册、未申请车厢或报文长度非法。
 * @note  算法块写完length和payload后调用，本函数更新车厢长度与校验和。
 */
int32_t platform_comm_geth_submit_tx_car(uint8_t sfp_id);

/**
 * @brief 获取指定SFP普通Geth口的上行接收车厢。
 * @param sfp_id G1.cfg中的SFP_ID，从1开始。
 * @param train_cfg 返回接收列车配置指针，可传NULL。
 * @return 最近一次接收车厢指针；未注册或尚未收到过数据时返回NULL。
 */
car_rx_t *platform_comm_geth_get_rx_car(uint8_t sfp_id, train_rx_t **train_cfg);

/**
 * @brief 获取指定SFP普通Geth口的诊断信息。
 * @param sfp_id G1.cfg中的SFP_ID，从1开始。
 * @return 诊断信息指针；未注册时返回NULL。
 */
diag_info_t *platform_comm_geth_get_diag_info(uint8_t sfp_id);

/**
 * @brief 此函数用于将合并单元采集的AD数据送到算法块
 *        取每周期最新的一帧数据
 * @param src_port 合并单元采集AD数据功能对应的端口号
 * @return 车厢指针，没有找到时返回NULL。
 */
uint8_t *platform_comm_geth_mu_ad(uint8_t src_port, uint32_t* hard_int_AD_samp_fre_coeff);

/**
 * @brief 将千兆的注册信息共享
 * @param type 0:将信息共享出去
 *             1:得到共享信息
 * @return 1:成功 0:失败
 */
uint8_t platform_comm_geth_share(uint8_t type);

/* 单独共享R5F0内网报文扫描开关，不改变既有Geth端口表的发布时序。 */
uint8_t platform_comm_geth_share_runtime_switch(uint8_t type, core_runtime_switch_cfg_t *cfg);

/* 发布/读取SCADA RPMessage总开关及握手等待参数。 */
uint8_t platform_comm_geth_share_scada_rpmsg(uint8_t type, scada_rpmsg_share_cfg_t *cfg);
void    platform_comm_geth_update_scada_rpmsg_state(uint8_t state);

/** @brief 解析上行百兆车厢，仅缓存G1.cfg中投入的Meth_PSCODE端口。 */
void parse_feth_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t car_index);

/** @brief 记录Meth_PSCODE百兆接收索引车校验错误。 */
void platform_comm_feth_handle_header_sum_error(void);

/** @brief 记录指定百兆接收端口的数据车厢校验错误。 */
void platform_comm_feth_handle_car_sum_error(uint32_t src_port);

car_tx_t *platform_comm_feth_get_tx_car(uint8_t sfp_id);

int32_t platform_comm_feth_submit_tx_car(uint8_t sfp_id);

car_rx_t *platform_comm_feth_get_rx_car(uint8_t sfp_id, train_rx_t **train_cfg);

diag_info_t *platform_comm_feth_diag_info(uint8_t sfp_id);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* PLATFORM_COMM_GETH_H */
