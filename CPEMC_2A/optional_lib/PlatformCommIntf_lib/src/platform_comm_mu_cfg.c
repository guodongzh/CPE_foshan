/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_mu_cfg.c
 *@author     wenjunf
 *@date       2026.03.17
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.03.17  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "platform_comm_mu_cfg.h"
#include "pcie_fpga.h"
#include "spi_fpga.h"
#include <string.h>
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
spi_mu_resamp_cfg_t spi_mu_resamp_cfg     = {0};
spi_mu_resamp_cfg_t spi_mu_resamp_cfg_bak = {0};

spi_mu_send_port_cfg_t spi_mu_send_port_cfg     = {0};
spi_mu_send_port_cfg_t spi_mu_send_port_cfg_bak = {0};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * @brief 重采样默认初始化
 * @param cfg 重采样配置结构体指针
 */
void spi_mu_resamp_cfg_init(void)
{
    spi_mu_resamp_cfg_t *cfg = &spi_mu_resamp_cfg;
    memset(cfg, 0, sizeof(*cfg));

    /* 默认全部关闭 */
    cfg->ad_send_flag1 = 0x7FF; //AD通道1~10

    // STATCOM-LT：RTDS：ADX（1~10）电压信号
    for (int i = 0; i < 10; ++i)
    {
        cfg->ad_param[i].k0_fix                   = 214405; // 电压信号(10KV，600A)
    }
}

/**
 * @brief 发送端口默认初始化
 * @param cfg 发送端口配置结构体指针
 */
void spi_mu_send_port_cfg_init(void)
{
    spi_mu_send_port_cfg_t *cfg = &spi_mu_send_port_cfg;
    memset(cfg, 0, sizeof(*cfg));

    /* 默认配置 */
    cfg->geth_tx_cfg.div2.bits.Geth5TxDiv = 1; // 0:不发送 1:100K 2:50K
    cfg->geth_tx_cfg.TxC_HEffect = 10; // 模拟量遥测通道有效个数
    cfg->geth_tx_cfg.GethTxAppid = 0x4002; // 千兆发送的APPID

    // AD通道来源配置
    for (int i = 0; i < 10; ++i)
    {
        cfg->geth_map[i].dev_idx = 0xFF;
        cfg->geth_map[i].ch_idx = i;
    }
}

/**
 * @brief spi接口 重采样配置下发
 * @param cfg 重采样配置结构体指针
 * @param cfg_bak 重采样配置备份结构体指针
 * @return int32_t 0:成功 -1:失败
 */
int32_t spi_mu_resamp_cfg_apply(void)
{
    spi_mu_resamp_cfg_t *cfg     = &spi_mu_resamp_cfg;
    spi_mu_resamp_cfg_t *cfg_bak = &spi_mu_resamp_cfg_bak;

    return spi_send_config_to_fpga(MU_RESAMP_CFG_TYPE,
                                   NON_PORT_PORT_NR,
                                   NON_PORT_SLOT_NR,
                                   cfg,
                                   cfg_bak,
                                   sizeof(spi_mu_resamp_cfg_t));
}
/**
 * @brief spi接口 发送端口配置下发
 * @param cfg 发送端口配置结构体指针
 * @param cfg_bak 发送端口配置备份结构体指针
 * @return int32_t 0:成功 -1:失败
 */
int32_t spi_mu_send_port_cfg_apply(void)
{
    spi_mu_send_port_cfg_t *cfg     = &spi_mu_send_port_cfg;
    spi_mu_send_port_cfg_t *cfg_bak = &spi_mu_send_port_cfg_bak;

    return spi_send_config_to_fpga(MU_SEND_PORT_CFG_TYPE,
                                   NON_PORT_PORT_NR,
                                   NON_PORT_SLOT_NR,
                                   cfg,
                                   cfg_bak,
                                   sizeof(spi_mu_send_port_cfg_t));
}