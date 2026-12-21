/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_mu_cfg.h
 *@author     wenjunf
 *@date       2026.03.17
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.03.17  1.0       wenjunf    example
 ******************************************************************************/
#ifndef PLATFORM_COMM_MU_CFG_H
#define PLATFORM_COMM_MU_CFG_H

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

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
/* ============================================================
 *  bitfield 定义
 * ============================================================ */

/* 重采样延迟 */
typedef struct
{
    uint16_t re_samp_p_dly : 4;
    uint16_t re_samp_t_dly : 12;
} resamp_delay_bits_t;

typedef union
{
    uint16_t            value;
    resamp_delay_bits_t bits;
} resamp_delay_u;

typedef struct
{
    uint16_t zeroffset : 12;
    uint16_t samptdly : 4;
} zofs_sdly_bits_t;

typedef union
{
    uint16_t         val;
    zofs_sdly_bits_t bits;
} zofs_sdly_u16_t;

/* ============================================================
 *  重采样结构
 * ============================================================ */
#pragma pack(push, 1)

/* AD 差值参数 */
typedef struct
{
    zofs_sdly_u16_t zofs_sdly;
    uint16_t        bak1;
    uint32_t        k0_fix;
    uint32_t        k1_fix;
    uint32_t        bak2;
} ad_diff_param_t;

/* FT3 通道参数 */
typedef struct
{
    uint16_t tsmpdly0;
    uint16_t bak1;
    uint32_t ascale0[4];
	int16_t zeroffset_chn0[4];
    uint8_t bak2[4];
} ft3_channel_param_t;

/* spi接口 重采样配置 */
typedef struct _spi_mu_resamp_cfg
{
    resamp_delay_u delay;

    uint16_t ad_send_flag1;
    uint32_t ad_send_flag2;

    uint32_t ft3_send_flag1;
    uint32_t ft3_send_flag2;

    ad_diff_param_t     ad_param[48];
    ft3_channel_param_t ft3_param[16];
} spi_mu_resamp_cfg_t;

#pragma pack(pop)
/* ============================================================
 *  千兆口发送配置结构
 * ============================================================ */
#pragma pack(push, 1)
/* 千兆口发送频率和配置 */
typedef struct
{
    uint8_t Geth1TxDiv : 4;  // 千兆口1发送频率
    uint8_t Geth2TxDiv : 4;  // 千兆口2发送频率
} geth_tx_div0_bits_t;
typedef struct
{
    uint8_t Geth3TxDiv : 4;  // 千兆口3发送频率
    uint8_t Geth4TxDiv : 4;  // 千兆口4发送频率
} geth_tx_div1_bits_t;
typedef struct
{
    uint8_t Geth5TxDiv : 4;  // 千兆口5发送频率
    uint8_t Geth6TxDiv : 4;  // 千兆口6发送频率
} geth_tx_div2_bits_t;
typedef struct
{
    uint8_t Geth7TxDiv : 4;  // 千兆口7发送频率
    uint8_t Geth8TxDiv : 4;  // 千兆口8发送频率
} geth_tx_div3_bits_t;

typedef struct
{
    uint16_t reserve : 4;		// 保留
    uint16_t GethTxDelay : 12;  // 千兆报文额定延时时间(单位：1us)
} geth_tx_point_delay_bits_t;

/* 千兆口发送配置联合 */
typedef union
{
    uint8_t             val;
    geth_tx_div0_bits_t bits;
} geth_tx_div0_u;
typedef union
{
    uint8_t             val;
    geth_tx_div1_bits_t bits;
} geth_tx_div1_u;
typedef union
{
    uint8_t             val;
    geth_tx_div2_bits_t bits;
} geth_tx_div2_u;
typedef union
{
    uint8_t             val;
    geth_tx_div3_bits_t bits;
} geth_tx_div3_u;

typedef union
{
    uint16_t                   val;
    geth_tx_point_delay_bits_t bits;
} geth_tx_point_delay_u;

/* 完整的千兆口发送配置结构 */
typedef struct _mu_geth_tx_cfg
{
    geth_tx_div0_u div0;
    geth_tx_div1_u div1;
    geth_tx_div2_u div2;
    geth_tx_div3_u div3;
    uint8_t        TxC_HEffect;  // 模拟量遥测通道有效个数
    uint8_t        Reserved;     // 保留
    uint16_t       GethTxAppid;  // 千兆发送的APPID
    geth_tx_point_delay_u geth_point_delay;
} mu_geth_tx_cfg_t;
#pragma pack(pop)

/* ============================================================
 *  发送端口结构
 * ============================================================ */
#pragma pack(push, 1)

/* 采样映射 */
typedef struct
{
    uint8_t dev_idx;
    uint8_t ch_idx;
} sample_map_t;

/* 单路 FT3 发送 */
typedef struct _ft3_send_cfg
{
    uint8_t      send_type;
    uint8_t      dev_name;
    uint8_t      tx_port_en;
    uint8_t      div;
    uint32_t     reserved;
    sample_map_t map[12];
} ft3_send_cfg_t;

/* spi接口 发送端口配置 */
typedef struct _spi_mu_send_port_cfg
{
    mu_geth_tx_cfg_t geth_tx_cfg;
    sample_map_t     geth_map[48];
    ft3_send_cfg_t   ft3_cfg[16];
} spi_mu_send_port_cfg_t;

#pragma pack(pop)
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern spi_mu_resamp_cfg_t spi_mu_resamp_cfg;
extern spi_mu_resamp_cfg_t spi_mu_resamp_cfg_bak;

extern spi_mu_send_port_cfg_t spi_mu_send_port_cfg;
extern spi_mu_send_port_cfg_t spi_mu_send_port_cfg_bak;

/* spi配置下发 */
void spi_mu_resamp_cfg_init(void);

void spi_mu_send_port_cfg_init(void);

int32_t spi_mu_resamp_cfg_apply(void);

int32_t spi_mu_send_port_cfg_apply(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* PLATFORM_COMM_MU_CFG_H */
