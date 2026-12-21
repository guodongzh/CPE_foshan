/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       spi_fpga.c
 *@author     wenjunf
 *@date       2025.09.12
 *@brief      cpu配置fpga接口程序
 *@par        History
 *Date        Version   Author     Description
 *2025.09.12  1.0       wenjunf    初版
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "middleware/spi/include/spi_fpga.h"
#include "gpio_intr.h"
#include "mcspi/v0/mcspi.h"
#include "ti_drivers_open_close.h"
#include "pcie_fpga.h"
#include "net_storm_filter_cfg.h"
#include "wdg_monitor.h"
#include "ipc_data_drv.h"
#include "common_lib_base_types.h"
#include <string.h>

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
spi_sys_cfg_t spi_sys_cfg     = {0};
spi_sys_cfg_t spi_sys_cfg_bak = {0};

spi_init_param_t spi_init_param_shm __attribute__((section(".bss.init_param_mem")));
spi_init_param_t spi_init_param_private = {0};

spi_app_cfg_table_t app_port_cfg_table = {0};
SPI_Cfg_Fpga_Monitor_Inf_Struct Spi_cfg_moniter_inf = {0};
spi_cfg_status_monitor_t spi_cfg_status_monitor = {0};

r1_cfg_prase_info_t r1_cfg_info = {0};
r1_cfg_prase_info_t r1_cfg_info_shm __attribute__((section(".r1_cfg_prase_info")));
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void                   spi_send_system_config(void);
static void                   spi_send_init_status_config(void);
static void                   spi_send_feth_config(const feth_cfg_entry_t *entries, uint8_t count, uint16_t forcelink_mode);
static void                   spi_send_feth_lan_config(uint8_t train_id, uint16_t forcelink_mode);
static void                   spi_send_geth_config(const geth_cfg_entry_t *entries, uint8_t count, uint8_t train_id, uint16_t forcelink_mode);
static void                   spi_send_aurora_config(const aurora_cfg_entry_t *entries, uint8_t count, uint8_t train_id);
static void                   spi_send_net_storm_filter_config(void);
int32_t __attribute__((weak)) spi_mu_resamp_cfg_apply(void);
int32_t __attribute__((weak)) spi_mu_send_port_cfg_apply(void);
void __attribute__((weak))    spi_mu_resamp_cfg_init(void);
void __attribute__((weak))    spi_mu_send_port_cfg_init(void);

static void     spi_train_tx_xdma_time_cfg(uint16_t send_move_time);
static void     spi_train_tx_irq_num_cfg(uint8_t exp_irq,
                                         uint8_t fast1_irq,
                                         uint8_t fast2_irq,
                                         uint8_t fast3_irq,
                                         uint8_t fast4_irq,
                                         uint8_t fast5_irq,
                                         uint8_t fast6_irq,
                                         uint8_t fast7_irq,
                                         uint8_t fast8_irq,
                                         uint8_t slow_irq);
static void     spi_ad_irq_ratio_config(uint32_t ad_samp_ratio,
                                        uint32_t t_ratio_irq1,
                                        uint32_t t_ratio_irq2,
                                        uint32_t t_ratio_irq3,
                                        uint32_t t_ratio_irq4);
static void     spi_train_rx_irq_cfg(uint8_t exp_irq,
                                     uint8_t fast_irq_s,
                                     uint8_t fast_irq_b,
                                     uint8_t slow_irq);
static void     spi_send_data(uint8_t *data, uint32_t length);
static void     spi_recv_data(uint8_t *recv_data, uint8_t *send_data, uint32_t length);
static uint16_t spi_calc_cfg_checksum(const uint16_t *data, uint32_t length);
static spi_cfg_item_monitor_t *spi_cfg_monitor_find_or_create(uint8_t cfg_type, uint8_t port_num, uint8_t slot_num);

void __attribute__((weak)) spi_send_ft3_config(void);
void __attribute__((weak)) spi_set_squ_mod_cfg_2_syscfg(spi_sys_cfg_t *p_sys_cfg);
void __attribute__((weak)) spi_get_syscfg_2_squ_mod_cfg(spi_sys_cfg_t *p_sys_cfg, uint32_t cfg_state);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
static spi_cfg_item_monitor_t *spi_cfg_monitor_find_or_create(uint8_t cfg_type, uint8_t port_num, uint8_t slot_num)
{
    uint8_t i;
    for (i = 0; i < Spi_cfg_moniter_inf.item_count; i++)
    {
        spi_cfg_item_monitor_t *item = &Spi_cfg_moniter_inf.items[i];
        if (item->cfg_type == cfg_type &&
            item->port_num == port_num &&
            item->slot_num == slot_num)
        {
            return item;
        }
    }

    if (Spi_cfg_moniter_inf.item_count >= SPI_CFG_MONITOR_ITEM_MAX)
        return NULL;

    spi_cfg_item_monitor_t *item = &Spi_cfg_moniter_inf.items[Spi_cfg_moniter_inf.item_count];
    item->cfg_type     = cfg_type;
    item->port_num     = port_num;
    item->slot_num     = slot_num;
    item->reserved     = 0;
    item->ok_count     = 0;
    item->err_count    = 0;
    item->err_location = 0;
    Spi_cfg_moniter_inf.item_count++;

    return item;
}



void spi_send_all_cfg(spi_app_cfg_table_t *app_cfg)
{
    cache_inv_com(&drv_init_flag, sizeof(drv_init_flag), CacheP_TYPE_ALL);
    // PCIE初始化检查，添加超时机制避免死循环
    uint32_t timeout = 0;
    const uint32_t MAX_TIMEOUT = 20; // 20秒超时
    while (drv_init_flag.gPcieOpenFlag != SWITCH_ON)
    {
        cache_inv_com(&drv_init_flag, sizeof(drv_init_flag), CacheP_TYPE_ALL);
        ClockP_sleep(1);
        timeout++;
        if (timeout >= MAX_TIMEOUT)
        {
            DebugP_log("[R1] [Error] PCIe initialization timeout\r\n");
            return;
        }
    }

    spi_send_system_config();                      // 系统配置(方波调制)
    spi_send_feth_lan_config(FAST_B_TRAIN, 0);     // 内网百兆口，快速大列车，无强制链路

    if (app_cfg->feth_count > 0)
    {
        spi_send_feth_config(app_cfg->feth_entries, app_cfg->feth_count, 0);
    }

    if (app_cfg->geth_count > 0)
    {
        spi_send_geth_config(app_cfg->geth_entries, app_cfg->geth_count, FAST_B_TRAIN, 0);
    }

    if (app_cfg->aurora_count > 0)
    {
        spi_send_aurora_config(app_cfg->aurora_entries, app_cfg->aurora_count, FAST_B_TRAIN);
    }

    if (app_cfg->ft3_cfg_func_enable && spi_send_ft3_config != NULL)
    {
        spi_send_ft3_config();
    }
    else
    {
        DebugP_log("[Warning] ft3_cfg_func not implemented\r\n");
    }

    // 若应用配置参数无效则默认配置4个百兆网口
    if (app_cfg->feth_count == 0 && app_cfg->geth_count == 0 && app_cfg->aurora_count == 0)
    {
        spi_cfg_status_monitor.cfg_file_status = 0;
        app_cfg->feth_count = 4;
        for (uint32_t i = 0; i < 4; i++)
        {
            app_cfg->feth_entries[i].port_num = i*2;
        }
        spi_send_feth_config(app_cfg->feth_entries, app_cfg->feth_count, 0);
    }
    else
    {
        spi_cfg_status_monitor.cfg_file_status = 1;
    }

    if (app_cfg->net_storm_filter_enable)
    {
        spi_cfg_status_monitor.netstorm_cfg_enable = 1;       
    }
    else
    {
        spi_cfg_status_monitor.netstorm_cfg_enable = 0;
    }
    spi_send_net_storm_filter_config();  // 若配置文件未配置风暴参数，就使用默认参数
    if (app_cfg->mu_resamp_cfg_enable && spi_mu_resamp_cfg_apply != NULL)
    {
#if (DRV_TEST_MODE == 1)
    spi_mu_resamp_cfg_init();     // 驱动测试代码，工程代码中不调用
#endif
        spi_cfg_status_monitor.mu_resamp_cfg_enable = 1;
        int32_t retVal = spi_mu_resamp_cfg_apply();
        if (UDMA_SOK != retVal)
        {
            spi_cfg_status_monitor.mu_resamp_cfg_status = 0;
            DebugP_log("[R1][Error] MU Resamp Cfg init failed!!\r\n");
        }
        else
        {
            spi_cfg_status_monitor.mu_resamp_cfg_status = 1;
            DebugP_log("[R1][Success] MU Resamp Cfg init OK!!\r\n");
        }
    }
    else
    {
        spi_cfg_status_monitor.mu_resamp_cfg_enable = 0;
    }

    if (app_cfg->mu_send_port_cfg_enable && spi_mu_send_port_cfg_apply != NULL)
    {
#if (DRV_TEST_MODE == 1)
    spi_mu_send_port_cfg_init();  // 驱动测试代码，工程代码中不调用
#endif
        spi_cfg_status_monitor.mu_send_port_cfg_enable = 1;
        int32_t retVal = spi_mu_send_port_cfg_apply();
        if (UDMA_SOK != retVal)
        {
            spi_cfg_status_monitor.mu_send_port_cfg_status = 0;
            DebugP_log("[R1][Error] MU Send Port Cfg init failed!!\r\n");
        }
        else
        {
            spi_cfg_status_monitor.mu_send_port_cfg_status = 1;
            DebugP_log("[R1][Success] MU Send Port Cfg init OK!!\r\n");
        }
    }
    else
    {
        spi_cfg_status_monitor.mu_send_port_cfg_enable = 0;
    }
    spi_send_init_status_config(); // 初始化状态配置
    spi_cfg_status_monitor.channel_num = sizeof(spi_cfg_status_monitor_t) - sizeof(spi_cfg_status_monitor.channel_num);
}

/**
 * @brief 发送配置数据到FPGA
 * @param cfg_type 配置类型
 * @param port_num 端口号
 * @param slot_num 槽位号
 * @param send_payload_data 发送有效载荷数据指针
 * @param payload_length 有效载荷数据长度（双字节为单位）
 */
int32_t spi_send_config_to_fpga(uint8_t     cfg_type,
                                uint8_t     port_num,
                                uint8_t     slot_num,
                                const void *send_payload_data,
                                void       *recv_payload_data,
                                uint16_t    payload_length)
{
    // 静态缓冲区：包头(8字节) + 最大有效数据 + 校验(2字节)
    static uint8_t send_spi_frame[8 + MAX_PAYLOAD_SIZE + 2] = {0};
    static uint8_t recv_spi_frame[8 + MAX_PAYLOAD_SIZE + 2] = {0};

    // 检查有效数据长度是否超出缓冲区,要求负载长度需为双字节的倍数
    spi_cfg_item_monitor_t *monitor = spi_cfg_monitor_find_or_create(cfg_type, port_num, slot_num);

    if ((payload_length > MAX_PAYLOAD_SIZE) || (payload_length == 0))
    {
        Spi_cfg_moniter_inf.total_err_count++;
        if (monitor)
        {
            monitor->err_count++;
            monitor->err_location = 1;
        }
        return UDMA_EFAIL;
    }

    if (send_payload_data == NULL || recv_payload_data == NULL)
    {
        Spi_cfg_moniter_inf.total_err_count++;
        if (monitor)
        {
            monitor->err_count++;
            monitor->err_location = 2;
        }
        return UDMA_EFAIL;
    }

    // 填充包头信息
    spi_fpga_cfg_t *send_cfg_header     = (spi_fpga_cfg_t *)send_spi_frame;
    send_cfg_header->FrameHead          = CPU_TO_FPGA;
    send_cfg_header->Cfg_type           = cfg_type;
    send_cfg_header->Cfg_port_num       = port_num;
    send_cfg_header->Cfg_slot_num       = slot_num;
    send_cfg_header->Recvd              = 0;
    send_cfg_header->Cfg_payload_length = (payload_length / 2);  // fpga要求填写双字节长度

    // 复制有效载荷数据
    memcpy(&send_cfg_header->Cfg_payload_data, send_payload_data, payload_length);

    // 计算校验和（仅对有效载荷数据）
    uint16_t send_checksum = spi_calc_cfg_checksum((uint16_t *)send_payload_data, payload_length);

    // 将校验和添加到帧末尾
    uint16_t *send_checksum_ptr = (uint16_t *)(send_spi_frame + 8 + payload_length);
    *send_checksum_ptr          = send_checksum;

    // 计算总帧长度
    uint32_t total_length = 8 + payload_length + 2;

    // 发送完整配置数据(包头+负载+校验和)
    spi_send_data(send_spi_frame, total_length);

    //    ClockP_usleep(1000);

    // 回读时只读取负载数据
    spi_recv_data((uint8_t *)recv_spi_frame, send_spi_frame, total_length);

    // 将回读数据的负载部分复制到用户空间
    memcpy(recv_payload_data, &recv_spi_frame[8], payload_length);

    uint16_t recv_checksum      = *((uint16_t *)&recv_spi_frame[8 + payload_length]);
    uint16_t recv_calc_checksum = spi_calc_cfg_checksum((uint16_t *)&recv_spi_frame[8], payload_length);
    // 校验回读的负载和校验和
    if (recv_checksum != recv_calc_checksum)
    {
        Spi_cfg_moniter_inf.total_err_count++;
        if (monitor)
        {
            monitor->err_count++;
            monitor->err_location = 3;
        }
        DebugP_log("[R1][Error] recv_checksum = 0x%04X != recv_calc_checksum = 0x%04X != send_checksum = 0x%04X!!\n", recv_checksum, recv_calc_checksum, send_checksum);

        return UDMA_EFAIL;
    }

    // 校验帧头16bit，[0]为低8位，[1]为高8位
    uint16_t recv_frame_head = ((recv_spi_frame[1] << 8) | recv_spi_frame[0]);
    if (recv_frame_head != FPGA_TO_CPU)
    {
        Spi_cfg_moniter_inf.total_err_count++;
        if (monitor)
        {
            monitor->err_count++;
            monitor->err_location = 4;
        }
        return UDMA_EFAIL;
    }

    // 校验初始化状态寄存器时，只校验负载部分前12个字节字段（CPU只读字段不比较）
    if (cfg_type == INIT_STA_CFG_TYPE)
    {
        if (memcmp((uint8_t *)(send_payload_data), (uint8_t *)(recv_payload_data), 12) != 0)
        {
            Spi_cfg_moniter_inf.total_err_count++;
            if (monitor)
            {
                monitor->err_count++;
                monitor->err_location = 5;
            }
            return UDMA_EFAIL;
        }
    }
    else
    {
        // 其余配置类型，校验负载部分长度的字段
        if (memcmp((uint8_t *)(send_payload_data), (uint8_t *)(recv_payload_data), payload_length) != 0)  // 负载长度
        {
            Spi_cfg_moniter_inf.total_err_count++;
            if (monitor)
            {
                monitor->err_count++;
                monitor->err_location = 6;
            }
            return UDMA_EFAIL;
        }
    }

    Spi_cfg_moniter_inf.total_ok_count++;
    if (monitor)
    {
        monitor->ok_count++;
    }

    return UDMA_SOK;
}

/**
 * @brief 发送初始化状态配置（Cfg_type=0xFE）
 */
static void spi_send_init_status_config(void)
{
    spi_init_sta_reg_t init_status     = {0};
    spi_init_sta_reg_t init_status_bak = {0};
    init_status.arm_init_ok            = 0xAA55;
    int32_t retVal                     = 0;

    retVal = spi_send_config_to_fpga(INIT_STA_CFG_TYPE, NON_PORT_PORT_NR, NON_PORT_SLOT_NR, &init_status, &init_status_bak, sizeof(spi_init_sta_reg_t));
    if (UDMA_SOK != retVal)
    {
        spi_cfg_status_monitor.init_cfg_status = 0;
        DebugP_log("[R1][Error] send init_status failed!!\r\n");
    }
    else
    {
        spi_cfg_status_monitor.init_cfg_status = 1;
        DebugP_log("[R1][Success] send init_status OK!!\r\n");
    }
    gSoftVerInfo.FPGASoftVer = init_status_bak.soft_ver;   // fpga软件版本
    gSoftVerInfo.FPGAFunVer  = init_status_bak.fun_ver;    // fpga功能版本
    gSoftVerInfo.pcie_ver    = init_status_bak.pcie_ver;   // pcie应用协议内部接口版本
    gSoftVerInfo.soft_code   = init_status_bak.soft_code;  // 软件校验码
    gSoftVerInfo.versionflag |= 0x20;                      // bit5 is valid
    ipc_data_drv_write(256, (uint8_t *)&gSoftVerInfo, sizeof(gSoftVerInfo));

    DebugP_log("FPGASoftVer: 0x%04X, "
               "FPGAFunVer : 0x%02X, "
               "pcie_ver : 0x%02X, "
               "soft_code : 0x%08X\r\n ",
               gSoftVerInfo.FPGASoftVer,
               gSoftVerInfo.FPGAFunVer,
               gSoftVerInfo.pcie_ver,
               gSoftVerInfo.soft_code);
}

/**
 * @brief 发送系统配置（Cfg_type=0xFF）
 */
static void spi_send_system_config(void)
{
    int32_t retVal = 0;

    spi_ad_irq_ratio_config(spi_init_param_private.ad_samp_ratio,
                            spi_init_param_private.core0_samp_ratio,
                            spi_init_param_private.core1_samp_ratio,
                            spi_init_param_private.core2_samp_ratio,
                            spi_init_param_private.core3_samp_ratio);
    // 发送列车：
    // 配置快速1号列车的小车厢（FT3下行数据）和大车箱（脉冲箱下行数据）
    // 配置快速2号列车的小车厢（CAN网下行数据）和大车箱（百兆以太网下行数据）
    spi_train_tx_irq_num_cfg(spi_init_param_private.tx_exp_irq_num,
                             spi_init_param_private.tx_fast1_irq_num,
                             spi_init_param_private.tx_fast2_irq_num,
                             spi_init_param_private.tx_fast3_irq_num,
                             spi_init_param_private.tx_fast4_irq_num,
                             spi_init_param_private.tx_fast5_irq_num,
                             spi_init_param_private.tx_fast6_irq_num,
                             spi_init_param_private.tx_fast7_irq_num,
                             spi_init_param_private.tx_fast8_irq_num,
                             spi_init_param_private.tx_slow_irq_num);

    spi_train_tx_xdma_time_cfg(spi_init_param_private.tx_train_move_time);

    spi_train_rx_irq_cfg(spi_init_param_private.rx_exp_irq,
                         spi_init_param_private.rx_fast_irq_s,
                         spi_init_param_private.rx_fast_irq_b,
                         spi_init_param_private.rx_slow_irq);

    retVal = spi_send_config_to_fpga(SYS_CFG_TYPE, NON_PORT_PORT_NR, NON_PORT_SLOT_NR, &spi_sys_cfg, &spi_sys_cfg_bak, sizeof(spi_sys_cfg_t));
    if (spi_get_syscfg_2_squ_mod_cfg)
    {
        spi_get_syscfg_2_squ_mod_cfg(&spi_sys_cfg_bak, (retVal == 0));
    }
    else
    {
        DebugP_log("[Warning] pcie_get_syscfg_2_squ_mod_cfg not implemented\r\n");
    }
    if (UDMA_SOK != retVal)
    {
        spi_cfg_status_monitor.sys_cfg_status = 0;
        DebugP_log("[R1][Error] send spi_sys_cfg failed!!\r\n");
    }
    else
    {
        spi_cfg_status_monitor.sys_cfg_status = 1;
        DebugP_log("[R1][Success] send spi_sys_cfg OK!!\r\n");
    }
}

static void spi_ad_irq_ratio_config(uint32_t ad_samp_ratio,
                                    uint32_t t_ratio_irq1,
                                    uint32_t t_ratio_irq2,
                                    uint32_t t_ratio_irq3,
                                    uint32_t t_ratio_irq4)
{
//    spi_sys_cfg.ad_samp_ratio                  = ad_samp_ratio;
//    spi_sys_cfg.samp_point_irq.samp_point_irq1 = (1000000u / t_ratio_irq1);
//    spi_sys_cfg.samp_point_irq.samp_point_irq2 = (1000000u / t_ratio_irq2);
//    spi_sys_cfg.samp_point_irq.samp_point_irq3 = (1000000u / t_ratio_irq3);
//    spi_sys_cfg.samp_point_irq.samp_point_irq4 = (1000000u / t_ratio_irq4);
//    spi_sys_cfg.samp_point_irq.samp_point_irq5 = 1000u;  // 1ms
//    spi_sys_cfg.samp_point_irq.samp_point_irq6 = 1000u;  // 1ms
//    spi_sys_cfg.samp_point_irq.samp_point_irq7 = 1000u;  // 1ms
//    spi_sys_cfg.samp_point_irq.samp_point_irq8 = 1000u;  // 1ms

    spi_sys_cfg.ad_samp_ratio          = ad_samp_ratio;
    spi_sys_cfg.samp_point_irq.samp_point_irq1 = ad_samp_ratio / 1000u;// 1ms
    spi_sys_cfg.samp_point_irq.samp_point_irq2 = ad_samp_ratio / 1000u;// 1ms
    spi_sys_cfg.samp_point_irq.samp_point_irq3 = ad_samp_ratio / 1000u;// 1ms
    spi_sys_cfg.samp_point_irq.samp_point_irq4 = t_ratio_irq4;
    spi_sys_cfg.samp_point_irq.samp_point_irq5 = t_ratio_irq1;
    spi_sys_cfg.samp_point_irq.samp_point_irq6 = t_ratio_irq2;
    spi_sys_cfg.samp_point_irq.samp_point_irq7 = t_ratio_irq3;
    spi_sys_cfg.samp_point_irq.samp_point_irq8 = ad_samp_ratio / 1000u;// 1ms
}

static void spi_train_tx_irq_num_cfg(uint8_t exp_irq,
                                     uint8_t fast1_irq,
                                     uint8_t fast2_irq,
                                     uint8_t fast3_irq,
                                     uint8_t fast4_irq,
                                     uint8_t fast5_irq,
                                     uint8_t fast6_irq,
                                     uint8_t fast7_irq,
                                     uint8_t fast8_irq,
                                     uint8_t slow_irq)
{
    spi_sys_cfg.tx_car[0].irq_num = exp_irq;
    spi_sys_cfg.tx_car[1].irq_num = fast1_irq;
    spi_sys_cfg.tx_car[2].irq_num = fast2_irq;
    spi_sys_cfg.tx_car[3].irq_num = fast3_irq;
    spi_sys_cfg.tx_car[4].irq_num = fast4_irq;
    spi_sys_cfg.tx_car[5].irq_num = fast5_irq;
    spi_sys_cfg.tx_car[6].irq_num = fast6_irq;
    spi_sys_cfg.tx_car[7].irq_num = fast7_irq;
    spi_sys_cfg.tx_car[8].irq_num = fast8_irq;
    spi_sys_cfg.tx_car[9].irq_num = slow_irq;
}

static void spi_train_tx_xdma_time_cfg(uint16_t send_move_time)
{
    spi_sys_cfg.send_move_time = send_move_time * 125;
}

static void spi_train_rx_irq_cfg(uint8_t exp_irq,
                                 uint8_t fast_irq_s,
                                 uint8_t fast_irq_b,
                                 uint8_t slow_irq)
{
    spi_sys_cfg.rx_car[0].irq_num = exp_irq;
    spi_sys_cfg.rx_car[1].irq_num = fast_irq_s;
    spi_sys_cfg.rx_car[2].irq_num = fast_irq_b;
    spi_sys_cfg.rx_car[3].irq_num = slow_irq;
}

void __attribute__((weak)) sw_spi_send_cfg(void)
{
}

/**
 * @brief 发送百兆网口配置（Cfg_type=0x02）
 */
static void spi_send_feth_config(const feth_cfg_entry_t *entries, uint8_t count, uint16_t forcelink_mode)
{
    spi_feth_cfg_t feth_config     = {0};
    spi_feth_cfg_t feth_config_bak = {0};
    feth_config.forcelink_mode     = forcelink_mode;

    spi_cfg_status_monitor.feth_cfg_num = count;

    uint8_t i;
    for (i = 0; i < count; i++)
    {
        feth_config.train_id = entries[i].train_id;
        int32_t retVal = spi_send_config_to_fpga(FRAME_TYPE_ETH, entries[i].port_num, 0, &feth_config, &feth_config_bak, sizeof(spi_feth_cfg_t));
        if (UDMA_SOK != retVal)
        {
            spi_cfg_status_monitor.feth_err_port_bit |= (1 << entries[i].port_num);
            DebugP_log("[R1][Error] send f-eth port:%d init failed!!\r\n", entries[i].port_num + 1);
        }
        else
        {
            spi_cfg_status_monitor.feth_ok_count++;
            DebugP_log("[R1][Success] send f-eth port:%d init OK!!\r\n", entries[i].port_num + 1);
        }
    }
}

/**
 * @brief 发送内网百兆网口配置（Cfg_type=0x41）
 */
static void spi_send_feth_lan_config(uint8_t train_id, uint16_t forcelink_mode)
{
    spi_feth_cfg_t feth_config     = {0};
    spi_feth_cfg_t feth_config_bak = {0};
    feth_config.train_id           = train_id;
    feth_config.forcelink_mode     = forcelink_mode;

    int32_t retVal = spi_send_config_to_fpga(FRAME_TYPE_LAN, NON_PORT_PORT_NR, NON_PORT_SLOT_NR, &feth_config, &feth_config_bak, sizeof(spi_feth_cfg_t));
    if (UDMA_SOK != retVal)
    {
        spi_cfg_status_monitor.feth_lan_cfg_status = 0;
        DebugP_log("[R1][Error] send lan f-eth init failed!!\r\n");
    }
    else
    {
        spi_cfg_status_monitor.feth_lan_cfg_status = 1;
        DebugP_log("[R1][Success] send lan f-eth init OK!!\r\n");
    }
}

/**
 * @brief 发送千兆光网口配置（Cfg_type=0x03）
 */
static void spi_send_geth_config(const geth_cfg_entry_t *entries, uint8_t count, uint8_t train_id, uint16_t forcelink_mode)
{
    spi_geth_cfg_t geth_config     = {0};
    extern spi_geth_cfg_t geth_config_bak[ETH_SFP_CFG_PORT_NUM];
    geth_config.train_id           = train_id;
    spi_cfg_status_monitor.geth_cfg_num = count;

    uint8_t i;
    for (i = 0; i < count; i++)
    {
        geth_config.commdis = entries[i].commdis;
        geth_config.max_timeout = entries[i].max_timeout;
        geth_config.comm_t_set = entries[i].comm_t_set;
        geth_config.monitor_mode = entries[i].monitor_mode;
        geth_config.Monitor_Samp_Slow_Mode = entries[i].Monitor_Samp_Slow_Mode;
        geth_config.Monitor_Samp_Slow_Point = entries[i].Monitor_Samp_Slow_Point;
        int32_t retVal = spi_send_config_to_fpga(FRAME_TYPE_GETH, entries[i].port_num, 0, &geth_config, &geth_config_bak[i], sizeof(spi_geth_cfg_t));
        if (UDMA_SOK != retVal)
        {
            spi_cfg_status_monitor.geth_err_port_bit |= (1 << entries[i].port_num);
            DebugP_log("[R1][Error] send g-eth port:%d init failed!!\r\n", entries[i].port_num + 1);
        }
        else
        {
            spi_cfg_status_monitor.geth_ok_count++;
            DebugP_log("[R1][Success] send g-eth port:%d monitor mode:%d, monitor samp slow:0x%X, monitor samp slow point:%d init OK!!\r\n", entries[i].port_num + 1, geth_config_bak[i].monitor_mode, geth_config_bak[i].Monitor_Samp_Slow_Mode,geth_config_bak[i].Monitor_Samp_Slow_Point);
        }
    }
}

/**
 * @brief 发送AURORA接口配置（Cfg_type=0x05）
 */
static void spi_send_aurora_config(const aurora_cfg_entry_t *entries, uint8_t count, uint8_t train_id)
{
    spi_aurora_cfg_t aurora_config     = {0};
    spi_aurora_cfg_t aurora_config_bak = {0};
    aurora_config.train_id             = train_id;
    spi_cfg_status_monitor.aurora_cfg_num = count;

    uint8_t i;
    for (i = 0; i < count; i++)
    {
        aurora_config.monitor_mode = entries[i].monitor_mode;
        aurora_config.Monitor_Samp_Slow_Mode = entries[i].Monitor_Samp_Slow_Mode;
        aurora_config.Monitor_Samp_Slow_Point = entries[i].Monitor_Samp_Slow_Point;
        int32_t retVal = spi_send_config_to_fpga(FRAME_TYPE_AURORA, entries[i].port_num, 0, &aurora_config, &aurora_config_bak, sizeof(spi_aurora_cfg_t));
        if (UDMA_SOK != retVal)
        {
            spi_cfg_status_monitor.aurora_err_port_bit |= (1 << entries[i].port_num);
            DebugP_log("[R1][Error] send aurora port:%d init failed!!\r\n", entries[i].port_num);
        }
        else
        {
            spi_cfg_status_monitor.aurora_ok_count++;
            DebugP_log("[R1][Success] send aurora port:%d init OK!!\r\n", entries[i].port_num);
        }
    }

}

/**
 * @brief 发送网络风暴抑制配置（Cfg_type=0x05）
 */
static void spi_send_net_storm_filter_config(void)
{
    int32_t retVal = spi_cfg_net_storm_filter(&spi_net_storm_filter_cfg, &spi_net_storm_filter_cfg_bak);
    if (UDMA_SOK != retVal)
    {
        spi_cfg_status_monitor.netstorm_cfg_status = 0;
        DebugP_log("[R1][Error] send net storm_filter init failed!!\r\n");
    }
    else
    {
        spi_cfg_status_monitor.netstorm_cfg_status = 1;
        DebugP_log("[R1][Success] send net storm_filter init OK!!\r\n");
    }
}

/**
 * @brief 计算数据的16位加和校验
 * @param data 数据指针
 * @param length 数据长度（字节数）
 * @return 16位校验和
 */
static uint16_t spi_calc_cfg_checksum(const uint16_t *data, uint32_t length)
{
    uint16_t sum        = 0;
    uint16_t word_count = length / 2;

    // 长度必须是双字节的整数倍
    if (length % 2)
    {
        DebugP_log("[Error] spi_calc_cfg_checksum: length must be even\n");
        return 0;
    }

    for (uint16_t i = 0; i < word_count; i++)
    {
        sum += data[i];
    }

    return (uint16_t)sum;
}

static void spi_send_data(uint8_t *data, uint32_t length)
{
    int32_t           transferOK;
    MCSPI_Transaction spiTransaction;

    /* Initiate transfer */
    MCSPI_Transaction_init(&spiTransaction);
    spiTransaction.channel   = gConfigMcspi0ChCfg[0].chNum;
    spiTransaction.dataSize  = 16;    // MCSPI 数据帧大小（以位为单位）
    spiTransaction.csDisable = true;  // 传输结束后取消片选
    spiTransaction.count     = length / (spiTransaction.dataSize / 8);
    spiTransaction.txBuf     = (void *)data;
    spiTransaction.rxBuf     = NULL;
    spiTransaction.args      = NULL;

    transferOK = MCSPI_transfer(gMcspiHandle[CONFIG_MCSPI0], &spiTransaction);
    if ((SystemP_SUCCESS != transferOK) ||
        (MCSPI_TRANSFER_COMPLETED != spiTransaction.status))
    {
        DebugP_assert(FALSE); /* MCSPI transfer failed!! */
    }
}

static void spi_recv_data(uint8_t *recv_data, uint8_t *send_data, uint32_t length)
{
    int32_t           transferOK;
    MCSPI_Transaction spiTransaction;

    /* Initiate transfer */
    MCSPI_Transaction_init(&spiTransaction);
    spiTransaction.channel   = gConfigMcspi0ChCfg[0].chNum;
    spiTransaction.dataSize  = 16;    // MCSPI 数据帧大小（以位为单位）
    spiTransaction.csDisable = true;  // 传输结束后取消片选
    spiTransaction.count     = length / (spiTransaction.dataSize / 8);
    spiTransaction.txBuf     = send_data;
    spiTransaction.rxBuf     = recv_data;
    spiTransaction.args      = NULL;

    transferOK = MCSPI_transfer(gMcspiHandle[CONFIG_MCSPI0], &spiTransaction);
    if ((SystemP_SUCCESS != transferOK) ||
        (MCSPI_TRANSFER_COMPLETED != spiTransaction.status))
    {
        DebugP_assert(FALSE); /* MCSPI transfer failed!! */
    }
}

#ifndef CORE_R5F1
uint8_t spi_get_init_param_cfg_state(void)
{
    uint32_t sec_cnt = 0u;
    CacheP_inv(&spi_init_param_shm, sizeof(spi_init_param_t), CacheP_TYPE_ALL);
    while (spi_init_param_shm.cfg_state != INIT_PARAM_OK_VAL)
    {
        CacheP_inv(&spi_init_param_shm, sizeof(spi_init_param_t), CacheP_TYPE_ALL);
        ClockP_sleep(1);
        sec_cnt++;
        if (sec_cnt >= 10u)  // 超过10秒即认为配置异常情况
        {
            DebugP_log("[R%d][Error] read spi init param cfg timeout!!\n", getCoreNr());
            spi_init_param_private.ad_samp_ratio           = 100000;  // 100K
            spi_init_param_private.core0_samp_ratio        = 10;
            spi_init_param_private.core1_samp_ratio        = 10;
            spi_init_param_private.core2_samp_ratio        = 10;
            spi_init_param_private.core3_samp_ratio        = 10;
            spi_init_param_private.core0_main_intr_time    = 1000000 / (spi_init_param_private.ad_samp_ratio/spi_init_param_private.core0_samp_ratio);
            spi_init_param_private.core1_main_intr_time    = 1000000 / (spi_init_param_private.ad_samp_ratio/spi_init_param_private.core1_samp_ratio);
            spi_init_param_private.core2_main_intr_time    = 1000000 / (spi_init_param_private.ad_samp_ratio/spi_init_param_private.core2_samp_ratio);
            spi_init_param_private.core3_main_intr_time    = 1000000 / (spi_init_param_private.ad_samp_ratio/spi_init_param_private.core3_samp_ratio);
            spi_init_param_private.core0_swi_time_interval = 1;
            spi_init_param_private.core1_swi_time_interval = 1;
            spi_init_param_private.core2_swi_time_interval = 1;
            spi_init_param_private.core3_swi_time_interval = 1;
#ifdef CORE_R5F0
            spi_init_param_private.core_irq_num.r0 = 5;
#elif defined(CORE_R5F2)
            spi_init_param_private.core_irq_num.r2 = 7;
#elif defined(CORE_R5F3)
            spi_init_param_private.core_irq_num.r3 = 4;
#endif
            DebugP_log("[R%d][Error] Use backup spi init param cfg!!\n", getCoreNr());
            return 0;
        }
    }
    DebugP_log("[R%d][Success] read spi init param cfg OK!!\n", getCoreNr());
    memcpy(&spi_init_param_private, &spi_init_param_shm, sizeof(spi_init_param_t));
    CacheP_wb(&spi_init_param_private, sizeof(spi_init_param_t), CacheP_TYPE_ALL);

    return 1;
}

// 获取R1解析出的配置文件信息
uint8_t get_r1_cfg_info(void)
{
    uint32_t sec_cnt = 0u;
    CacheP_inv((uint8_t *)&r1_cfg_info_shm, sizeof(r1_cfg_info_shm), CacheP_TYPE_ALL);
    while ((r1_cfg_info_shm.flag & R1_CFG_PRASE_SFP_TYPE) != R1_CFG_PRASE_SFP_TYPE)
    {
        CacheP_inv((uint8_t *)&r1_cfg_info_shm, sizeof(r1_cfg_info_shm), CacheP_TYPE_ALL);
        ClockP_sleep(1);
        sec_cnt++;
        if (sec_cnt >= 10u)  // 超过10秒即认为配置异常情况
        {
            DebugP_log("[R%d][Error] get r1 cfg param timeout!!\n", getCoreNr());
            r1_cfg_info.sfp_type[0]  = ETH_SFP_METH_A_TYPE;
            r1_cfg_info.sfp_type[1]  = ETH_SFP_METH_A_TYPE;
            r1_cfg_info.sfp_type[2]  = ETH_SFP_METH_A_TYPE;
            r1_cfg_info.sfp_type[3]  = ETH_SFP_METH_A_TYPE;
            r1_cfg_info.sfp_type[4]  = ETH_SFP_GETH_SV_TYPE;
            r1_cfg_info.sfp_type[5]  = ETH_SFP_GETH_TYPE;
            r1_cfg_info.sfp_type[6]  = ETH_SFP_GETH_TYPE;
            r1_cfg_info.sfp_type[7]  = IRIGB_SFP_TYPE;
            r1_cfg_info.sfp_type[8]  = ETH_SFP_METH_TYPE;
            r1_cfg_info.sfp_type[9]  = ETH_SFP_METH_TYPE;
            r1_cfg_info.sfp_type[10] = ETH_SFP_METH_TYPE;
            r1_cfg_info.sfp_type[11] = ETH_SFP_METH_TYPE;
            r1_cfg_info.sfp_type[12] = FT3_SFP_S_S_TYPE;
            r1_cfg_info.sfp_type[13] = FT3_SFP_S_S_TYPE;
            r1_cfg_info.sfp_type[14] = FT3_SFP_R_R_TYPE;
            r1_cfg_info.sfp_type[15] = FT3_SFP_R_R_TYPE;
            DebugP_log("[R%d][Error] Use backup r1 cfg param!!\n", getCoreNr());
            return 0;
        }
    }
    DebugP_log("[R%d][Success] get r1 cfg param OK!!\n", getCoreNr());
    memcpy((uint8_t *)&r1_cfg_info, (uint8_t *)&r1_cfg_info_shm, sizeof(r1_cfg_info));
    CacheP_wb(&r1_cfg_info, sizeof(r1_cfg_info), CacheP_TYPE_ALL);

    return 1;
}
#endif