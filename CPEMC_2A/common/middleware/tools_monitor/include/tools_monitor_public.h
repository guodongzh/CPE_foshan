/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_public.h
 *@brief      Public base structures registered by the application for tools monitor.
 ******************************************************************************/
#ifndef __TOOLS_MONITOR_PUBLIC_H_
#define __TOOLS_MONITOR_PUBLIC_H_ 1

#include <stddef.h>
#include "common_lib_base_types.h"
#include "tools_monitor/include/tools_monitor_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.h
 *
 * Reason:
 *   These fields are the common scheduler-owned part of tools_monitor_run_inf.
 *   The application embeds this structure as the first member of
 *   TOOLS_MONITOR_RUN_INF_STRUCT and registers &tools_monitor_run_inf.base.
 *   Common code only sees this base object, so future common fields are added
 *   in one place instead of duplicating a prefix list in the application struct.
 */
typedef struct
{
    uint32 rec_tools_delay_time_10ms;
    uint8  rec_tools_PortType;     // 接收工具的网络类型
    uint8  rec_tools_Src_Slot_ID;  // 接收工具的网络槽位序号
    uint8  rec_tools_Src_Port_ID;  // 接收工具的网络端口序号,从0开始，每个网口占2个Bit

    uint8  self_slot_SrcMac[6];         // 本插件的源Mac
    uint8  self_slot_Can_ID;            // 本插件的Can_ID
    uint8  slot_2_Tools_DstMac[6];      // 本插件发送给工具的目的MAC地址
    uint32 rec_tools_net_err_number;    // 以太网出错次数
    uint32 rec_tools_net_err_location;  // 以太网出错定位

    uint32 Macro_Define_Func_state_flag;		// 宏定义状态
	uint32 Net_Storm_define_Func_state_flag;	//风暴定义状态

    uint32 Equ_alarm_state_flag;      // 装置告警状态
    uint32 Equ_alarm_state_flag_bak;  // 装置告警状态
    uint32 Equ_alarm_state_flag_number[32];

    uint32 st_alarm_state_flag;  // 智能终端运行告警状态
    uint32 st_alarm_state_flag_bak;
    uint32 st_alarm_state_flag_number[32];

    uint32 mu_alarm_state_flag;      // 合并单元运行告警状态
    uint32 mu_alarm_state_flag_bak;  // 合并单元运行告警状态
    uint32 mu_alarm_state_flag_number[32];

    uint32 other_alarm_state_flag;      // 其它告警状态
    uint32 other_alarm_state_flag_bak;  // 其它告警状态
    uint32 other_alarm_state_flag_number[32];

    uint32 Equ_test_inf[24];    // 装置调试信息
    uint32 St_test_inf[24];     // 智能终端调试信息
    uint32 Mu_test_inf[24];     // 合并单元调试信息
    uint32 other_test_inf[24];  // 其它调试信息
} TOOLS_MONITOR_RUN_INF_BASE;

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.h
 *
 * Reason:
 *   These communication-state structures are the subset used by the common
 *   monitor receive/send/dispatch scheduler. The application embeds
 *   TOOLS_MONITOR_ALL_COMM_STATE_BASE as the first member of its full
 *   ALL_COMM_STATE_MONITOR_INF_STRUCT, while app-only Goose/SV/MMI states stay
 *   outside the base object.
 */
#ifndef MAX_COMM_PORT_NUMBER
#define MAX_COMM_PORT_NUMBER 2  // 每条报文通讯口个数
#endif

// 通信中断、恢复判断
typedef struct
{
    uint32 slot_alm_flag;                           // 插件告警标志
    uint32 CommErr[MAX_COMM_PORT_NUMBER];           // 通讯断链标志，SWITCH_ON--通讯出错告警
    uint32 DataValid[MAX_COMM_PORT_NUMBER];         // 断链后收第一帧标志，数据有效标志,SWITCH_ON--数据有效
    uint32 DataValid_All;                           //=0为数据无效，双网同时断链标志，SWITCH_ON--数据有效
    uint32 RcvCfgErr[MAX_COMM_PORT_NUMBER];         // 接收配置错
    uint32 RcvCfgErr_number[MAX_COMM_PORT_NUMBER];  // 接收配置错连续出错次数
    uint32 IdleCnt[MAX_COMM_PORT_NUMBER];           // 空闲计数器
    uint32 storm_Flag[MAX_COMM_PORT_NUMBER];        // 风暴标志
    uint32 TTLtime_0_flag[MAX_COMM_PORT_NUMBER];    // 生存时间=0标志
    uint32 port_ID;
} TOOLS_MONITOR_ETH_PORT_COMM_INF_BASE;

// 通讯状态统计信息
typedef struct
{
    uint8                                cfg_flag;                    // 配置标志，SWITCH_ON
    uint8                                run_road_number;             // 总通道个数
    uint8                                DIO_Can_ID;                  // DIO的Can_ID
    uint8                                GooseSub_First_rec_Flag;     // 每个sub的第一接收标志
    uint32                               expect_rec_cnt;              // 希望获得的CNT值
    uint16                               Goose_SV_Appid;              // Goose,SV的设备号
    uint32                               send_socket_ok_number;       // 发送正确帧数
    uint32                               send_state_change_number;    // 发送变位次数
    uint32                               send_socket_err_number;      // 发送错误帧数
    uint32                               send_socket_err_number_old;  // 发送错误帧数
    uint32                               send_err_locate;             // 发送出错定位
    uint32                               not_send_time_1s;            // 不能发送计时
    uint32                               rec_socket_ok_number;        // 接收正确帧数
    uint32                               rec_state_change_number;     // 接收变位次数
    uint32                               rec_net_storm_number;        // 接收网络风暴计数
    uint32                               rec_socket_err_number;       // 接收错误帧数
    uint32                               rec_socket_err_number_old;   // 接收错误帧数
    uint32                               rec_err_locate;              // 接收出错定位
    uint32                               rec_lost_number;             // 接收丢帧次数
    uint8                                port_ID;                     // 接收端口号,针对GooseSub
    uint32                               location_err_flag;           // 插槽位置异常
    TOOLS_MONITOR_ETH_PORT_COMM_INF_BASE each_port_comm_inf;          // 每个链路通讯状态
    uint32                               not_rec_time_1s;             // 没有接收时间,用于判断断链
    uint32                               slot_alarm_state;            // 插件告警状态
    uint32                               QD_state;                    // 开入、开出插件上送的启动状态
} TOOLS_MONITOR_ETH_COMM_STATE_BASE;

typedef struct
{
    uint8  cfg_flag;                 // 配置标志，SWITCH_ON
    uint32 FT3_type;                 // FT3类型，0x10--FT3Sub 0x11--FT3Pub
    uint8  run_road_number;          // 总通道个数
    uint32 expect_rec_cnt;           // 希望获得的CNT值
    uint32 not_rec_time_1s;          // 没有接收时间,用于判断断链
    uint32 break_flag;               //=SWITCH_ON--断链
    uint32 monitor_FT3_Sub_inf[24];  // FT3Sub监视信息
} TOOLS_MONITOR_FT3_COMM_STATE_BASE;

typedef struct
{
    TOOLS_MONITOR_ETH_COMM_STATE_BASE inside_eth_comm_state_monitor_inf;                                     // 内网
    TOOLS_MONITOR_ETH_COMM_STATE_BASE eth_comm_state_monitor_inf[TOOLS_MONITOR_CFG_MAX_ETH_NETPORT_NUMBER];  // 以太网通讯监视信息
    TOOLS_MONITOR_FT3_COMM_STATE_BASE FT3_comm_state_monitor_inf[TOOLS_MONITOR_CFG_MAX_FT3_PORT_NUMBER];     // FT3通讯监视信息
    TOOLS_MONITOR_ETH_COMM_STATE_BASE Tools_comm_state_monitor_inf;                                          // 工具通讯监视信息
} TOOLS_MONITOR_ALL_COMM_STATE_BASE;

/*
 * Source of the registered objects:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
 *
 * Reason:
 *   common code reads application-owned storage through these registered base
 *   pointers. No weak full object is kept in common, which avoids duplicate
 *   ownership and keeps the common library independent from application headers.
 */
extern TOOLS_MONITOR_RUN_INF_BASE        *g_tools_monitor_run_inf;
extern TOOLS_MONITOR_ALL_COMM_STATE_BASE *g_tools_monitor_all_comm_state;

void tools_monitor_register_run_info(TOOLS_MONITOR_RUN_INF_BASE *run_info);
void tools_monitor_register_comm_state(TOOLS_MONITOR_ALL_COMM_STATE_BASE *comm_state);

#ifdef __cplusplus
}
#endif

#endif