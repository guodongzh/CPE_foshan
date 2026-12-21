/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_receive.c
 *@brief      Common debug-tool monitor receive scheduler.
 ******************************************************************************/
#include <string.h>
#ifdef	WINNT
#include "tools_monitor_private_win.h"
#else
#include "tools_monitor_private.h"
#include "tools_monitor/include/tools_monitor_app_adapter.h"
#endif


// 接收工具以太网报文处理主程序
bool Process_Tools_EthRec_main(NET_RAW_PKG_INFO *pInfo)
{
    TOOLS_MONITOR_ETH_COMM_STATE_BASE *p_each_comm_state_monitor_inf_port;
    uint16                             MsgLen   = 0;
    uint8                              SrcCanID = 0;
    uint8                              DesCanID = 0;
    uint8                              Can_code_ID;
    uint32                             loop_i;
    uint8                              rpt_sum;
    uint8                              cal_sum;
    uint8                             *p_report_buff;

    /*
     * Source:
     *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
     *
     * Reason:
     *   The application owns the real run-info object. Common must only use it
     *   after tools_monitor_register_run_info() has provided the public prefix.
     */
    if (g_tools_monitor_run_inf == (TOOLS_MONITOR_RUN_INF_BASE *)0)
    {
        return FALSE;
    }

    if (g_tools_monitor_all_comm_state == (TOOLS_MONITOR_ALL_COMM_STATE_BASE *)0)
    {
        return FALSE;
    }

#if ((TOOLS_MONITOR_CFG_KAIPU_TEST_MODE) && (TOOLS_MONITOR_CFG_WATCHDOG_ENABLE))
    /*
     * Source macro dependency:
     *   KAIPU_TEST_MODE + WATCHDOG_FUNC from Core1 must_all_include.h.
     * Reason:
     *   common cannot read watchdog_monitor directly. The application adapter
     *   reports whether the debug tool should be blocked while watchdog testing.
     */
    if (tools_monitor_app_watchdog_is_busy() == SWITCH_ON)
    {
        return FALSE;
    }
#endif

    g_tools_monitor_run_inf->rec_tools_PortType    = (uint8)pInfo->PortType;
    g_tools_monitor_run_inf->rec_tools_Src_Slot_ID = (uint8)pInfo->Src_Slot_ID;
    g_tools_monitor_run_inf->rec_tools_Src_Port_ID = (uint8)pInfo->Src_Port_ID;

    if (pInfo->PortType == INSIDE_HECTO_METH_TYPE)
    {
        p_each_comm_state_monitor_inf_port = &g_tools_monitor_all_comm_state->inside_eth_comm_state_monitor_inf;
    }
    else
    {
        p_each_comm_state_monitor_inf_port = &g_tools_monitor_all_comm_state->eth_comm_state_monitor_inf[(pInfo->Src_Port_ID >> 1)];
    }

    if (g_tools_monitor_run_inf->rec_tools_Src_Port_ID > 32)
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 1;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 1;
        return FALSE;
    }

    if (pInfo->nEtherType != ETHTYPE_TOOLS)
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 2;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 2;
        return FALSE;
    }

    // 这部分代码调试时先注释掉，等确定了再开启
#if 0
    if (g_tools_monitor_run_inf->rec_tools_delay_time_10ms < 50)
    {
        // 刚收到工具的500ms以内退出
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 3;
        return FALSE;
    }

    // 比较目的MAC地址是否正确
    for (loop_i = 0; loop_i < 6; loop_i++)
    {
        if (pInfo->dstMac[loop_i] != g_tools_monitor_run_inf->self_slot_SrcMac[loop_i])
        {
            g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
            g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 4;
            return FALSE;
        }
    }
#endif

    p_report_buff = (uint8 *)&pInfo->pRawPkg[0];
    DesCanID      = p_report_buff[0];
    SrcCanID      = p_report_buff[1];
    Can_code_ID   = p_report_buff[2];

    if (Can_code_ID != CAN_CODE_LOOP_TOOLS_2_CPU_DOWN_CMD)
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 5;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 5;
        return FALSE;
    }

    MsgLen = p_report_buff[3] + (p_report_buff[4] * 0x100);
    if ((MsgLen < 3) || (MsgLen > MAX_NET_SOCKET_LENGTH - 3))
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 6;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 6;
        return FALSE;
    }

    if (SrcCanID != MONITOR_TOOLS_CAN_ID)
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 7;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 7;
        return FALSE;
    }

    g_tools_monitor_run_inf->self_slot_Can_ID = DesCanID;
    if ((DesCanID != g_tools_monitor_run_inf->self_slot_Can_ID) && (DesCanID >= CPU_2_DIO_CAN_GROUP_ID))
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 8;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 8;
        return FALSE;
    }

    cal_sum = sys_CalcCheckSum_8(&p_report_buff[3], MsgLen + 2);
    rpt_sum = p_report_buff[4 + MsgLen + 1];
    if (rpt_sum != cal_sum)
    {
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_socket_err_number++;
        g_tools_monitor_all_comm_state->Tools_comm_state_monitor_inf.rec_err_locate = 9;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 9;
        return FALSE;
    }

#if TOOLS_MONITOR_CFG_DIO_FORWARD_ENABLE
    /*
     * Source macro dependency:
     *   DI_SLOT_FUNC_RUN/DO_SLOT_FUNC_RUN/AI_SLOT_FUNC_RUN from all_DIO_include.h.
     * Reason:
     *   common keeps only the routing decision; actual CAN queue forwarding stays
     *   in the application adapter because it depends on app_DIO_prog structures.
     */
    if (DesCanID < CPU_2_DIO_CAN_GROUP_ID)
    {
        int8 ret_val                                                    = tools_monitor_app_forward_tools_to_dio(&p_report_buff[3], DesCanID);
        monitor_tools_eth_check_send_report.rec_tools_heart_report_flag = SWITCH_ON;
        monitor_tools_eth_check_send_report.heart_life_time             = 0;
        return ret_val;
    }
#endif

    for (loop_i = 0; loop_i < 6; loop_i++)
    {
        g_tools_monitor_run_inf->slot_2_Tools_DstMac[loop_i] = pInfo->rmtMac[loop_i];
    }

    g_tools_monitor_run_inf->rec_tools_delay_time_10ms = 0;
    Process_Tools_Lo_EthRec_Data(&p_report_buff[3]);
    p_each_comm_state_monitor_inf_port->rec_socket_ok_number++;
    monitor_tools_eth_check_send_report.rec_tools_heart_report_flag = SWITCH_ON;
    monitor_tools_eth_check_send_report.heart_life_time             = 0;

    return TRUE;
}

// p_buff--为以太网接收缓存区，从17个字节开始，Len(APDU长度开始）
int8 Process_Tools_Lo_EthRec_Data(uint8 *p_buff)
{
    uint8 interface_main_ID;
    uint8 interface_sub1_ID;
    uint8 interface_sub2_ID;

    interface_main_ID = p_buff[2];
    interface_sub1_ID = p_buff[3];
    interface_sub2_ID = p_buff[4];

    if ((interface_main_ID == 0x7E) && (interface_sub1_ID == 1) && (interface_sub2_ID == 1))
    {
        // 工具心跳报文,返回装置心跳报文
        if (p_buff[6] == 0x01)
        {
            if (monitor_tools_eth_check_send_report.rec_tools_heart_report_flag == SWITCH_ON)
            {
				input_monitor_tools_life_time(3 * 50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
                monitor_tools_eth_check_send_report.send_other_report_type = SEND_OTHER_REPORT_HEART_TYPE;

            }
            else
            {
				input_monitor_tools_life_time(3 * 50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
                monitor_tools_eth_check_send_report.send_other_report_type = SEND_OTHER_REPORT_DIO_CFG_TYPE;

            }
            return TRUE;
        }
        return FALSE;
    }

    if ((interface_main_ID == 0x7D) && (interface_sub1_ID == 1) && (interface_sub2_ID == 1))
    {
        if (p_buff[6] == 0x01)
        {
			input_monitor_tools_life_time(3 * 50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
            monitor_tools_eth_check_send_report.send_other_report_type = SEND_OTHER_REPORT_DIO_CFG_TYPE;
            return TRUE;
        }
        return FALSE;
    }

    memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
    memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 10);
	monitor_tools_eth_check_send_report.send_continue_ram_flag = 0;				//清连续调取内存标志
#if TOOLS_MONITOR_CFG_AD_SAMP_ENABLE
    if (3 == interface_main_ID)			//刻度校正
	{		
		if(interface_sub1_ID == 1)		//直流校正
		{
			if(interface_sub2_ID == 1)		//手动校正
			{
				if (tools_monitor_app_hand_set_dc_scale(p_buff) == FALSE)
				{
					return FALSE;
				}
				input_monitor_tools_life_time(50 * 10, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
				return TRUE;
			}

			if(interface_sub2_ID == 2)		//自动校正
			{
				int32 ret_val = tools_monitor_app_auto_set_dc_scale(p_buff);
				if (ret_val == FALSE)
				{
					return FALSE;
				}
				input_monitor_tools_life_time(50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
				return TRUE;							
			}
		}

		if(interface_sub1_ID == 2)				//交流校正
		{
			if(interface_sub2_ID == 1)			//手动校正
			{
				if (tools_monitor_app_hand_set_ac_scale(p_buff) == FALSE)
				{
					return FALSE;
				}
				input_monitor_tools_life_time(50 * 10, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
				return TRUE;
			}

			if(interface_sub2_ID == 2)			//自动校正
			{
				int32 ret_val = tools_monitor_app_auto_set_ac_scale(p_buff);
				if (ret_val == FALSE)
				{
					return FALSE;
				}
				input_monitor_tools_life_time(50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
				return TRUE;								
			}
		}
	}
#endif

    if (4 == interface_main_ID)
    {
        if (0x01 == (p_buff[6] & 0xff))
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 2);
        }
        else if (0x10 == (p_buff[6] & 0xff))
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, (p_buff[7] * (p_buff[8] * 4 + 1) + 4));
        }
    }

    if (5 == interface_main_ID)
    {
        if (1 == interface_sub1_ID)
        {
            if ((0x55 == (p_buff[6] & 0xff)) || (0xaa == (p_buff[6] & 0xff)))
            {
                return tools_monitor_app_manual_do_control(p_buff); // 传动开出
            }
        }
        if (3 == interface_sub1_ID)
        {
            return tools_monitor_app_manual_reset(p_buff); // 装置复归
        }
        if (4 == interface_sub1_ID)
        {
            return tools_monitor_app_internal_command(p_buff); // 内部命令
        }
    }

    if (6 == interface_main_ID)			//实时数据
    {
        if ((interface_sub1_ID == 1) || (interface_sub1_ID == 2) || (interface_sub1_ID == 6) || (interface_sub1_ID == 11))
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 11);
        }

        if (interface_sub1_ID == 8)
        {
#if TOOLS_MONITOR_CFG_FT3_SUB_ENABLE
            if (interface_sub2_ID == 1)
            {
                int32 ret_val = tools_monitor_app_ft3Sub_rt_monitor(p_buff);
                if (ret_val == FALSE)
                {
                    return FALSE;
                }
                input_monitor_tools_life_time(50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
                return TRUE;
            }
#endif

#if TOOLS_MONITOR_CFG_FT3_PUB_ENABLE
            if (interface_sub2_ID == 3)			//仿照FT3Sub编写
            {
				return	FALSE;
            }
#endif

        }

        if (interface_sub1_ID == 10)
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 11);
        }
    }

    if (8 == interface_main_ID)					//调取内存信息
    {
        memcpy(monitor_tools_eth_check_send_report.param, p_buff + 6, 12);
/*
#if TOOLS_MONITOR_CFG_KAIPU_TEST_MODE
        if (monitor_tools_eth_check_send_report.param[0] == 0x81)
        {
            return tools_monitor_app_handle_memory_falsify(&p_buff[6]);
        }
#endif
*/
    }

    if (9 == interface_main_ID)
    {
        if (0x01 == (p_buff[7] & 0x0f))
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 5);
        }
        else if (0x02 == (p_buff[7] & 0x0f))
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 13);
        }
        else if (0x03 == (p_buff[7] & 0x0f))
        {
            memset(monitor_tools_eth_check_send_report.param, 0, sizeof(monitor_tools_eth_check_send_report.param));
            memcpy(monitor_tools_eth_check_send_report.param, p_buff + 5, 11);
        }
    }

    input_monitor_tools_life_time(3 * 50, interface_main_ID, interface_sub1_ID, interface_sub2_ID);
    return TRUE;
}