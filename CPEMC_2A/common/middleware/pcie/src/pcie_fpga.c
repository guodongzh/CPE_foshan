/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pcie_fpga.c
 *@author     wenjunf
 *@date       2025.03.17
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.17  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "pcie_fpga.h"
#include "enet_queue_manage_core0.h"
#include "gpio_intr.h"
#include "enet_queue_manage_othercore.h"
#include "can_ipc.h"
#include "net_storm_filter_cfg.h"
#include "fpga_monitor_info.h"
#include "spi_fpga.h"
#include "wdg_monitor.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/**
 * @brief PCIe内存映射区域，起始地址最低4KB对齐，若映射内存大小超过4KB，需要按实际映射的内存大小对齐
 */
uint8_t ib_space[IB_SPACE_SIZE] __attribute__((aligned(ALIGN_SIZE), section(".pcie_ib")));             // 16MB字节对齐
uint8_t ib_sram_space[IB_SRAM_SIZE] __attribute__((aligned(IB_SRAM_SIZE), section(".pcie_ib_sram")));  // 256KB字节对齐

sys_config_t sys_cfg __attribute__((aligned(UDMA_CACHELINE_ALIGNMENT)))     = {0};
sys_config_t sys_cfg_bak __attribute__((aligned(UDMA_CACHELINE_ALIGNMENT))) = {0};

static sys_cmd_queue_t g_sys_cmd_queue = {0};

slot_port_fast_state_monitor_t g_slot_port_fast_state_monitor = {0};

// CPU->FPGA
train_tx_t g_train_tx[10] = {
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 0,
        .car_num_s     = CAR_NUM,
        .car_num_b     = 0,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 128,
        .car_size_b    = 2048,
        .car_num_s     = CAR_NUM,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
    {
        .header        = NULL,
        .car_s         = {{NULL}},
        .car_b         = {{NULL}},
        .car_size_s    = 0,
        .car_size_b    = 2048,
        .car_num_s     = 0,
        .car_num_b     = CAR_NUM,
        .write_index_s = 0,
        .write_index_b = 0,
    },
};

// FPGA->CPU
train_rx_t g_train_rx[4] = {
    {
        .header   = NULL,
        .car0     = {NULL},
        .car1     = {NULL},
        .car_size = CAR_LEN_S,
        .car_num  = CAR_NUM,
    },
    {
        .header   = NULL,
        .car0     = {NULL},
        .car1     = {NULL},
        .car_size = CAR_LEN_S,
        .car_num  = CAR_NUM,
    },
    {
        .header   = NULL,
        .car0     = {NULL},
        .car1     = {NULL},
        .car_size = CAR_LEN_B,
        .car_num  = CAR_NUM,
    },
    {
        .header   = NULL,
        .car0     = {NULL},
        .car1     = {NULL},
        .car_size = CAR_LEN_B,
        .car_num  = CAR_NUM,
    },
};

pcie_fbk_ptr_t g_pcie_fbk_ptr = {0};
pcie_cmd_ptr_t g_pcie_cmd_ptr = {0};

extern uint32_t g_rx_irigb_train_header_vld;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static int                    memcmp_(const void *cs, const void *ct, size_t n);
static void                   parse_data_frame_by_type(uint8_t car_type, car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
static void                   handle_header_sum_error(uint8_t train_id);
static void                   handle_car_sum_error(uint8_t train_id, uint8_t car_type, uint32_t src_port);
void __attribute__((weak))    ft3_pcie_send_cfg(void);
void __attribute__((weak))    sw_pcie_send_cfg(void);
int32_t __attribute__((weak)) mu_resamp_cfg_apply(void);
int32_t __attribute__((weak)) mu_send_port_cfg_apply(void);
void __attribute__((weak))    mu_resamp_cfg_init(void);
void __attribute__((weak))    mu_send_port_cfg_init(void);
void __attribute__((weak))    parse_ad_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void __attribute__((weak))    parse_ft3_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void __attribute__((weak))    parse_geth_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void __attribute__((weak))    parse_feth_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void __attribute__((weak))    parse_aurora_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void __attribute__((weak))    parse_sw_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void __attribute__((weak))    handle_ad_header_sum_error(void);
void __attribute__((weak))    handle_ft3_header_sum_error(void);
void __attribute__((weak))    platform_comm_geth_handle_header_sum_error(void);
void __attribute__((weak))    platform_comm_feth_handle_header_sum_error(void);
void __attribute__((weak))    handle_aurora_header_sum_error(void);
void __attribute__((weak))    handle_sw_header_sum_error(void);
void __attribute__((weak))    handle_ad_car_sum_error(void);
void __attribute__((weak))    platform_comm_geth_handle_car_sum_error(uint32_t src_port);
void __attribute__((weak))    platform_comm_feth_handle_car_sum_error(uint32_t src_port);
void __attribute__((weak))    handle_aurora_car_sum_error(uint32_t src_port);
void __attribute__((weak))    handle_ft3_car_sum_error(uint32_t src_port);
void __attribute__((weak))    handle_sw_car_sum_error(void);
void __attribute__((weak))    pcie_set_squ_mod_cfg_2_syscfg(sys_config_t *p_sys_cfg);
void __attribute__((weak))    pcie_get_syscfg_2_squ_mod_cfg(sys_config_t *p_sys_cfg, uint32_t cfg_state);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void train_tx_irq_num_cfg(uint8_t exp_irq,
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
    sys_cfg.tx_car[0].irq_num = exp_irq;
    sys_cfg.tx_car[1].irq_num = fast1_irq;
    sys_cfg.tx_car[2].irq_num = fast2_irq;
    sys_cfg.tx_car[3].irq_num = fast3_irq;
    sys_cfg.tx_car[4].irq_num = fast4_irq;
    sys_cfg.tx_car[5].irq_num = fast5_irq;
    sys_cfg.tx_car[6].irq_num = fast6_irq;
    sys_cfg.tx_car[7].irq_num = fast7_irq;
    sys_cfg.tx_car[8].irq_num = fast8_irq;
    sys_cfg.tx_car[9].irq_num = slow_irq;
}

void train_tx_xdma_time_cfg(uint16_t move_time1,
                            uint16_t move_time2,
                            uint16_t move_time3,
                            uint16_t move_time4,
                            uint16_t move_time5,
                            uint16_t move_time6,
                            uint16_t move_time7,
                            uint16_t move_time8,
                            uint16_t move_time9,
                            uint16_t move_time10)
{
    sys_cfg.tx_car[0].move_time = move_time1 * 125;
    sys_cfg.tx_car[1].move_time = move_time2 * 125;
    sys_cfg.tx_car[2].move_time = move_time3 * 125;
    sys_cfg.tx_car[3].move_time = move_time4 * 125;
    sys_cfg.tx_car[4].move_time = move_time5 * 125;
    sys_cfg.tx_car[5].move_time = move_time6 * 125;
    sys_cfg.tx_car[6].move_time = move_time7 * 125;
    sys_cfg.tx_car[7].move_time = move_time8 * 125;
    sys_cfg.tx_car[8].move_time = move_time9 * 125;
    sys_cfg.tx_car[9].move_time = move_time10 * 125;
}

void train_rx_irq_cfg(uint8_t exp_irq, uint8_t fast_irq_s, uint8_t fast_irq_b, uint8_t slow_irq)
{
    sys_cfg.rx_car[0].irq_num = exp_irq;
    sys_cfg.rx_car[1].irq_num = fast_irq_s;
    sys_cfg.rx_car[2].irq_num = fast_irq_b;
    sys_cfg.rx_car[3].irq_num = slow_irq;
}

static uint32_t
pcie_cpu_to_fpga_addr_init(train_car_info_t *tx_car, train_tx_t *train_tx, uint32_t train_num, uint32_t base_addr)
{
    uint32_t base_addr1, base_addr2;
    uint32_t scar_len, bcar_len, header_len;

    if (tx_car == NULL || train_tx == NULL)
        return 0;

    for (int i = 0; i < train_num; ++i)
    {
        scar_len              = train_tx[i].car_num_s * train_tx[i].car_size_s;
        bcar_len              = train_tx[i].car_num_b * train_tx[i].car_size_b;
        tx_car[i].header_addr = base_addr;

        /* get ram addr */
        train_tx[i].header = (train_header_tx_t *)(base_addr);
        if (train_tx[i].car_num_s != 0)
        {
            header_len = 0;

            /* get pcie addr*/
            tx_car[i].car_addr_s0 = base_addr + TRAIN_HEADER_LEN;
            tx_car[i].car_addr_s1 = base_addr + TRAIN_HEADER_LEN + scar_len;

            /* update pcie base addr*/
            base_addr = tx_car[i].car_addr_s1 + scar_len;

            /* update ram base addr*/
            base_addr1 = tx_car[i].car_addr_s0;
            base_addr2 = tx_car[i].car_addr_s1;

            /* get ram addr*/
            for (int j = 0; j < train_tx[i].car_num_s; ++j)
            {
                train_tx[i].car_s[0][j] = (car_tx_t *)(base_addr1 + (train_tx[i].car_size_s * j));
                train_tx[i].car_s[1][j] = (car_tx_t *)(base_addr2 + (train_tx[i].car_size_s * j));
            }
        }
        else
        {
            header_len            = TRAIN_HEADER_LEN;
            tx_car[i].car_addr_s0 = 0;
            tx_car[i].car_addr_s1 = 0;
        }

        if (train_tx[i].car_num_b != 0)
        {
            /* get sys cfg addr*/
            tx_car[i].car_addr_b0 = base_addr + header_len;
            tx_car[i].car_addr_b1 = base_addr + header_len + bcar_len;

            /* update pcie base addr*/
            base_addr = tx_car[i].car_addr_b1 + bcar_len;

            /* update ram base addr*/
            base_addr1 = tx_car[i].car_addr_b0;
            base_addr2 = tx_car[i].car_addr_b1;

            /* get ram addr*/
            for (int j = 0; j < train_tx[i].car_num_b; ++j)
            {
                train_tx[i].car_b[0][j] = (car_tx_t *)(base_addr1 + (train_tx[i].car_size_b * j));
                train_tx[i].car_b[1][j] = (car_tx_t *)(base_addr2 + (train_tx[i].car_size_b * j));
            }
        }
        else
        {
            tx_car[i].car_addr_b0 = 0;
            tx_car[i].car_addr_b1 = 0;
        }
    }
    return base_addr;
}

static uint32_t
pcie_fpga_to_cpu_addr_init(train_car_info_t *rx_car, train_rx_t *train_rx, uint32_t train_num, uint32_t base_addr)
{
    uint32_t base_addr1, base_addr2;
    uint32_t car_len;

    if (rx_car == NULL || train_rx == NULL)
        return 0;

    for (int i = 0; i < train_num; ++i)
    {
        car_len               = train_rx[i].car_size * train_rx[i].car_num;
        rx_car[i].header_addr = base_addr;

        /* get ram addr */
        train_rx[i].header = (train_header_rx_t *)(base_addr);
        if (train_rx[i].car_size == CAR_LEN_B)
        {
            rx_car[i].car_addr_s0 = 0;
            rx_car[i].car_addr_s1 = 0;
            rx_car[i].car_addr_b0 = base_addr + TRAIN_HEADER_LEN;
            rx_car[i].car_addr_b1 = base_addr + TRAIN_HEADER_LEN + car_len;

            /* update ram base addr*/
            base_addr1 = rx_car[i].car_addr_b0;
            base_addr2 = rx_car[i].car_addr_b1;
        }
        else
        {
            rx_car[i].car_addr_s0 = base_addr + TRAIN_HEADER_LEN;
            rx_car[i].car_addr_s1 = base_addr + TRAIN_HEADER_LEN + car_len;
            rx_car[i].car_addr_b0 = 0;
            rx_car[i].car_addr_b1 = 0;

            /* update ram base addr*/
            base_addr1 = rx_car[i].car_addr_s0;
            base_addr2 = rx_car[i].car_addr_s1;
        }

        /* update pcie base addr*/
        base_addr = rx_car[i].car_addr_b1 + rx_car[i].car_addr_s1 + car_len;

        for (int j = 0; j < train_rx[i].car_num; ++j)
        {
            train_rx[i].car0[j] = (car_rx_t *)(base_addr1 + (train_rx[i].car_size * j));
            train_rx[i].car1[j] = (car_rx_t *)(base_addr2 + (train_rx[i].car_size * j));
        }
    }
    return base_addr;
}

#ifdef CORE_R5F0
int pcie_recv_rx_fastb_train(uint32_t index_car_chk_status)
{
    register car_rx_t **car = NULL;
    //    register uint32_t  *sum_data  = NULL;
    register uint16_t length    = 0;
    train_rx_t       *train_cfg = &g_train_rx[2];
    int32_t           ret_val   = 0;
    uint32_t          valid_r5f_src_port = 0;

    car_ctrl_t enet_ctrl = {0};

    // 判断索引车的心跳计数g_train_rx[2].header->heart_beat_cnt是否不再变化（心跳计数每次会递增1）?
        // 判断索引车的心跳计数是否不再变化（心跳计数每次会递增1）?
    if (train_cfg->header->heart_beat_cnt == train_cfg->header_heart_beat_cnt_last)
    {
        // 心跳计数不再变化，说明索引车已停止心跳，设置故障标志
        train_cfg->heart_beat_sotp_errs++;
    }
    train_cfg->header_heart_beat_cnt_last = train_cfg->header->heart_beat_cnt;
    // TODO 当心跳heart_beat_cnt不变或car_num为0时直接退出
    if (train_cfg->header->effect_car_num_alarm == 1)
    {
        train_cfg->header->car_num = CAR_NUM;
        train_cfg->car_num_over_errs++;
    }

    // 比较索引车校验和
    /*check header is sum_data ok?*/
    if (index_car_chk_status)
    {
        // core1_can_tx_fifo_full     = train_cfg->header->can_txfifo_full;
        fpga_monitor_info_update(train_cfg->header);
        Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Index_train_OK_number++;  // Core0接收FPGA的索引车帧数
        if (train_cfg->header->car_num == 0)
        {
            return -3;
        }
        if (train_cfg->header->train_num == 1)  // 车次1
        {
            car = train_cfg->car0;
        }
        else
        {
            car = train_cfg->car1;
        }

        for (register uint32_t i = 0; i < train_cfg->header->car_num; ++i)
        {
            // cache_inv_com(car[i], train_cfg->car_size, CacheP_TYPE_ALL);
            cache_inv_com(car[i], CAR_HEADER_LEN, CacheP_TYPE_ALL);
            // sum_data = (uint32_t *)car[i];
            if (car[i]->length >= train_cfg->car_size || car[i]->length == 0)
            {
                ret_val = -5;
                train_cfg->car_len_errs++;
            }
            else
            {
                length                 = CAR_HEADER_LEN + CHECK_SUM_LEN + car[i]->length;
                register uint16_t diff = length % ALIGNED_SIZE;
                if (diff != 0)
                {
                    diff = ALIGNED_SIZE - diff;
                }
                uint8_t *base = (uint8_t *)(car[i]);
                base += CAR_HEADER_LEN;
                cache_inv_com(base, length + diff - CAR_HEADER_LEN, CacheP_TYPE_ALL);

                if (car[i]->port_type == FRAME_TYPE_LAN)  // 内网
                {
                    if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_port_lan_frame_cnt + 1))
                    {
                        train_cfg->eth_lan_lost_errs++;
                        Core_enet_queue_monitor_inf.Enet_rec_err_number++;
                        Core_enet_queue_monitor_inf.Enet_rec_err_location = 42;
                    }
                    train_cfg->pre_port_lan_frame_cnt = car[i]->port_frame_cnt;
                    Core_enet_queue_monitor_inf
                        .Enet_rec_FPGA_2_Core0_valid_Lan_Meth_Car_OK_number++;  // Core0接收FPGA的内网口100M以太网列车帧数
                    enet_ctrl.car[enet_ctrl.frame_cnt] = (uint8_t *)car[i];
                    enet_ctrl.frame_cnt++;
                }
                else if (car[i]->port_type == FRAME_TYPE_ETH)
                {
                    /* R5F0只接收G1.cfg中归属协议栈的百兆端口，Meth_PSCODE端口严格隔离。 */
                    valid_r5f_src_port = FALSE;
                    for (uint8_t cfg_pos = 0U; cfg_pos < app_port_cfg_table.r5f_feth_count; cfg_pos++)
                    {
                        if (app_port_cfg_table.r5f_feth_entries[cfg_pos].feth_src_port == car[i]->src_port)
                        {
                            valid_r5f_src_port = TRUE;
                            break;
                        }
                    }
                    if (valid_r5f_src_port && (car[i]->src_port % 2 == 1) && (car[i]->src_port <= 31))
                    {
                        if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_port_frame_cnt[car[i]->src_port / 2] + 1))
                        {
                            train_cfg->eth_lost_errs[car[i]->src_port / 2]++;
                            Core_enet_queue_monitor_inf.Enet_rec_err_number++;
                            Core_enet_queue_monitor_inf.Enet_rec_err_location = 44;
                        }
                        train_cfg->pre_port_frame_cnt[car[i]->src_port / 2] = car[i]->port_frame_cnt;
                        // 风暴信息
                        if (car[i]->net_storm_state != 0)
                        {                                                                                                                                 // 为网络风暴帧
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_number++;                                             // 风暴帧计数
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Enet_type                 = car[i]->eth_type;         // 报文类型
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Appid                     = car[i]->appid;            // 风暴Appid
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Enet_Port                 = car[i]->src_port;         // 风暴端口
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Enet_FPGA_net_storm_state = car[i]->net_storm_state;  // 风暴状态
                        }
                        else
                        {  // 正常帧
                            Core_enet_queue_monitor_inf
                                .Enet_rec_FPGA_2_Core0_valid_Meth_Car_OK_number++;  // Core0接收FPGA的面板100M以太网列车帧数
                        }
                        enet_ctrl.car[enet_ctrl.frame_cnt] = (uint8_t *)car[i];
                        enet_ctrl.frame_cnt++;
                    }
                }
            }
        }
        // 转发以太网报文
        for (register uint32_t i = 0; i < enet_ctrl.frame_cnt; ++i)
        {
            pcie_to_enet_rxque(enet_ctrl.car[i], i, enet_ctrl.frame_cnt);
        }

        return ret_val;
    }
    else
    {
        g_rx_irigb_train_header_vld = FALSE;
        // core1_can_tx_fifo_full     = 0xFF;  // 索引车加和错误时不发CAN
        train_cfg->sum_err_cnt_header++;
        return -2;
    }
}

void irigb_train_header_check(uint32_t *index_car_check_status)
{
    uint32_t *sum_data  = NULL;
    uint32_t  check_sum = 0;

    cache_inv_com(g_train_rx[2].header, 128, CacheP_TYPE_ALL);

    sum_data = (uint32_t *)g_train_rx[2].header;

    for (uint32_t i = 0; i < 31; ++i)
    {
        check_sum += sum_data[i];
    }

    /* check header checksum */
    if (check_sum == sum_data[31])
    {
        *index_car_check_status = TRUE;
    }
    else
    {
        *index_car_check_status = FALSE;
    }
}

int pcie_recv(train_rx_t *train_cfg, uint8_t train_id)
{
    register car_rx_t **car       = NULL;
    register uint32_t  *sum_data  = NULL;
    register uint32_t   check_sum = 0;
    register uint16_t   length    = 0;
    int32_t             ret_val   = 0;
    uint32_t            valid_r5f_src_port = FALSE;

    //    car_ctrl_t can_ctrl  = {0};
    car_ctrl_t enet_ctrl = {0};

    if (train_cfg == NULL)
        return -1;

    cache_inv_com(train_cfg->header, 128, CacheP_TYPE_ALL);
    // 判断索引车的心跳计数是否不再变化（心跳计数每次会递增1）?
    if (train_cfg->header->heart_beat_cnt == train_cfg->header_heart_beat_cnt_last)
    {
        // 心跳计数不再变化，说明索引车已停止心跳，设置故障标志
        train_cfg->heart_beat_sotp_errs++;
    }
    train_cfg->header_heart_beat_cnt_last = train_cfg->header->heart_beat_cnt;
    // TODO 当心跳heart_beat_cnt不变或car_num为0时直接退出
    sum_data = (uint32_t *)train_cfg->header;
    for (register int i = 0; i < 31; ++i)
    {
        check_sum += sum_data[i];
    }
    // 比较索引车校验和
    /*check header is sum_data ok?*/
    if (check_sum == sum_data[31])
    {
        if (train_id == 2)
        {
            g_rx_irigb_train_header_vld = TRUE;
            fpga_monitor_info_update(train_cfg->header);
        }
        Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Index_train_OK_number++;  // Core0接收FPGA的索引车帧数
        if (train_cfg->header->car_num == 0)
        {
            return -3;
        }
        if (train_cfg->header->effect_car_num_alarm == 1)
        {
            train_cfg->header->car_num = CAR_NUM;
            train_cfg->car_num_over_errs++;
        }
        if (train_cfg->header->train_num == 1)  // 车次1
        {
            car = train_cfg->car0;
        }
        else
        {
            car = train_cfg->car1;
        }

        for (register uint32_t i = 0; i < train_cfg->header->car_num; ++i)
        {
            // cache_inv_com(car[i], train_cfg->car_size, CacheP_TYPE_ALL);
            cache_inv_com(car[i], CAR_HEADER_LEN, CacheP_TYPE_ALL);
            sum_data = (uint32_t *)car[i];
            if (car[i]->length >= train_cfg->car_size || car[i]->length == 0)
            {
                ret_val = -5;
                train_cfg->car_len_errs++;
            }
            else
            {
                length                 = CAR_HEADER_LEN + CHECK_SUM_LEN + car[i]->length;
                register uint16_t diff = length % ALIGNED_SIZE;
                if (diff != 0)
                {
                    diff = ALIGNED_SIZE - diff;
                }
                uint8_t *base = (uint8_t *)(car[i]);
                base += CAR_HEADER_LEN;
                cache_inv_com(base, length + diff - CAR_HEADER_LEN, CacheP_TYPE_ALL);

                if (car[i]->port_type == FRAME_TYPE_LAN)  // 内网
                {
                    if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_port_lan_frame_cnt + 1))
                    {
                        train_cfg->eth_lan_lost_errs++;
                        Core_enet_queue_monitor_inf.Enet_rec_err_number++;
                        Core_enet_queue_monitor_inf.Enet_rec_err_location = 42;
                    }
                    train_cfg->pre_port_lan_frame_cnt = car[i]->port_frame_cnt;
                    Core_enet_queue_monitor_inf
                        .Enet_rec_FPGA_2_Core0_valid_Lan_Meth_Car_OK_number++;  // Core0接收FPGA的内网口100M以太网列车帧数
                    enet_ctrl.car[enet_ctrl.frame_cnt] = (uint8_t *)car[i];
                    enet_ctrl.frame_cnt++;
                }
                else if (car[i]->port_type == FRAME_TYPE_ETH)
                {
                    /* 通用接收路径同样只放行协议栈百兆口，禁止Meth_PSCODE报文进入R5F0网络队列。 */
                    valid_r5f_src_port = FALSE;
                    for (uint8_t cfg_pos = 0U; cfg_pos < app_port_cfg_table.r5f_feth_count; cfg_pos++)
                    {
                        if (app_port_cfg_table.r5f_feth_entries[cfg_pos].feth_src_port == car[i]->src_port)
                        {
                            valid_r5f_src_port = TRUE;
                            break;
                        }
                    }
                    if (valid_r5f_src_port && (car[i]->src_port % 2 == 1) && (car[i]->src_port <= 31))
                    {
                        if (car[i]->port_frame_cnt != (uint16_t)(train_cfg->pre_port_frame_cnt[car[i]->src_port / 2] + 1))
                        {
                            train_cfg->eth_lost_errs[car[i]->src_port / 2]++;
                            Core_enet_queue_monitor_inf.Enet_rec_err_number++;
                            Core_enet_queue_monitor_inf.Enet_rec_err_location = 44;
                        }
                        train_cfg->pre_port_frame_cnt[car[i]->src_port / 2] = car[i]->port_frame_cnt;
                        // 风暴信息
                        if (car[i]->net_storm_state != 0)
                        {                                                                                                                                 // 为网络风暴帧
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_number++;                                             // 风暴帧计数
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Enet_type                 = car[i]->eth_type;         // 报文类型
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Appid                     = car[i]->appid;            // 风暴Appid
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Enet_Port                 = car[i]->src_port;         // 风暴端口
                            Core_enet_queue_monitor_inf.Enet_rec_FPGA_2_Core0_Meth_Car_OK_Net_Storm_Enet_FPGA_net_storm_state = car[i]->net_storm_state;  // 风暴状态
                        }
                        else
                        {  // 正常帧
                            Core_enet_queue_monitor_inf
                                .Enet_rec_FPGA_2_Core0_valid_Meth_Car_OK_number++;  // Core0接收FPGA的面板100M以太网列车帧数
                        }
                        enet_ctrl.car[enet_ctrl.frame_cnt] = (uint8_t *)car[i];
                        enet_ctrl.frame_cnt++;
                    }
                }
            }
        }
        // 转发以太网报文
        for (register uint32_t i = 0; i < enet_ctrl.frame_cnt; ++i)
        {
            pcie_to_enet_rxque(enet_ctrl.car[i], i, enet_ctrl.frame_cnt);
        }

        return ret_val;
    }
    else
    {
        if (train_id == 2)
        {
            g_rx_irigb_train_header_vld = FALSE;
        }
        train_cfg->sum_err_cnt_header++;
        return -2;
    }
}
#endif

#ifndef CORE_R5F0
int pcie_recv(train_rx_t *train_cfg, uint8_t train_id)
{
    register car_rx_t **car       = NULL;
    register uint32_t  *sum_data  = NULL;
    register uint32_t   check_sum = 0;
    register uint16_t   length    = 0;
#ifdef CORE_R5F1
    car_ctrl_t can_ctrl = {0};
#endif
    if (train_cfg == NULL)
        return -1;

    cache_inv_com(train_cfg->header, 128, CacheP_TYPE_ALL);
    // 判断索引车的心跳计数是否不再变化（心跳计数每次会递增1）?
    if (train_cfg->header->heart_beat_cnt == train_cfg->header_heart_beat_cnt_last)
    {
        // 心跳计数不再变化，说明索引车已停止心跳，设置故障标志
        train_cfg->heart_beat_sotp_errs++;
    }
    train_cfg->header_heart_beat_cnt_last = train_cfg->header->heart_beat_cnt;
    sum_data = (uint32_t *)train_cfg->header;
    for (register uint32_t i = 0; i < 31; ++i)
    {
        check_sum += sum_data[i];
    }
    /* check header is sum_data ok? */
    if (check_sum == sum_data[31])
    {
#ifdef CORE_R5F1
        if (train_id == 0)
        {
            core1_can_tx_fifo_full = train_cfg->header->can_txfifo_full;
        }
#endif
        if (train_cfg->header->car_num == 0)
        {
            return 0;
        }
        if (train_cfg->header->effect_car_num_alarm == 1)
        {
            train_cfg->header->car_num = CAR_NUM;
            train_cfg->car_num_over_errs++;
        }
        // FPGA核电压告警
        if (train_cfg->header->vcc_flt_real == 1)
        {
            train_cfg->fpga_core_vcc_alarm_errs++;
        }
        // 存储槽位1端口快速通信状态solt1_port_fast_state
        train_cfg->solt1_port_fast_state.value_64 = train_cfg->header->solt1_port_state;
        if (train_cfg->header->train_num == 1)  // 车次1
        {
            car = train_cfg->car0;
        }
        else
        {
            car = train_cfg->car1;
        }

        for (register uint32_t i = 0; i < train_cfg->header->car_num; ++i)
        {
            //          cache_inv_com(car[i], train_cfg->car_size, CacheP_TYPE_ALL);
            cache_inv_com(car[i], CAR_HEADER_LEN, CacheP_TYPE_ALL);
            /*align 16 bytes*/
            sum_data = (uint32_t *)car[i];
            if (car[i]->length >= train_cfg->car_size || car[i]->length == 0)
            {
                train_cfg->car_len_errs++;
                continue;
            }
            else
            {
                length                 = CAR_HEADER_LEN + 4 + car[i]->length;
                register uint16_t diff = length % ALIGNED_SIZE;
                if (diff != 0)
                {
                    diff = ALIGNED_SIZE - diff;
                }
                uint8_t *base = (uint8_t *)(car[i]);
                base += CAR_HEADER_LEN;
                cache_inv_com(base, length + diff - CAR_HEADER_LEN, CacheP_TYPE_ALL);
                length = ((length + diff) / 4) - 1;  // 计算车厢加和校验的长度
            }

            /*check car calc check sum*/
            check_sum = 0;
            for (register uint32_t j = 0; j < length; ++j)
            {
                check_sum += sum_data[j];
            }
            /* check car calc check sum */
            if (check_sum == sum_data[length])
            {
#ifdef CORE_R5F1
                if (car[i]->port_type == FRAME_TYPE_CAN)
                {
                    uint32_t can_efid_temp = ((each_can_report_t *)&car[i]->payload)->can_efid;
                    // 必须为扩展帧，数据帧才为有效can帧
                    if ((car[i]->src_port <= CAN_NUM - 1) && ((can_efid_temp >> 19) & 0x1) &&
                        (!(can_efid_temp & 0x1)))
                    {
                        Core_Can_queue_monitor_inf.Can_rec_Pcie_2_Core1_number[car[i]->src_port]++;  // Core1接收FPGA的can报文帧数
                        can_ctrl.car[can_ctrl.frame_cnt] = (uint8_t *)car[i];
                        can_ctrl.frame_cnt++;
                    }
                    else
                    {
                        train_cfg->can_port_errs++;
                    }
                }
                else
                {
                    parse_data_frame_by_type(car[i]->port_type, car, train_cfg, i);
                }
#else
                parse_data_frame_by_type(car[i]->port_type, car, train_cfg, i);
#endif
            }
            else
            {
                // 车厢数据加和校验错误
                handle_car_sum_error(train_id, car[i]->port_type, car[i]->src_port);
                train_cfg->sum_err_cnt_car++;
            }
        }
#ifdef CORE_R5F1
        // // 转发can网报文
        for (register uint32_t i = 0; i < can_ctrl.frame_cnt; ++i)
        {
            pcie_to_can_rxque(can_ctrl.car[i], i, can_ctrl.frame_cnt);
        }
#endif
        return 0;
    }
    else
    {
        // 索引车加和校验错误
        if (train_id == 0)
        {
#ifdef CORE_R5F1
            core1_can_tx_fifo_full = 0xFF;  // 索引车加和错误时不发CAN
#endif
        }
        handle_header_sum_error(train_id);
        train_cfg->sum_err_cnt_header++;
        return -1;
    }
}

/**
 * @brief 解析不同类型的数据帧
 * @param car_type 车厢端口类型
 * @param car 车厢数据指针数组
 * @param train_cfg 列车配置指针
 * @param i 当前处理的车厢索引
 */
static void parse_data_frame_by_type(uint8_t car_type, car_rx_t **car, train_rx_t *train_cfg, uint32_t i)
{
    switch (car_type)
    {
    case FRAME_TYPE_AD:
        parse_ad_data_frame(car, train_cfg, i);
        break;
    case FRAME_TYPE_SW:
        parse_sw_data_frame(car, train_cfg, i);
        break;
    case FRAME_TYPE_FT3:
        parse_ft3_data_frame(car, train_cfg, i);
        break;
    case FRAME_TYPE_GETH:
        parse_geth_data_frame(car, train_cfg, i);
        break;
    case FRAME_TYPE_ETH:
        /* 百兆报文仅由Meth_PSCODE私有端口表筛选后提供给R5F2可视化算法块。 */
        parse_feth_data_frame(car, train_cfg, i);
        break;
    case FRAME_TYPE_AURORA:
        parse_aurora_data_frame(car, train_cfg, i);
        break;
    }
}

/**
 * @brief 处理索引车加和校验错误
 * @param train_id 列车ID
 * @param train_cfg 列车配置指针
 */
static void handle_header_sum_error(uint8_t train_id)
{
    switch (train_id)
    {
    case 0:  // ad
        handle_ad_header_sum_error();
        break;
    case 1:  // ft3
        handle_ft3_header_sum_error();
        break;
    case 2:  // 脉冲箱、千兆网口
        platform_comm_geth_handle_header_sum_error();
        platform_comm_feth_handle_header_sum_error();
        handle_sw_header_sum_error();
        handle_aurora_header_sum_error();
        break;
    default:
        break;
    }
}

/**
 * @brief 车厢数据加和校验错误处理入口函数
 * @param train_id 列车ID
 * @param car_type 车厢类型
 * @param src_port 车厢号（仅在FT3类型时使用）
 */
static void handle_car_sum_error(uint8_t train_id, uint8_t car_type, uint32_t src_port)
{
    switch (train_id)
    {
    case 0:  // ad、快速保护数据
        if (car_type == FRAME_TYPE_AD)
        {
            handle_ad_car_sum_error();
        }
        else if (car_type == FRAME_TYPE_FT3)
        {
            handle_ft3_car_sum_error(src_port);
        }
        break;
    case 1:  // ft3
        handle_ft3_car_sum_error(src_port);
        break;
    case 2:  // sw、千兆网口
        if (car_type == FRAME_TYPE_GETH)
        {
            platform_comm_geth_handle_car_sum_error(src_port);
        }
        else if (car_type == FRAME_TYPE_SW)
        {
            handle_sw_car_sum_error();
        }
        else if (car_type == FRAME_TYPE_AURORA)
        {
            handle_aurora_car_sum_error(src_port);
        }
        else if (car_type == FRAME_TYPE_ETH)
        {
            platform_comm_feth_handle_car_sum_error(src_port);
        }
        break;
    default:
        break;
    }
}
#endif

/**
 * @brief
 */

int train_tx_get_buff(train_tx_t *tx_cfg, uint8_t car_type, car_tx_t **buff)
{
    if (tx_cfg == NULL)
        return -1;

    *buff = NULL;
    if (car_type == CAR_TYPE_S)
    {
        if (tx_cfg->write_index_s == tx_cfg->car_num_s)
            return -1;

        if (tx_cfg->header->train_num == 1)
            *buff = tx_cfg->car_s[1][tx_cfg->write_index_s];
        else
            *buff = tx_cfg->car_s[0][tx_cfg->write_index_s];
        tx_cfg->write_index_s++;
    }
    else
    {
        if (tx_cfg->write_index_b == tx_cfg->car_num_b)
            return -1;
        if (tx_cfg->header->train_num == 1)
            *buff = tx_cfg->car_b[1][tx_cfg->write_index_b];
        else
            *buff = tx_cfg->car_b[0][tx_cfg->write_index_b];
        tx_cfg->write_index_b++;
    }

    return 0;
}

int train_tx_update_header(train_tx_t *tx_cfg)
{
    if (tx_cfg == NULL)
        return -1;
    if (tx_cfg->header == NULL)
        return -1;

    tx_cfg->header->fream_head = CPU_TO_FPGA;
    tx_cfg->header->heart_beat_cnt += 1;
    tx_cfg->header->car_num_s = tx_cfg->write_index_s;
    tx_cfg->header->car_num_b = tx_cfg->write_index_b;
    tx_cfg->write_index_b     = 0;
    tx_cfg->write_index_s     = 0;

    if (tx_cfg->header->car_num_s != 0 || tx_cfg->header->car_num_b != 0)
    {
        // 当前周期若无车厢，则不切换车次
        if (tx_cfg->header->train_num == 0 || tx_cfg->header->train_num == 2)
        {
            tx_cfg->header->train_num = 1;
        }
        else
        {
            tx_cfg->header->train_num = 2;
        }
    }

    // set small car len and CacheP_wb small car data
    memset(tx_cfg->header->car_len_s, 0, sizeof(tx_cfg->header->car_len_s));
    for (int i = 0; i < tx_cfg->header->car_num_s; ++i)
    {
        tx_cfg->header->car_len_s[i] = tx_cfg->car_len_s[i];
        if (tx_cfg->header->train_num == 1)
        {
            cache_wb_com(tx_cfg->car_s[0][i], tx_cfg->car_len_s[i], CacheP_TYPE_ALL);
        }
        else
        {
            cache_wb_com(tx_cfg->car_s[1][i], tx_cfg->car_len_s[i], CacheP_TYPE_ALL);
        }
    }
    memset(tx_cfg->car_len_s, 0, sizeof(tx_cfg->car_len_s));

    // set big car len and CacheP_wb big car data
    memset(tx_cfg->header->car_len_b, 0, sizeof(tx_cfg->header->car_len_b));
    for (int i = 0; i < tx_cfg->header->car_num_b; ++i)
    {
        tx_cfg->header->car_len_b[i] = tx_cfg->car_len_b[i];
        if (tx_cfg->header->train_num == 1)
        {
            cache_wb_com(tx_cfg->car_b[0][i], tx_cfg->car_len_b[i], CacheP_TYPE_ALL);
        }
        else
        {
            cache_wb_com(tx_cfg->car_b[1][i], tx_cfg->car_len_b[i], CacheP_TYPE_ALL);
        }
    }
    memset(tx_cfg->car_len_b, 0, sizeof(tx_cfg->car_len_b));

    // calc header checksum
    uint32_t *sum_data  = (uint32_t *)tx_cfg->header;
    uint32_t  sum_check = 0;
    for (int i = 0; i < sizeof(train_header_tx_t) / 4 - 1; ++i)
    {
        sum_check += sum_data[i];
    }
    tx_cfg->header->check_sum = sum_check;

    // CacheP_wb header
    cache_wb_com(tx_cfg->header, sizeof(train_header_tx_t), CacheP_TYPE_ALL);

    return 0;
}

static void pcie_sys_cfg_print(void)
{
    // 打印发送列车的配置地址信息
    DebugP_log("[R%d][TX-Train] Exp_Car header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[0].header_addr,
               sys_cfg.tx_car[0].car_addr_s0,
               sys_cfg.tx_car[0].car_addr_s1);
    DebugP_log("[R%d][TX-Train] Fast_Car1 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[1].header_addr,
               sys_cfg.tx_car[1].car_addr_s0,
               sys_cfg.tx_car[1].car_addr_s1,
               sys_cfg.tx_car[1].car_addr_b0,
               sys_cfg.tx_car[1].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car2 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[2].header_addr,
               sys_cfg.tx_car[2].car_addr_s0,
               sys_cfg.tx_car[2].car_addr_s1,
               sys_cfg.tx_car[2].car_addr_b0,
               sys_cfg.tx_car[2].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car3 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[3].header_addr,
               sys_cfg.tx_car[3].car_addr_s0,
               sys_cfg.tx_car[3].car_addr_s1,
               sys_cfg.tx_car[3].car_addr_b0,
               sys_cfg.tx_car[3].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car4 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[4].header_addr,
               sys_cfg.tx_car[4].car_addr_s0,
               sys_cfg.tx_car[4].car_addr_s1,
               sys_cfg.tx_car[4].car_addr_b0,
               sys_cfg.tx_car[4].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car5 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[5].header_addr,
               sys_cfg.tx_car[5].car_addr_s0,
               sys_cfg.tx_car[5].car_addr_s1,
               sys_cfg.tx_car[5].car_addr_b0,
               sys_cfg.tx_car[5].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car6 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[6].header_addr,
               sys_cfg.tx_car[6].car_addr_s0,
               sys_cfg.tx_car[6].car_addr_s1,
               sys_cfg.tx_car[6].car_addr_b0,
               sys_cfg.tx_car[6].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car7 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[7].header_addr,
               sys_cfg.tx_car[7].car_addr_s0,
               sys_cfg.tx_car[7].car_addr_s1,
               sys_cfg.tx_car[7].car_addr_b0,
               sys_cfg.tx_car[7].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Fast_Car8 header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[8].header_addr,
               sys_cfg.tx_car[8].car_addr_s0,
               sys_cfg.tx_car[8].car_addr_s1,
               sys_cfg.tx_car[8].car_addr_b0,
               sys_cfg.tx_car[8].car_addr_b1);
    DebugP_log("[R%d][TX-Train] Slow_Car header_addr: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.tx_car[9].header_addr,
               sys_cfg.tx_car[9].car_addr_b0,
               sys_cfg.tx_car[9].car_addr_b1);
    // 分隔符
    DebugP_log("----------------------------------------------------------------------------------------------------\n");
    // 打印接收列车的配置地址信息
    DebugP_log("[R%d][RX-Train] Exp_Car header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X\n",
               getCoreNr(),
               sys_cfg.rx_car[0].header_addr,
               sys_cfg.rx_car[0].car_addr_s0,
               sys_cfg.rx_car[0].car_addr_s1);
    DebugP_log("[R%d][RX-Train] Fast_sCar header_addr: 0x%X, car_addr_s0: 0x%X, car_addr_s1: 0x%X\n",
               getCoreNr(),
               sys_cfg.rx_car[1].header_addr,
               sys_cfg.rx_car[1].car_addr_s0,
               sys_cfg.rx_car[1].car_addr_s1);
    DebugP_log("[R%d][RX-Train] Fast_bCar header_addr: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.rx_car[2].header_addr,
               sys_cfg.rx_car[2].car_addr_b0,
               sys_cfg.rx_car[2].car_addr_b1);
    DebugP_log("[R%d][RX-Train] Slow_Car header_addr: 0x%X, car_addr_b0: 0x%X, car_addr_b1: 0x%X\n",
               getCoreNr(),
               sys_cfg.rx_car[3].header_addr,
               sys_cfg.rx_car[3].car_addr_b0,
               sys_cfg.rx_car[3].car_addr_b1);
}

int32_t pcie_addr_init(void)
{
    uint32_t base_addr = 0;
    //   uint32_t base_addr1, base_addr2;

    base_addr = pcie_cpu_to_fpga_addr_init(
        &sys_cfg.tx_car[0], &g_train_tx[0], (sizeof(g_train_tx) / sizeof(train_tx_t) - 1), (uint32_t)ib_space);

    pcie_fpga_to_cpu_addr_init(
        &sys_cfg.rx_car[0], &g_train_rx[0], (sizeof(g_train_rx) / sizeof(train_rx_t) - 1), base_addr);

    base_addr = pcie_cpu_to_fpga_addr_init(
        &sys_cfg.tx_car[9], &g_train_tx[9], 1, (uint32_t)ib_sram_space);

    if (base_addr % 4096)  // 确保4K对齐
    {
        base_addr = (base_addr / 4096 + 1) * 4096;
    }
    pcie_fpga_to_cpu_addr_init(
        &sys_cfg.rx_car[3], &g_train_rx[3], 1, (uint32_t)base_addr);

    // 初始化下行发送车次号
    for (int i = 0; i < 10; ++i)
    {
        train_tx_t *tx_cfg        = &g_train_tx[i];
        tx_cfg->header->train_num = 1;
    }

#if defined(CORE_R5F2) || defined(CORE_R5F3)
    get_ft3_cfg_state();
#endif

#ifndef CORE_R5F1
    platform_comm_geth_share(1);
#endif
    return 0;
}

static int memcmp_(const void *cs, const void *ct, size_t n)
{
    if (n)
    {
        const unsigned char *mem1 = (unsigned char *)cs;
        const unsigned char *mem2 = (unsigned char *)ct;
        int                  cp1, cp2;

        while ((cp1 = *mem1++) == (cp2 = *mem2++) && --n)
            ;
        return cp1 - cp2;
    }
    return 0;
}

int32_t pcie_send_cfg_use_cpu(const void *cfg, void *cfg_bak, uint32_t pcie_addr, uint32_t len)
{
    uint8_t  status_mask = 0;
    uint32_t cmp_len     = 0;

    /* send cfg */
    cache_wb_com(cfg, len, CacheP_TYPE_ALLD);
    memcpy((uint32_t *)pcie_addr, cfg, len);

    ClockP_usleep(100);

    /* get cfg */
    memcpy(cfg_bak, (uint32_t *)pcie_addr, len);

    uint16_t frame_head = *(uint16_t *)cfg_bak;
    if (frame_head == FPGA_TO_CPU)
    {
        uint32_t *data;
        uint32_t  sum_check     = 0;
        data                    = (uint32_t *)cfg_bak;
        uint32_t *sum_check_bak = (uint32_t *)((uint8_t *)cfg_bak + len - 4);
        for (int i = 0; i < len / 4 - 1; ++i)
        {
            sum_check += data[i];
        }
        if (sum_check == *sum_check_bak)
        {
            status_mask |= (1 << 0);
            DebugP_log("recv cfg checksum ok!\r\n");
        }
        else
        {
            DebugP_log("recv cfg checksum error!\r\n");
        }
    }
    else
    {
        DebugP_log("[Error] cfg_bak frame_head:0x%X!!\r\n", frame_head);
    }

    // 不比较帧头与校验和
    if (pcie_addr == SYS_INIT_ADDR)
    {
        cmp_len = len - 18;
    }
    else
    {
        cmp_len = len - 6;
    }
    if (memcmp_((uint8_t *)cfg + 2, (uint8_t *)cfg_bak + 2, cmp_len) != 0)
    {
        DebugP_log("[Error] cfg and cfg_bak is not match!!\r\n");
        uint8_t *test_data     = (uint8_t *)cfg + 2;
        uint8_t *test_data_bak = (uint8_t *)cfg_bak + 2;
        for (int i = 0; i < (len - 6); ++i)
        {
            if (test_data[i] != test_data_bak[i])
            {
                DebugP_log(
                    "[Error] test_data[%d]:0x%X, test_data_bak[%d]:0x%X\r\n", i, test_data[i], i, test_data_bak[i]);
            }
        }
    }
    else
    {
        status_mask |= (1 << 1);
        DebugP_log("cfg and cfg_bak match!\r\n");
    }
    if (status_mask == 0x3)
    {
        return UDMA_SOK;
    }
    else
    {
        return UDMA_EFAIL;
    }
}

#ifdef CORE_R5F1
void ad_irq_ratio_config(uint32_t ad_samp_ratio,
                         uint32_t t_ratio_irq1,
                         uint32_t t_ratio_irq2,
                         uint32_t t_ratio_irq3,
                         uint32_t t_ratio_irq4)
{
    // AM6442只需配置5个中断即可
#if 1
    // @liuzhijia-irigb-debug
    sys_cfg.ad_samp_ratio          = ad_samp_ratio;
    sys_cfg.ratio_irq.t_ratio_irq1 = 1000u;  // 1ms
    sys_cfg.ratio_irq.t_ratio_irq2 = 1000u;  // 1ms
    sys_cfg.ratio_irq.t_ratio_irq3 = 1000u;  // 1ms
    sys_cfg.ratio_irq.t_ratio_irq4 = (1000000u / t_ratio_irq4);
    sys_cfg.ratio_irq.t_ratio_irq5 = (1000000u / t_ratio_irq1);
    sys_cfg.ratio_irq.t_ratio_irq6 = (1000000u / t_ratio_irq2);
    sys_cfg.ratio_irq.t_ratio_irq7 = (1000000u / t_ratio_irq3);
    sys_cfg.ratio_irq.t_ratio_irq8 = 1000u;  // 1ms

#else
    sys_cfg.tclk_det = TCLKDET_VAL;
    // fpga不使用cpu配置的ad采样率,而直接使用CPU的中断周期作为采样频率(在中断前30us启动采样)
    sys_cfg.ad_samp_ratio          = ad_samp_ratio * 125;
    sys_cfg.ratio_irq.t_ratio_irq1 = t_ratio_irq1 * 125u;
    sys_cfg.ratio_irq.t_ratio_irq2 = t_ratio_irq2 * 125u;
    sys_cfg.ratio_irq.t_ratio_irq3 = t_ratio_irq3 * 125u;
    sys_cfg.ratio_irq.t_ratio_irq4 = t_ratio_irq4 * 125u;
    sys_cfg.ratio_irq.t_ratio_irq5 = 12500u;
    sys_cfg.ratio_irq.t_ratio_irq6 = 12500u;
    sys_cfg.ratio_irq.t_ratio_irq7 = 12500u;
    sys_cfg.ratio_irq.t_ratio_irq8 = 12500u;
#endif
}
#endif

// 判空
static inline bool is_empty(sys_cmd_queue_t *q)
{
    return (q->rd_point == q->wr_point);
}

// 判满
static inline bool is_full(sys_cmd_queue_t *q)
{
    return ((q->wr_point + 1) & SYS_CMD_QUEUE_MASK) == q->rd_point;
}

static bool enqueue_sys_cmd(tx_syscmddata_t *data)
{
    sys_cmd_queue_t *q = &g_sys_cmd_queue;

    uint32_t wr   = q->wr_point;
    uint32_t next = (wr + 1) & SYS_CMD_QUEUE_MASK;

    // 队列满，丢弃
    if (next == q->rd_point)
    {
        return false;
    }

    // 先写数据
    q->buffer[wr] = *data;

    // 再更新写指针
    q->wr_point = next;

    return true;
}

#if 0
static bool enqueue_sys_cmd(tx_syscmddata_t *data)
{
    sys_cmd_queue_t *q = &g_sys_cmd_queue;

    uint32_t wr = q->wr_point;
    uint32_t next = (wr + 1) % SYS_CMD_QUEUE_SIZE;

    // 队列满：覆盖最旧（推进读指针）
    if (next == q->rd_point)
    {
        q->rd_point = (q->rd_point + 1) % SYS_CMD_QUEUE_SIZE;
    }

    // 写数据
    q->buffer[wr] = *data;

    // 更新写指针
    q->wr_point = next;

    return true;
}
#endif

static bool dequeue_sys_cmd(tx_syscmddata_t *data)
{
    sys_cmd_queue_t *q = &g_sys_cmd_queue;

    uint32_t rd = q->rd_point;

    // 队列空
    if (rd == q->wr_point)
    {
        return false;
    }

    // 先取数据
    *data = q->buffer[rd];

    // 再移动读指针
    q->rd_point = (rd + 1) & SYS_CMD_QUEUE_MASK;

    return true;
}

void intr_set_sys_cmd(train_tx_t *tx_cfg)
{
    tx_syscmddata_t app_cmd;
    if (dequeue_sys_cmd(&app_cmd))
    {
        memcpy(tx_cfg->header->cmd, &app_cmd, sizeof(tx_syscmddata_t));
    }
}

/**
 * @brief 设置列车6命令数据
 * @param cmd_data 指向命令数据结构体的指针
 * @param nCount 表示命令数据结构体的个数
 * @note 维护计数器（UpdataCnt）的唯一性，用于区分不同类型的命令，目前仅支持1个检修命令
 */
void app_set_sys_cmd_data(tx_syscmddata_t *cmd_data, uint32_t nCount)
{
    for (uint32_t i = 0; i < nCount; i++)
    {
        tx_syscmddata_t temp = cmd_data[i];

        // 底层维护计数器（静态自增）
        static uint16_t s_update_cnt_maint = 0;

        if (temp.CmdID == CMD_ID_MAINTENANCE)
        {
            temp.UpdataCnt = ++s_update_cnt_maint;
        }

        // 入队
        enqueue_sys_cmd(&temp);
    }
}

/**
 * @brief 设置列车6命令数据，支持不同CmdID的命令数据并行处理
 * @param cmd_data 指向命令数据结构体的指针
 * @param nCount 表示命令数据结构体的个数
 * @note 维护计数器（UpdataCnt）的唯一性，用于区分不同类型的命令
 */
void app_set_sys_cmd_data_compatiable(tx_syscmddata_t *cmd_data, uint32_t nCount)
{
    static uint16_t s_update_cnt[256] = {0};

    for (uint32_t i = 0; i < nCount; i++)
    {
        tx_syscmddata_t temp = cmd_data[i];

        uint8_t cmd = temp.CmdID;

        // 按CmdID独立递增
        temp.UpdataCnt = ++s_update_cnt[cmd];

        enqueue_sys_cmd(&temp);
    }
}
