/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_dispatch.c
 *@brief      Common pToolFunCall dispatch entry for debug-tool monitor pages.
 ******************************************************************************/
#ifdef	WINNT
#include "tools_monitor_private_win.h"
#else
#include "tools_monitor_private.h"
#include "tools_monitor/include/tools_menu_item.h"
#endif
/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
 *
 * Reason for migration:
 *   The dispatch rule only depends on the fixed tool menu protocol and the
 *   common pToolFunCall table. It is moved to common so applications only need
 *   to provide concrete input_st_2_tools_* page implementations.
 */
int8 input_st_2_tools_up_inf_main(uint8 *p_buff, uint32 *p_report_len)
{
    int32 iHmiMainID;
    int32 iHmiSub1ID;
    int32 iHmiSub2ID;

    if (g_tools_monitor_all_comm_state == (TOOLS_MONITOR_ALL_COMM_STATE_BASE *)0)
    {
        return FALSE;
    }

    if ((monitor_tools_eth_check_send_report.main_ID < 1) ||
        (monitor_tools_eth_check_send_report.sub1_ID < 1) ||
        (monitor_tools_eth_check_send_report.sub2_ID < 1))
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_err_locate = 20;
        return FALSE;
    }

    if ((monitor_tools_eth_check_send_report.main_ID >= MAX_MAIN_UI_COUNT) ||
        (monitor_tools_eth_check_send_report.sub1_ID >= MAX_SUB1_UI_COUNT) ||
        (monitor_tools_eth_check_send_report.sub2_ID >= MAX_SUB2_UI_COUNT))
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_err_locate = 21;
        return FALSE;
    }

    iHmiMainID = monitor_tools_eth_check_send_report.main_ID - 1;
    iHmiSub1ID = monitor_tools_eth_check_send_report.sub1_ID - 1;
    iHmiSub2ID = monitor_tools_eth_check_send_report.sub2_ID - 1;

    if (pToolFunCall[iHmiMainID][iHmiSub1ID][iHmiSub2ID] != (handler)0)
    {
        if (pToolFunCall[iHmiMainID][iHmiSub1ID][iHmiSub2ID](p_buff, p_report_len) == FALSE)
        {
            g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_err_number++;
            g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_err_locate = 22;
            return FALSE;
        }
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_ok_number++;
    }
    else
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.send_err_locate = 23;
    }

    return TRUE;
}
