#include "../app_common_prog/must_all_include.h"
#include "tools_monitor/include/tools_monitor_app_adapter.h"

/*
 * Source before migration:
 *   smartdev_mu_branch/Core1/app/app_tools_prog/st_net_receive.c
 *
 * Migration note:
 *   The common receive scheduler now lives in
 *   CPEMC_2A/common/middleware/tools_monitor/src/tools_monitor_receive.c.
 *   This application file keeps only product/application-specific strong
 *   adapters, because the logic below depends on Core1 application structures,
 *   DIO queues, watchdog test state, report storage, and KAIPU test handlers.
 */

int8 send_tools_net_2_DIO_prog(uint8 *p_buff, uint8 DesCanID);
int8 pii_tools_manual_DO_slot_CanBuf_loop(uint8 *p_buff);
int8 pii_tools_manual_Reset_loop(uint8 *p_buff);

int8 tools_monitor_app_watchdog_is_busy(void)
{
#if ((defined KAIPU_TEST_MODE) && (defined WATCHDOG_FUNC))
    /*
     * Source:
     *   Original Process_Tools_EthRec_main() guarded tool access with
     *   KAIPU_TEST_MODE + WATCHDOG_FUNC and watchdog_monitor.watchdog_start_flag.
     * Reason:
     *   common cannot include must_all_include.h, so this application adapter
     *   preserves the original behavior without exposing watchdog_monitor to common.
     */
    if (watchdog_monitor.watchdog_start_flag == SWITCH_ON)
    {
        return SWITCH_ON;
    }
#endif
    return FALSE;
}

int8 tools_monitor_app_forward_tools_to_dio(uint8 *p_buff, uint8 des_can_id)
{
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    return send_tools_net_2_DIO_prog(p_buff, des_can_id);
#else
    (void)p_buff;
    (void)des_can_id;
    return FALSE;
#endif
}

int8 tools_monitor_app_manual_do_control(uint8 *p_buff)
{
    return pii_tools_manual_DO_slot_CanBuf_loop(p_buff);
}

int8 tools_monitor_app_manual_reset(uint8 *p_buff)
{
    return pii_tools_manual_Reset_loop(p_buff);
}


int32 tools_monitor_app_hand_set_dc_scale(uint8 *p_buff)
{
#ifdef AD_SAMP_FUNC_RUN
    return mu_rec_tools_Hand_Set_DC_Scale_main(p_buff);
#else
    (void)p_buff;
    return FALSE;
#endif
}

int32 tools_monitor_app_auto_set_dc_scale(uint8 *p_buff)
{
#ifdef AD_SAMP_FUNC_RUN
    return mu_rec_tools_Auto_Set_DC_Scale_main(p_buff);
#else
    (void)p_buff;
    return FALSE;
#endif
}

int32 tools_monitor_app_hand_set_ac_scale(uint8 *p_buff)
{
#ifdef AD_SAMP_FUNC_RUN
    return mu_rec_tools_Hand_Set_AC_Scale_main(p_buff);
#else
    (void)p_buff;
    return FALSE;
#endif
}

int32 tools_monitor_app_auto_set_ac_scale(uint8 *p_buff)
{
#ifdef AD_SAMP_FUNC_RUN
    return mu_rec_tools_Auto_Set_AC_Scale_main(p_buff);
#else
    (void)p_buff;
    return FALSE;
#endif
}

int32 tools_monitor_app_ft3Sub_rt_monitor(uint8 *p_buff)
{
#ifdef FT3_SUB_FUNC_RUN
    return mu_rec_tools_FT3Sub_RT_monitor_main(p_buff);
#else
    (void)p_buff;
    return FALSE;
#endif
}

/*
 * 调试工具"输入内部命令"菜单（Main=5/Sub1=4）：
 *   通过命令字符串比对执行对应的内部测试函数。
 * Data 从 p_buff[5] 开始：[5]帧序号 [6]下行命令 [7]字符串开始符
 *   [8]字符串长度(不含0结尾符) [9..]命令字符串
 */
typedef struct
{
    const char *cmd_str;       // 命令字符串
    void (*cmd_handler)(void); // 对应执行函数
} INTERNAL_TOOLS_CMD_DB_STRUCT;

#define MAX_INTERNAL_CMD_STR_LEN 31  // 内部命令字符串最大长度(不含0结尾符)

/* 触发 Undefined异常，用于测试 CPU 异常处理 */
static void exec_internal_cmd_undefined_test(void)
{
#ifndef	WINNT
    __asm volatile ("udf #0");
#endif
}

/* 触发 DATA Abort，用于测试 CPU 异常处理 */
static void exec_internal_cmd_data_abort_test(void)
{
    volatile const uint32_t *invalidAddress =
        (volatile const uint32_t *)(uintptr_t)0xFFFFFFFCU;
    volatile uint32_t value;

    /* 故意读取未映射地址，仅用于验证Data Abort故障留存路径。 */
    value = *invalidAddress;
    (void)value;

    for (;;)
    {
    }
}

/* 占位命令，后续新增内部命令时替换 */
static void exec_internal_cmd_dummy(void)
{
}

/* 内部命令数据库，共 10 条，当前仅实现 UndefinedTest 和 DATAABTTest */
static const INTERNAL_TOOLS_CMD_DB_STRUCT g_internal_tools_cmd_db[] = {
#ifdef STABILITY_TEST_FUNC_RUN
    { "UNDF",      exec_internal_cmd_undefined_test },
    { "DATAABT",   exec_internal_cmd_data_abort_test },
#else
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
#endif
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
    { "",          exec_internal_cmd_dummy },
};

/* 解析内部命令并执行对应函数 */
int8 input_st_2_tools_internal_command_5_4_1(uint8 *p_buff)
{
    uint8  cmd_str[MAX_INTERNAL_CMD_STR_LEN + 1];
    uint8  cmd_len;
    uint32 i;

    cmd_len = p_buff[8];
    if ((cmd_len == 0) || (cmd_len > MAX_INTERNAL_CMD_STR_LEN))
    {
        return FALSE;
    }

    memcpy(cmd_str, &p_buff[9], cmd_len);
    cmd_str[cmd_len] = 0;

    for (i = 0; i < (sizeof(g_internal_tools_cmd_db) / sizeof(g_internal_tools_cmd_db[0])); i++)
    {
        if (strcmp((const char *)cmd_str, g_internal_tools_cmd_db[i].cmd_str) == 0)
        {
            if (g_internal_tools_cmd_db[i].cmd_handler != (void (*)(void))0)
            {
                g_internal_tools_cmd_db[i].cmd_handler();
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

int8 tools_monitor_app_internal_command(uint8 *p_buff)
{
    return input_st_2_tools_internal_command_5_4_1(p_buff);
}


#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
/*
 * Source:
 *   Original send_tools_net_2_DIO_prog() in this file.
 * Reason:
 *   CAN queue type EACH_APP_256BYTE_SEND_BUFF_STRUCT and app_input_can1_loop_socket()
 *   are application/DIO-layer details, so they remain as a strong app adapter.
 */
int8 send_tools_net_2_DIO_prog(uint8 *p_buff, uint8 DesCanID)
{
    EACH_APP_256BYTE_SEND_BUFF_STRUCT App_loop_send_buff;
    CAN_EXTENDER_ID_STRUCT           *p_can_externder_ID;
    uint8                             report_len;

    report_len = p_buff[0];
    if (report_len > 120)
    {
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.rec_socket_err_number++;
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.rec_err_locate = 20;
        return FALSE;
    }

    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_loop_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_LOOP_TOOLS_2_CPU_DOWN_CMD;
    p_can_externder_ID->Dest_can_addr = DesCanID;
    p_can_externder_ID->Src_can_addr  = MONITOR_TOOLS_CAN_ID;

    memcpy(&App_loop_send_buff.send_buff[0], p_buff, report_len + 3);
    App_loop_send_buff.send_len = report_len + 3;
    app_input_can1_loop_socket(&App_loop_send_buff);

    return TRUE;
}
#endif

/*
 * Source:
 *   Original pii_tools_manual_DO_slot_CanBuf_loop() in this file.
 * Reason:
 *   Manual DO control depends on DIO configuration, real-time data, operation
 *   report storage and queue APIs, all of which are application-owned.
 */
int8 pii_tools_manual_DO_slot_CanBuf_loop(uint8 *p_buff)
{
#ifdef DO_SLOT_FUNC_RUN
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT  each_Dio_control_can_socket;
    DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report_buff;
    uint16                              cal_crc    = 0;
    uint16                              report_crc = 0;
    uint8                               DO_ID;
    INPUT_OPERATE_REPORT_INF_STRUCT     Operate_Report_inf;
    int8                                content[30]    = {0};
    int8                                param[42]      = {0};
    uint32                              temp_uint32_new;
    uint32                              temp_uint32_old;
    uint32                              temp_uint32_other_state;
    uint32                              loop_slot;
    uint8                               slot_ID;

    if (p_buff[5] != 0x80)
    {
        return FALSE;
    }
    if ((p_buff[6] != 0x55) && (p_buff[6] != 0xAA))
    {
        return FALSE;
    }
    cal_crc    = sys_CalcArrayCrc_16_Interrupt(&p_buff[7], 7, 0);
    report_crc = p_buff[15] & 0xff;
    report_crc = (report_crc << 8) + p_buff[14];
    if (cal_crc != report_crc)
    {
        return FALSE;
    }
    slot_ID = p_buff[7];
    if (p_buff[8] != (uint8)(~p_buff[9]))
    {
        return FALSE;
    }
    if (p_buff[10] != (uint8)(~p_buff[11]))
    {
        return FALSE;
    }
    if (p_buff[12] != (uint8)(~p_buff[13]))
    {
        return FALSE;
    }

    DO_ID = 0;
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        DO_ID++;
        if (DO_ID == p_buff[8])
        {
            break;
        }
    }
    if (DO_ID == 0)
    {
        return FALSE;
    }
    DO_ID = loop_slot;
    if ((DO_ID + 5) != slot_ID)
    {
        return FALSE;
    }

    each_Dio_control_can_socket.socket_len = 6;
    p_DO_can_control_queue_report_buff = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
    p_DO_can_control_queue_report_buff->DO_report_len = 4;
    if (p_buff[6] == 0x55)
    {
        p_DO_can_control_queue_report_buff->Report_type = CAN_CODE_INT_DO_REC_OUT_CLOSE;
    }
    else if (p_buff[6] == 0xAA)
    {
        p_DO_can_control_queue_report_buff->Report_type = CAN_CODE_INT_DO_REC_OUT_OPEN;
    }
    else
    {
        return FALSE;
    }

    operate_relay.operate_delay_5s = 0;
    operate_relay.operate_qd_delay_5s = 0;
    operate_relay.Tools_operate_flag = SWITCH_ON;
    operate_relay.Tools_operate_qd_flag = SWITCH_ON;
    p_DO_can_control_queue_report_buff->DO_slot_ID = DO_ID;
    p_DO_can_control_queue_report_buff->DO_Group_ID = p_buff[10] - 1;
    p_DO_can_control_queue_report_buff->DO_state = p_buff[12];
    p_DO_can_control_queue_report_buff->sum =
        sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report_buff->DO_report_len + 1);
    push_Tools_send_DIO_control_can_socket_queue(&each_Dio_control_can_socket);
    push_Tools_send_DIO_control_can_socket_queue_qd(&each_Dio_control_can_socket);

    Operate_Report_inf.Operate_ID = OPERATE_TOOLS_MANUAL_DO_OUT;
    temp_uint32_new = p_DO_can_control_queue_report_buff->DO_state;
    temp_uint32_old = ST_DIO_RT_data_lib.total_doStateCSD[slot_ID][p_DO_can_control_queue_report_buff->DO_Group_ID];

    if (p_DO_can_control_queue_report_buff->DO_Group_ID == 0)
    {
        temp_uint32_other_state = ST_DIO_RT_data_lib.total_doStateCSD[slot_ID][1];
        temp_uint32_other_state = ((temp_uint32_other_state << 8) & 0x0000ff00);
        temp_uint32_new = (temp_uint32_new & 0x000000ff) | temp_uint32_other_state;
        temp_uint32_old = (temp_uint32_old & 0x000000ff) | temp_uint32_other_state;
    }
    else
    {
        temp_uint32_other_state = ST_DIO_RT_data_lib.total_doStateCSD[slot_ID][0];
        temp_uint32_other_state = (temp_uint32_other_state & 0x000000ff);
        temp_uint32_new = ((temp_uint32_new << 8) & 0x0000ff00) | temp_uint32_other_state;
        temp_uint32_old = ((temp_uint32_old << 8) & 0x0000ff00) | temp_uint32_other_state;
    }

    Operate_Report_inf.Operate_new_state = temp_uint32_new;
    Operate_Report_inf.Operate_old_state = temp_uint32_old;
    Operate_Report_inf.state_dis_mode = REPORT_DIS_TYPE_HEX;
    Operate_Report_inf.Operate_result = 1;

    /*
     * Source before migration:
     *   This operation record belongs to the original application-side manual
     *   DO control path in st_net_receive.c.
     * Reason for this local fix:
     *   The previous merge left the string literal truncated, which broke the
     *   Core1 build before the tools_monitor common/app boundary could be
     *   verified. Keep the application behavior path unchanged and only use a
     *   valid, stable description string for the saved operation record.
     */
    sprintf(&content[0], "Tools manual DO output");
    sprintf(&param[0], "Slot:%d Group:%d State:%d",
            p_DO_can_control_queue_report_buff->DO_slot_ID,
            p_DO_can_control_queue_report_buff->DO_Group_ID,
            p_DO_can_control_queue_report_buff->DO_state);

    Input_Operate_Report_Save_Flash(&Operate_Report_inf, &content[0], &param[0]);
    return TRUE;
#else
    (void)p_buff;
    return FALSE;
#endif
}

/*
 * Source:
 *   Original pii_tools_manual_Reset_loop() in this file.
 * Reason:
 *   Reset command touches application reset state and optional OP-slot behavior,
 *   so common calls it through tools_monitor_app_manual_reset().
 */
int8 pii_tools_manual_Reset_loop(uint8 *p_buff)
{
    uint8 cal_sum;
    uint8 report_sum;

    if (p_buff[5] != 0x80)
    {
        return FALSE;
    }
    if (p_buff[6] != 0x55)
    {
        return FALSE;
    }
    if (p_buff[8] != 0xAA)
    {
        return FALSE;
    }
    cal_sum = p_buff[7] + p_buff[8];
    cal_sum = cal_sum & 0xff;
    report_sum = p_buff[9] & 0xff;
    if (cal_sum != report_sum)
    {
        return FALSE;
    }
#ifdef OP_SLOT_FUNC_RUN
    if (Equ_DIO_G1_cfg_inf.OP_slot_run_flag == SWITCH_ON)
    {
        set_HHZT_LAST_for_replace_cpu();
    }
#endif

    all_resetcmd_flag.g_u8RstFlag_Mst[TOOL_RST] = SWITCH_ON;
    Tools_Reset_operate_prog();

    return TRUE;
}
