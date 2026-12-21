#include <stdio.h>
#include <string.h>
#include "must_all_include.h"
#ifndef	WINNT
#include "platform_comm_geth.h"
#include "eeprom_op.h"
#include "ipc_scada_rpmsg.h"
#endif

INIT_PARAM_TEMPLATE_STRUCT param_template;
extern sys_samp_info_t     g_sys_samp_info;

static void publish_scada_rpmsg_share_cfg(void);
static void publish_runtime_switch_cfg(void);

core_runtime_state_t g_core_runtime_state = {SWITCH_OFF, SWITCH_OFF, SWITCH_OFF};
#ifdef PSCODE_FUNC_RUN
static void init_core_runtime_state(void)
{
    g_core_runtime_state.pscode_func_run_enable = sharecfg_equ_func_define.Pscode_Func_Run;
    g_core_runtime_state.scada_rpmsg_ready_enable = Scada_RPMessage_InitByShareCfg();
}

/* 将SCADA RPMessage故障同时记入装置告警和调试工具“其它信息”。 */
static void report_scada_rpmsg_fault(uint8_t config_error, const int8 *detail)
{
    if (config_error != 0U)
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_SHARE_CFG_ERROR);
    }
    else
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_SCADA_RPMSG_ERROR);
    }
    input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG, (const int8 *)"SCADA RPMsg", (const int8 *)"A53 handshake", detail, 0U, 0U, 0U);
}
#endif

/* 将光口/网口/FT3配置下发FPGA失败(CPU按G1.cfg配置与FPGA实际不一致)同时记入
 * 装置告警第29行(宏28)和调试工具"其它出错信息"页。
 * 必须在spi_send_all_cfg()之后调用。
 * 上报采用"逐条定位"方式：每类配置每次只报第一条失败，三个字符串字段由
 * sprintf动态生成，用户可按字段2的条目名(如Eth_SFP_4/FT3Sub_1)直接到G1.cfg
 * 中搜索定位修改位置；改完重新烧录后，剩余失败会依次再报。
 * 逻辑按"遍历该类型配置条目→取第一个失败"实现，不依赖固定端口数量，
 * 后续扩充光口数量无需修改本函数。 */
static void report_sfp_cfg_fault_item(const char *block_name, const char *item_prefix,
                                      const char *fail_prefix, uint32_t sfp_idx, uint32_t cfg_num)
{
    int8 title_buf[24] = {0};
    int8 line1_buf[24] = {0};
    int8 line2_buf[24] = {0};

    /* 字段1：G1.cfg Eth_SFP_Cfg / G1.cfg MU_FT3Sub_Lib，指明配置文件名与结构块 */
    sprintf((char *)title_buf, "G1.cfg %s", block_name);
    /* 字段2：具体条目名，如 Eth_SFP_4 / FT3Sub_1，可在G1.cfg中直接搜索定位 */
    sprintf((char *)line1_buf, "%s_%u", item_prefix, (unsigned int)sfp_idx);
    /* 字段3：直观错误提示，如 port4 cfg fail / ch1 cfg fail */
    sprintf((char *)line2_buf, "%s%u cfg fail", fail_prefix, (unsigned int)sfp_idx);

    input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                              (const int8 *)title_buf,
                              (const int8 *)line1_buf,
                              (const int8 *)line2_buf,
                              (uint8)sfp_idx,   /* 参数1：失败端口/通道序号(1起) */
                              (uint8)cfg_num,   /* 参数2：该类本次下发配置总数 */
                              0U);              /* 参数3：保留 */
}

/* FT3Sub专用上报：字段2直接显示G1.cfg中的实际条目名(MU_FT3Sub%d_Inf)，
 * 条目名来自解析时建立的映射表ft3sub_cfg_entry_name[]，Uart_ID配错时
 * 也能指回用户实际写的那行，用户可立即在G1.cfg中搜索对应条目定位问题。 */
static void report_ft3sub_cfg_fault_item(const int8 *entry_name, uint32_t ch_num, uint32_t cfg_num)
{
    int8 title_buf[24] = {0};
    int8 line1_buf[24] = {0};
    int8 line2_buf[24] = {0};

    /* 字段1：配置文件+结构块，与其它出错信息保持同一格式 */
    sprintf((char *)title_buf, "G1.cfg MU_FT3Sub_Lib");
    /* 字段2：G1.cfg中的具体条目名，如 MU_FT3Sub1_Inf */
    if ((entry_name != NULL) && (entry_name[0] != '\0'))
    {
        memcpy((void *)line1_buf, (const void *)entry_name, 24U);
    }
    else
    {
        /* 防御：映射表缺失时退回面板端口号格式 */
        sprintf((char *)line1_buf, "FT3Sub_%u", (unsigned int)ch_num);
    }
    /* 字段3：直观错误提示，保留面板端口号便于底层定位 */
    sprintf((char *)line2_buf, "ch%u cfg fail", (unsigned int)ch_num);

    input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                              (const int8 *)title_buf,
                              (const int8 *)line1_buf,
                              (const int8 *)line2_buf,
                              (uint8)ch_num,   /* 参数1：失败通道序号(1起) */
                              (uint8)cfg_num,  /* 参数2：该类本次下发配置总数 */
                              0U);             /* 参数3：保留 */
}

void report_sfp_cfg_fault(void)
{
    extern spi_cfg_status_monitor_t spi_cfg_status_monitor;
    extern spi_app_cfg_table_t app_port_cfg_table;
    uint32_t sfp_idx;
#ifdef FT3_SUB_FUNC_RUN	
    uint32_t ft3_err_bit;
    uint32_t ft3_ch;
#endif	
    uint8_t  i;

    if ((spi_cfg_status_monitor.geth_err_port_bit != 0U) ||
        (spi_cfg_status_monitor.feth_err_port_bit != 0U) ||
        (spi_cfg_status_monitor.aurora_err_port_bit != 0U) ||
        (spi_cfg_status_monitor.ft3_err_port_bit != 0U))
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_SFP_CFG_ERR);
    }

    /* 百兆/千兆/Aurora同属G1.cfg的Eth_SFP_Cfg块。
     * 位图bit位置=port_num(SFP1=port0,SFP2=port2,...)，光口序号=port_num/2+1。
     * 字段3加Feth/Geth前缀区分百兆/千兆，便于用户识别配错的接口类型。 */
    for (i = 0; i < app_port_cfg_table.feth_count; i++)
    {
        if ((spi_cfg_status_monitor.feth_err_port_bit & (1U << app_port_cfg_table.feth_entries[i].port_num)) != 0U)
        {
            sfp_idx = (uint32_t)(app_port_cfg_table.feth_entries[i].port_num / 2U) + 1U;
            report_sfp_cfg_fault_item("Eth_SFP_Cfg", "Eth_SFP", "Feth port", sfp_idx, spi_cfg_status_monitor.feth_cfg_num);
            break;
        }
    }

    for (i = 0; i < app_port_cfg_table.geth_count; i++)
    {
        if ((spi_cfg_status_monitor.geth_err_port_bit & (1U << app_port_cfg_table.geth_entries[i].port_num)) != 0U)
        {
            sfp_idx = (uint32_t)(app_port_cfg_table.geth_entries[i].port_num / 2U) + 1U;
            report_sfp_cfg_fault_item("Eth_SFP_Cfg", "Eth_SFP", "Geth port", sfp_idx, spi_cfg_status_monitor.geth_cfg_num);
            break;
        }
    }

    for (i = 0; i < app_port_cfg_table.aurora_count; i++)
    {
        if ((spi_cfg_status_monitor.aurora_err_port_bit & (1U << app_port_cfg_table.aurora_entries[i].port_num)) != 0U)
        {
            sfp_idx = (uint32_t)(app_port_cfg_table.aurora_entries[i].port_num / 2U) + 1U;
            report_sfp_cfg_fault_item("Eth_SFP_Cfg", "Eth_SFP", "port", sfp_idx, spi_cfg_status_monitor.aurora_cfg_num);
            break;
        }
    }

#ifdef FT3_SUB_FUNC_RUN	
    /* FT3同属G1.cfg的MU_FT3Sub_Lib块，位图bit=通道号(bit0=CH1)，取第一条失败通道上报。
     * FT3Sub订阅通道从面板丝印17号(底层bit16)起，对应条目名按解析时建立的
     * 映射表ft3sub_cfg_entry_name[Uart_ID-1]查询，Uart_ID配错也能指回实际写的行。 */
    ft3_err_bit = spi_cfg_status_monitor.ft3_err_port_bit;
    for (ft3_ch = 0U; ft3_ch < 32U; ft3_ch++)
    {
        if ((ft3_err_bit & (1U << ft3_ch)) != 0U)
        {
            if (ft3_ch >= 16U)
            {
                /* 底层bit16起为FT3Sub订阅通道，查映射表显示实际cfg条目名 */
                report_ft3sub_cfg_fault_item((const int8 *)&ft3sub_cfg_entry_name[ft3_ch - 16U][0],
                                             ft3_ch + 1U, spi_cfg_status_monitor.ft3_cfg_num);
            }
            else
            {
                /* bit0~15当前无FT3发布初始化，防御性保留原格式 */
                report_sfp_cfg_fault_item("MU_FT3Sub_Lib", "FT3Sub", "ch", ft3_ch + 1U, spi_cfg_status_monitor.ft3_cfg_num);
            }
            break;
        }
    }
#endif
}


#ifdef CPU_PLATFORM_TI6442
void app_bsp_param_init(void)
{
#ifndef WINNT
    /* 共享配置文件读取 */
    uint8_t* core_irq_num[5] = {&spi_init_param_shm.core_irq_num.r0,
                                &spi_init_param_shm.core_irq_num.r1,
                                &spi_init_param_shm.core_irq_num.r2,
                                &spi_init_param_shm.core_irq_num.r3,
                                &spi_init_param_shm.core_irq_num.a53};
    if (share_cfg_read_main() != 0)
    {
        // 配置文件解析失败使用默认值
        read_share_r1_app_cfg_default();
        DebugP_log("[warning] Shared configuration file parameters use default values.\r\n");
    }

    share_cfg_runtime_init();

    // 配置平台暴露出去的可配置参数，例如：中断时间、采样率等。
    spi_init_param_shm.ad_samp_ratio           = g_share_samp_runtime_cfg.ad_samp_ratio;
    spi_init_param_shm.core0_samp_ratio        = (Share_Cfg.R1_App_Cfg.R0_Samp_Ratio_Ratio != 0U) ? Share_Cfg.R1_App_Cfg.R0_Samp_Ratio_Ratio : 20U;
    spi_init_param_shm.core1_samp_ratio        = g_share_samp_runtime_cfg.r1_samp_ratio_ratio;
    spi_init_param_shm.core2_samp_ratio        = (Share_Cfg.R1_App_Cfg.R2_Samp_Ratio_Ratio != 0U) ? Share_Cfg.R1_App_Cfg.R2_Samp_Ratio_Ratio : 20U;
    spi_init_param_shm.core3_samp_ratio        = (Share_Cfg.R1_App_Cfg.R3_Samp_Ratio_Ratio != 0U) ? Share_Cfg.R1_App_Cfg.R3_Samp_Ratio_Ratio : 20U;
    /* 共享配置非法时，R0/R2/R3 也采用安全分频，避免异常值造成除零。 */
    if (g_share_samp_runtime_cfg.valid == SWITCH_OFF)
    {
        spi_init_param_shm.core0_samp_ratio = 20U;
        spi_init_param_shm.core2_samp_ratio = 20U;
        spi_init_param_shm.core3_samp_ratio = 20U;
    }
    spi_init_param_shm.core0_main_intr_time    = 1000000u / (spi_init_param_shm.ad_samp_ratio / spi_init_param_shm.core0_samp_ratio);
    spi_init_param_shm.core1_main_intr_time    = g_share_samp_runtime_cfg.hard_int_period_us;
    spi_init_param_shm.core2_main_intr_time    = 1000000u / (spi_init_param_shm.ad_samp_ratio / spi_init_param_shm.core2_samp_ratio);
    spi_init_param_shm.core3_main_intr_time    = 1000000u / (spi_init_param_shm.ad_samp_ratio / spi_init_param_shm.core3_samp_ratio);

    spi_init_param_shm.core0_swi_time_interval = Share_Cfg.R1_App_Cfg.R0_Swi_Time_Interval;
    spi_init_param_shm.core1_swi_time_interval = Share_Cfg.R1_App_Cfg.R1_Swi_Time_Interval;
    spi_init_param_shm.core2_swi_time_interval = Share_Cfg.R1_App_Cfg.R2_Swi_Time_Interval;
    spi_init_param_shm.core3_swi_time_interval = Share_Cfg.R1_App_Cfg.R3_Swi_Time_Interval;

    g_sys_samp_info.ad_samp_ratio = spi_init_param_shm.ad_samp_ratio;
    g_sys_samp_info.sys_clk_fre_hz = g_share_samp_runtime_cfg.system_freq_hz;
    g_sys_samp_info.ad_samp_fre_coeff = spi_init_param_shm.core1_samp_ratio;
    g_sys_samp_info.samp_rate_1sec_hz = g_share_samp_runtime_cfg.r1_intr_freq_hz;
#ifdef PSCODE_FUNC_RUN
    /* R5F0网络初始化前发布开关，不影响既有Geth端口表的发布时序。 */
    publish_runtime_switch_cfg();
    /* 发布SCADA RPMessage总开关及有限握手等待参数，R核据此决定是否接入A核。 */
    publish_scada_rpmsg_share_cfg();
#endif
    /**
     * 4个R核对应分配有4个GPIO中断引脚，每个中断引脚对应1个中断号,中断引脚一共8个，对应中断编号为1-8
     * irq_num    core_name     gpio_pin_num        pin_name
     *  1           A53           GPIO0_42       GPMC0_CSn1 (R20)
     *  2           not used      GPIO0_43       GPMC0_CSn2 (P19)
     *  3           not used      GPIO0_44       GPMC0_CSn3 (R21)
     *  4           R3            GPIO0_7        OSPI0_D4 (P21)
     *  5           R0            GPIO0_8        OSPI0_D5 (P20)
     *  6           R1            GPIO0_9        OSPI0_D6 (N18)
     *  7           R2            GPIO0_10       OSPI0_D7 (M17)
     *  8           not used      GPIO0_2        OSPI0_DQS (N19)
     */
    spi_init_param_shm.core_irq_num.a53 = 1;
    spi_init_param_shm.core_irq_num.r3  = 4;
    spi_init_param_shm.core_irq_num.r0  = 5;
    spi_init_param_shm.core_irq_num.r1  = 6;
    spi_init_param_shm.core_irq_num.r2  = 7;

    spi_init_param_shm.tx_exp_irq_num   = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_ExpTrain_IntID];    // 方波调制/光调制<索引车> — R1
    spi_init_param_shm.tx_fast1_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast1Train_IntID];  // 千兆/AURORA<大车厢> — R3
    spi_init_param_shm.tx_fast2_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast2Train_IntID];  // 子板FT3<小车厢> + 脉冲箱<大车厢> — R1
    spi_init_param_shm.tx_fast3_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast3Train_IntID];  // 扩展背板FT3<小车厢> — R1
    spi_init_param_shm.tx_fast4_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast4Train_IntID];  // not used
    spi_init_param_shm.tx_fast5_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast5Train_IntID];  // not used
    spi_init_param_shm.tx_fast6_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast6Train_IntID];  // CAN<小车厢> — R1
    spi_init_param_shm.tx_fast7_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast7Train_IntID];  // 智能终端专用 SV <大车厢> - 百兆 — R1
    spi_init_param_shm.tx_fast8_irq_num = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_Fast8Train_IntID];  // 内网<大车厢> — R0
    spi_init_param_shm.tx_slow_irq_num  = *core_irq_num[Share_Cfg.R1_App_Cfg.Tx_SlowTrain_IntID];   // 外网<大车厢> — A53

    spi_init_param_shm.tx_train_move_time = Share_Cfg.R1_App_Cfg.Train_Move_Time;

    spi_init_param_shm.rx_exp_irq    = *core_irq_num[Share_Cfg.R1_App_Cfg.Rx_ExpTrain_IntID];  // CAN - R1, AD/底板快速FT3 - R1、R2、R3
    spi_init_param_shm.rx_fast_irq_s = *core_irq_num[Share_Cfg.R1_App_Cfg.Rx_FSTrain_IntID];   // 子板慢速FT3-R1
    spi_init_param_shm.rx_fast_irq_b = *core_irq_num[Share_Cfg.R1_App_Cfg.Rx_FBTrain_IntID];   // 内网百兆(外网百兆[智能终端])-R0, 脉冲箱/千兆以太网/AURORA - R1、R2、R3
    spi_init_param_shm.rx_slow_irq   = *core_irq_num[Share_Cfg.R1_App_Cfg.Rx_SlowTrain_IntID]; // 外网百兆-A53

    spi_init_param_shm.cfg_state = INIT_PARAM_OK_VAL;
    CacheP_wb(&spi_init_param_shm, sizeof(spi_init_param_t), CacheP_TYPE_ALL);

    memcpy(&spi_init_param_private, &spi_init_param_shm, sizeof(spi_init_param_t));
    CacheP_wb(&spi_init_param_private, sizeof(spi_init_param_t), CacheP_TYPE_ALL);
#endif
}
#endif

// 修改应用层逻辑时不可修改此函数
void app_init(void)
{
#ifdef CPU_PLATFORM_TI6442
    app_bsp_param_init();
    app_init_main_prog();
    app_register_init();
#endif
}

void app_init_net_param(void)
{
    uint16 report_type[10];

    // 初始化接收Socket_ID
    // 设置以太网的Socket_ID对应的以太网类型
#ifdef GOOSESUB_FUNC_RUN
    report_type[0] = ETHTYPE_GOOSE;                                  // Goose主机报文
    init_Rx_Socket(ETH_REC_GOOSESUB_SOCKET_ID, 1, &report_type[0]);  // 将Goose以太网加入到Socket_ID中
#endif

    report_type[0] = ETHTYPE_TOOLS;                               // 工具报文
    init_Rx_Socket(ETH_REC_TOOLS_SOCKET_ID, 1, &report_type[0]);  // 将Tools以太网加入到Socket_ID中

#ifdef RELAY_MMS_FUNC_RUN
    report_type[0] = ETHTYPE_RELAY_MMS;                                // MMS和控保主机报文
    init_Rx_Socket(ETH_SEND_RELAY_MMS_SOCKET_ID, 1, &report_type[0]);  // 将MMS和控保以太网加入到Socket_ID中
#endif

#ifdef GOOSEPUB_FUNC_RUN
    // 初始化发送Socket_ID
    report_type[0] = ETHTYPE_GOOSE;                                                                      // Goose主机报文
    init_Tx_Socket_with_sendmode(ETH_SEND_GOOSEPUB_SOCKET_ID, 1, &report_type[0], ETH_SEND_MODE_CORE0);  // 将Goose以太网加入到Socket_ID中
#endif

#ifdef ETH_MONITOR_SV_PUB_FUNC_RUN
    report_type[0] = ETHTYPE_SV;				// SV主机报文
    init_Tx_Socket_with_sendmode(ETH_SEND_SVPUB_SOCKET_ID, 1, &report_type[0], ETH_SEND_MODE_SELF_CORE);
#endif

    report_type[0] = ETHTYPE_TOOLS;                                                                   // 工具报文
    init_Tx_Socket_with_sendmode(ETH_SEND_TOOLS_SOCKET_ID, 1, &report_type[0], ETH_SEND_MODE_CORE0);  // 将Tools以太网加入到Socket_ID中
#ifdef RELAY_MMS_FUNC_RUN
    report_type[0] = ETHTYPE_RELAY_MMS;                                                                   // MMS和控保主机报文
    init_Tx_Socket_with_sendmode(ETH_SEND_RELAY_MMS_SOCKET_ID, 1, &report_type[0], ETH_SEND_MODE_CORE0);  // 将MMS和控保以太网加入到Socket_ID中
#endif
}

void app_device_port_cfg(void)
{
#ifndef	WINNT
    extern spi_app_cfg_table_t app_port_cfg_table;
    extern EQU_G1_CFG_INF_STRUCT Equ_G1_cfg_inf;
    spi_app_cfg_table_t *app_cfg = &app_port_cfg_table;
    uint32 i;
    uint32 sfp_cfg_number = Equ_G1_cfg_inf.Eth_SFP_Number;
    uint32 feth_cfg_entry_max = sizeof(app_cfg->feth_entries) / sizeof(app_cfg->feth_entries[0]);
    uint32 r5f_feth_cfg_entry_max = sizeof(app_cfg->r5f_feth_entries) / sizeof(app_cfg->r5f_feth_entries[0]);
    uint32 pscode_feth_cfg_entry_max = sizeof(app_cfg->pscode_feth_entries) / sizeof(app_cfg->pscode_feth_entries[0]);
    uint32 geth_cfg_entry_max = sizeof(app_cfg->geth_entries) / sizeof(app_cfg->geth_entries[0]);

#ifdef  GETH_SV_PUB_FUNC_RUN
	uint32	first_Geth_set;
	first_Geth_set=SWITCH_ON;
#endif

    memset(app_cfg, 0, sizeof(spi_app_cfg_table_t));
    /*
     * PSCODE千兆算法块端口来自G1.cfg的Eth_SFP_Cfg。
     * 这里只清可视化普通Geth端口表，后续仅注册ETH_SFP_GETH_TYPE。
     */
#ifdef PSCODE_FUNC_RUN
    platform_comm_geth_cfg_reset();
#endif

    /*
     * SFP端口数量以G1.cfg的Eth_SFP_Number为准。若旧配置结构没有写入数量，
     * 保留MAX_ETH_NETPORT_NUMBER兜底，兼容历史初始化流程。
     */
    if ((sfp_cfg_number == 0U) || (sfp_cfg_number > MAX_ETH_NETPORT_NUMBER))
    {
        sfp_cfg_number = MAX_ETH_NETPORT_NUMBER;
    }

    for (i = 0; i < sfp_cfg_number; i++)
    {
        /* 仅检查有效端口；冲突配置告警后剔除，避免向FPGA和PSCODE注册非法端口。 */
        if ((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON) &&
            (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_METH_PSCODE_TYPE) &&
            (g_core_runtime_state.pscode_func_run_enable != SWITCH_ON))
        {
            input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                                      (const int8 *)"G1.cfg",
                                      (const int8 *)"Meth_PSCODE",
                                      (const int8 *)"Pscode_Func_Run OFF",
                                      i + 1U, 0U, 0U);
            continue;
        }
        if ((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON) &&
            (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_METH_A_TYPE) &&
            (Share_Cfg.Sbl_Cfg.A53_Boot == SWITCH_OFF))
        {
            input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                                      (const int8 *)"G1.cfg",
                                      (const int8 *)"Meth_A",
                                      (const int8 *)"A53_Boot OFF",
                                      i + 1U, 0U, 0U);
            continue;
        }
        if ((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON) &&
            (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_GETH_TYPE) &&
            (g_core_runtime_state.pscode_func_run_enable == SWITCH_OFF))
        {
            input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                                      (const int8 *)"G1.cfg",
                                      (const int8 *)"Geth",
                                      (const int8 *)"Pscode_Func_Run OFF",
                                      i + 1U, 0U, 0U);
            continue;
        }
        if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_METH_R_TYPE && Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON)
        {
            if ((app_cfg->feth_count >= feth_cfg_entry_max) ||
                (app_cfg->r5f_feth_count >= r5f_feth_cfg_entry_max))
            {
                DebugP_log("[R1][Warning] Meth_R port config table full, SFP:%d ignored.\r\n", i + 1U);
                continue;
            }
            app_cfg->feth_entries[app_cfg->feth_count].port_num = i*2; // 0 1 2 3 -> 0 2 4 6
            app_cfg->feth_entries[app_cfg->feth_count].train_id = FAST_B_TRAIN;
            app_cfg->feth_count++;
            app_cfg->r5f_feth_entries[app_cfg->r5f_feth_count].train_id = FAST_B_TRAIN;
            app_cfg->r5f_feth_entries[app_cfg->r5f_feth_count].feth_src_port = i*2+1; // 控制周期管理核判断百兆接收端口使用，0 1 2 3 -> 1 3 5 7
            app_cfg->r5f_feth_entries[app_cfg->r5f_feth_count].feth_dst_port = i*2;
            app_cfg->r5f_feth_count++;
        }
        else if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_METH_A_TYPE && Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON)
        {
            if (app_cfg->feth_count >= feth_cfg_entry_max)
            {
                DebugP_log("[R1][Warning] Meth_A port config table full, SFP:%d ignored.\r\n", i + 1U);
                continue;
            }
            app_cfg->feth_entries[app_cfg->feth_count].port_num = i*2; // 0 1 2 3 -> 0 2 4 6
            app_cfg->feth_entries[app_cfg->feth_count].train_id = SLOW_TRAIN;
            app_cfg->feth_count++;
        }
        else if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_METH_PSCODE_TYPE && Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON)
        {
            if ((app_cfg->feth_count >= feth_cfg_entry_max) ||
                (app_cfg->pscode_feth_count >= pscode_feth_cfg_entry_max))
            {
                DebugP_log("[R1][Warning] Meth_PSCODE port config table full, SFP:%d ignored.\r\n", i + 1U);
                continue;
            }
            app_cfg->feth_entries[app_cfg->feth_count].port_num = i*2;
            app_cfg->feth_entries[app_cfg->feth_count].train_id = FAST_B_TRAIN; // 配置周期使用
            app_cfg->feth_count++;
            app_cfg->pscode_feth_entries[app_cfg->pscode_feth_count].train_id = FAST_B_TRAIN;
            app_cfg->pscode_feth_entries[app_cfg->pscode_feth_count].feth_dst_port = i*2; // 控制周期PSCODE可视化使用，0 1 2 3 -> 0 2 4 6的bit权重
            app_cfg->pscode_feth_entries[app_cfg->pscode_feth_count].feth_src_port = i*2+1; // 控制周期PSCODE可视化使用，0 1 2 3 -> 1 3 5 7
            app_cfg->pscode_feth_count++;
        }
#ifdef	GETH_SV_PUB_FUNC_RUN
        else if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_GETH_SV_TYPE && Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON)
        {
            if (app_cfg->geth_count >= geth_cfg_entry_max)
            {
                DebugP_log("[R1][Warning] Geth_SV port config over app table, SFP:%d ignored.\r\n", i + 1);
                continue;
            }

            app_cfg->geth_entries[app_cfg->geth_count].port_num = i*2; // 4 5 6 -> 8 10 12 
            app_cfg->sv_geth_entries[app_cfg->sv_geth_count].sv_geth_src_port = i*2; // 控制周期SV发送回拉端口号，4 5 6 -> 8 10 12
            if(first_Geth_set==SWITCH_ON)
            {
                app_cfg->geth_entries[app_cfg->geth_count].commdis.bits.unlock_com_err_dis = 1; // 屏蔽通信故障
                app_cfg->geth_entries[app_cfg->geth_count].max_timeout = spi_init_param_private.core1_main_intr_time; //1us一个刻度
                app_cfg->geth_entries[app_cfg->geth_count].comm_t_set  = spi_init_param_private.core1_main_intr_time;  //1us一个刻度
                app_cfg->geth_entries[app_cfg->geth_count].monitor_mode = 2;			// 发回拉
		app_cfg->geth_entries[app_cfg->geth_count].Monitor_Samp_Slow_Mode = 0xFD;	//中断沿按CNT=0点回拉
                app_cfg->geth_entries[app_cfg->geth_count].Monitor_Samp_Slow_Point = (spi_init_param_private.ad_samp_ratio/SAMP_RATED_DOT_1SEC) -1;	//中断沿按CNT=0点回拉,20点取一点
            }
	    first_Geth_set=0;
            app_cfg->geth_count++;
            app_cfg->sv_geth_count++;
        }
#endif
        else if ((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_GETH_TYPE) &&
                 (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON) &&
                 (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON))
        {
            uint8 sfp_id = (uint8)(i + 1U);
            uint8 tx_bit = platform_comm_geth_tx_bit_by_sfp_id(sfp_id);

            /*
             * 普通Geth口允许CPU控制，可供PSCODE千兆发送/接收算法块使用。
             * 端口规则来自FPGA接口文档：SFP_ID从1开始，发送使用DstPortEn_slot1偶数bit，
             * 接收使用同一个SFP对应的奇数SrcPort；Geth_SV由FPGA直发，不能注册给PSCODE。
             */
            if (app_cfg->geth_count >= geth_cfg_entry_max)
            {
                DebugP_log("[R1][Warning] PSCODE GETH app config table full, SFP:%d ignored.\r\n", sfp_id);
                continue;
            }

            if (platform_comm_geth_cfg_add(sfp_id, tx_bit) != 0)
            {
                DebugP_log("[R1][Warning] PSCODE GETH visual port config invalid, SFP:%d ignored by algorithm blocks.\r\n", sfp_id);
                continue;
            }

            app_cfg->geth_entries[app_cfg->geth_count].port_num = tx_bit;
            app_cfg->geth_count++;
        }
#ifdef	AURORA_RTDS_FUNC_RUN
        else if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_Type == ETH_SFP_AURORA_TYPE && Equ_G1_cfg_inf.Eth_SFP_Net_Inf[i].SFP_run_cfg == SWITCH_ON)
        {
            app_cfg->aurora_entries[app_cfg->aurora_count].port_num = i*2; // 4 5 6 -> 8 10 12
            app_cfg->aurora_entries[app_cfg->aurora_count].monitor_mode = 1;			// 正常模式，收回拉

            app_cfg->aurora_entries[app_cfg->aurora_count].Monitor_Samp_Slow_Mode = 0xFF;
	        app_cfg->aurora_entries[app_cfg->aurora_count].Monitor_Samp_Slow_Point = 0;
            app_cfg->aurora_count++;
        }
#endif
    }
#if	((defined	FT3_SUB_FUNC_RUN) ||(defined FT3_PUB_FUNC_RUN))
    app_cfg->ft3_cfg_func_enable = SWITCH_ON; // FT3配置函数使能位
#elif defined PSCODE_FUNC_RUN
    /* 仅由PSCODE带入FT3配置时，运行期关闭必须同步停止该配置。 */
    app_cfg->ft3_cfg_func_enable = (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON) ? SWITCH_ON : SWITCH_OFF;
#endif

	if(equ_func_define.Net_Storm_Filter_Func_run_flag==SWITCH_ON)			//抗网络风暴功能投入
	{
            app_cfg->net_storm_filter_enable = SWITCH_ON; // 网络风暴过滤使能位
	}
#ifdef	GETH_SV_PUB_FUNC_RUN
    /* 采样参数非法时不向FPGA下发千兆SV业务配置。 */
    app_cfg->mu_resamp_cfg_enable = g_share_samp_runtime_cfg.valid;
    app_cfg->mu_send_port_cfg_enable = g_share_samp_runtime_cfg.valid;
#endif

    platform_comm_geth_share(0);
#endif			//WINNT
}

// 初始化程序
void app_init_main_prog(void)
{
#ifdef GETH_SV_PUB_FUNC_RUN
uint32	bit_map;
uint32	send_flag;
#endif

#ifndef	WINNT
    file_system_init();
    initSocketManager();
    protocol_stack_init();
    init_core_softver();
    DebugP_log("[R%d] SourceCode VSC Version: 0x%x\r\n", getCoreNr(), APP_VSC_VERSION);
    DebugP_log("[R%d] VSC Commit Time: 20%d-%d-%d\r\n", getCoreNr(), APP_VSC_YEAR, APP_VSC_MONTH, APP_VSC_DAY);
    /* RPMessage初始化由运行时共享总开关决定，与PSCODE编译裁剪解耦。 */
#ifdef PSCODE_FUNC_RUN
    init_core_runtime_state();
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        eeprom_recover_data_init();
    }
#endif
#endif

    init_self_check_prog();
    memset(&task_time, 0, sizeof(task_time));
    memset(&gps_sync_inf, 0, sizeof(gps_sync_inf));
    app_init_net_param();  // 初始化接收和发送的Socket_ID

#ifndef WINNT
    report_init();
#endif
    init_ccd_param();

#ifdef MMI_SLOT_FUNC_RUN
    init_Led_mmi_prog();
#endif

#ifdef GOOSESUB_FUNC_RUN
    init_GooseSub_param_prog();
#endif

#if ((defined GOOSESUB_FUNC_RUN) && (defined DO_SLOT_FUNC_RUN))
    init_GooseSub_qd_param_prog();
#endif

#ifdef GOOSEPUB_FUNC_RUN
    init_GoosePub_param_prog();
#endif

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    init_ST_RT_data_lib_prog();
    init_DIO_lib_param_prog();  // DIO库参数初始化
#endif

#ifdef	KAIPU_TEST_MODE
	Time_Manage_init();
#endif

    init_report_manage();
    init_monitor_prog();


    init_equ_alarm_prog();

    if (g_share_samp_runtime_cfg.valid == SWITCH_OFF)
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_SHARE_CFG_ERROR);
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_OTHER_ERR_ALM);
        input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                                  (const int8 *)"ShareCfg.cfg",
                                  (const int8 *)"sampling parameter",
                                  (const int8 *)share_cfg_error_detail,
                                  1, 0, 0);
    }

    /* R5F1在此处已具备调试工具告警对象，扩展功能段异常独立上送具体字段和原因。 */
    if (share_comm_equ_extern_func_error_field[0] != 0)
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_SHARE_CFG_ERROR);
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_OTHER_ERR_ALM);
        input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                                  (const int8 *)"ShareCfg.cfg",
                                  (const int8 *)share_comm_equ_extern_func_error_field,
                                  (const int8 *)share_comm_equ_extern_func_error_detail,
                                  1, 0, 0);
    }
#ifdef PSCODE_FUNC_RUN
    /* 告警对象初始化完成后再记录RPMessage状态，确保调试工具可查询到详细原因。 */
    /* A53未启动但仍投入相关通信功能属于配置冲突，此时向调试工具上送告警和详细原因。
     * 若两个功能均未投入，则A53_Boot=0是合法配置，不产生告警。 */
    if ((Share_Cfg.Sbl_Cfg.A53_Boot == SWITCH_OFF) &&
        ((sharecfg_equ_func_define.Scada_RPMessage_Func_Run == SWITCH_ON) ||
         (sharecfg_equ_func_define.Scan_ACore_Inet_UnicastPkt == SWITCH_ON)))
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_SHARE_CFG_ERROR);
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1U << EQU_ALARM_ST_OTHER_ERR_ALM);
        input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG,
                                  (const int8 *)"ShareCfg.cfg",
                                  (const int8 *)"A53_Boot",
                                  (const int8 *)"A53OFF,Rpmsg/A_Inet Set",
                                  1, 0, 0);
    }
    else if (Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_valid == SWITCH_OFF)
    {
        report_scada_rpmsg_fault(1U,
                                  (share_cfg_error_detail[0] != '\0') ?
                                  (const int8 *)share_cfg_error_detail :
                                  (const int8 *)"Wait_Timeout_Sec invalid/miss");
    }
    else if ((sharecfg_equ_func_define.Scada_RPMessage_Func_Run == SWITCH_ON) &&
             (g_core_runtime_state.scada_rpmsg_ready_enable == SWITCH_OFF))
    {
        report_scada_rpmsg_fault(0U, (const int8 *)"A53 timeout");
    }
#endif
    iapp_read_ccd_cfg_main();

#ifdef	OP_SLOT_FUNC_RUN
	if(Equ_DIO_G1_cfg_inf.OP_slot_run_flag==SWITCH_ON)	
	{
		init_Logic_param_prog();
	}
#endif


    app_device_port_cfg();  // 初始化设备端口配置
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        pscode_main();
    }
#endif
    if(equ_func_define.Net_Storm_Filter_Func_run_flag==SWITCH_ON)			//抗风暴功能投入
    {
	#ifdef	KAIPU_TEST_MODE	
		app_net_storm_cfg_kaipu_init();
	#else
    	app_net_storm_cfg_normal_init();  // 网络风暴初始化
	#endif
    }
    else					//无网络风暴功能
    {
        app_net_storm_cfg_no_fenbao_func_init();		//没有网络风暴功能
    }
    init_equ_setting_prog();

    init_Equ_Run_Inf_DB_lib_prog();

    init_macro_define_Net_storm_prog();
#ifdef RELAY_MMS_FUNC_RUN
    init_relay_mms_prog();
#endif

#ifdef GETH_SV_PUB_FUNC_RUN
    init_Geth_SVPub_prog();
	init_FT3Sub_GethSVPub_alm_state();

//如配置错，定值出错，则不向FPGA发送配置
//判装置告警
	bit_map = (1<<EQU_ALARM_ST_FILE_CCD_ERROR)|(1<<EQU_ALARM_ST_FILE_CFG_ERROR) |(1<<EQU_ALARM_ST_SETTING_ERR_ALM);
	
	send_flag = SWITCH_ON;
	if((tools_monitor_run_inf.base.Equ_alarm_state_flag & bit_map)!=0)			//有告警，则不向FPGA发送参数
	{
		send_flag = 0;
	}
//判合并单元相关告警
	if((tools_monitor_run_inf.base.mu_alarm_state_flag & (1<<MU_RUN_ALARM_BIAOBIAN_ERROR))!=0)			//有告警，则不向FPGA发送参数
	{
		send_flag = 0;
	}

	if(send_flag == SWITCH_ON)
	{
		init_spi_fpga_resamp_prog(&spi_mu_resamp_cfg);
		init_spi_fpga_send_port_prog(&spi_mu_send_port_cfg);
	}
        input_FPGA_Equ_test_state(0);		//FPGA检修状态清0
#endif

#ifdef ETH_MONITOR_SV_PUB_FUNC_RUN
        init_Meth_monitor_92_SvPub_prog();
#endif

#ifdef  AURORA_RTDS_FUNC_RUN
        Init_Aurora_Prog();
#endif

#ifdef	KAIPU_TEST_MODE
//置写装置重启报告标志
    tools_monitor_run_inf.Equ_restart_inf.Write_Equ_restart_report_flag=SWITCH_ON;	
	init_falsify_ram_addr_prog();
#endif
}

//宏定义和网络风暴功能
void init_macro_define_Net_storm_prog(void)
{
#ifndef OP_SLOT_FUNC_RUN  // 操作插件功能
char s1[32];
char s2[32];
char s3[32];
#endif

#ifdef WATCHDOG_FUNC  // Watchdog功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_WATCHDOG_FUNC);
#endif
#ifdef KAIPU_TEST_MODE  // 开普送检模式
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_KAIPU_TEST_MODE);
#endif
#ifdef DI_SLOT_FUNC_RUN  // DI插件功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_DI_SLOT_FUNC_RUN);
#endif
#ifdef DO_SLOT_FUNC_RUN  // DO插件功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_DO_SLOT_FUNC_RUN);
#endif
#ifdef OP_SLOT_FUNC_RUN  // 操作插件功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_OP_SLOT_FUNC_RUN);
#else
	if(Equ_DIO_G1_cfg_inf.OP_slot_run_flag==SWITCH_ON)		//操作宏没有定义，操作插件投运，出错
	{
		sprintf(s1,"init_macro_prog");
		sprintf(s2,"OP_Macro no run");
		sprintf(s3,"OP_slot run Err");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
	}
#endif
#ifdef AI_SLOT_FUNC_RUN  // AI插件功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_AI_SLOT_FUNC_RUN);
#endif
#ifdef MMI_SLOT_FUNC_RUN  // MMI插件功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_MMI_SLOT_FUNC_RUN);
#endif
#ifdef AD_SAMP_FUNC_RUN  // AD采集功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_AD_SAMP_FUNC_RUN);
#endif

#ifdef FT3_SUB_FUNC_RUN  // FT3订阅功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_FT3_SUB_FUNC_RUN);
#endif
#ifdef FT3_PUB_FUNC_RUN  // FT3发布功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_FT3_PUB_FUNC_RUN);
#endif
#ifdef GETH_SV_PUB_FUNC_RUN			// FPGA千兆以太网SV发布功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_GETH_SV_PUB_FUNC_RUN);
#endif
#ifdef ETH_MONITOR_SV_PUB_FUNC_RUN  // 百兆以太网SV监视发布功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_ETH_MONITOR_SV_PUB_FUNC_RUN);
#endif
#ifdef GOOSESUB_FUNC_RUN  // GooseSub功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_GOOSESUB_FUNC_RUN);
#endif
#ifdef GOOSEPUB_FUNC_RUN  // GoosePub功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_GOOSEPUB_FUNC_RUN);
#endif
#ifdef RELAY_MMS_FUNC_RUN  // 控保或MMS功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_RELAY_MMS_FUNC_RUN);
#endif

#ifdef CPU_PLATFORM_TI6442  // TI6442平台
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_PLATFORM_TI6442_FUNC_RUN);
#endif

#ifdef CPU_PLATFORM_TI829  // TI829平台
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_PLATFORM_TI829_FUNC_RUN);
#endif

#ifdef SMARTDEV_FUNC  // 智能终端功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_SMARTDEV_FUNC_RUN);
#endif

#ifdef AURORA_RTDS_FUNC_RUN  // RTDS 的AUTORA功能投入
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_RTDS_AURORA_FUNC_RUN);
#endif  

#ifdef PSCODE_FUNC_RUN  // PSCODE功能
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_PSCODE_FUNC_RUN);
#endif

#ifdef STABILITY_TEST_FUNC_RUN  // 装置稳定性测试功能投入
    tools_monitor_run_inf.base.Macro_Define_Func_state_flag |= (1 << MACRO_FUNC_STABILITY_TEST_FUNC_RUN);
#endif

//网络风暴功能 从24开始
	if(spi_net_storm_filter_cfg.func_sel_filter.bits.all_filter_en==1)			//分类过滤总使能
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_ALL_FILTER_EN);
	}
	if(spi_net_storm_filter_cfg.func_sel_filter.bits.goose_filter_en==1)			//开启GOOSE报文过滤
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_GOOSE_FILTER_EN);
	}
	if(spi_net_storm_filter_cfg.func_sel_filter.bits.sv_filter_en==1)			//开启SV报文过滤
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_SV_FILTER_EN);
	}
	if(spi_net_storm_filter_cfg.func_sel_filter.bits.mms_filter_en==1)			//开启MMS报文过滤
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_MMS_FILTER_EN);
	}
	if(spi_net_storm_filter_cfg.func_sel_filter.bits.other_filter_en==1)			//开启其它报文过滤
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_OTHER_FILTER_EN);
	}

	if(spi_net_storm_filter_cfg.func_sel_filter.bits.crc_filter_en==1)			//开启CRC重复报文过滤
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_CRC_REPEAT_EN);
	}
	if(spi_net_storm_filter_cfg.func_sel_filter.bits.mac_check_en==1)			//开启MAC地址检查功能
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_MAC_CHECK_EN);
	}
//流控功能	
	if(spi_net_storm_filter_cfg.flow_ctrl_en.bits.goose_flow_en==1)			//GooseSub流控功能开启
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_STREAM_CTRL_GOOSESUB_EN);
	}

	if(spi_net_storm_filter_cfg.flow_ctrl_en.bits.sv_flow_en==1)			// SVSub流控功能开启
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_STREAM_CTRL_SVSUB_EN);
	}

	if(spi_net_storm_filter_cfg.flow_ctrl_en.bits.mms_flow_en==1)			// MMS流控功能开启
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_STREAM_CTRL_MMS_EN);
	}
	if(spi_net_storm_filter_cfg.flow_ctrl_en.bits.bc_mc_flow_en==1)			// 广播流控功能开启
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_STREAM_CTRL_BC_MC_EN);
	}

	if(spi_net_storm_filter_cfg.flow_ctrl_en.bits.uc_flow_en==1)			// 单播流控功能开启
	{
            tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag |=(1<<NET_STORM_FUNC_STREAM_CTRL_UC_EN);
	}


}
#ifdef PSCODE_FUNC_RUN
/* 将SCADA配置发布到共享内存，供其它R核读取。 */
static void publish_scada_rpmsg_share_cfg(void)
{
    scada_rpmsg_share_cfg_t cfg = {0};
    /* A53未启动时R核没有RPMessage对端，禁止发布开启状态，所有R核将跳过端点初始化。 */
    cfg.enable = ((Share_Cfg.Sbl_Cfg.A53_Boot != SWITCH_OFF) &&
                  (sharecfg_equ_func_define.Scada_RPMessage_Func_Run == SWITCH_ON)) ?
                 SWITCH_ON : SWITCH_OFF;
    cfg.config_valid = Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_valid;
    cfg.wait_timeout_sec = Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec;
    (void)platform_comm_geth_share_scada_rpmsg(0U, &cfg);
}

/* 将R5F1解析出的跨核运行期开关一次性发布到统一共享结构。 */
static void publish_runtime_switch_cfg(void)
{
    core_runtime_switch_cfg_t cfg = {0};
    cfg.pscode_func_run = sharecfg_equ_func_define.Pscode_Func_Run;
    /* 仅当A53实际启动且功能投入时，R0才扫描A核内网共享队列。 */
    cfg.scan_acore_inet_unicast_pkt = ((Share_Cfg.Sbl_Cfg.A53_Boot != SWITCH_OFF) &&
                                       (sharecfg_equ_func_define.Scan_ACore_Inet_UnicastPkt == SWITCH_ON)) ?
                                      SWITCH_ON : SWITCH_OFF;
    (void)platform_comm_geth_share_runtime_switch(0U, &cfg);
}
#endif
