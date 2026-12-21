/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       net_storm_filter_cfg.c
 *@author     wenjunf
 *@date       2025.12.23
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.12.23  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "net_storm_filter_cfg.h"
#include "pcie_fpga.h"
#include "spi_fpga.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// spi配置接口
spi_net_storm_filter_cfg_t spi_net_storm_filter_cfg = {0};
spi_net_storm_filter_cfg_t spi_net_storm_filter_cfg_bak = {0};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
int32_t spi_cfg_net_storm_filter(spi_net_storm_filter_cfg_t *cfg, spi_net_storm_filter_cfg_t *cfg_bak)
{
    if (cfg == NULL || cfg_bak == NULL)
    {
        return -1;
    }

    int32_t retVal = spi_send_config_to_fpga(NET_STORM_FILTER_CFG_TYPE, NON_PORT_PORT_NR, NON_PORT_SLOT_NR, cfg, cfg_bak, sizeof(spi_net_storm_filter_cfg_t));

    return retVal;
}

void spi_net_storm_cfg_init_default(void)
{
    spi_net_storm_filter_cfg_t *p_spi_cfg = &spi_net_storm_filter_cfg;
    memset(p_spi_cfg, 0, sizeof(*p_spi_cfg));

    /* 报文过滤功能：默认关闭（应用可自行打开） */
//    p_spi_cfg->func_sel_filter.value = 0;
    p_spi_cfg->func_sel_filter.bits.all_filter_en = 1;
    p_spi_cfg->func_sel_filter.bits.crc_filter_en = 1;
    p_spi_cfg->func_sel_filter.bits.other_filter_en = 1;

    /* ---------------- Goose ---------------- */
    p_spi_cfg->goose_eth_type  = 0x88B8;
    p_spi_cfg->goose_appid_num = 0;

    /* ---------------- SV ---------------- */
    p_spi_cfg->sv_eth_type  = 0x88BA;
    p_spi_cfg->sv_appid_num = 0;

    /* ---------------- MMS ---------------- */
    p_spi_cfg->mms_eth_type = 0x0800;
    p_spi_cfg->mac_addr_num  = 0;

    /* ---------------- Other Ethernet ---------------- */
    p_spi_cfg->other_type_num = 2;
    p_spi_cfg->other_eth_type[0].Ethnet_Type = 0x0800;
    p_spi_cfg->other_eth_type[1].Ethnet_Type = 0x0806;

    /* ---------------- Flow Control ---------------- */
    p_spi_cfg->flow_ctrl_en.value = 0;

    /* 推荐默认流控参数（文档示例值） */
    p_spi_cfg->goose_flow_period = 50; // 50ms
    p_spi_cfg->goose_flow_num    = 100; // 100帧

    p_spi_cfg->sv_flow_period = 20; // 20ms
    p_spi_cfg->sv_flow_num    = 200; // 200帧

    p_spi_cfg->mms_flow_period = 100; // 100ms
    p_spi_cfg->mms_flow_num    = 250; // 250帧

    p_spi_cfg->bc_mc_flow_period = 200; // 200ms
    p_spi_cfg->bc_mc_flow_num    = 100; // 100帧

    p_spi_cfg->uc_flow_period = 100; // 100ms
    p_spi_cfg->uc_flow_num    = 250; // 250帧
}
