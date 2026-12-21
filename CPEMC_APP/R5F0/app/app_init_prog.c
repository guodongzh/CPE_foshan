/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       app_main.c
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide application layer templates.
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "must_all_include.h"
#include "platform_comm_geth.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
extern rtc_irgb_template rtc_irgb_task;
extern core_runtime_state_t g_core_runtime_state;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/* 读取R5F1发布的运行期开关，并写入R5F0唯一的私有运行状态结构。 */
static void init_core_runtime_state(void)
{
    core_runtime_switch_cfg_t runtime_cfg = {0};
    if (platform_comm_geth_share_runtime_switch(1U, &runtime_cfg) != 0U)
    {
        g_core_runtime_state.pscode_func_run_enable = runtime_cfg.pscode_func_run;
        g_core_runtime_state.scan_acore_inet_unicast_pkt_enable = runtime_cfg.scan_acore_inet_unicast_pkt;
    }
}
/* R5F0仅保留原有SCADA端点职责，握手失败时放弃该通信并继续启动。 */
static int32_t Scada_Rpmsg_Drv_Init(uint32_t wait_timeout_sec)
{
#define CORE0_SCADA_RPMSG_LOCAL_ENDPT 2U
    static RPMessage_Object g_core0_scada_rpmsg_obj;
    RPMessage_CreateParams params;
    uint32_t timeout_ticks;
    int32_t status;

    if ((wait_timeout_sec < 10U) || (wait_timeout_sec > 40U))
    {
        wait_timeout_sec = 15;
        DebugP_logWarn("[R%d][SCADA] wait_timeout_sec out of range, use default 10s\r\n", getCoreNr());
    }
    timeout_ticks = ClockP_usecToTicks((uint64_t)wait_timeout_sec * 1000000ULL);
    status = RPMessage_waitForLinuxReady(timeout_ticks);
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("[R%d][SCADA] Linux RPMessage handshake timeout\r\n", getCoreNr());
        return status;
    }

    RPMessage_CreateParams_init(&params);
    params.localEndPt = CORE0_SCADA_RPMSG_LOCAL_ENDPT;
    status = RPMessage_construct(&g_core0_scada_rpmsg_obj, &params);
    if (status != SystemP_SUCCESS)
    {
        DebugP_logError("[R%d][SCADA] create endpoint failed\n", getCoreNr());
        return status;
    }
    return RPMessage_announce(CSL_CORE_ID_A53SS0_0, params.localEndPt, "rpmsg_chrdev");
}

/* R5F0保留独立SCADA端点，统一根据R5F1发布的ShareCfg决定是否初始化。 */
static uint8_t Scada_Rpmsg_InitByShareCfg(void)
{
    scada_rpmsg_share_cfg_t scada_cfg = {0};
    int32_t status;

    /* 共享配置未就绪或Scada Rpmsg功能开关关闭时，安全地跳过本核A53通信功能。 */
    if (platform_comm_geth_share_scada_rpmsg(1U, &scada_cfg) == 0U)
    {
        DebugP_log("[R%d][SCADA] ShareCfg Scada Rpmsg not found\r\n", getCoreNr());
        return SWITCH_OFF;
    }
    if (scada_cfg.enable != SWITCH_ON)
    {
        DebugP_log("[R%d][SCADA] Scada Rpmsg function switch off\r\n", getCoreNr());
        return SWITCH_OFF;
    }

    platform_comm_geth_update_scada_rpmsg_state(1U);
    status = Scada_Rpmsg_Drv_Init(scada_cfg.wait_timeout_sec);
    platform_comm_geth_update_scada_rpmsg_state((status == SystemP_SUCCESS) ? 2U : 3U);
    return (status == SystemP_SUCCESS) ? SWITCH_ON : SWITCH_OFF;
}

// 应用层启动顺序与现有框架绑定，新增功能时不要改动该入口顺序。
void app_init(void)
{
    app_bsp_param_init();
    app_init_main_prog();
    app_register_init();
}
void app_bsp_param_init(void)
{


    //   复位FPGA
    Set_Fpga_F_CFG_PROG_B_Low_Reset();
    delay_ms(100);
    Clear_Fpga_F_CFG_PROG_B_High_Reset();
    delay_ms(1000);


    // 配置平台暴露出去的可配置参数，例如：中断时间、采样率等。
    spi_get_init_param_cfg_state();
}

void app_init_main_prog(void)
{
    file_system_init();
    ecc_soft_info_init();
    initSocketManager();
    irigb_ip_cfg_read_main();  // 读取(IP & IRIGB)配置文件
    enet_addr_init(get_config_dev_addr());
    set_all_port_ip();
#ifdef PSCODE_FUNC_RUN
    /* R5F1先解析ShareCfg并发布；读取超时或异常时保持默认关闭。 */
    init_core_runtime_state();
    protocol_stack_init_ex(g_core_runtime_state.scan_acore_inet_unicast_pkt_enable == SWITCH_ON);
    if (g_core_runtime_state.scan_acore_inet_unicast_pkt_enable == SWITCH_ON)
    {
        rec_net_raw_core_2_core_port_enable(0x0010);  // bit4对应A53核；关闭时不扫描其共享队列
    }
#else
    protocol_stack_init();
#endif

    printf_borad_ip_mac();
    init_core_softver(); // 初始化软件版本信息，供公共监视和调试侧读取
    DebugP_log("[R%d] SourceCode VSC Version: 0x%x\r\n", getCoreNr(), APP_VSC_VERSION);
    DebugP_log("[R%d] VSC Commit Time: 20%d-%d-%d\r\n", getCoreNr(), APP_VSC_YEAR, APP_VSC_MONTH, APP_VSC_DAY);

#ifdef PSCODE_FUNC_RUN
    g_core_runtime_state.scada_rpmsg_ready_enable = Scada_Rpmsg_InitByShareCfg();
    /* PSCODE库保留编译进镜像，是否初始化由ShareCfg运行期开关决定。 */
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        pscode_main();
    }
    /* Linux完成启动介质选择后，恢复POR锁存模式以支持后续任意时刻热复位。 */
    SOC_restoreBootModeFromBootCfg();
#endif

#ifndef WINNT
    init_down_file_app_can1_param_prog();
#endif

    get_r1_cfg_info();
    app_rtc_irigb_init_prog();
}

void app_rtc_irigb_init_prog(void)
{
    memset((int8_t *)&rtc_irgb_task, 0, sizeof(rtc_irgb_task));
    memset((int8_t *)&Share_Ram_time_test_inf, 0, sizeof(Share_Ram_time_test_inf));
    Share_Ram_time_test_inf.time_test_inf[TEST_INF_UINT32_MIN_HARD_INT_PERIOD] = 0xFFFFFFFF;
    Share_Ram_time_test_inf.time_test_inf[TEST_INF_UINT32_MAX_HARD_INT_PERIOD] = 0;
    rtc_irgb_task.set_rtc_time_12h                                                 = 12 * 3600 + 1;  // 上电第一次对时，设置时钟

    read_analog_data_init();
    init_irigb_sync_prog();
}

/**
 * @brief 设置某个核某个端口的外网 IP 地址
 *
 * 根据 core_id 和 port_id，修改共享内存中对应的外网 IP 地址。
 * 内网 IP 地址不可修改。
 *
 * @param[in] core_id  核号 (范围: 0 .. CORE_MAX-1)
 * @param[in] port_id  网口号 (范围: 0 .. MAX_PORT_ID-1)
 * @param[in] ip       指向 4 字节的 IP 地址数组
 *
 * @retval true   设置成功
 * @retval false  参数错误 (越界或指针为空)
 */
void set_all_port_ip(void)
{
#ifdef CORE_R5F0
    uint8_t  ip_array[4] = {0};
    uint8_t  ip_addr[CFG_IRIGB_INET_ADDR_LEN] = {0};
    uint8_t  core_num;
    uint8_t  eth_num;
    uint32_t port_ip_number = cfg_prase_app_get_port_ip_number();

    for (uint32_t i = 0; i < port_ip_number; i++)
    {
        if (cfg_prase_app_get_port_ip_cfg(i, &core_num, &eth_num, ip_addr) == 0U)
        {
            continue;
        }

        uint8_t port_id = eth_num - 1U;
        uint8_t core_id = core_num - 1U;

        if (port_id >= MAX_PORT_ID || core_id >= CORE_MAX)
        {
            continue;
        }

        if (parse_ipv4_string_to_array(ip_addr, ip_array) == 0U)
        {
            continue;
        }

        memcpy(ipc_shm_info.addr_info.cores[core_id].ip[port_id], ip_array, sizeof(ip_array));
    }

    update_addr_checksum(&ipc_shm_info.addr_info);
    cache_wb_com(&ipc_shm_info, sizeof(ipc_shm_info), CacheP_TYPE_ALLD);
#else
    /*
     * 端口 IP 覆盖只由 Core0 在协议栈初始化时执行。
     * 其他核通过共享内存读取 Core0 初始化后的地址，避免 common 反向依赖 Core0 应用头。
     */
    return;
#endif
}
