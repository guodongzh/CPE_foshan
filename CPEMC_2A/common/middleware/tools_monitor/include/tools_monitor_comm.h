/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_comm.h
 *@brief      Debug-tool monitor transport protocol and scheduler interface.
 ******************************************************************************/
#ifndef __TOOLS_MONITOR_COMM_H_
#define __TOOLS_MONITOR_COMM_H_ 1
#ifndef	WINNT
#include <stdbool.h>
#include "enet_queue_common.h"
#endif
#include "common_lib_base_types.h"

/*
 * enet_queue_common.h uses bool in callback typedefs. Include stdbool.h above
 * and keep this wrapper as the single public monitor communication header.
 */


#ifdef __cplusplus
extern "C" {
#endif

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_net_receive.h
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_net_send.h
 *
 * These constants are part of the fixed protocol between the device and the
 * debug tool. They are moved to common because the scheduler and packet framing
 * are now common code. Application data pages still live in app_tools_prog.
 */

#define	MAX_TOOLS_NET_SOCKET_LENGTH        1500				//发送给工具的长度，考虑到内存连续调取
#define MAX_NET_SOCKET_LENGTH              256
#define ETH_REC_GOOSESUB_SOCKET_ID         1
#define ETH_REC_TOOLS_SOCKET_ID            2
#define ETH_REC_INSIDE_CORE_2_CORE_SOCKET_ID 3
#define ETH_SEND_GOOSEPUB_SOCKET_ID        1
#define ETH_SEND_SVPUB_SOCKET_ID           2
#define ETH_SEND_TOOLS_SOCKET_ID           3
#define ETH_SEND_RELAY_MMS_SOCKET_ID       4
#define ETH_SEND_MODE_CORE0                0
#define ETH_SEND_MODE_SELF_CORE            1
#define ETHTYPE_CTRL_LAN_GETH              0x88EC
#define ETHTYPE_SV                         0x88BA
#define ETHTYPE_GOOSE                      0x88B8
#define ETHTYPE_TOOLS                      0x88E1
#define ETHTYPE_RELAY_MMS                  0x4211
#define INSIDE_HECTO_METH_TYPE             0x41
#define OUTSIDE_HECTO_METH_TYPE            0x02
#define OUTSIDE_KILO_METH_TYPE             0x03

#define SENDING_REPORT                     0xaaaa
#define SEND_OTHER_REPORT_HEART_TYPE       0x01
#define SEND_OTHER_REPORT_DIO_CFG_TYPE     0x10

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_net_send.h
 *
 * ABI note:
 *   The fields are kept in the original order because many application-side
 *   strong page implementations access this global object directly. Reordering
 *   or deleting members would change offsets and break those implementations.
 */
// 检查发送报文
typedef struct
{
    uint32 send_other_report_type;
    uint32 rec_tools_heart_report_flag;
    uint32 heart_life_time;
    uint32 send_report_flag;
    uint32 sendlife_time;
    uint8  main_ID;
    uint8  sub1_ID;
    uint8  sub2_ID;
    uint32 send_report_seq;
    uint8  param[128];
	uint32	send_continue_ram_flag;					//连续调取Ram内容标志
} MONITOR_TOOLS_CHECK_SEND_REPORT_STRUCT;

// 中型报文
typedef struct
{
    uint8 Report_Len;
    uint8 main_ID;
    uint8 sub1_ID;
    uint8 sub2_ID;
    uint8 buff[20];
} MONITOR_TOOLS_CAN_SEND_REPORT_STRUCT;

extern MONITOR_TOOLS_CHECK_SEND_REPORT_STRUCT monitor_tools_eth_check_send_report;

bool Process_Tools_EthRec_main(NET_RAW_PKG_INFO *pInfo);
int8 Process_Tools_Lo_EthRec_Data(uint8 *p_buff);

int8 Send_Tools_many_eth(void);
void input_monitor_tools_life_time(uint32 life_time, uint32 main_ID, uint32 sub1_ID, uint32 sub2_ID);
void clear_eth_life_time(void);
void clear_eth_life_time_bak(void);
void statistics_eth_send_number(ENET_SEND_PORT_DEF_STRUCT *p_Enet_send_port_def);

#ifdef __cplusplus
}
#endif

#endif