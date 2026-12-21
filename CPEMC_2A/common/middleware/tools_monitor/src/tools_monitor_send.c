/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_send.c
 *@brief      Common debug-tool monitor send scheduler.
 ******************************************************************************/
#include <string.h>
#ifdef	WINNT
#include "tools_monitor_private_win.h"
#else
#include "tools_monitor_private.h"
#include "tools_monitor/include/tools_menu_item.h"
#endif
/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_net_send.c
 *
 * These objects belong to the common transport scheduler after migration.
 * Application page implementations still access them directly, so the names and
 * structure layout are kept unchanged for source/link compatibility.
 */
MONITOR_TOOLS_CHECK_SEND_REPORT_STRUCT monitor_tools_eth_check_send_report;

static uint8 tools_monitor_net_send_buff[MAX_TOOLS_NET_SOCKET_LENGTH];

void input_monitor_tools_life_time(uint32 life_time, uint32 main_ID, uint32 sub1_ID, uint32 sub2_ID)
{
    monitor_tools_eth_check_send_report.send_report_flag = SENDING_REPORT;
    monitor_tools_eth_check_send_report.sendlife_time    = 2 * life_time;
    monitor_tools_eth_check_send_report.main_ID          = main_ID;
    monitor_tools_eth_check_send_report.sub1_ID          = sub1_ID;
    monitor_tools_eth_check_send_report.sub2_ID          = sub2_ID;
    monitor_tools_eth_check_send_report.send_report_seq  = 0;
}


void clear_eth_life_time(void)
{
    monitor_tools_eth_check_send_report.send_report_flag       = 0;
    monitor_tools_eth_check_send_report.sendlife_time          = 0;
    monitor_tools_eth_check_send_report.main_ID                = 0;
    monitor_tools_eth_check_send_report.sub1_ID                = 0;
    monitor_tools_eth_check_send_report.sub2_ID                = 0;
    monitor_tools_eth_check_send_report.send_report_seq        = 0;
    monitor_tools_eth_check_send_report.send_other_report_type = 0;
	monitor_tools_eth_check_send_report.send_continue_ram_flag = 0;
}



int8 Send_Tools_many_eth(void)
{
    uint32 report_len = 0;
    uint8 *p_msg;
    uint32 loop_i;
    ENET_SEND_PORT_DEF_STRUCT enet_send_port_def;
    uint32 bit_map;

    /*
     * Source:
     *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
     *
     * Reason:
     *   The common send scheduler needs only the registered public run-info
     *   prefix. Return early if an application has not registered its real
     *   monitor object yet.
     */
    if (g_tools_monitor_run_inf == (TOOLS_MONITOR_RUN_INF_BASE *)0)
    {
        return FALSE;
    }

    if (g_tools_monitor_all_comm_state == (TOOLS_MONITOR_ALL_COMM_STATE_BASE *)0)
    {
        return FALSE;
    }

    memset(tools_monitor_net_send_buff, 0, sizeof(tools_monitor_net_send_buff));
    p_msg = &tools_monitor_net_send_buff[8];

    if (monitor_tools_eth_check_send_report.send_other_report_type != 0)
    {


        if (monitor_tools_eth_check_send_report.send_other_report_type == SEND_OTHER_REPORT_HEART_TYPE)
        {
            tools_monitor_net_send_buff[5] = 0x7E;
            tools_monitor_net_send_buff[6] = 1;
            tools_monitor_net_send_buff[7] = 1;
            input_st_2_tools_comm_heart(p_msg, &report_len);
        }
        else if (monitor_tools_eth_check_send_report.send_other_report_type == SEND_OTHER_REPORT_DIO_CFG_TYPE)
        {
            tools_monitor_net_send_buff[5] = 0x7D;
            tools_monitor_net_send_buff[6] = 1;
            tools_monitor_net_send_buff[7] = 1;
            input_st_2_tools_comm_DIO_cfg(p_msg, &report_len);
        }
        else
        {
            clear_eth_life_time();
            return FALSE;
        }

        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_ok_number++;
        monitor_tools_eth_check_send_report.send_other_report_type = 0;
    }
    else
    {
        tools_monitor_net_send_buff[5] = monitor_tools_eth_check_send_report.main_ID;
        tools_monitor_net_send_buff[6] = monitor_tools_eth_check_send_report.sub1_ID;
        tools_monitor_net_send_buff[7] = monitor_tools_eth_check_send_report.sub2_ID;

        if (input_st_2_tools_up_inf_main(p_msg, &report_len) == FALSE)
        {
			clear_eth_life_time();
            return FALSE;
        }
    }

    if ((report_len < 2) || (report_len > MAX_TOOLS_NET_SOCKET_LENGTH - 9))
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_err_locate = 2;
        clear_eth_life_time();
        return FALSE;
    }

    tools_monitor_net_send_buff[0] = MONITOR_TOOLS_CAN_ID;
    tools_monitor_net_send_buff[1] = g_tools_monitor_run_inf->self_slot_Can_ID;
    tools_monitor_net_send_buff[2] = CAN_CODE_LOOP_CPU_2_TOOLS_UP_CMD;
    tools_monitor_net_send_buff[3] = (report_len + 3) & 0xff;
    tools_monitor_net_send_buff[4] = ((report_len + 3) >> 8) & 0xff;
    tools_monitor_net_send_buff[report_len + 5 + 3] = sys_CalcCheckSum_8(&tools_monitor_net_send_buff[3], report_len + 3 + 2);

    report_len = report_len + 5 + 3 + 1;
    if (report_len <= 64)
    {
        for (loop_i = report_len; loop_i < 64; loop_i++)
        {
            tools_monitor_net_send_buff[loop_i] = 0;
        }
        report_len = 64;
    }

    memset(&enet_send_port_def, 0, sizeof(enet_send_port_def));
    enet_send_port_def.enet_send_Port_type = g_tools_monitor_run_inf->rec_tools_PortType;

    bit_map = 0x01;
    for (loop_i = 0; loop_i < g_tools_monitor_run_inf->rec_tools_Src_Port_ID; loop_i++)
    {
        bit_map = bit_map << 1;
    }

#if TOOLS_MONITOR_CFG_PLATFORM_TI829
    enet_send_port_def.nEthMask[1] = bit_map;
#else
    enet_send_port_def.nEthMask[0] = bit_map;
#endif

    statistics_eth_send_number(&enet_send_port_def);
    if (sendto_raw_socket(0,
                          ETH_SEND_TOOLS_SOCKET_ID,
                          &tools_monitor_net_send_buff[0],
                          report_len,
                          0,
                          enet_send_port_def,
                          &g_tools_monitor_run_inf->slot_2_Tools_DstMac[0],
                          htons_86(ETHTYPE_TOOLS),
                          0) == TRUE)
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_ok_number++;
    }
    else
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_err_locate = 3;
    }

    return TRUE;
}

void statistics_eth_send_number(ENET_SEND_PORT_DEF_STRUCT *p_Enet_send_port_def)
{
    TOOLS_MONITOR_ETH_COMM_STATE_BASE *p_eth_net_comm_state_monitor_inf;
    uint32 loop_i;
    uint32 bit_map;

    if (g_tools_monitor_all_comm_state == (TOOLS_MONITOR_ALL_COMM_STATE_BASE *)0)
    {
        return;
    }

    if (p_Enet_send_port_def->enet_send_Port_type == INSIDE_HECTO_METH_TYPE)
    {
        bit_map = 1;
        if ((p_Enet_send_port_def->nEthMask[0] & bit_map) == bit_map)
        {
            p_eth_net_comm_state_monitor_inf = &g_tools_monitor_all_comm_state->inside_eth_comm_state_monitor_inf;
            p_eth_net_comm_state_monitor_inf->send_socket_ok_number++;
        }
        return;
    }

    if (p_Enet_send_port_def->enet_send_Port_type == OUTSIDE_HECTO_METH_TYPE)
    {
        bit_map = 1;
        for (loop_i = 0; loop_i < TOOLS_MONITOR_CFG_MAX_ETH_NETPORT_NUMBER; loop_i++)
        {
            if ((p_Enet_send_port_def->nEthMask[0] & bit_map) == bit_map)
            {
                p_eth_net_comm_state_monitor_inf = &g_tools_monitor_all_comm_state->eth_comm_state_monitor_inf[loop_i];
                p_eth_net_comm_state_monitor_inf->send_socket_ok_number++;
            }
            bit_map = (bit_map << 2);
        }
    }
}
