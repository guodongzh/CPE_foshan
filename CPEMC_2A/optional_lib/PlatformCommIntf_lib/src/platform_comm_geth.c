/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_geth.c
 *@author     wenjunf
 *@date       2026.01.14
 *@brief      平台千兆接口公共层：按SFP_ID统一维护普通Geth收发车厢和诊断信息
 *@par        History
 *Date        Version   Author     Description
 *2026.01.14  1.0       wenjunf    初始版本
 *2026.07.09  1.1       wenjunf    按G1.cfg注册普通Geth口，排除Geth_SV口
 *2026.07.12  1.2       wenjunf    统一SFP_ID、发送bit、接收SrcPort的端口规则
 *2026.07.12  1.3       wenjunf    GETH发送改为算法块按需申请和提交
 ******************************************************************************/
#ifndef	WINNT
#include "platform_comm_geth.h"
#endif


comm_interface_share_t         comm_interface_share_shm __attribute__((section(".comm_interface_share_shm"))) = {0};
platform_geth_context_t s_geth_ctx;
platform_feth_context_t s_feth_ctx;
uint8_t                        geth_car_pos = 0;
sys_samp_info_t     g_sys_samp_info = {0};
spi_geth_cfg_t      geth_config_bak[ETH_SFP_CFG_PORT_NUM] = {0};

/**
 * @brief 判断SFP_ID是否落在G1.cfg可表达范围内。
 */
static inline bool platform_comm_geth_is_valid_sfp_id(uint8_t sfp_id)
{
    return ((sfp_id >= PLATFORM_COMM_GETH_MIN_SFP_ID) && (sfp_id <= PLATFORM_COMM_GETH_MAX_SFP_ID));
}

/**
 * @brief 千兆公共数组的存储位置。
 * @note  该位置固定为SFP_ID-1，不再使用"注册顺序index"，便于和G1.cfg、PSCODE参数对应。
 */
static inline uint8_t platform_comm_geth_table_pos(uint8_t sfp_id)
{
    return (uint8_t)(sfp_id - PLATFORM_COMM_GETH_MIN_SFP_ID);
}

/**
 * @brief 由FPGA上报SrcPort反推SFP_ID。
 * @note  CPE平台约定普通接收方向使用奇数SrcPort：SFP1->1，SFP2->3，依次类推。
 */
static uint8_t platform_comm_geth_sfp_id_from_rx_src_port(uint8_t src_port)
{
    if ((src_port >= PLATFORM_GETH_SRC_PORT_COUNT) || ((src_port % PLATFORM_COMM_GETH_PORTS_PER_SFP) == 0U))
    {
        return PLATFORM_GETH_INVALID_SFP_ID;
    }

    return (uint8_t)((src_port / PLATFORM_COMM_GETH_PORTS_PER_SFP) + PLATFORM_COMM_GETH_MIN_SFP_ID);
}

/**
 * @brief 获取已注册普通Geth口上下文。
 */
static platform_geth_sfp_context_t *platform_comm_geth_enabled_sfp(uint8_t sfp_id)
{
    if (!platform_comm_geth_is_valid_sfp_id(sfp_id) || !s_geth_ctx.sfp[sfp_id].enabled)
    {
        return NULL;
    }

    return &s_geth_ctx.sfp[sfp_id];
}

/**
 * @brief 获取R5F2私有表中已投入的Meth_PSCODE百兆端口。
 */
static platform_feth_sfp_context_t *platform_comm_feth_enabled_sfp(uint8_t sfp_id)
{
    if (!platform_comm_geth_is_valid_sfp_id(sfp_id) || !s_feth_ctx.sfp[sfp_id].enabled)
    {
        return NULL;
    }

    return &s_feth_ctx.sfp[sfp_id];
}

/**
 * @brief 从R5F1共享的G1.cfg解析结果重建R5F2私有百兆端口表。
 * @note  控制周期只访问本核私有表，不反复读取共享内存。
 */
static void platform_comm_feth_cfg_from_app_table(void)
{
    memset(&s_feth_ctx, 0, sizeof(s_feth_ctx));

#ifdef CORE_R5F2
    uint8_t cfg_count = app_port_cfg_table.pscode_feth_count;
    if (cfg_count > PLATFORM_COMM_GETH_MAX_SFP_ID)
    {
        cfg_count = PLATFORM_COMM_GETH_MAX_SFP_ID;
    }

    for (uint8_t cfg_pos = 0U; cfg_pos < cfg_count; cfg_pos++)
    {
        feth_cfg_entry_t *entry  = &app_port_cfg_table.pscode_feth_entries[cfg_pos];
        uint8_t           sfp_id = (uint8_t)((entry->feth_dst_port / PLATFORM_COMM_GETH_PORTS_PER_SFP) +
                                   PLATFORM_COMM_GETH_MIN_SFP_ID);

        /* 偶数DstPort和对应的奇数SrcPort必须同时匹配，异常配置不进入算法块。 */
        if (((entry->feth_dst_port % PLATFORM_COMM_GETH_PORTS_PER_SFP) != 0U) ||
            !platform_comm_geth_is_valid_sfp_id(sfp_id) ||
            (entry->feth_src_port != platform_comm_geth_rx_src_port_by_sfp_id(sfp_id)) ||
            s_feth_ctx.sfp[sfp_id].enabled)
        {
            DebugP_log("[R2][Warning] invalid Meth_PSCODE port config, SrcPort:%u DstPort:%u.\r\n",
                       entry->feth_src_port, entry->feth_dst_port);
            continue;
        }

        s_feth_ctx.sfp[sfp_id].enabled = true;
        s_feth_ctx.sfp[sfp_id].tx_bit  = entry->feth_dst_port;
        s_feth_ctx.enabled_sfp_id[s_feth_ctx.enabled_sfp_count] = sfp_id;
        s_feth_ctx.enabled_sfp_count++;
    }
#endif
}

/**
 * @brief 计算车厢总长度对齐后的长度。
 */
static uint16_t platform_comm_geth_aligned_car_len(uint16_t payload_len)
{
    uint16_t car_len = (uint16_t)(CAR_HEADER_LEN + CHECK_SUM_LEN + payload_len);
    uint16_t diff    = car_len % ALIGNED_SIZE;

    if (diff != 0U)
    {
        car_len = (uint16_t)(car_len + ALIGNED_SIZE - diff);
    }

    return car_len;
}

/**
 * @brief 填写普通Geth发送车厢校验和。
 */
static void platform_comm_geth_fill_tx_checksum(car_tx_t *tx_car, uint16_t aligned_car_len)
{
    uint32_t  check_sum      = 0U;
    uint32_t *sum_data       = (uint32_t *)tx_car;
    uint16_t  sum_word_count = (uint16_t)((aligned_car_len / sizeof(uint32_t)) - 1U);

    for (uint16_t word_pos = 0; word_pos < sum_word_count; word_pos++)
    {
        check_sum += sum_data[word_pos];
    }

    sum_data[sum_word_count] = check_sum;
}

void platform_comm_geth_cfg_reset(void)
{
    memset(&s_geth_ctx, 0, sizeof(s_geth_ctx));
    geth_car_pos = 0;

    g_pcie_fbk_ptr.geth_monitor_diag_info.data_valid = 0U;
}

int32_t platform_comm_geth_cfg_add(uint8_t sfp_id, uint8_t tx_bit)
{
    if (!platform_comm_geth_is_valid_sfp_id(sfp_id) ||
        (tx_bit != platform_comm_geth_tx_bit_by_sfp_id(sfp_id)) ||
        (s_geth_ctx.enabled_sfp_count >= PLATFORM_COMM_GETH_MAX_SFP_ID))
    {
        return -1;
    }

    platform_geth_sfp_context_t *sfp_ctx = &s_geth_ctx.sfp[sfp_id];
    if (sfp_ctx->enabled)
    {
        return -2;
    }

    /*
     * 本函数只注册普通Geth。Geth_SV由FPGA按合并单元SV功能直接发送，
     * 不允许进入PSCODE普通千兆算法块，避免CPU发送与FPGA发送抢同一端口。
     */
    sfp_ctx->enabled = true;
    sfp_ctx->tx_bit  = tx_bit;

    s_geth_ctx.enabled_sfp_id[s_geth_ctx.enabled_sfp_count] = sfp_id;
    s_geth_ctx.enabled_sfp_count++;
    return 0;
}

/**
 * @brief 清除GETH类型数据的有效标志位
 * @param 无
 * @return 无
 */
void platform_comm_geth_clear_data_valid_flag(void)
{
    for (uint8_t i = 0; i < PLATFORM_GETH_TABLE_SIZE; i++)
    {
        s_geth_ctx.sfp[i].rx_car = NULL;
        s_geth_ctx.sfp[i].tx_car = NULL;
        s_feth_ctx.sfp[i].rx_car = NULL;
        s_feth_ctx.sfp[i].rx_train_cfg = NULL;
        s_feth_ctx.sfp[i].tx_car = NULL;
    }
    g_pcie_fbk_ptr.geth_monitor_diag_info.data_valid = 0;
    geth_car_pos                                     = 0;

    for (uint8_t table_pos = 0U; table_pos < GETH_NUM; table_pos++)
    {
        g_pcie_fbk_ptr.feth_diag_info[table_pos].data_valid = 0U;
    }
}

void platform_comm_geth_spi_cfg(uint8_t sfp_num, geth_cfg_entry_t* geth_cfg_data)
{
    spi_app_cfg_table_t *app_cfg = &app_port_cfg_table;
    uint8_t tx_port_id = platform_comm_geth_tx_bit_by_sfp_id(sfp_num);

    for (uint8_t i = 0; i < app_cfg->geth_count; i++)
    {
        if (app_cfg->geth_entries[i].port_num == tx_port_id)
        {
            app_cfg->geth_entries[i].commdis.bits.unlock_com_err_dis = geth_cfg_data->commdis.bits.unlock_com_err_dis;
            app_cfg->geth_entries[i].max_timeout                     = geth_cfg_data->max_timeout;
            app_cfg->geth_entries[i].comm_t_set                      = geth_cfg_data->comm_t_set;
            app_cfg->geth_entries[i].monitor_mode                    = geth_cfg_data->monitor_mode;
            app_cfg->geth_entries[i].Monitor_Samp_Slow_Mode          = geth_cfg_data->Monitor_Samp_Slow_Mode;
            app_cfg->geth_entries[i].Monitor_Samp_Slow_Point         = geth_cfg_data->Monitor_Samp_Slow_Point;
            break;
        }
    }
}

spi_geth_cfg_t *platform_comm_geth_spi_get_cfg(uint8_t sfp_num)
{
    spi_app_cfg_table_t *app_cfg = &app_port_cfg_table;
    uint8_t tx_port_id = platform_comm_geth_tx_bit_by_sfp_id(sfp_num);

    for (uint8_t i = 0; i < app_cfg->geth_count; i++)
    {
        if ((app_cfg->geth_entries[i].port_num == tx_port_id) &&
            (!(spi_cfg_status_monitor.geth_err_port_bit & (0x01 << tx_port_id))))
        {
            return &geth_config_bak[i];
        }
    }
    return NULL;
}

int32_t platform_comm_geth_rxfifo_to_app(callback_recvfrom_geth pCallback, uint32_t nCount)
{
    if ((pCallback == NULL) || (nCount == 0U))
    {
        return -1;
    }

    const uint32_t max_count       = (nCount > geth_car_pos) ? geth_car_pos : nCount;
    int32_t        valid_frame_cnt = 0;

    for (uint32_t car_pos = 0; car_pos < max_count; car_pos++)
    {
        if (s_geth_ctx.monitor_car[car_pos] == NULL)
        {
            continue;
        }

        pCallback(s_geth_ctx.monitor_car[car_pos]);
        valid_frame_cnt++;
    }

    return valid_frame_cnt;
}

car_rx_t *platform_comm_geth_get_rx_car(uint8_t sfp_id, train_rx_t **train_cfg)
{
    platform_geth_sfp_context_t *sfp_ctx = platform_comm_geth_enabled_sfp(sfp_id);
    if (sfp_ctx == NULL)
    {
        if (train_cfg != NULL)
        {
            *train_cfg = NULL;
        }
        return NULL;
    }

    if (train_cfg != NULL)
    {
        *train_cfg = sfp_ctx->rx_train_cfg;
    }
    return sfp_ctx->rx_car;
}

diag_info_t *platform_comm_geth_get_diag_info(uint8_t sfp_id)
{
    platform_geth_sfp_context_t *sfp_ctx = platform_comm_geth_enabled_sfp(sfp_id);
    if (sfp_ctx == NULL)
    {
        return NULL;
    }

    uint8_t table_pos = platform_comm_geth_table_pos(sfp_id);

    return &g_pcie_fbk_ptr.geth_diag_info[table_pos];
}

void parse_geth_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t car_pos)
{
    uint32_t i;
    bool     valid_sv_src_port = FALSE;

    if ((car == NULL) || (car_pos >= CAR_NUM) || (car[car_pos] == NULL) || (train_cfg == NULL))
    {
        return;
    }

    car_rx_t *rx_car = car[car_pos];

    /*
     * 合并单元刻度校准继续使用完整千兆车厢回调，注意要区分普通Geth和Geth_SV，合并单元只处理Geth_SV。
     * PSCODE普通千兆算法块只读取下方接收SrcPort对应的普通Geth缓存。
     */
    if (geth_car_pos >= CAR_NUM)
    {
        geth_car_pos = 0;
    }

    for (i = 0; i < app_port_cfg_table.sv_geth_count; i++)
    {
        if (app_port_cfg_table.sv_geth_entries[i].sv_geth_src_port == rx_car->src_port)
        {
            valid_sv_src_port = TRUE;
            break;
        }
    }
    if (valid_sv_src_port)
    {
        s_geth_ctx.monitor_car[geth_car_pos] = (uint8_t *)&rx_car->fream_head;
        geth_car_pos++;
    }
    if (rx_car->src_slot != PLATFORM_COMM_GETH_SRC_SLOT)
    {
        return;
    }

    uint8_t                      sfp_id  = platform_comm_geth_sfp_id_from_rx_src_port(rx_car->src_port);
    platform_geth_sfp_context_t *sfp_ctx = platform_comm_geth_enabled_sfp(sfp_id);
    if (sfp_ctx == NULL)
    {
        return;
    }

    uint8_t      table_pos = platform_comm_geth_table_pos(sfp_id);
    diag_info_t *diag_info = &g_pcie_fbk_ptr.geth_diag_info[table_pos];

    diag_info->time_tag = rx_car->time_cnt;
    if (rx_car->port_frame_cnt != (uint16_t)(train_cfg->pre_geth_frame_cnt[table_pos] + 1U))
    {
        diag_info->lost_frm_cnt++;
        diag_info->data_valid = 0U;
    }
    else
    {
        sfp_ctx->rx_car       = rx_car;
        sfp_ctx->rx_train_cfg = train_cfg;
    }

    train_cfg->pre_geth_frame_cnt[table_pos] = rx_car->port_frame_cnt;
}

void platform_comm_geth_bind_tx_train(train_tx_t *tx_cfg, uint8_t tx_irq_num)
{
    s_geth_ctx.tx_train_cfg = tx_cfg;
    s_geth_ctx.tx_irq_num   = tx_irq_num;
}

car_tx_t *platform_comm_geth_get_tx_car(uint8_t sfp_id)
{
    platform_geth_sfp_context_t *sfp_ctx = platform_comm_geth_enabled_sfp(sfp_id);
    if ((sfp_ctx == NULL) || (s_geth_ctx.tx_train_cfg == NULL))
    {
        return NULL;
    }

    car_tx_t *tx_car = NULL;
    if ((train_tx_get_buff(s_geth_ctx.tx_train_cfg, CAR_TYPE_B, &tx_car) != 0) || (tx_car == NULL))
    {
        return NULL;
    }
    uint8_t tx_car_pos = (uint8_t)(s_geth_ctx.tx_train_cfg->write_index_b - 1U);

    sfp_ctx->tx_frame_cnt++;
    tx_car->fream_head         = CPU_TO_FPGA;
    tx_car->port_frame_cnt     = (uint16_t)sfp_ctx->tx_frame_cnt;
    tx_car->msg_type           = FRAME_TYPE_GETH;
    tx_car->send_mode1         = 0U;
    tx_car->send_mode2         = 0U;
    tx_car->length             = 0U;
    tx_car->solt1_port_bit_map = (uint32_t)(1UL << sfp_ctx->tx_bit);
    tx_car->solt2_port_bit_map = 0U;
    tx_car->solt3_port_bit_map = 0U;
    tx_car->solt4_port_bit_map = 0U;
    tx_car->irq_num            = s_geth_ctx.tx_irq_num;

    /* 记录本车厢在B类长度表中的位置，提交时同步回填car_len_b。 */
    sfp_ctx->tx_car     = tx_car;
    sfp_ctx->tx_car_pos = tx_car_pos;
    return tx_car;
}

int32_t platform_comm_geth_submit_tx_car(uint8_t sfp_id)
{
    platform_geth_sfp_context_t *sfp_ctx = platform_comm_geth_enabled_sfp(sfp_id);
    if ((sfp_ctx == NULL) || (s_geth_ctx.tx_train_cfg == NULL) || (sfp_ctx->tx_car == NULL))
    {
        return -1;
    }

    if (sfp_ctx->tx_car->length > (s_geth_ctx.tx_train_cfg->car_size_b - CAR_HEADER_LEN - CHECK_SUM_LEN))
    {
        return -2;
    }

    uint16_t aligned_car_len = platform_comm_geth_aligned_car_len(sfp_ctx->tx_car->length);

    s_geth_ctx.tx_train_cfg->car_len_b[sfp_ctx->tx_car_pos] = aligned_car_len;
    platform_comm_geth_fill_tx_checksum(sfp_ctx->tx_car, aligned_car_len);
    return 0;
}

void platform_comm_geth_handle_car_sum_error(uint32_t src_port)
{
    uint8_t                      sfp_id  = platform_comm_geth_sfp_id_from_rx_src_port((uint8_t)src_port);
    platform_geth_sfp_context_t *sfp_ctx = platform_comm_geth_enabled_sfp(sfp_id);
    if (sfp_ctx != NULL)
    {
        uint8_t table_pos = platform_comm_geth_table_pos(sfp_id);
        g_pcie_fbk_ptr.geth_diag_info[table_pos].car_sum_errs++;
        g_pcie_fbk_ptr.geth_diag_info[table_pos].data_valid = 0U;
    }

    g_pcie_fbk_ptr.geth_monitor_diag_info.car_sum_errs++;
    g_pcie_fbk_ptr.geth_monitor_diag_info.data_valid = 0U;
}

void platform_comm_geth_handle_header_sum_error(void)
{
    for (uint32_t order = 0; order < s_geth_ctx.enabled_sfp_count; order++)
    {
        uint8_t sfp_id    = s_geth_ctx.enabled_sfp_id[order];
        uint8_t table_pos = platform_comm_geth_table_pos(sfp_id);
        g_pcie_fbk_ptr.geth_diag_info[table_pos].head_sum_errs++;
        g_pcie_fbk_ptr.geth_diag_info[table_pos].data_valid = 0U;
    }

    g_pcie_fbk_ptr.geth_monitor_diag_info.head_sum_errs++;
    g_pcie_fbk_ptr.geth_monitor_diag_info.data_valid = 0U;
}

/**
 * @brief 此函数用于将合并单元采集的AD数据送到算法块
 *        取每周期最新的一帧数据
 * @param src_port 合并单元采集AD数据功能对应的端口号
 * @return 车厢指针，没有找到时返回NULL。
 */
uint8_t *platform_comm_geth_mu_ad(uint8_t src_port, uint32_t* hard_int_AD_samp_fre_coeff)
{
    if (geth_car_pos == 0)
    {
        return NULL;
    }

    for (int i = geth_car_pos - 1; i >= 0; i--)
    {
        if (((car_rx_t *)s_geth_ctx.monitor_car[i])->src_port == src_port)
        {
            *hard_int_AD_samp_fre_coeff = g_sys_samp_info.ad_samp_fre_coeff;
            return s_geth_ctx.monitor_car[i];
        }
    }

    return NULL;
}

/**
 * @brief 将千兆的注册信息共享
 * @param type 0:将信息共享出去
 *             1:得到共享信息
 * @return 1:成功 0:失败
 */
uint8_t platform_comm_geth_share(uint8_t type)
{
    if (type == 0)
    {
        comm_interface_share_shm.geth_register_ctrl.enabled_sfp_count = s_geth_ctx.enabled_sfp_count;
        memcpy(&comm_interface_share_shm.geth_register_ctrl.enabled_sfp_id, &s_geth_ctx.enabled_sfp_id, sizeof(comm_interface_share_shm.geth_register_ctrl.enabled_sfp_id));
        for (uint8_t i = 0; i < PLATFORM_GETH_TABLE_SIZE; i++)
        {
            comm_interface_share_shm.geth_register_ctrl.enabled[i] = s_geth_ctx.sfp[i].enabled;
            comm_interface_share_shm.geth_register_ctrl.tx_bit[i]  = s_geth_ctx.sfp[i].tx_bit;
        }
        memcpy(&comm_interface_share_shm.app_port_cfg_table, &app_port_cfg_table, sizeof(comm_interface_share_shm.app_port_cfg_table));
        memcpy(&comm_interface_share_shm.sys_samp_info, &g_sys_samp_info, sizeof(g_sys_samp_info));
        comm_interface_share_shm.share_flag = 0xAB;
        CacheP_wb(&comm_interface_share_shm, sizeof(comm_interface_share_shm), CacheP_TYPE_ALL);
        return 1;
    }
    else if (type == 1)
    {
        uint32_t sec_cnt = 0u;
        CacheP_inv(&comm_interface_share_shm, sizeof(comm_interface_share_shm), CacheP_TYPE_ALL);
        while (comm_interface_share_shm.share_flag != 0xAB)
        {
            CacheP_inv(&comm_interface_share_shm, sizeof(comm_interface_share_shm), CacheP_TYPE_ALL);
            ClockP_sleep(1);
            sec_cnt++;
            if (sec_cnt >= 5u)  // 超过5秒即认为配置异常情况
            {
                DebugP_log("[R%d][Error] get geth register info err!!\n", getCoreNr());
                memset(&comm_interface_share_shm, 0u, sizeof(comm_interface_share_shm));
                return 0;
            }
        }
        DebugP_log("[R%d][Success] get geth register info OK!!\n", getCoreNr());
        s_geth_ctx.enabled_sfp_count = comm_interface_share_shm.geth_register_ctrl.enabled_sfp_count;
        memcpy(&s_geth_ctx.enabled_sfp_id, &comm_interface_share_shm.geth_register_ctrl.enabled_sfp_id, sizeof(comm_interface_share_shm.geth_register_ctrl.enabled_sfp_id));
        for (uint8_t i = 0; i < PLATFORM_GETH_TABLE_SIZE; i++)
        {
            s_geth_ctx.sfp[i].enabled = comm_interface_share_shm.geth_register_ctrl.enabled[i];
            s_geth_ctx.sfp[i].tx_bit  = comm_interface_share_shm.geth_register_ctrl.tx_bit[i];
        }
        memcpy(&app_port_cfg_table, &comm_interface_share_shm.app_port_cfg_table, sizeof(comm_interface_share_shm.app_port_cfg_table));
        memcpy(&g_sys_samp_info, &comm_interface_share_shm.sys_samp_info, sizeof(g_sys_samp_info));
        platform_comm_feth_cfg_from_app_table();
        CacheP_wb(&s_geth_ctx, sizeof(s_geth_ctx), CacheP_TYPE_ALL);
        return 1;
    }

    /* 仅支持共享写入和读取两种操作，非法类型不执行共享内存访问。 */
    return 0;
}

/* R5F1发布SCADA配置，其他R核读取；读取只检查一次，不能阻塞GPIO初始化。 */
uint8_t platform_comm_geth_share_scada_rpmsg(uint8_t type, scada_rpmsg_share_cfg_t *cfg)
{
    if ((type == 0U) && (cfg != NULL))
    {
        comm_interface_share_shm.scada_rpmsg_cfg = *cfg;
        /* 就绪标志必须在整块配置复制完成后再置位，避免被输入结构中的0覆盖。 */
        comm_interface_share_shm.scada_rpmsg_cfg.config_ready = 0xABU;
        CacheP_wb(&comm_interface_share_shm.scada_rpmsg_cfg,
                  sizeof(comm_interface_share_shm.scada_rpmsg_cfg), CacheP_TYPE_ALL);
        return 1U;
    }

    if ((type == 1U) && (cfg != NULL))
    {
        CacheP_inv(&comm_interface_share_shm.scada_rpmsg_cfg,
                   sizeof(comm_interface_share_shm.scada_rpmsg_cfg), CacheP_TYPE_ALL);
        if (comm_interface_share_shm.scada_rpmsg_cfg.config_ready != 0xABU)
        {
            /* R1尚未发布配置时立即按关闭处理，不能延迟本核HW_Interrupt_Init。 */
            DebugP_log("[R%d][Error] get scada rpmsg cfg err!!\n", getCoreNr());
            return 0U;
        }
        *cfg = comm_interface_share_shm.scada_rpmsg_cfg;
        return 1U;
    }
    return 0U;
}

/* 各R核只更新自身状态字节，避免跨核写共享状态时相互覆盖。 */
void platform_comm_geth_update_scada_rpmsg_state(uint8_t state)
{
    uint32_t core_id = getCoreNr();

    if (core_id < 4U)
    {
        comm_interface_share_shm.scada_rpmsg_cfg.core_state[core_id] = state;
        CacheP_wb(&comm_interface_share_shm.scada_rpmsg_cfg.core_state[core_id],
                  sizeof(comm_interface_share_shm.scada_rpmsg_cfg.core_state[core_id]), CacheP_TYPE_ALL);
    }
}

car_tx_t *platform_comm_feth_get_tx_car(uint8_t sfp_id)
{
    platform_feth_sfp_context_t *sfp_ctx = platform_comm_feth_enabled_sfp(sfp_id);
    if ((sfp_ctx == NULL) || (s_feth_ctx.tx_train_cfg == NULL))
    {
        return NULL;
    }

    car_tx_t *tx_car = NULL;
    if ((train_tx_get_buff(s_feth_ctx.tx_train_cfg, CAR_TYPE_B, &tx_car) != 0) || (tx_car == NULL))
    {
        return NULL;
    }

    sfp_ctx->tx_frame_cnt++;
    tx_car->fream_head         = CPU_TO_FPGA;
    tx_car->port_frame_cnt     = (uint16_t)sfp_ctx->tx_frame_cnt;
    tx_car->msg_type           = FRAME_TYPE_ETH;
    tx_car->send_mode1         = 0U;
    tx_car->send_mode2         = 0U;
    tx_car->length             = 0U;
    tx_car->solt1_port_bit_map = (uint32_t)(1UL << sfp_ctx->tx_bit);
    tx_car->solt2_port_bit_map = 0U;
    tx_car->solt3_port_bit_map = 0U;
    tx_car->solt4_port_bit_map = 0U;
    tx_car->irq_num            = s_feth_ctx.tx_irq_num;

    sfp_ctx->tx_car     = tx_car;
    sfp_ctx->tx_car_pos = (uint8_t)(s_feth_ctx.tx_train_cfg->write_index_b - 1U);
    return tx_car;
}

void platform_comm_feth_bind_tx_train(train_tx_t *tx_cfg, uint8_t tx_irq_num)
{
    s_feth_ctx.tx_train_cfg = tx_cfg;
    s_feth_ctx.tx_irq_num   = tx_irq_num;
}

int32_t platform_comm_feth_submit_tx_car(uint8_t sfp_id)
{
    platform_feth_sfp_context_t *sfp_ctx = platform_comm_feth_enabled_sfp(sfp_id);
    if ((sfp_ctx == NULL) || (s_feth_ctx.tx_train_cfg == NULL) || (sfp_ctx->tx_car == NULL))
    {
        return -1;
    }

    if (sfp_ctx->tx_car->length > (s_feth_ctx.tx_train_cfg->car_size_b - CAR_HEADER_LEN - CHECK_SUM_LEN))
    {
        return -2;
    }

    uint16_t aligned_car_len = platform_comm_geth_aligned_car_len(sfp_ctx->tx_car->length);
    s_feth_ctx.tx_train_cfg->car_len_b[sfp_ctx->tx_car_pos] = aligned_car_len;
    platform_comm_geth_fill_tx_checksum(sfp_ctx->tx_car, aligned_car_len);
    return 0;
}

void parse_feth_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t car_pos)
{
    if ((car == NULL) || (car_pos >= CAR_NUM) || (car[car_pos] == NULL) || (train_cfg == NULL))
    {
        return;
    }

    car_rx_t *rx_car = car[car_pos];
    if (rx_car->src_slot != PLATFORM_COMM_GETH_SRC_SLOT)
    {
        return;
    }

    uint8_t                      sfp_id  = platform_comm_geth_sfp_id_from_rx_src_port(rx_car->src_port);
    platform_feth_sfp_context_t *sfp_ctx = platform_comm_feth_enabled_sfp(sfp_id);
    if (sfp_ctx == NULL)
    {
        return;
    }

    uint8_t      table_pos = platform_comm_geth_table_pos(sfp_id);
    diag_info_t *diag_info = &g_pcie_fbk_ptr.feth_diag_info[table_pos];
    uint16_t      expected_frame_cnt = (uint16_t)(train_cfg->pre_port_frame_cnt[table_pos] + 1U);

    diag_info->time_tag = rx_car->time_cnt;
    if (rx_car->port_frame_cnt != expected_frame_cnt)
    {
        diag_info->lost_frm_cnt++;
        diag_info->data_valid = 0U;
    }
    else
    {
        /* 同一端口单周期多帧时覆盖旧指针，算法块始终取得最后一帧有效数据。 */
        sfp_ctx->rx_car       = rx_car;
        sfp_ctx->rx_train_cfg = train_cfg;
    }
    train_cfg->pre_port_frame_cnt[table_pos] = rx_car->port_frame_cnt;
}

car_rx_t *platform_comm_feth_get_rx_car(uint8_t sfp_id, train_rx_t **train_cfg)
{
    platform_feth_sfp_context_t *sfp_ctx = platform_comm_feth_enabled_sfp(sfp_id);
    if (sfp_ctx == NULL)
    {
        if (train_cfg != NULL)
        {
            *train_cfg = NULL;
        }
        return NULL;
    }

    if (train_cfg != NULL)
    {
        *train_cfg = sfp_ctx->rx_train_cfg;
    }
    return sfp_ctx->rx_car;
}

void platform_comm_feth_handle_car_sum_error(uint32_t src_port)
{
    uint8_t                      sfp_id  = platform_comm_geth_sfp_id_from_rx_src_port((uint8_t)src_port);
    platform_feth_sfp_context_t *sfp_ctx = platform_comm_feth_enabled_sfp(sfp_id);
    if (sfp_ctx != NULL)
    {
        uint8_t table_pos = platform_comm_geth_table_pos(sfp_id);
        g_pcie_fbk_ptr.feth_diag_info[table_pos].car_sum_errs++;
        g_pcie_fbk_ptr.feth_diag_info[table_pos].data_valid = 0U;
        sfp_ctx->rx_car = NULL;
        sfp_ctx->rx_train_cfg = NULL;
    }
}

void platform_comm_feth_handle_header_sum_error(void)
{
    for (uint8_t order = 0U; order < s_feth_ctx.enabled_sfp_count; order++)
    {
        uint8_t sfp_id    = s_feth_ctx.enabled_sfp_id[order];
        uint8_t table_pos = platform_comm_geth_table_pos(sfp_id);
        g_pcie_fbk_ptr.feth_diag_info[table_pos].head_sum_errs++;
        g_pcie_fbk_ptr.feth_diag_info[table_pos].data_valid = 0U;
        s_feth_ctx.sfp[sfp_id].rx_car = NULL;
        s_feth_ctx.sfp[sfp_id].rx_train_cfg = NULL;
    }
}

diag_info_t *platform_comm_feth_diag_info(uint8_t sfp_id)
{
    if (platform_comm_feth_enabled_sfp(sfp_id) == NULL)
    {
        return NULL;
    }

    return &g_pcie_fbk_ptr.feth_diag_info[platform_comm_geth_table_pos(sfp_id)];
}

/* 统一发布/读取各核运行期开关；发布方为R5F1，读取方为其它R核。 */
uint8_t platform_comm_geth_share_runtime_switch(uint8_t type, core_runtime_switch_cfg_t *cfg)
{
    if ((cfg == NULL) || ((type != 0U) && (type != 1U)))
    {
        return 0U;
    }

    if (type == 0U)
    {
        comm_interface_share_shm.runtime_switch_cfg = *cfg;
        comm_interface_share_shm.runtime_switch_cfg.config_ready = 0xABU;
        CacheP_wb(&comm_interface_share_shm.runtime_switch_cfg,
                  sizeof(comm_interface_share_shm.runtime_switch_cfg), CacheP_TYPE_ALL);
    }
    else
    {
        CacheP_inv(&comm_interface_share_shm.runtime_switch_cfg,
                   sizeof(comm_interface_share_shm.runtime_switch_cfg), CacheP_TYPE_ALL);
        if (comm_interface_share_shm.runtime_switch_cfg.config_ready != 0xABU)
        {
            return 0U;
        }
        *cfg = comm_interface_share_shm.runtime_switch_cfg;
    }
    return 1U;
}