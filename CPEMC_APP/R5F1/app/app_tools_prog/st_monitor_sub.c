#include <stdio.h>
#include <string.h>
#include "../app_common_prog/must_all_include.h"
#include "tools_menu_item.h"
#include "tools_monitor/include/tools_monitor_public.h"
#include "fpga_monitor_info.h"

#include "../Equ_ver_manage_prog/equ_factory_ver.h"

#ifndef	WINNT
	#include "can_ipc.h"
	#include "gpio_intr.h"
#endif

// 本插件的MAC地址
const uint8 SELF_SLOT_DEFAULT_MAC[6] = {0x00, 0x58, 0xc0, 0x82, 0x6F, 0x11};

// 工具监视信息
TOOLS_MONITOR_RUN_INF_STRUCT tools_monitor_run_inf;
// 通讯监视信息
ALL_COMM_STATE_MONITOR_INF_STRUCT all_comm_state_monitor_inf;
APP_FPGA_MONITOR_INF_STRUCT	app_fpga_monitor_inf[48];

CCD_CFG_SETTING_ALM_INF_STRUCT ccd_cfg_setting_alm_inf;  // 文件定值出错信息

uint32                         iCurrentIndex_Alm;                  // 告警报告当前索引
uint32                         iCurrentIndex_Oper;                 // 操作报告当前索引
uint32                         iCurrentIndex_Active;               // 动作报告当前索引
uint32                         iCurrentIndex_SOE;                  // SOE报告当前索引
uint32                         iCurrentIndex_Result;               // 结果报告当前索引
uint32                         iCurrentIndex_Other;                // 结果报告当前索引
EACH_INDEX_CONTENT_STRUCT      index_content_found[32];            // 找到的索引内容
uint32                         index_found_count;                  // 找到的索引个数
uint32                         report_index_send_count;            // 发送的索引个数
SOC_BLOCK_INDEX_CONTENT_STRUCT SOC_block_index_content_found[32];  // 找到的索引内容按时间块分类
uint32                         index_soc_block_found_count;        // 找到的索引块个数
uint32                         report_index_soc_block_send_count;  // 发送的索引块个数

#ifndef WINNT
extern const CPU_RAM_ADDR_STRUCT TI6442_ram_addr_c1;
#endif

// ##################################################################################
//		程序区
// ##################################################################################

void init_monitor_prog(void)
{
    uint32 loop_i;

    memset(&equ_func_define, 0, sizeof(equ_func_define));  // 清除装置功能

    memset(&all_comm_state_monitor_inf, 0, sizeof(all_comm_state_monitor_inf));
    memset(&ccd_cfg_setting_alm_inf, 0, sizeof(ccd_cfg_setting_alm_inf));

    memset(&monitor_tools_eth_check_send_report, 0, sizeof(monitor_tools_eth_check_send_report));
    memset(&tools_monitor_run_inf, 0, sizeof(tools_monitor_run_inf));

	tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Max_core1_hard_int_peroid_us = 0;
	tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Min_core1_hard_int_peroid_us =1000000L;
	tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MIN_HARD_PERIOD_TIME_US]=1000000L;


    for (loop_i = 0; loop_i < 6; loop_i++)
    {
        tools_monitor_run_inf.base.self_slot_SrcMac[loop_i] = SELF_SLOT_DEFAULT_MAC[loop_i];
    }
    tools_monitor_run_inf.base.self_slot_Can_ID = ST_MAIN_CTRL_CORE1_CAN_ID;  // 主控Can地址

    // 填写默认值
    tools_monitor_run_inf.base.slot_2_Tools_DstMac[0] = 0x00;
    tools_monitor_run_inf.base.slot_2_Tools_DstMac[1] = 0x01;
    tools_monitor_run_inf.base.slot_2_Tools_DstMac[2] = 0x03;
    tools_monitor_run_inf.base.slot_2_Tools_DstMac[3] = 0xc1;
    tools_monitor_run_inf.base.slot_2_Tools_DstMac[4] = 0x04;
    tools_monitor_run_inf.base.slot_2_Tools_DstMac[5] = 0x05;

    /*
     * Register the application-owned monitor state bases with common.
     * Source of both full objects is this file; common only keeps the embedded
     * base pointers so it does not depend on Core1 application struct layout.
     */
    tools_monitor_register_run_info(&tools_monitor_run_inf.base);
    tools_monitor_register_comm_state(&all_comm_state_monitor_inf.base);
}

// ############################################################################
//		工具以太网接收处理子程序区
// p_buff-以太网报文缓存区指针，DesCanID--Can目的地址
// #############################################################################

// #############################################################################
//		工具以太网发送子程序区
// #############################################################################
// 输入：p_buff--填写缓存区，p_report_len--报文长度
// 返回：TRUE--填写正确，FALSE--填写出错
/*
 * Migration note:
 *   input_st_2_tools_up_inf_main() is the common pToolFunCall dispatcher now.
 *   It was moved to CPEMC_2A/common/middleware/tools_monitor/src/tools_monitor_dispatch.c
 *   so app_tools_prog only keeps concrete input_st_2_tools_* page implementations.
 */

// #################################################################################
//		其它报文
// ##################################################################################

// 返回所有插件配置报文
int8 input_st_2_tools_comm_DIO_cfg(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_uint8;
    uint8 *p_slot_total;
    uint8  total_number;
    uint32 loop_slot;
    uint8  type_ID;

    p_report_uint8 = p_buff;

    *p_report_uint8 = 0x80;  // 帧序号
    p_report_uint8++;
    *p_report_uint8 = 0x01;  // 命令类型
    p_report_uint8++;
    p_slot_total = p_report_uint8;  // 总槽位个数地址
    p_report_uint8++;

    total_number = 0;

    // 填写主控插件
    *p_report_uint8 = total_number + 1;  // 总的插件序号
    total_number++;
    p_report_uint8++;

    *p_report_uint8 = MCTRL_SLOT_TYPE;  // 插件类型，主控
    p_report_uint8++;
    *p_report_uint8 = 1;  // 插件序号
    p_report_uint8++;
    *p_report_uint8 = 3;  // 槽位序号
    p_report_uint8++;
    *p_report_uint8 = 1;  // Core序号
    p_report_uint8++;
    *p_report_uint8 = ST_MAIN_CTRL_CORE1_CAN_ID;  // Can地址
    p_report_uint8++;

    // 查找DI插件投运信息
    type_ID = 0;

    for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)  // 没有投运
        {
            continue;
        }
        type_ID++;
        *p_report_uint8 = total_number + 1;  // 总的插件序号
        total_number++;
        p_report_uint8++;

        *p_report_uint8 = DI_SLOT_TYPE;  // 插件类型，DI
        p_report_uint8++;
        *p_report_uint8 = type_ID;  // 插件序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + 5;  // 槽位序号
        p_report_uint8++;
        *p_report_uint8 = 1;  // Core序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + DI_BASE_CAN_ID;  // Can地址
        p_report_uint8++;
    }
    // 查找DO插件投运信息
    type_ID = 0;
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)  // 没有投运
        {
            continue;
        }
        type_ID++;
        *p_report_uint8 = total_number + 1;  // 总的插件序号
        total_number++;
        p_report_uint8++;
        *p_report_uint8 = DO_SLOT_TYPE;  // 插件类型，DO
        p_report_uint8++;
        *p_report_uint8 = type_ID;  // 插件序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + 5;  // 槽位序号
        p_report_uint8++;
        *p_report_uint8 = 1;  // Core序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + DO_BASE_CAN_ID;  // Can地址
        p_report_uint8++;
    }

    // 查找AI插件投运信息
    type_ID = 0;
    for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)  // 没有投运
        {
            continue;
        }
        type_ID++;
        *p_report_uint8 = total_number + 1;  // 总的插件序号
        total_number++;
        p_report_uint8++;
        *p_report_uint8 = AI_SLOT_TYPE;  // 插件类型，AI
        p_report_uint8++;
        *p_report_uint8 = type_ID;  // 插件序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + 10;  // 槽位序号
        p_report_uint8++;
        *p_report_uint8 = 1;  // Core序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + AI_BASE_CAN_ID;  // Can地址
        p_report_uint8++;
    }

    // 查找OP插件投运信息
    type_ID = 0;
    for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)  // 没有投运
        {
            continue;
        }
        type_ID++;
        *p_report_uint8 = total_number + 1;  // 总的插件序号
        total_number++;
        p_report_uint8++;
        *p_report_uint8 = OP_SLOT_TYPE;  // 插件类型，OP
        p_report_uint8++;
        *p_report_uint8 = type_ID;  // 插件序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + 13;  // 槽位序号
        p_report_uint8++;
        *p_report_uint8 = 1;  // Core序号
        p_report_uint8++;
        *p_report_uint8 = loop_slot + OP_BASE_CAN_ID;  // Can地址
        p_report_uint8++;
    }

    *p_slot_total = total_number;

    *p_report_len                                              = p_report_uint8 - p_buff;
    monitor_tools_eth_check_send_report.send_other_report_type = 0;  // 发送完毕
    clear_eth_life_time();
    return TRUE;
}

// 心跳报文
int8 input_st_2_tools_comm_heart(uint8 *p_buff, uint32 *p_report_len)
{

    uint8 *p_report_uint8;
    int16  temp_int16;

    p_report_uint8 = p_buff;

    *p_report_uint8 = 0x80;  // 帧序号
    p_report_uint8++;
    *p_report_uint8 = 0x01;  // 命令类型
    p_report_uint8++;

    *p_report_uint8 = 0x78;
    p_report_uint8++;
    *p_report_uint8 = 0x56;
    p_report_uint8++;
    *p_report_uint8 = 0x34;
    p_report_uint8++;
    *p_report_uint8 = 0x12;
    p_report_uint8++;

    // 时区秒数
    temp_int16      = gps_sync_inf.Irigb_Clk_Time_Edge.sTimeZone_min;
    *p_report_uint8 = temp_int16 & 0xff;  // 低
    p_report_uint8++;
    *p_report_uint8 = (temp_int16 >> 8) & 0xff;
    p_report_uint8++;

    *p_report_len                                              = p_report_uint8 - p_buff;
    monitor_tools_eth_check_send_report.send_other_report_type = 0;  // 发送完毕
    clear_eth_life_time();
    return TRUE;
}

// ##################################################################################
//		填写以太网通讯信息
// ##################################################################################
int8 input_st_2_tools_comm_1_1_1_ETH(uint8 *p_buff, uint32 *p_report_len)
{
    uint32                                  loop_i;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;
    uint32                                  current_send_eth_num;
    static uint32                           have_send_eth_num  = 0;
    static uint32			    send_eth_ID=0;
    uint32                                  last_send_eth_Loop = 0;
    uint32                                  total_send_socket_num;
    uint8                                  *p_report_buff;

    p_comm_state_monitor_inf = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[0];

    *p_report_len = 0;
    // 获得总的发送个数
    total_send_socket_num = 0;
    for (loop_i = 0; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {
        if (p_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        if ((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_Type >= 0x10) || (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_Type == 0))
        {  // 为FT3不上送
            continue;
        }
        total_send_socket_num++;
    }

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧开始填写
        have_send_eth_num  = 0;
        last_send_eth_Loop = 0;
        send_eth_ID =0;
    }
    // 填写帧序号
    if (total_send_socket_num == 0)
    {                                                                                // 没有需要发送的帧
        p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;  // 帧序号
        p_buff[1]     = 0;                                                           // 总的帧数
        *p_report_len = 2;
        clear_eth_life_time();
        last_send_eth_Loop = 0;
        have_send_eth_num  = 0;
        return TRUE;
    }

    p_report_buff  = p_buff;
    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号
    p_report_buff++;
    *p_report_buff = total_send_socket_num;  // 总的通道个数
    p_report_buff++;

    last_send_eth_Loop   = send_eth_ID;  // Save last scan loop Number
    current_send_eth_num = 0;
    for (loop_i = last_send_eth_Loop; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {  // Modify by jin-chx at 25.01.10
        if (p_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {
            send_eth_ID++;
            continue;
        }
        if ((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_Type >= FT3_SFP_S_R_TYPE) || (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_Type == 0))
        {  // 为FT3,不显示
            send_eth_ID++;
            continue;
        }

        *p_report_buff = loop_i + 1;  // 帧序号 每帧19个Byte
        p_report_buff++;

        // SFP光模块类型
        *p_report_buff = Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_Type;
        p_report_buff++;
        // 组网类型
        *p_report_buff = Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].CommPortCfg;
        p_report_buff++;

        // 出错定位
        *p_report_buff = (uint8)p_comm_state_monitor_inf[loop_i].rec_err_locate;
        p_report_buff++;
        // 接收出错个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].rec_socket_err_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 接收正确个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].rec_socket_ok_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 发送出错定位
        *p_report_buff = (uint8)p_comm_state_monitor_inf[loop_i].send_err_locate;
        p_report_buff++;
        // 发送出错个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].send_socket_err_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_err_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_err_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_err_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 发送正确个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].send_socket_ok_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 24) & 0xff);  // 高
        p_report_buff++;

	send_eth_ID++;
        have_send_eth_num++;  // 已经发送个数
        current_send_eth_num++;
        if (current_send_eth_num >= MAX_ST_2_TOOLS_COMM_SEND_NUMBER)
        {  // 最多发送6帧
            break;
        }
    }

    // 填写帧序号
    if (have_send_eth_num >= total_send_socket_num)
    {                           // 发送完毕
        p_buff[0] |= 0x80;      // 置末尾帧标志
        clear_eth_life_time();  // 发送完毕
        last_send_eth_Loop = 0;
        have_send_eth_num  = 0;
    }
    else
    {
        monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    }

    *p_report_len = p_report_buff - p_buff;  // 报文长度
    return TRUE;
}

// ##################################################################################
//		填写CAN网通讯信息
// ##################################################################################
int8 input_st_2_tools_comm_1_1_2_CAN(uint8 *p_buff, uint32 *p_report_len)
{
    uint32                                  loop_i;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;
    uint32                                  current_send_eth_num;
    static uint32                           have_send_eth_num  = 0;
    uint32                                  last_send_eth_Loop = 0;
    uint32                                  total_send_socket_num;
    uint8                                  *p_report_buff;

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    p_comm_state_monitor_inf = (EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *)&all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
    *p_report_len            = 0;
    // 获得总的发送个数
    total_send_socket_num = 0;
    for (loop_i = 0; loop_i < MAX_CAN_NET_NUMBER; loop_i++)
    {
        if (p_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        total_send_socket_num++;
    }

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧开始填写
        have_send_eth_num  = 0;
        last_send_eth_Loop = 0;
    }
#else
    total_send_socket_num = 0;
#endif

    // 填写帧序号
    if (total_send_socket_num == 0)
    {                                                                                // 没有需要发送的帧
        p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;  // 帧序号
        p_buff[1]     = 0;                                                           // 总的帧数
        *p_report_len = 2;
        clear_eth_life_time();
        last_send_eth_Loop = 0;
        have_send_eth_num  = 0;
        return TRUE;
    }

    p_report_buff  = p_buff;
    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号
    p_report_buff++;
    *p_report_buff = total_send_socket_num;  // 总的通道个数
    p_report_buff++;

    last_send_eth_Loop   = have_send_eth_num;  // Save last scan loop Number
    current_send_eth_num = 0;
    for (loop_i = last_send_eth_Loop; loop_i < MAX_CAN_NET_NUMBER; loop_i++)
    {  // Modify by jin-chx at 25.01.10
        if (p_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        *p_report_buff = loop_i + 1;  // 帧序号 每帧19个Byte
        p_report_buff++;
        // 出错定位
        *p_report_buff = (uint8)p_comm_state_monitor_inf[loop_i].rec_err_locate;
        p_report_buff++;
        // 接收出错个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].rec_socket_err_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 接收正确个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].rec_socket_ok_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 发送出错定位
        *p_report_buff = (uint8)p_comm_state_monitor_inf[loop_i].send_err_locate;
        p_report_buff++;
        // 发送出错个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].send_socket_err_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_err_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_err_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_err_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 发送正确个数
        *p_report_buff = (uint8)(p_comm_state_monitor_inf[loop_i].send_socket_ok_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 24) & 0xff);  // 高
        p_report_buff++;

        have_send_eth_num++;  // 已经发送个数
        current_send_eth_num++;
        if (current_send_eth_num >= MAX_ST_2_TOOLS_COMM_SEND_NUMBER)
        {  // 最多发送6帧
            break;
        }
    }

    // 填写帧序号
    if (have_send_eth_num >= total_send_socket_num)
    {                           // 发送完毕
        p_buff[0] |= 0x80;      // 置末尾帧标志
        clear_eth_life_time();  // 发送完毕
        last_send_eth_Loop = 0;
        have_send_eth_num  = 0;
    }
    else
    {
        monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    }

    *p_report_len = p_report_buff - p_buff;  // 报文长度
    return TRUE;
}


#ifdef FT3_SUB_FUNC_RUN


// 填写FT3的FPGA通讯其它信息
void input_monitor_FT3_comm_inf(uint32 FT3_port_ID)
{
	FT3SUB_SAMP_FRAME_CFG_STRUCT           *p_FT3Sub_samp_Frame_cfg;
    EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT *p_FT3_comm_state_monitor_inf_dest;
    fpga_FT3Sub_monitor_info_t             *p_fpga_FT3Sub_monitor_src;
	fpga_gen_com_monitor_inf_t			   *p_fpga_gen_com_monitor_src;
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_sub_samp_src_lib;
	EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT	*p_each_Group_samp_FT3_sub_data_lib;	
	uint32								   FT3Sub_wr_p;
	uint32								   timestamp_new;
	uint32								   timestamp_old;
	uint32								   temp_uint32;


#ifndef WINNT
    cache_inv_com(&all_fpga_monitor_inf, sizeof(fpga_monitor_inf_t), CacheP_TYPE_ALL);
#endif
    p_FT3_comm_state_monitor_inf_dest = &all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[FT3_port_ID];

//CPU计算FT3Sub接收间隔,不抽点
	p_FT3Sub_samp_Frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[FT3_port_ID];
	p_each_port_FT3_sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[FT3_port_ID];
	FT3Sub_wr_p = p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p - 1;
	FT3Sub_wr_p = FT3Sub_wr_p & MAX_SAMP_BUFF_NUMBER;
	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[FT3Sub_wr_p];
	timestamp_new=p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp;
	FT3Sub_wr_p = FT3Sub_wr_p - 1;
	FT3Sub_wr_p = FT3Sub_wr_p & MAX_SAMP_BUFF_NUMBER;
	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[FT3Sub_wr_p];
	timestamp_old=p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp;
    timestamp_new = (((timestamp_new-timestamp_old)*8)/1000)/(p_FT3Sub_samp_Frame_cfg->FT3_Sub_Extract_point_number+1);
	p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_PERIOD_US] = timestamp_new;
	
//填写FPGA接收FT3Sub的信息
    // FPGA接收FT3出错次数
    p_fpga_FT3Sub_monitor_src = &all_fpga_monitor_inf.fpga_FT3Sub_monitor[FT3_port_ID];
    p_fpga_gen_com_monitor_src = &all_fpga_monitor_inf.fpga_port_monitor[16+FT3_port_ID];
//CPU的FT3接收状态信息
	p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SAMP_STATE] =p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_samp_state;
//CPU的FT3Sub逻辑设备序号,配置*104+CPU接收到的*104+FPGA接收到的
	temp_uint32 =p_FT3Sub_samp_Frame_cfg->FT3_Sub_Appid;
	temp_uint32 = temp_uint32 << 8;
	temp_uint32 = temp_uint32 + p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_Equ_logic_ID;
	temp_uint32 = temp_uint32 << 8;
	temp_uint32 = temp_uint32 + p_fpga_FT3Sub_monitor_src->logic_name_id;
	p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_CPU_EQU_LOGIC_ID] =temp_uint32;


// FPGA接收出错计数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_REC_ERR_NUMBER] = p_fpga_gen_com_monitor_src->fpga_err_cnt;
// FPGA接收出错定位
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_REC_ERR_LOCATION] =p_fpga_gen_com_monitor_src->fpga_err_locate;

// FT3Sub的FPGA插值正确次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_INTERPOLATE_OK_NUMBER] =p_fpga_FT3Sub_monitor_src->samp_OK_interpolate_OK_number;
// FT3Sub的FPGA丢点插值正确次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_LOST_INTERPOLATE_OK_NUMBER] =p_fpga_FT3Sub_monitor_src->samp_lost_interpolate_ok_number;
// FT3Sub的FPGA插值出错次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_INTERPOLATE_ERR_NUMBER] =p_fpga_FT3Sub_monitor_src->samp_lost_interpolate_err_number;
// FT3Sub的FPGA的CH1品质异常无插值次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_CH0_INVALID_INTERPOLATE_ERR_NUMBER] =p_fpga_FT3Sub_monitor_src->ch0_q_err_interpolate_err_number;

// FT3Sub的FPGA的CH2品质异常无插值次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_CH1_INVALID_INTERPOLATE_ERR_NUMBER] =p_fpga_FT3Sub_monitor_src->ch1_q_err_interpolate_err_number;

// FT3Sub的FPGA的CH3品质异常无插值次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_CH2_INVALID_INTERPOLATE_ERR_NUMBER] =p_fpga_FT3Sub_monitor_src->ch2_q_err_interpolate_err_number;

// FT3Sub的FPGA的CH4品质异常无插值次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_CH3_INVALID_INTERPOLATE_ERR_NUMBER] =p_fpga_FT3Sub_monitor_src->ch3_q_err_interpolate_err_number;

    // FPGA接收逻辑设备名错误累计次数
    p_FT3_comm_state_monitor_inf_dest->monitor_FT3_Sub_inf[FT3SUB_FPGA_LOGIC_NAME_ERR_NUMBER] = p_fpga_FT3Sub_monitor_src->logic_name_err_number;

}
#endif

// ##################################################################################
//		填写以太网通讯信息、CAN网、FT3
// ##################################################################################
int8 input_st_2_tools_comm_1_1_3_FT3(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef FT3_SUB_FUNC_RUN
    uint32                                  loop_i;
    EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT *p_FT3_comm_state_monitor_inf;
    FT3SUB_SAMP_FRAME_CFG_STRUCT           *p_FT3Sub_samp_frame_cfg;
    uint8                                  *p_report_uint8;
    uint32                                  FT3_Uart_port_ID;  // 发送FT3的序号
    uint32                                  find_FT3_cfg_ID;
    uint32                                  temp_uint32;
    uint32                                  FT3_monitor_road_num;
    uint32                                  run_flag;
    uint32                                  bit_map;

    if (monitor_tools_eth_check_send_report.sub2_ID != 3)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    // 命令码0x01：调取FT3投运信息
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回投运信息
        p_report_uint8++;
        *p_report_uint8 = 2 * 8 +1;  // 起始端口序号，固定从17开始
        p_report_uint8++;
        run_flag = 0;
        bit_map  = 0x01;
        for (loop_i = 0; loop_i < MAX_FT3_PORT_NUMBER; loop_i++)
        {
            if (all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_i].cfgFlag != SWITCH_ON)
            {
                bit_map = bit_map * 2;
                continue;
            }

            run_flag |= bit_map;
            bit_map = bit_map * 2;
        }
        *p_report_uint8 = run_flag & 0xff;  // FT3投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 8) & 0xff;
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 16) & 0xff;
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 24) & 0xff;
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }

    // 命令码0x10：返回FT3运行信息
    if (monitor_tools_eth_check_send_report.param[1] != 0x10)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    if (monitor_tools_eth_check_send_report.param[2] > MAX_FT3_PORT_NUMBER)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    FT3_Uart_port_ID     = 0xFF;  // FT3端口序号
    find_FT3_cfg_ID = 0;     // FT3投运序号
    for (loop_i = 0; loop_i < MAX_FT3_PORT_NUMBER; loop_i++)
    {
        if (all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        find_FT3_cfg_ID++;
        if (find_FT3_cfg_ID == monitor_tools_eth_check_send_report.param[2])
        {
            FT3_Uart_port_ID = loop_i;
            break;
        }
    }

    if (FT3_Uart_port_ID == 0xFF)
    {  // 没有找到，发送空帧
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 帧序号
        p_report_uint8++;
        *p_report_uint8 = 0;  // 总的通道个数
        p_report_uint8++;
        *p_report_uint8 = 0;  // 端口序号
        p_report_uint8++;
        *p_report_uint8 = 0;  // FT3 类型
        p_report_uint8++;

        *p_report_len = p_report_uint8 - p_buff;  // 报文长度

        clear_eth_life_time();
        return TRUE;
    }
    input_monitor_FT3_comm_inf(FT3_Uart_port_ID);

    p_FT3_comm_state_monitor_inf = &all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[FT3_Uart_port_ID];
    p_FT3Sub_samp_frame_cfg      = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[FT3_Uart_port_ID];

    FT3_monitor_road_num = 24;  // 24个信息

    p_report_uint8 = p_buff;
    // 帧序号
    *p_report_uint8 = 0x80;
    p_report_uint8++;
    // 命令码
    *p_report_uint8 = 0x10;
    p_report_uint8++;
    // FT3序号
    *p_report_uint8 = find_FT3_cfg_ID;
    p_report_uint8++;
    // SFP端口序号
    *p_report_uint8 = 8 + 1 + (FT3_Uart_port_ID/2);			//从9开始
    p_report_uint8++;
    // SFP类型FT3Sub、FT3Pub
    *p_report_uint8 = p_FT3Sub_samp_frame_cfg->FT3_Type;	// FT3 类型
    p_report_uint8++;
    // SFP端口内序号
    *p_report_uint8 = (FT3_Uart_port_ID & 0x01) + 1;  // 1 或 2
    p_report_uint8++;

    *p_report_uint8 = FT3_monitor_road_num;  // 总的通道个数
    p_report_uint8++;

    for (loop_i = 0; loop_i < FT3_monitor_road_num; loop_i++)
    {
        temp_uint32     = p_FT3_comm_state_monitor_inf->monitor_FT3_Sub_inf[loop_i];
        *p_report_uint8 = (uint8)(temp_uint32 & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((temp_uint32 >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((temp_uint32 >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((temp_uint32 >> 24) & 0xff);  // 高
        p_report_uint8++;
    }

    clear_eth_life_time();  // 发送完毕

    *p_report_len = p_report_uint8 - p_buff;  // 报文长度
    return TRUE;
#else
    return FALSE;
#endif
}

// ##################################################################################
//		填写MMI面板、DI插件、DO插件、直流插件
// ##################################################################################
int8 input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP(uint8 *p_buff, uint32 *p_report_len)
{
#if (defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN) || (defined OP_SLOT_FUNC_RUN)
    uint32                                  loop_i;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;
    uint32                                  current_send_num;
    static uint32                           have_send_num  = 0;
    static uint32                           last_send_Loop = 0;
    uint32                                  total_send_socket_num;
    uint8                                  *p_report_buff;
    uint32                                  max_group_number;
    uint32                                  can_ID_offset = 0;
    uint8                                   temp_uint8;
    uint8                                   slot_ID=0;
    uint8                                   cpu_ID;
    uint32                                  temp_uint32;

    if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // MMI插件
        p_can_comm_state_monitor_inf = &all_comm_state_monitor_inf.MMI_comm_state_monitor;
        max_group_number             = 1;
        can_ID_offset                = MONITOR_TOOLS_CAN_ID;
    }
#ifdef DI_SLOT_FUNC_RUN
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 2))
    {  // DI插件
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[0];
        max_group_number             = MAX_DICPU_NUM;
        can_ID_offset                = DI_BASE_CAN_ID;
        slot_ID                      = 4;
    }
#endif
#ifdef DO_SLOT_FUNC_RUN
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 3))
    {  // DO插件
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[0];
        max_group_number             = MAX_DOCPU_NUM;
        can_ID_offset                = DO_BASE_CAN_ID;
        slot_ID                      = 4;
    }
#endif
#ifdef AI_SLOT_FUNC_RUN
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 4))
    {  // AI插件
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[0];
        max_group_number             = MAX_AICPU_NUM;
        can_ID_offset                = AI_BASE_CAN_ID;
        slot_ID                      = 9;
    }
#endif
#ifdef OP_SLOT_FUNC_RUN
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 11))  // 操作插件OP
    {                                                                                                                    // AI插件
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[0];
        max_group_number             = MAX_OPCPU_NUM;
        can_ID_offset                = OP_BASE_CAN_ID;
        slot_ID                      = 12;
    }
#endif
    else
    {
        return FALSE;
    }

    *p_report_len = 0;
    // 获得总的发送个数
    total_send_socket_num = 0;
    for (loop_i = 0; loop_i < max_group_number; loop_i++)
    {
        if (p_can_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        total_send_socket_num++;
    }

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧开始填写
        have_send_num  = 0;
        last_send_Loop = 0;  // Add by jin-chx at 25.01.10
    }

    if (total_send_socket_num == 0)
    {  // 没有需要发送的帧
        p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        p_buff[1]     = 0;  // 通道个数
        *p_report_len = 2;
        clear_eth_life_time();  // 发送完毕Add by jin-chx at 25.01.09
        last_send_Loop = 0;     // Add by jin-chx at 25.01.10
        have_send_num  = 0;     // Add by jin-chx at 25.01.10
        return TRUE;
    }

    p_report_buff  = p_buff;
    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;
    p_report_buff++;
    *p_report_buff = total_send_socket_num;  // 通道个数
    p_report_buff++;

    current_send_num = 0;
    cpu_ID           = 1;
    for (loop_i = last_send_Loop; loop_i < max_group_number; loop_i++)
    {  // Modify by jin-chx at 25.01.10
        slot_ID++;
        if (p_can_comm_state_monitor_inf[loop_i].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        *p_report_buff = cpu_ID;  // CPU序号 每帧23个Byte
        p_report_buff++;
        cpu_ID++;
        *p_report_buff = slot_ID;  // 槽位序号DI、DO从5开始，AI从10开始，OP从13开始
        p_report_buff++;

        // Can地址
        *p_report_buff = (uint8)(can_ID_offset + loop_i);
        p_report_buff++;
        // 启动方式
        temp_uint8 = 0;
        if (can_ID_offset == DI_BASE_CAN_ID)
        {
            // DI配置启动
            if (Equ_DIO_G1_cfg_inf.DO_slot_qd_flag == SWITCH_ON)
            {  // 有外部启动DO，则DI0为带启动继电器
                if (loop_i == 0)
                {
                    temp_uint8 |= 0x01;
                }
            }
            // DI运行启动方式
            if ((p_can_comm_state_monitor_inf[loop_i].QD_state & 0x20) == 0x20)
            {  // DI插件带启动继电器
                temp_uint8 |= 0x02;
            }
        }
        else if (can_ID_offset == DO_BASE_CAN_ID)
        {
            // DO配置启动
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].qd_flag == SWITCH_ON)
            {  // 本DO配置为外部启动
                temp_uint8 |= 0x01;
            }
            // DO运行启动方式
            if ((p_can_comm_state_monitor_inf[loop_i].QD_state & 0x10) == 0x10)
            {  // DO插件外部启动
                temp_uint8 |= 0x02;
            }
        }
        *p_report_buff = temp_uint8;
        p_report_buff++;
        // Can01接收次数
        temp_uint32    = p_can_comm_state_monitor_inf[loop_i].rec_socket_can_ID_ok_number[CAN0_APP_ID] % 10000;
        temp_uint32    = (temp_uint32 * 100000) + (p_can_comm_state_monitor_inf[loop_i].rec_socket_can_ID_ok_number[CAN1_APP_ID] % 10000);
        *p_report_buff = (uint8)(temp_uint32 & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((temp_uint32 >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((temp_uint32 >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // 高
        p_report_buff++;
        // 出错定位
        *p_report_buff = (uint8)p_can_comm_state_monitor_inf[loop_i].rec_err_locate;
        p_report_buff++;
        // 接收出错个数
        *p_report_buff = (uint8)(p_can_comm_state_monitor_inf[loop_i].rec_socket_err_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_socket_err_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 接收正确个数
        *p_report_buff = (uint8)(p_can_comm_state_monitor_inf[loop_i].rec_socket_ok_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_socket_ok_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 接收变位个
        *p_report_buff = (uint8)(p_can_comm_state_monitor_inf[loop_i].rec_state_change_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_state_change_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_state_change_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].rec_state_change_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 发送正确个数
        *p_report_buff = (uint8)(p_can_comm_state_monitor_inf[loop_i].send_socket_ok_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].send_socket_ok_number >> 24) & 0xff);  // 高
        p_report_buff++;
        // 发送变位个
        *p_report_buff = (uint8)(p_can_comm_state_monitor_inf[loop_i].send_state_change_number & 0xff);  // 低
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].send_state_change_number >> 8) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].send_state_change_number >> 16) & 0xff);
        p_report_buff++;
        *p_report_buff = (uint8)((p_can_comm_state_monitor_inf[loop_i].send_state_change_number >> 24) & 0xff);  // 高
        p_report_buff++;
        have_send_num++;  // 已经发送个数
        current_send_num++;
        if (current_send_num >= MAX_ST_2_TOOLS_COMM_SEND_NUMBER)
        {  // 最多发送4帧
            break;
        }
    }
    last_send_Loop = loop_i + 1;  // Add by jin-chx at 25.01.11
    // 填写帧序号
    if (have_send_num >= total_send_socket_num)
    {  // 发送完毕
        p_buff[0] = p_buff[0] | 0x80;
        clear_eth_life_time();  // 发送完毕
        last_send_Loop = 0;     // Add by jin-chx at 25.01.11
        have_send_num  = 0;     // Add by jin-chx at 25.01.11
    }

    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号

    *p_report_len = p_report_buff - p_buff;

    return TRUE;
#else
    return FALSE;
#endif
}

// ##################################################################################
//		填写GooseSub
// ##################################################################################
// 需要填写stsq的信息
uint8 *input_each_GooseSub_stsq_report_buff(EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_eth_comm_state_monitor_inf,
                                            tGOOSESUB_STSQ_STRUCT                  *p_GooseSub_stsq,
                                            uint8                                  *p_buff)
{
    uint8 *p_report_buff;
    uint32 temp_uint32;

    p_report_buff = p_buff;

    // APPID低位
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->Goose_SV_Appid & 0xff);
    p_report_buff++;
    // APPID高位
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->Goose_SV_Appid >> 8) & 0xff);
    p_report_buff++;
    // 出错定位
    *p_report_buff = (uint8)p_eth_comm_state_monitor_inf->rec_err_locate;
    p_report_buff++;
    // 接收出错个数
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_socket_err_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_err_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_err_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_err_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收正确个数
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_socket_ok_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_ok_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_ok_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_ok_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收变位个
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_state_change_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_state_change_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_state_change_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_state_change_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收风暴个数
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_net_storm_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_net_storm_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_net_storm_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_net_storm_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // st的合成的值
    temp_uint32    = p_GooseSub_stsq->StNum;
    *p_report_buff = (uint8)(temp_uint32 & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // 高
    p_report_buff++;
    // sq的合成的值
    temp_uint32    = p_GooseSub_stsq->SqNum;
    *p_report_buff = (uint8)(temp_uint32 & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // 高
    p_report_buff++;

    return p_report_buff;
}

// 不填写stsq的信息
uint8 *input_each_GooseSub_SVSub_report_buff(EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_eth_comm_state_monitor_inf, uint8 *p_buff)
{
    uint8 *p_report_buff;
    uint32 temp_uint32;

    p_report_buff = p_buff;

    // APPID低位
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->Goose_SV_Appid & 0xff);
    p_report_buff++;
    // APPID高位
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->Goose_SV_Appid >> 8) & 0xff);
    p_report_buff++;
    // 出错定位
    *p_report_buff = (uint8)p_eth_comm_state_monitor_inf->rec_err_locate;
    p_report_buff++;
    // 接收出错个数
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_socket_err_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_err_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_err_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_err_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收正确个数
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_socket_ok_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_ok_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_ok_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_socket_ok_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收变位个
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_state_change_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_state_change_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_state_change_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_state_change_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收风暴个数
    *p_report_buff = (uint8)(p_eth_comm_state_monitor_inf->rec_net_storm_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_net_storm_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_net_storm_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_eth_comm_state_monitor_inf->rec_net_storm_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // st的合成的值
    temp_uint32    = 0;
    *p_report_buff = (uint8)(temp_uint32 & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // 高
    p_report_buff++;
    // sq的合成的值
    temp_uint32    = 0;
    *p_report_buff = (uint8)(temp_uint32 & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // 高
    p_report_buff++;

    return p_report_buff;
}

int8 input_st_2_tools_comm_GooseSub_1_2_5(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef GOOSESUB_FUNC_RUN
    uint32                                  loop_i;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;
    tGOOSESUB_STSQ_STRUCT                  *p_GooseSub_stsq;
    uint32                                  current_send_num;
    static uint32                           have_send_num  = 0;
    static uint32                           last_send_Loop = 0;  // Add by jin-chx at 25.01.10
    uint32                                  total_send_socket_num;
    uint8                                   *p_report_buff;
	uint8									max_GooseSub_send_number;
	uint8									temp_uint8;
	EACH_ETH_PORT_COMM_INF_STRUCT			*p_each_eth_port_comm_inf;

    *p_report_len = 0;
    // 获得总的发送个数
    total_send_socket_num = 0;
	max_GooseSub_send_number =3;					//每帧发送的GooseSub个数=3

    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        if (pii_gooseSub[loop_i].cfgFlag != SWITCH_ON)
        {
            continue;
        }
        total_send_socket_num++;
    }

    if (total_send_socket_num == 0)
    {  // 没有需要发送的帧
        p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        p_buff[1]     = 0;  // 通道个数
        *p_report_len = 2;
        clear_eth_life_time();  // 发送完毕
        have_send_num = 0;
        return TRUE;
    }

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧开始填写
        have_send_num = 0;
    }

    p_report_buff  = p_buff;
    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号
    p_report_buff++;
#ifdef DO_SLOT_FUNC_RUN
    *p_report_buff = 2 * total_send_socket_num + 1;  // 总通道个数 = 公共+标准+启动
#else
    *p_report_buff = total_send_socket_num + 1;  // 总通道个数 = 公共+标准
#endif

    p_report_buff++;

    current_send_num = 0;
    if ((monitor_tools_eth_check_send_report.send_report_seq == 0) || (have_send_num == 0))
    {  // 第1帧，发送GooseSub共用部分通讯监视信息
        // GooseSub共用部分通讯监视信息
        *p_report_buff = 1;  // 序号
        p_report_buff++;

		*p_report_buff = 0xFF;  //端口序号
		p_report_buff++;

		*p_report_buff = 0x80;  //告警标志,不显示断链状态
		p_report_buff++;

        *p_report_buff = ST_2_TOOLS_COMM_TYPE_GOOSE_SV_COMMON;  // 帧类型
        p_report_buff++;
        p_comm_state_monitor_inf                 = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_common;
        p_comm_state_monitor_inf->Goose_SV_Appid = 0;
        p_report_buff                            = input_each_GooseSub_SVSub_report_buff(p_comm_state_monitor_inf, p_report_buff);
        current_send_num++;
        have_send_num++;
    }
    // GooseSub通讯监视信息
    if ((have_send_num >= 1) && (have_send_num < total_send_socket_num + 1))
    {
        last_send_Loop = have_send_num - 1;
        for (loop_i = last_send_Loop; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
        {
            if (pii_gooseSub[loop_i].cfgFlag != SWITCH_ON)
            {
                continue;
            }
            *p_report_buff = loop_i + 2;  // 帧序号 每帧15个Byte		
            p_report_buff++;


			temp_uint8=pii_gooseSub[loop_i].Goosesub_net.GcbVport_A;			//序号从1开始
			if(pii_gooseSub[loop_i].Goosesub_net.Goose_Double_mode==GOOSESUB_DOUBLE_NET)			//双网
			{
				temp_uint8 |=0x80;			//为双网显示n-n+1
			}
		
			*p_report_buff = temp_uint8;  //端口序号
			p_report_buff++;

			p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i].each_port_comm_inf;

			temp_uint8=0;
			if(pii_gooseSub[loop_i].Goosesub_net.Goose_Double_mode==GOOSESUB_DOUBLE_NET)		//双网
			{
				if((p_each_eth_port_comm_inf->DataValid[0] == 0)&&(p_each_eth_port_comm_inf->DataValid[1] == 0))
				{
					temp_uint8 = 0x04;				//双网断链
				}
				else
				{
					if(p_each_eth_port_comm_inf->DataValid[0] == 0)
					{
						temp_uint8 = 0x01;				//单网A断链
					}
					if(p_each_eth_port_comm_inf->DataValid[1] == 0)
					{
						temp_uint8 = 0x02;				//单网B断链
					}
				}
			}
			else					//为单网
			{
				if(p_each_eth_port_comm_inf->DataValid[0] == 0)
				{
					temp_uint8 = 0x01;				//单网A断链
				}
			}
			*p_report_buff = temp_uint8;  //告警标志
			p_report_buff++;


            *p_report_buff = ST_2_TOOLS_COMM_TYPE_GOOSE_SV_NORMAL;  // 类型
            p_report_buff++;
            p_comm_state_monitor_inf                 = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i];
            p_comm_state_monitor_inf->Goose_SV_Appid = pii_gooseSub[loop_i].appid;
            p_GooseSub_stsq                          = &gooseSub_stsq[loop_i];
            p_report_buff                            = input_each_GooseSub_stsq_report_buff(p_comm_state_monitor_inf, p_GooseSub_stsq, p_report_buff);
            current_send_num++;
            have_send_num++;
            if (current_send_num >= max_GooseSub_send_number)
            {  // 最多发送3帧
                break;
            }
        }
    }
#ifdef DO_SLOT_FUNC_RUN
    if ((have_send_num >= total_send_socket_num + 1) && (current_send_num < max_GooseSub_send_number))
    {  // GooseSub启动帧通讯监视信息
        last_send_Loop = have_send_num - total_send_socket_num - 1;
        for (loop_i = last_send_Loop; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
        {  // GooseSub启动帧通讯监视信息
            if (pii_gooseSub[loop_i].cfgFlag != SWITCH_ON)
            {
                continue;
            }
            *p_report_buff = total_send_socket_num + 1 + loop_i + 1;  // 帧序号 每帧15个Byte
            p_report_buff++;

			temp_uint8=pii_gooseSub[loop_i].Goosesub_net.GcbVport_A;			//序号从1开始

			if(pii_gooseSub[loop_i].Goosesub_net.Goose_Double_mode==GOOSESUB_DOUBLE_NET)			//双网
			{
				temp_uint8 |=0x80;			//为双网显示n-n+1
			}
		
			*p_report_buff = temp_uint8;  //端口序号
			p_report_buff++;


			p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_i].each_port_comm_inf;

			temp_uint8=0;
			if(pii_gooseSub[loop_i].Goosesub_net.Goose_Double_mode==GOOSESUB_DOUBLE_NET)		//双网
			{
				if((p_each_eth_port_comm_inf->DataValid[0] == 0)&&(p_each_eth_port_comm_inf->DataValid[1] == 0))
				{
					temp_uint8 = 0x04;				//双网断链
				}
				else
				{
					if(p_each_eth_port_comm_inf->DataValid[0] == 0)
					{
						temp_uint8 = 0x01;				//单网A断链
					}
					if(p_each_eth_port_comm_inf->DataValid[1] == 0)
					{
						temp_uint8 = 0x02;				//单网B断链
					}
				}
			}
			else					//为单网
			{
				if(p_each_eth_port_comm_inf->DataValid[0] == 0)
				{
					temp_uint8 = 0x01;				//单网A断链
				}
			}
			*p_report_buff = temp_uint8;  //告警标志
			p_report_buff++;


            *p_report_buff = ST_2_TOOLS_COMM_TYPE_GOOSE_SV_QD;  // 类型
            p_report_buff++;

            p_comm_state_monitor_inf                 = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_i];
            p_comm_state_monitor_inf->Goose_SV_Appid = pii_gooseSub[loop_i].appid;
            p_GooseSub_stsq                          = &gooseSub_stsq_qd[loop_i];
            p_report_buff                            = input_each_GooseSub_stsq_report_buff(p_comm_state_monitor_inf, p_GooseSub_stsq, p_report_buff);
            current_send_num++;
            have_send_num++;
            if (current_send_num >= max_GooseSub_send_number)
            {  // 最多发送3帧
                break;
            }
        }
    }
    // 填写帧序号
    if (have_send_num >= (2 * total_send_socket_num + 1))
    {  // 发送完毕
        p_buff[0] |= 0x80;
        clear_eth_life_time();  // 发送完毕
        have_send_num = 0;      // Add by jin-chx at 25.01.11
    }

#else  // 没有启动的GooseSub
    // 填写帧序号
    if (have_send_num >= (total_send_socket_num + 1))
    {  // 发送完毕
        p_buff[0] |= 0x80;
        clear_eth_life_time();  // 发送完毕
        have_send_num = 0;      // Add by jin-chx at 25.01.11
    }
#endif
    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    *p_report_len = p_report_buff - p_buff;

    return TRUE;
#else
    return FALSE;

#endif
}

// ################################################################################
//	填写 GoosePub
// #################################################################################

uint8 *input_each_GoosePub_SVPub_report_buff(EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf, uint8 *p_buff)
{
    uint8 *p_report_buff;

    p_report_buff = p_buff;
    // APPID低位
    *p_report_buff = (uint8)(p_comm_state_monitor_inf->Goose_SV_Appid & 0xff);
    p_report_buff++;
    // APPID高位
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->Goose_SV_Appid >> 8) & 0xff);
    p_report_buff++;
    // 出错定位
    *p_report_buff = (uint8)p_comm_state_monitor_inf->send_err_locate;
    p_report_buff++;
    // 接收出错个数
    *p_report_buff = (uint8)(p_comm_state_monitor_inf->send_socket_err_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_socket_err_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_socket_err_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_socket_err_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收正确个数
    *p_report_buff = (uint8)(p_comm_state_monitor_inf->send_socket_ok_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_socket_ok_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_socket_ok_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_socket_ok_number >> 24) & 0xff);  // 高
    p_report_buff++;
    // 接收变位个
    *p_report_buff = (uint8)(p_comm_state_monitor_inf->send_state_change_number & 0xff);  // 低
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_state_change_number >> 8) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_state_change_number >> 16) & 0xff);
    p_report_buff++;
    *p_report_buff = (uint8)((p_comm_state_monitor_inf->send_state_change_number >> 24) & 0xff);  // 高
    p_report_buff++;

    return p_report_buff;
}

int8 input_st_2_tools_comm_GoosePub_1_2_6(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef GOOSEPUB_FUNC_RUN
    uint32                                  loop_i;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;
    uint32                                  current_send_num;
    static uint32                           have_send_num  = 0;
    uint32                                  last_send_Loop = 0;  // Add by jin-chx at 25.01.10
    uint32                                  total_send_socket_num;
    uint8                                  *p_report_buff;
    CCD_GOOSEPUB_INF_STRUCT                *p_GoosePub_inf;

    *p_report_len = 0;
    // 获得总的发送个数
    total_send_socket_num = 0;
    for (loop_i = 0; loop_i < PII_MAX_GOOSE_PUB_NUM; loop_i++)
    {
        p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[loop_i];
        if (p_GoosePub_inf->cfg_flag != SWITCH_ON)
        {
            continue;
        }
        total_send_socket_num++;
    }

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧开始填写
        have_send_num = 0;
    }

    if (total_send_socket_num == 0)
    {  // 没有需要发送的帧
        p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        p_buff[1]     = 0;  // 通道个数
        *p_report_len = 2;
        clear_eth_life_time();  // 发送完毕Add by jin-chx at 25.01.09
        last_send_Loop = 0;     // Add by jin-chx at 25.01.10
        have_send_num  = 0;     // Add by jin-chx at 25.01.10
        return TRUE;
    }

    p_report_buff  = p_buff;
    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号
    p_report_buff++;
    *p_report_buff = total_send_socket_num + 1;  // 总通道个数 = 公共+标准
    p_report_buff++;

    current_send_num = 0;
    if ((monitor_tools_eth_check_send_report.send_report_seq == 0) || (have_send_num == 0))
    {  // 第1帧，发送GoosePub共用部分通讯监视信息
        // GoosePub共用部分通讯监视信息
        *p_report_buff = 1;  // 序号
        p_report_buff++;
        *p_report_buff = ST_2_TOOLS_COMM_TYPE_GOOSE_SV_COMMON;  // 帧类型
        p_report_buff++;
        p_comm_state_monitor_inf                 = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common;
        p_comm_state_monitor_inf->Goose_SV_Appid = 0;
        p_report_buff                            = input_each_GoosePub_SVPub_report_buff(p_comm_state_monitor_inf, p_report_buff);
        current_send_num++;
        have_send_num++;
    }
    // GoosePub通讯监视信息
    if ((have_send_num >= 1) && (have_send_num < total_send_socket_num + 1))
    {
        last_send_Loop = have_send_num - 1;
        for (loop_i = last_send_Loop; loop_i < PII_MAX_GOOSE_PUB_NUM; loop_i++)
        {
            p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[loop_i];
            if (p_GoosePub_inf->cfg_flag != SWITCH_ON)
            {
                continue;
            }

            *p_report_buff = loop_i + 2;  // 帧序号 每帧15个Byte
            p_report_buff++;
            *p_report_buff = ST_2_TOOLS_COMM_TYPE_GOOSE_SV_NORMAL;  // 类型
            p_report_buff++;
            p_comm_state_monitor_inf                 = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[loop_i];
            p_comm_state_monitor_inf->Goose_SV_Appid = htons_86(p_GoosePub_inf->appid);
            p_report_buff                            = input_each_GoosePub_SVPub_report_buff(p_comm_state_monitor_inf, p_report_buff);
            current_send_num++;
            have_send_num++;
            if (current_send_num >= MAX_ST_2_TOOLS_COMM_SEND_NUMBER)
            {  // 最多发送6帧
                break;
            }
        }
    }

    // 填写帧序号
    if (have_send_num >= total_send_socket_num + 1)
    {  // 发送完毕
        p_buff[0] |= 0x80;
        clear_eth_life_time();  // 发送完毕
        have_send_num = 0;      // Add by jin-chx at 25.01.11
    }

    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号

    *p_report_len = p_report_buff - p_buff;  // 发送长度

    return TRUE;
#else
    return FALSE;
#endif
}

int8 input_st_2_tools_comm_SVSub_1_2_7(uint8 *p_buff, uint32 *p_report_len)
{


    p_buff[0]     = 0x80;
    p_buff[1]     = 0;  // 通道个数
    *p_report_len = 2;
    clear_eth_life_time();  // 发送完毕Add by jin-chx at 25.01.09
    return TRUE;
}

int8 input_st_2_tools_comm_SVPub_1_2_8(uint8 *p_buff, uint32 *p_report_len)
{
    p_buff[0]     = 0x80;
    p_buff[1]     = 0;  // 通道个数
    *p_report_len = 2;
    clear_eth_life_time();
    return TRUE;
}

int8 input_st_2_tools_comm_FT3Sub_1_2_9(uint8 *p_buff, uint32 *p_report_len)
{
    p_buff[0]     = 0x80;
    p_buff[1]     = 0;  // 通道个数
    *p_report_len = 2;
    clear_eth_life_time();

    return TRUE;
}

int8 input_st_2_tools_comm_FT3Pub_1_2_10(uint8 *p_buff, uint32 *p_report_len)
{
    p_buff[0]     = 0x80;
    p_buff[1]     = 0;  // 通道个数
    *p_report_len = 2;
    clear_eth_life_time();
    return TRUE;
}

// ###################################################################################
//	模拟Can网或Can网报文监视
// ##################################################################################
int8 input_st_2_tools_comm_CANMonitor_1_3_1(uint8 *p_buff, uint32 *p_report_len)
{
    p_buff[0]     = 0x80;
    p_buff[1]     = 0;  // 通道个数
    *p_report_len = 2;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}
int8 input_st_2_tools_comm_CANSend_1_3_2(uint8 *p_buff, uint32 *p_report_len)
{

    p_buff[0]     = 0x80;
    p_buff[1]     = 0;  // 通道个数
    *p_report_len = 2;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// #####################################################################################
//		关键信息
// ####################################################################################
// 关键信息 - >告警信息
int8 input_st_2_tools_KeyInf_AlmAll_2_1_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32 alarm_state_uint32;
    uint8 *p_report_uint8;

    if ((monitor_tools_eth_check_send_report.sub1_ID == 1) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // 装置告警信息
        alarm_state_uint32 = tools_monitor_run_inf.base.Equ_alarm_state_flag;
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 1) && (monitor_tools_eth_check_send_report.sub2_ID == 2))
    {  // 智能终端告警信息
        alarm_state_uint32 = tools_monitor_run_inf.base.st_alarm_state_flag;
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 1) && (monitor_tools_eth_check_send_report.sub2_ID == 3))
    {  // 合并单元告警信息
        alarm_state_uint32 = tools_monitor_run_inf.base.mu_alarm_state_flag;
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 1) && (monitor_tools_eth_check_send_report.sub2_ID == 4))
    {  // 其它告警信息
        alarm_state_uint32 = tools_monitor_run_inf.base.other_alarm_state_flag;
    }
    else
    {
        return FALSE;
    }

    p_report_uint8 = p_buff;

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 32;  // 通道个数
    p_report_uint8++;

    // 装置告警状态
    *p_report_uint8 = (uint8)(alarm_state_uint32 & 0xff);  // 低
    p_report_uint8++;
    *p_report_uint8 = (uint8)((alarm_state_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = (uint8)((alarm_state_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = (uint8)((alarm_state_uint32 >> 24) & 0xff);  // 高
    p_report_uint8++;

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 填写装置调试信息组合
void input_Equ_test_inf_from_dis_inter(void)
{
    TIME_TEST_INF_STRUCT share_ram_time_test_inf;
    uint32               temp_uint32;

    Read_ShareRam_Time_test_inf(&share_ram_time_test_inf);
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE0_HARD_INT_COST_TIME_US] =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_HARD_INT_COST_TIME_US];
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE1_HARD_INT_COST_TIME_US] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_cost_time_us;

//硬中断最大和最小周期us
	temp_uint32 =(tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Max_core1_hard_int_peroid_us % 10000)* 100000;;
	temp_uint32 = temp_uint32 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Min_core1_hard_int_peroid_us % 10000);
	tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE1_HARD_INT_MAX_MIN_PERIOD_US] = temp_uint32;

//软中断花费时间
	tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE1_SOFT_INT_COST_TIME_800M] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_soft_int_cost_time_800M / 800;  // 转换为us

    // 写EEPROM和FLASH次数 出错 * 10000 +正确次数
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number % 100000;
    temp_uint32 = temp_uint32 * 10000 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number;
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_WRITE_FLASH_EEPROM_NUMBER] = temp_uint32;

    // 接收PCIE百兆以太网OK帧数
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE0_REC_PCIE_METH_OK_NUMBER] =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_REC_PCIE_METH_OK_NUMBER];
    // 接收PCIE百兆以太网出错信息,次数*100+定位
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE0_REC_PCIE_METH_ERR_INF] =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_REC_PCIE_METH_ERR_INF];

    // Core0风暴信息1,报文类型+APPID
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE0_REC_PCIE_METH_STORM_INF1] =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_REC_PCIE_METH_STORM_INF1];
    // Core0风暴信息2,端口*100H+状态
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE0_REC_PCIE_METH_STORM_INF2] =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_REC_PCIE_METH_STORM_INF2];
    // Core0风暴帧数
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CORE0_REC_PCIE_METH_STORM_NUMBE] =
        share_ram_time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_REC_PCIE_METH_STORM_NUMBER];
}

#ifdef  GETH_SV_PUB_FUNC_RUN
// 将合并单元的调试信息合并
void input_mu_test_inf_from_dis_inter(void)
{
    uint32                             temp_uint32;

    // 1-填写SV不能发送信息
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_number % 10000000;
    temp_uint32 = temp_uint32 * 100 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_not_send_location;
    tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_SV_92_NOT_SEND_INF] = temp_uint32;
    // 2--SVPub同步信息, 9-2输出失步计数*1000+变化次数
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_lost_sync_number % 1000000;
    temp_uint32 = temp_uint32 * 1000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_sync_change_number % 1000);
    tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_SVPub_92_SYNC_INF] = temp_uint32;

    // 3-SVPub的CNT异常信息,超范围*105+跳变次数
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_cnt_err_number % 100000;                            // 超范围次数
    temp_uint32 = temp_uint32 * 100000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_cnt_jump_number % 100000);  // 跳变次数
    tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_SV_92_CNT_ERR_NUMBER] = temp_uint32;

    // 4-填写对齐数据库无效信息
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.input_out_lib_Data_Invalid_number % 10000000;
    temp_uint32 = temp_uint32 * 100 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.input_out_lib_Data_Invalid_location;
    tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_INPUT_OUT_LIB_DATA_INVALID_INF] = temp_uint32;

    // 5-填写SV发送数据无效信息
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_Data_Invalid_number % 10000000;
    temp_uint32 = temp_uint32 * 100 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.SVPub_92_Data_Invalid_location;
    tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_SV_92_SEND_INVALID_INF] = temp_uint32;
#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN
    // 7 9-2SV发送延时,CNT=0-PPS
    temp_uint32 = send_adj_cnt.SV_92_Cnt0_send_TimeStamp - send_adj_cnt.PPS_TimeStamp;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_SV_92_SEND_CNT0_DELAY_100NS]=(temp_uint32 *10)/FPGA_FREQ_MHZ;		//转换为100ns;
#endif

	//8 SPI配置千兆对齐延时点数和延时			延时*103+点数
	temp_uint32 = spi_mu_send_port_cfg.geth_tx_cfg.geth_point_delay.bits.GethTxDelay;
	temp_uint32 = temp_uint32 *1000 + (spi_mu_resamp_cfg.delay.bits.re_samp_p_dly % 100);
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_SPI_ALIGN_DELAY_100NS_P]=temp_uint32;

	//10 千兆同失步跳变次数，失到同*105+同到失	
	temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_lost_2_sync_number;
	temp_uint32 = temp_uint32 *100000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_sync_2_lost_number % 100000);
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_SYNC_LOST_NUMBER]=temp_uint32;


//11 千兆同步失步持续时间s,同步*105+失步
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_sync_continue_time_s % 100000;
	temp_uint32 = temp_uint32 *100000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_lost_continue_time_s % 100000);
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_SYNC_LOST_CONTINUE_S]=temp_uint32;

	//12 千兆接收丢帧次数,回调*105+接收丢帧
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_call_err_number % 10000;
	temp_uint32 = temp_uint32 *100000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_rec_lost_number % 100000);
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_LOST_NUMBER]=temp_uint32;
#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN	
	//13 千兆网FPGA发送延时100ns,CNT=0-PPS
	temp_uint32 = all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.Geth_send_TimeStamp-send_adj_cnt.PPS_TimeStamp;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_GETH_FPGA_SEND_CNT0_DELAY_100NS]=(temp_uint32*10)/FPGA_FREQ_MHZ;		//转换为100ns
#endif


	//14 FT3接收回调空帧和丢帧次数,回调*100000+丢帧
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_call_err_number % 10000;
	temp_uint32 = temp_uint32 *100000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_rec_lost_number % 100000);
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_FT3SUB_LOST_NUMBER]=temp_uint32;


	//15 -填写AD出错信息
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_number;
	temp_uint32 = temp_uint32 *100 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_err_location % 10000000;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_AD_SAMP_ERR_INF]=temp_uint32;

//16- AD采样丢帧次数,回调*105+接收丢帧
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_call_err_number % 10000;
	temp_uint32 = temp_uint32 *100000 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_rec_lost_number % 100000);
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_AD_SAMP_LOST_REPORT_NUM]=temp_uint32;

	//18- AD插值丢帧信息,次数*100+定位
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_Lagrange_Lost_number % 10000000;
	temp_uint32 = temp_uint32 *100 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_Lagrange_Lost_location;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_AD_REC_LAGRANGE_LOST_INF]=temp_uint32;

	//19-AD插值无效信息,次数*100+定位
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_Lagrange_Invalid_number % 10000000;
	temp_uint32 = temp_uint32 *100 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_Lagrange_Invalid_location;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_AD_REC_LAGRANGE_INVALID_INF]=temp_uint32;

	//20 AD采样5V越低限次数,越I限*10000+越II限
	temp_uint32 =tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.mu_test_inf_5V_L % 10000;
	temp_uint32 = temp_uint32 *10000 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.mu_test_inf_5V_LL % 10000;
	tools_monitor_run_inf.base.Mu_test_inf[TEST_MU_RUN_AD_5V_LOW_NUMBER]=temp_uint32;
}
#endif

// 填写智能终端的组合信息
void input_st_test_inf_from_dis_inter(void)
{
    uint32 temp_uint32;

    // GooseSub网络风暴信息1,次数*100H+FPGA的状态
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_Number % 1000000;
    temp_uint32 = temp_uint32 * 0x1000;
    temp_uint32 = temp_uint32 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_Fpga_state & 0xff);
    tools_monitor_run_inf.base.St_test_inf[TEST_ST_RUN_GOOSESUB_STORM_INF1] = temp_uint32;
    // GooseSub网络风暴信息2,端口*1000+AB网
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_Eth_ID % 1000000;
    temp_uint32 = temp_uint32 * 1000;
    temp_uint32 = temp_uint32 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_AB_Port_ID;
    tools_monitor_run_inf.base.St_test_inf[TEST_ST_RUN_GOOSESUB_STORM_INF2] = temp_uint32;

    // 智能终端逻辑出错信息,次数*1000+slot*100定位
    temp_uint32 = tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_number;
    temp_uint32 = temp_uint32 * 10;
    temp_uint32 = temp_uint32 + (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_Gap_ID % 10);
    temp_uint32 = temp_uint32 * 100;
    temp_uint32 = temp_uint32 + tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_location;
    tools_monitor_run_inf.base.St_test_inf[TEST_ST_LOGIC_ERR_INF] = temp_uint32;
}

// 填写其他的组合信息
void input_other_test_inf_from_dis_inter(void)
{
/*
#ifdef STABILITY_TEST_FUNC_RUN
    // Core0硬中断负载统计
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL1] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level1_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL2] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level2_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL3] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level3_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL4] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level4_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL5] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core0_hard_int_load_over_level5_cnt;

    // Core1硬中断负载统计
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL1] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level1_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL2] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level2_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL3] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level3_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL4] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level4_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL5] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level5_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL6] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level6_cnt;
    tools_monitor_run_inf.base.other_test_inf[TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL7] =
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_load_over_level7_cnt;
#endif
*/
}


// 关键信息 - >调试信息
int8 input_st_2_tools_KeyInf_TestAll_2_2_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32  iLoop;
    uint32 *p_test_inf_uint32;
    uint8  *p_report_uint8;

    if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // 装置调试信息
        input_Equ_test_inf_from_dis_inter();
        p_test_inf_uint32 = &tools_monitor_run_inf.base.Equ_test_inf[0];
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 2))
    {  // 智能终端调试信息
        input_st_test_inf_from_dis_inter();
        p_test_inf_uint32 = &tools_monitor_run_inf.base.St_test_inf[0];
    }
#ifdef  GETH_SV_PUB_FUNC_RUN
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 3))
    {  // 合并单元调试信息
        input_mu_test_inf_from_dis_inter();
        p_test_inf_uint32 = &tools_monitor_run_inf.base.Mu_test_inf[0];
    }
#endif
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 4))
    {  // 其它调试信息
        input_other_test_inf_from_dis_inter();
        p_test_inf_uint32 = &tools_monitor_run_inf.base.other_test_inf[0];
    }
    else
    {
        return FALSE;
    }

    p_report_uint8 = p_buff;

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 24;  // 通道个数
    p_report_uint8++;

    // 装置调试信息
    for (iLoop = 0; iLoop < 24; iLoop++)
    {
        *p_report_uint8 = (uint8)(p_test_inf_uint32[iLoop] & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_test_inf_uint32[iLoop] >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_test_inf_uint32[iLoop] >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_test_inf_uint32[iLoop] >> 24) & 0xff);  // 高
        p_report_uint8++;
    }
    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

int8 input_st_2_tools_KeyInf_Restart_Inf_2_3_1(uint8 *p_buff, uint32 *p_report_len)
{
    uint32 iLoop;
    uint32 soft_active_start_param[6] = {tools_monitor_run_inf.Equ_restart_inf.soft_active_start_param1,
                                         tools_monitor_run_inf.Equ_restart_inf.soft_active_start_param2,
                                         tools_monitor_run_inf.Equ_restart_inf.soft_active_start_param3,
                                         tools_monitor_run_inf.Equ_restart_inf.soft_active_start_param4,
                                         tools_monitor_run_inf.Equ_restart_inf.soft_active_start_param5,
                                         tools_monitor_run_inf.Equ_restart_inf.soft_active_start_param6};

    p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_buff[1] = 6;  // 重启参数个数

    // 程序启动总次数
    p_buff[2] = (uint8)(tools_monitor_run_inf.Equ_restart_inf.Equ_Total_hot_start_number & 0xff);         // 低
    p_buff[3] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.Equ_Total_hot_start_number >> 8) & 0xff);  // 高

    ////最后启动时间
    p_buff[4] = (uint8)(tools_monitor_run_inf.Equ_restart_inf.last_start_time_soc & 0xff);  // 低
    p_buff[5] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.last_start_time_soc >> 8) & 0xff);
    p_buff[6] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.last_start_time_soc >> 16) & 0xff);
    p_buff[7] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.last_start_time_soc >> 24) & 0xff);  // 高
    // 程序主动启动总次数
    p_buff[8] = (uint8)(tools_monitor_run_inf.Equ_restart_inf.soft_active_start_number & 0xff);         // 低
    p_buff[9] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.soft_active_start_number >> 8) & 0xff);  // 高
    // 装置主动重启原因
    p_buff[10] = (uint8)(tools_monitor_run_inf.Equ_restart_inf.soft_active_start_Src & 0xff);  // 高

    // 程序主动重启原因ASCII Start
    memset(&p_buff[11], 0, 16);
    // 程序主动重启原因ASCII End

    // 装置主动重启时间
    p_buff[27] = (uint8)(tools_monitor_run_inf.Equ_restart_inf.soft_active_start_time_soc & 0xff);  // 低
    p_buff[28] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.soft_active_start_time_soc >> 8) & 0xff);
    p_buff[29] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.soft_active_start_time_soc >> 16) & 0xff);
    p_buff[30] = (uint8)((tools_monitor_run_inf.Equ_restart_inf.soft_active_start_time_soc >> 24) & 0xff);  // 高

    // 重启参数
    for (iLoop = 0; iLoop < 6; iLoop++)
    {
        p_buff[31 + 4 * iLoop] = (uint8)(soft_active_start_param[iLoop] & 0xff);  // 低
        p_buff[32 + 4 * iLoop] = (uint8)((soft_active_start_param[iLoop] >> 8) & 0xff);
        p_buff[33 + 4 * iLoop] = (uint8)((soft_active_start_param[iLoop] >> 16) & 0xff);
        p_buff[34 + 4 * iLoop] = (uint8)((soft_active_start_param[iLoop] >> 24) & 0xff);  // 高
    }

    *p_report_len = 2 + 2 + 4 + 2 + 1 + 16 + 4 + 4 * 6;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// ####################################################################################
// 刻度调整程序区
// ###################################################################################
// 直流量手动调整
int8 input_st_2_DC_Hand_Adj_3_1_1(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef AD_SAMP_FUNC_RUN
    uint32 DC_Ask_Scale_flag;

    if (monitor_hand_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_AUTO_ASK_0_5V_CFG_CODE)
    {  // 调取0~5V通道配置命令
        if (monitor_hand_scale.monitor_scale_done_step == MONITOR_SCALE_UP_CFG_STEP)
        {
            if (hand_auto_DC_scale_input_road_inf(p_buff, p_report_len) == TRUE)
            {  // 配置信息填到最后一帧
                monitor_hand_scale.monitor_scale_code      = 0;
                monitor_hand_scale.monitor_scale_done_step = 0;
                clear_eth_life_time();  // 发送完毕
            }
            return TRUE;
        }
        return FALSE;
    }

    DC_Ask_Scale_flag = 0;
    if (monitor_hand_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE1_CODE)
    {  // 调取0~5V施加值1命令
        DC_Ask_Scale_flag = SWITCH_ON;
    }
    if (monitor_hand_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN1_CODE)
    {  // 调取0~5V施加值1命令
        DC_Ask_Scale_flag = SWITCH_ON;
    }
    if (monitor_hand_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE2_CODE)
    {  // 调取0~5V施加值1命令
        DC_Ask_Scale_flag = SWITCH_ON;
    }
    if (monitor_hand_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN2_CODE)
    {  // 调取0~5V施加值1命令
        DC_Ask_Scale_flag = SWITCH_ON;
    }

    if (monitor_hand_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_FIRST_RATED_VALUE)
    {  // 调取0~5V施加值1命令
        DC_Ask_Scale_flag = SWITCH_ON;
    }

    if (DC_Ask_Scale_flag == SWITCH_ON)
    {  // 调取各刻度命令
        if (monitor_hand_scale.monitor_scale_done_step == MONITOR_SCALE_UP_CFG_STEP)
        {
            if (hand_DC_0_5V_scale_value_input_report(p_buff, p_report_len, monitor_hand_scale.monitor_scale_code) == TRUE)
            {  // 配置信息填到最后一帧
                monitor_hand_scale.monitor_scale_code      = 0;
                monitor_hand_scale.monitor_scale_done_step = 0;
                clear_eth_life_time();  // 发送完毕
            }
            return TRUE;
        }
        return FALSE;
    }

#endif
    return FALSE;
}

// 直流量自动调整
int8 input_st_2_DC_Auto_Adj_3_1_2(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef AD_SAMP_FUNC_RUN
    if (monitor_auto_scale.monitor_scale_code == DC_DOWN_MONITOR_HAND_AUTO_ASK_0_5V_CFG_CODE)
    {  // 调取0~5V通道配置命令
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_UP_CFG_STEP)
        {
            if (hand_auto_DC_scale_input_road_inf(p_buff, p_report_len) == TRUE)
            {  // 配置信息填到最后一帧
                monitor_auto_scale.monitor_scale_code      = 0;
                monitor_auto_scale.monitor_scale_done_step = 0;
                clear_eth_life_time();  // 发送完毕
            }
            return TRUE;
        }
        return FALSE;
    }

    if (monitor_auto_scale.monitor_scale_code == DC_DOWN_MONITOR_AUTO_0_5V_ASK_RT_VALUE_CODE)
    {  // 调取0~5V实时码值和调整值命令
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {  // 进入计算阶段
            if (auto_DC_scale_input_RT_Value(p_buff, p_report_len) == TRUE)
            {  // 填写计算后的各通道向量
                monitor_auto_scale.monitor_scale_code      = 0;
                monitor_auto_scale.monitor_scale_done_step = 0;
                clear_eth_life_time();
            }
            return TRUE;
        }
        return FALSE;
    }

    if (monitor_auto_scale.monitor_scale_code == DC_DOWN_MONITOR_AUTO_0_5V_1V_SCALE_BIAOBIAN_CODE)
    {  // 自动校正1V校标变命令
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {                                                                                     // 进入计算阶段
            auto_DC_scale_deal_biaobian_result(p_buff, p_report_len, DC_0_5V_1V_VALUE_TYPE);  // 填写1V校正结果
            monitor_auto_scale.monitor_scale_code      = 0;
            monitor_auto_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }

    if (monitor_auto_scale.monitor_scale_code == DC_DOWN_MONITOR_AUTO_0_5V_4V_SCALE_BIAOBIAN_CODE)
    {  // 4V校标变命令
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {                                                                                     // 进入计算阶段
            auto_DC_scale_deal_biaobian_result(p_buff, p_report_len, DC_0_5V_4V_VALUE_TYPE);  // 填写4V校正结果
            monitor_auto_scale.monitor_scale_code      = 0;
            monitor_auto_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }

#endif
    return FALSE;
}

// 交流信号手动调整
int8 input_st_2_AC_Hand_Adj_3_2_1(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef AD_SAMP_FUNC_RUN
    if (monitor_hand_scale.monitor_scale_done_step != MONITOR_SCALE_UP_CFG_STEP)
    {
        return FALSE;
    }
    switch (monitor_hand_scale.monitor_scale_code)
    {
    case AC_DOWN_MONITOR_HAND_AUTO_ASK_CFG_CODE:  // 调取配置信息
        if (hand_auto_AC_scale_input_road_inf(p_buff, p_report_len) == TRUE)
        {  // 配置信息填到最后一帧
            monitor_hand_scale.monitor_scale_code      = 0;
            monitor_hand_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();  // 发送完毕
        }
        break;
    case AC_DOWN_MONITOR_HAND_SCALE_ASK_ZERO:  // 调取零漂值
        if (hand_AC_scale_input_report(p_buff, p_report_len, AC_ZERO_SCALE_TYPE) == TRUE)
        {  // 配置信息填到最后一帧
            monitor_hand_scale.monitor_scale_code      = 0;
            monitor_hand_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();  // 发送完毕
        }
        break;

    case AC_DOWN_MONITOR_HAND_SCALE_ASK_KEDU:  // 调取刻度值
        if (hand_AC_scale_input_report(p_buff, p_report_len, AC_RATED_CODE_SCALE_TYPE) == TRUE)
        {  // 配置信息填到最后一帧
            monitor_hand_scale.monitor_scale_code      = 0;
            monitor_hand_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();  // 发送完毕
        }
        break;

    case AC_DOWN_MONITOR_HAND_SCALE_ASK_ANGLE:  // 调取角度值
        if (hand_AC_scale_input_report(p_buff, p_report_len, AC_ANGLE_SCALE_TYPE) == TRUE)
        {  // 配置信息填到最后一帧
            monitor_hand_scale.monitor_scale_code      = 0;
            monitor_hand_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();  // 发送完毕
        }
        break;

    case AC_DOWN_MONITOR_HAND_SCALE_ASK_FIRST_RATED_VALUE:  // 调取一次值
        if (hand_AC_scale_input_report(p_buff, p_report_len, AC_RATED_FIRST_VALUE_TYPE) == TRUE)
        {  // 配置信息填到最后一帧
            monitor_hand_scale.monitor_scale_code      = 0;
            monitor_hand_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();  // 发送完毕
        }
        break;

    default:

        return FALSE;
    }

    return TRUE;
#else
    return FALSE;

#endif
}

// 交流信号自动调整
int8 input_st_2_AC_Auto_Adj_3_2_2(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef AD_SAMP_FUNC_RUN
    if (monitor_auto_scale.monitor_scale_code == AC_DOWN_MONITOR_HAND_AUTO_ASK_CFG_CODE)
    {  // 调取配置信息
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_UP_CFG_STEP)
        {
            if (hand_auto_AC_scale_input_road_inf(p_buff, p_report_len) == TRUE)
            {  // 配置信息填到最后一帧
                monitor_auto_scale.monitor_scale_code      = 0;
                monitor_auto_scale.monitor_scale_done_step = 0;
                clear_eth_life_time();  // 发送完毕
            }
            return TRUE;
        }
        return FALSE;
    }
    if (monitor_auto_scale.monitor_scale_code == AC_DOWN_MONITOR_AUTO_SCALE_RE_IM_CODE)
    {  // 上送向量数据
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {  // 进入计算阶段
            if (auto_AC_scale_input_Re_Im(p_buff, p_report_len) == TRUE)
            {  // 填写计算后的各通道向量
                monitor_auto_scale.monitor_scale_code      = 0;
                monitor_auto_scale.monitor_scale_done_step = 0;
                clear_eth_life_time();
            }
            return TRUE;
        }
        return FALSE;
    }

    if (monitor_auto_scale.monitor_scale_code == AC_DOWN_MONITOR_AUTO_SCALE_ZERO_CODE)
    {  // 自动校正零漂
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {                                                                         // 进入计算阶段
            auto_AC_scale_deal_result(p_buff, p_report_len, AC_ZERO_SCALE_TYPE);  // 填写零漂校正结果
            monitor_auto_scale.monitor_scale_code      = 0;
            monitor_auto_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }

    if (monitor_auto_scale.monitor_scale_code == AC_DOWN_MONITOR_AUTO_SCALE_BIAOBIAN_CODE)
    {  // 自动校正刻度
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {                                                                               // 进入计算阶段
            auto_AC_scale_deal_result(p_buff, p_report_len, AC_RATED_CODE_SCALE_TYPE);  // 填写刻度校正结果
            monitor_auto_scale.monitor_scale_code      = 0;
            monitor_auto_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }

    if (monitor_auto_scale.monitor_scale_code == AC_DOWN_MONITOR_AUTO_SCALE_PHASE_CODE)
    {  // 自动校正相位
        if (monitor_auto_scale.monitor_scale_done_step == MONITOR_SCALE_CAL_STEP)
        {                                                           // 进入计算阶段
            auto_AC_scale_deal_phase_result(p_buff, p_report_len);  // 填写相位校正结果
            monitor_auto_scale.monitor_scale_code      = 0;
            monitor_auto_scale.monitor_scale_done_step = 0;
            clear_eth_life_time();
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }
#endif
    return FALSE;
}

// #############################################################################
// 工具参数设定
int8 input_st_2_tools_SettingValues_4_1_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32                          iLoop;
    uint8                           iSettingNo;
    int8                            res_content[30] = {0};
    int8                            res_para[42]    = {0};
    int32                           res;
    EQU_ALL_SETTING_STRUCT          Equ_all_Setting_Temp_write;
    EQU_ALL_SETTING_STRUCT          Equ_all_Setting_Temp_read;
    uint32                          param_ID;
    uint32                          setting_len;
    uint32                          temp_uint32;
    INPUT_OPERATE_REPORT_INF_STRUCT Operate_Report_inf;

    if (0x01 == monitor_tools_eth_check_send_report.param[1])  // 调取实时数据和状态值
    {
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        p_buff[1] = 1;                       // 定值参数
        p_buff[2] = RT_SETTING_ITEM_NUMBER;  // 定值通道个数
        p_buff[3] = 1;                       // 参数个数

        for (iLoop = 0; iLoop < RT_SETTING_ITEM_NUMBER; iLoop++)
        {
            p_buff[4 + iLoop * 5] = iLoop + 1;  // 通道号1
            p_buff[5 + iLoop * 5] = Equ_all_Setting.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32 & 0xff;
            p_buff[6 + iLoop * 5] = (Equ_all_Setting.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32 >> 8) & 0xff;
            p_buff[7 + iLoop * 5] = (Equ_all_Setting.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32 >> 16) & 0xff;
            p_buff[8 + iLoop * 5] = (Equ_all_Setting.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32 >> 24) & 0xff;
        }
        *p_report_len = 4 + RT_SETTING_ITEM_NUMBER * 5;
        clear_eth_life_time();  // 发送完毕
        return TRUE;
    }
    else if (0x10 == monitor_tools_eth_check_send_report.param[1])  // 调整命令
    {
        sprintf(&res_content[0], "上位机工具下载参数");
        for (iLoop = 0; iLoop < monitor_tools_eth_check_send_report.param[2]; iLoop++)
        {
            iSettingNo = monitor_tools_eth_check_send_report.param[4 + iLoop * 5];
            if ((0 >= iSettingNo) || (MAX_SETTING_ITEM < iSettingNo))
            {
                sprintf(&res_para[0], "通道号异常");
                Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
                Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
                Operate_Report_inf.Operate_result = 0;                         // 操作失败
                Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
                *p_report_len = 0;
                clear_eth_life_time();  // 发送完毕
                return FALSE;
            }
            temp_uint32 = monitor_tools_eth_check_send_report.param[8 + iLoop * 5];
            temp_uint32 = (temp_uint32 << 8) + monitor_tools_eth_check_send_report.param[7 + iLoop * 5];
            temp_uint32 = (temp_uint32 << 8) + monitor_tools_eth_check_send_report.param[6 + iLoop * 5];
            temp_uint32 = (temp_uint32 << 8) + monitor_tools_eth_check_send_report.param[5 + iLoop * 5];
            Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32 = temp_uint32;
        }
        tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_ST_SETTING_ERR_ALM);  // 清定值出错告警
        ccd_cfg_setting_alm_inf.setting_file_alm.alm_item_number = 0;                             // 清定值告警个数
        if (check_setting_param_ok(&Equ_all_Setting_Temp_write, &param_ID, 0) == FALSE)
        {
            if (param_ID == 12)
            {
                sprintf(&res_para[0],
                        "GSPub=%XH,SVPub=%XH 端口一致",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32,
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32);
            }
            else if (param_ID == 13)
            {
                sprintf(&res_para[0],
                        "GSPub=%XH,GthPub=%XH 端口一致",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32,
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
            }
            else if (param_ID == 14)
            {
                sprintf(&res_para[0],
                        "SVPub=%XH,GthPub=%XH 端口一致",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32,
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
            }
            else if (param_ID == 20)
            {
                sprintf(&res_para[0],
                        "SVPub=%XH,isn't SVPub",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32);
            }

			else if (param_ID == 21)
            {
                sprintf(&res_para[0],
                        "GethPub=%XH,isn't Geth",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
            }
			else if (param_ID == 22)
            {
                sprintf(&res_para[0],
                        "GoPub=%XH,isn't GoPub",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32);
            }

            else if (param_ID == 23)
            {
                sprintf(&res_para[0],
                        "SVPub=%XH,GthPub=%XH 端口一致",
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32,
                        Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
            }
            else
            {
                sprintf(&res_para[0], "param_%d 参数异常", param_ID);
            }
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
        // 写入Flash Start
        Equ_all_Setting_Temp_write.cfg_flag                       = SETTING_CFG_FLAG;
        Equ_all_Setting_Temp_write.Must_cpu_Settbl.setting_number = RT_SETTING_ITEM_NUMBER;
        setting_len                                               = (sizeof(Equ_all_Setting_Temp_write) / 4) - 1;
        Equ_all_Setting_Temp_write.sum                            = sys_CalcCheckSum_32((uint32 *)&Equ_all_Setting_Temp_write, setting_len);
        res = write_param_flash(SETTING_FLASH_SECTOR_ID, (uint8 *)&Equ_all_Setting_Temp_write, sizeof(Equ_all_Setting_Temp_write));
        if (0 >= res)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;
            sprintf(&res_para[0], "设定值写入flash1异常");
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);

            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }

        res = write_param_flash(SETTING_BAK_FLASH_SECTOR_ID, (uint8 *)&Equ_all_Setting_Temp_write, sizeof(Equ_all_Setting_Temp_write));
        if (0 >= res)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;
            sprintf(&res_para[0], "设定值写入flash2异常");
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
        // 写入Flash End

        // 从Flash再次读出来，校验与写入的是否一致 Start
        res = read_param_flash(SETTING_FLASH_SECTOR_ID, (uint8 *)&Equ_all_Setting_Temp_read, sizeof(Equ_all_Setting_Temp_read));
        if (0 >= res)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;
            sprintf(&res_para[0], "设定值flash1读取异常");
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
        if (0 != memcmp((uint8 *)&Equ_all_Setting_Temp_read, (uint8 *)&Equ_all_Setting_Temp_write, sizeof(Equ_all_Setting_Temp_write)))
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;
            sprintf(&res_para[0], "设定值flash1写入读出不一致");
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
        res = read_param_flash(SETTING_BAK_FLASH_SECTOR_ID, (uint8 *)&Equ_all_Setting_Temp_read, sizeof(Equ_all_Setting_Temp_read));
        if (0 >= res)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;
            sprintf(&res_para[0], "设定值flash2读取异常");
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
        if (0 != memcmp((uint8 *)&Equ_all_Setting_Temp_read, (uint8 *)&Equ_all_Setting_Temp_write, sizeof(Equ_all_Setting_Temp_read)))
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;
            sprintf(&res_para[0], "设定值flash2写入读出不一致");
            Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
            Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
            Operate_Report_inf.Operate_result = 0;                         // 操作失败
            Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
            *p_report_len = 0;
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }

        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number++;
        // 一致，写入成功
        sprintf(&res_para[0], "下载参数成功");
        Operate_Report_inf.Operate_ID     = OPERATE_FIRE_SETTING;
        Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;  // 不显示参数
        Operate_Report_inf.Operate_result = 1;                         // 操作正确
        Input_Operate_Report_Save_Flash(&Operate_Report_inf, &res_content[0], &res_para[0]);
		temp_uint32 = 0;
//判断定值参数是否有修改，如有修改则实时更新数据库	
		for(iLoop=0;iLoop<RT_SETTING_ITEM_NUMBER;iLoop++)
		{
			if (Equ_all_Setting.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32 !=
				Equ_all_Setting_Temp_write.Must_cpu_Settbl.Settings[iLoop].setting_value.Value_uint32)
			{
				temp_uint32 = SWITCH_ON;
				break;
			}
		}

        if (temp_uint32 == SWITCH_ON)
        {  // 发送网口有刷新
            memcpy((uint8 *)&Equ_all_Setting, (uint8 *)&Equ_all_Setting_Temp_write, sizeof(Equ_all_Setting));
            refresh_equ_setting_app();  // 刷新新设定值,并生效
                                        // 清除定值告警
            tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_ST_SETTING_ERR_ALM);
        }

        *p_report_len = 0;
        clear_eth_life_time();  // 发送完毕
        return TRUE;
    }

    *p_report_len = 0;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 开出传动各开出状态上送
int8 input_st_2_tools_manual_Control_DO_State_5_1_X(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef DO_SLOT_FUNC_RUN
    uint8 *p_report_uint8;
    uint32 cpu_ID;
    uint32 loop_slot;
    uint32 DO_slot_ID;
    uint32 run_flag;
    uint32 bit_map;

    if (monitor_tools_eth_check_send_report.sub2_ID != 1)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    // 01H-召唤DO投运信息
    // 命令码：调取总的槽位个数
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回投运信息
        p_report_uint8++;
        *p_report_uint8 = 0x05;  // 起始槽位序号，DI、DO从5开始
        p_report_uint8++;
        run_flag = 0;
        bit_map  = 0x01;
        for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
            {
                bit_map = bit_map * 2;
                continue;
            }

            run_flag |= bit_map;
            bit_map = bit_map * 2;
        }
        *p_report_uint8 = run_flag & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 8) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 16) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 24) & 0xff;  // DI投运信息
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }

    // 0x02—调取开出状态
    if (monitor_tools_eth_check_send_report.param[1] != 0x02)
    {

        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    if (monitor_tools_eth_check_send_report.param[2] > MAX_DOCPU_NUM)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    p_report_uint8 = p_buff;

    DO_slot_ID = 0xff;
    cpu_ID     = 0;
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        cpu_ID++;
        if (cpu_ID == monitor_tools_eth_check_send_report.param[2])
        {
            DO_slot_ID = loop_slot;  // 需要上送的DO插件序号
            break;
        }
    }
    if (DO_slot_ID == 0xff)
    {
        return FALSE;
    }

    *p_report_uint8 = 0x80;  // 帧序号
    p_report_uint8++;
    *p_report_uint8 = 0x02;  // 调取开出状态命令
    p_report_uint8++;

    *p_report_uint8 = cpu_ID;  // CPU序号
    p_report_uint8++;
    *p_report_uint8 = ~cpu_ID;  // CPU序号反码
    p_report_uint8++;
    *p_report_uint8 = DO_slot_ID + 5;  // 槽位序号，从5开始
    p_report_uint8++;
    // chengenmin 2025-10-10
    *p_report_uint8 = DO_slot_ID + DO_BASE_CAN_ID;  // Can地址
    p_report_uint8++;
    *p_report_uint8 = 14;  // 总通道个数
    p_report_uint8++;

    // GooseSub总状态
    *p_report_uint8 = ST_DIO_RT_data_lib.doStateCSD[ETH_OR_SEQ][DO_slot_ID][0];  // 状态低
    p_report_uint8++;
    *p_report_uint8 = ST_DIO_RT_data_lib.doStateCSD[ETH_OR_SEQ][DO_slot_ID][1];  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态高
    p_report_uint8++;

    // 逻辑总状态
    *p_report_uint8 = 0;  // 状态低
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态高
    p_report_uint8++;

    // 工具状态
    *p_report_uint8 = ST_DIO_RT_data_lib.doStateCSD[TOOL_OR_SEQ][DO_slot_ID][0];  // 状态低
    p_report_uint8++;
    *p_report_uint8 = ST_DIO_RT_data_lib.doStateCSD[TOOL_OR_SEQ][DO_slot_ID][1];  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态高
    p_report_uint8++;
    // 总状态
    *p_report_uint8 = ST_DIO_RT_data_lib.total_doStateCSD[DO_slot_ID][0];  // 状态低
    p_report_uint8++;
    *p_report_uint8 = ST_DIO_RT_data_lib.total_doStateCSD[DO_slot_ID][1];  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态
    p_report_uint8++;
    *p_report_uint8 = 0;  // 状态高
    p_report_uint8++;
    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
#else
    return FALSE;
#endif
}

// DI遥信状态上送
int8 input_st_2_tools_comm_DIState_6_1_X(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef DI_SLOT_FUNC_RUN
    uint32                         iLoopByte;
    uint32                         iLoopBit;
    uint8                          Data[6];
    uint8                          bit_map_8;
    uint8                         *p_report_uint8;
    uint32                         cpu_ID;
    uint32                         loop_slot;
    uint32                         DI_slot_ID;
    EACH_CAN_PORT_COMM_INF_STRUCT *p_can_port_comm_inf;
    uint8                          com_state;
    uint8                          temp_uint8;
    uint32                         run_flag;
    uint32                         bit_map;

    if (monitor_tools_eth_check_send_report.sub2_ID != 1)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    // 命令码0x01：调取总的槽位个数
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回投运信息
        p_report_uint8++;
        *p_report_uint8 = 0x05;  // 起始槽位序号，DI、DO从5开始
        p_report_uint8++;
        run_flag = 0;
        bit_map  = 0x01;
        for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
            {
                bit_map = bit_map * 2;
                continue;
            }

            run_flag |= bit_map;
            bit_map = bit_map * 2;
        }
        *p_report_uint8 = run_flag & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 8) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 16) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 24) & 0xff;  // DI投运信息
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }

    // 命令码0x10：返回各槽位的DI遥信状态
    if (monitor_tools_eth_check_send_report.param[1] != 0x10)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    if (monitor_tools_eth_check_send_report.param[2] > MAX_DICPU_NUM)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    p_report_uint8 = p_buff;

    DI_slot_ID = 0xff;
    cpu_ID     = 0;
    for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        cpu_ID++;
        if (cpu_ID == monitor_tools_eth_check_send_report.param[2])  // CPU序号相等
        {
            DI_slot_ID = loop_slot;
            break;
        }
    }
    if (DI_slot_ID == 0xff)
    {
        return FALSE;
    }

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 0x10;  // 命令码
    p_report_uint8++;
    *p_report_uint8 = 27;  // 总通道个数
    p_report_uint8++;
    *p_report_uint8 = cpu_ID;  // CPU序号开始计数
    p_report_uint8++;
    *p_report_uint8 = DI_slot_ID + 5;  // 与实际物理槽位一致：@wenjunf 20260606
    p_report_uint8++;

    *p_report_uint8 = DI_slot_ID + DI_BASE_CAN_ID;  // Can地址
    p_report_uint8++;
    // 通讯状态
    p_can_port_comm_inf = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[DI_slot_ID].each_port_comm_inf;
    com_state           = 0;
    if ((p_can_port_comm_inf->CommErr[0] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can0断链
        *p_report_uint8 |= 1;
    }
    if ((p_can_port_comm_inf->CommErr[1] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can1断链
        *p_report_uint8 |= 2;
    }

    *p_report_uint8 = com_state;
    p_report_uint8++;
    // 告警状态
    *p_report_uint8 = ST_DIO_RT_data_lib.DI_Slot_Group[DI_slot_ID].slot_alm_state;
    p_report_uint8++;
    memset(&Data, 0, sizeof(Data));

    for (iLoopByte = 0; iLoopByte < 4; iLoopByte++)
    {
        bit_map_8 = 1;
        for (iLoopBit = 0; iLoopBit < 8; iLoopBit++)
        {
            if (ST_DIO_RT_data_lib.Di_Slot_Data_state[DI_slot_ID][iLoopByte * 8 + iLoopBit].val == SWITCH_ON)
            {
                Data[iLoopByte] |= bit_map_8;
            }
            bit_map_8 = bit_map_8 * 2;
        }
    }

    *p_report_uint8 = Data[0];  // 开入状态1
    p_report_uint8++;
    *p_report_uint8 = Data[1];  // 开入状态2
    p_report_uint8++;
    *p_report_uint8 = Data[2];  // 开入状态3
    p_report_uint8++;
    *p_report_uint8 = Data[3];  // 开入状态4
    p_report_uint8++;
    *p_report_uint8 = Data[4];  // 开入状态5
    p_report_uint8++;

    temp_uint8 = all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[DI_slot_ID].QD_state;  // 开入状态6,启动状态
                                                                                             // 判断DI配置是否带启动继电器
    if (DI_slot_ID == 0)
    {  // DI0插件
        if (Equ_DIO_G1_cfg_inf.DO_slot_qd_flag == SWITCH_ON)
        {  // 有外部启动DO，则DI0为带启动继电器
            temp_uint8 |= 0x10;
        }
    }

    *p_report_uint8 = temp_uint8;
    p_report_uint8++;

    *p_report_uint8 = ST_DIO_RT_data_lib.DI_Slot_Group[DI_slot_ID].Voltage_24V;  // 24V 放大5倍
    p_report_uint8++;

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
#else
    return FALSE;
#endif
}

int8 input_st_2_tools_comm_DoState_6_2_X(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef DO_SLOT_FUNC_RUN
    uint32                          iLoopByte, iLoopBit = 0;
    uint8                          DataLogic[6];
    uint8                          DataRelay[6];
    uint8                          bit_map_8;
    uint8                         *p_report_uint8;
    uint32                         cpu_ID;
    uint32                         DO_slot_ID;
    uint32                         loop_slot;
    EACH_CAN_PORT_COMM_INF_STRUCT *p_can_port_comm_inf;
    uint8                          com_state;
    uint8                          temp_uint8;
    uint32                         run_flag;
    uint32                         bit_map;
#ifdef	GOOSESUB_FUNC_RUN
	uint32						   Appid;
	EACH_DO_GOOSESUB_APPID_STRUCT	*p_each_DO_GooseSub_Appid;
	uint32							find_appid;
#endif

    if (monitor_tools_eth_check_send_report.sub2_ID != 1)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    // 命令码：调取总的槽位个数
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回投运信息
        p_report_uint8++;
        *p_report_uint8 = 0x05;  // 起始槽位序号，DI、DO从5开始
        p_report_uint8++;
        run_flag = 0;
        bit_map  = 0x01;
        for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
            {
                bit_map = bit_map * 2;
                continue;
            }

            run_flag |= bit_map;
            bit_map = bit_map * 2;
        }
        *p_report_uint8 = run_flag & 0xff;  // DO投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 8) & 0xff;  // DO投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 16) & 0xff;  // DO投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 24) & 0xff;  // DO投运信息
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }

    // 命令码0x10：返回各槽位的DO遥信状态
    if (monitor_tools_eth_check_send_report.param[1] != 0x10)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    if (monitor_tools_eth_check_send_report.param[2] > MAX_DOCPU_NUM)  // CPU的序号
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    p_report_uint8 = p_buff;

    DO_slot_ID = 0xff;
    cpu_ID     = 0;
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        cpu_ID++;
        if (cpu_ID == monitor_tools_eth_check_send_report.param[2])
        {
            DO_slot_ID = loop_slot;  // 需要上送的DI插件序号
            break;
        }
    }
    if (DO_slot_ID == 0xff)
    {
        return FALSE;
    }

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 0x10;  // 命令码
    p_report_uint8++;
    *p_report_uint8 = 14;  // 总通道个数
    p_report_uint8++;
    *p_report_uint8 = cpu_ID;  // 插件序号
    p_report_uint8++;

    *p_report_uint8 = DO_slot_ID + 5;  // 与实际物理槽位一致：@wenjunf 20260606
    p_report_uint8++;

    *p_report_uint8 = DO_slot_ID + DO_BASE_CAN_ID;  // Can地址;	//Can地址
    p_report_uint8++;

    // 通讯状态
    p_can_port_comm_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[DO_slot_ID].each_port_comm_inf;
    com_state           = 0;
    if ((p_can_port_comm_inf->CommErr[0] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can0断链
        com_state |= 1;
    }
    if ((p_can_port_comm_inf->CommErr[1] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can1断链
        com_state |= 2;
    }
    *p_report_uint8 = com_state;
    p_report_uint8++;
    // 告警状态
    *p_report_uint8 = ST_DIO_RT_data_lib.DO_Slot_Logic_Group[DO_slot_ID].slot_alm_state;
    p_report_uint8++;

    memset(&DataLogic[0], 0, sizeof(DataLogic));
    memset(&DataRelay[0], 0, sizeof(DataRelay));

    // 获取继电器返校状态（接点）
    for (iLoopByte = 0; iLoopByte < 2; iLoopByte++)
    {
        bit_map_8 = 1;
        for (iLoopBit = 0; iLoopBit < 8; iLoopBit++)
        {
            if (ST_DIO_RT_data_lib.Do_Slot_Data_Relay_state[DO_slot_ID][iLoopByte * 8 + iLoopBit].val == SWITCH_ON)
            {
                DataRelay[iLoopByte] |= bit_map_8;
            }
            bit_map_8 = bit_map_8 * 2;
        }
    }
    // 继电器返校第6个点特殊
    temp_uint8 = all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[DO_slot_ID].QD_state;
    // 本板启动继电器焊接与DO报文反了，
    temp_uint8 = temp_uint8 & 0xE7;
	if((all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[DO_slot_ID].QD_state & 0x10)!=0)			//1--外部启动（无启动继电器），0-本板启动（有启动继电器）
    {
        temp_uint8 |= 0x10;  // 本板无启动继电器
    }

    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[DO_slot_ID].qd_flag == SWITCH_ON)
    {                        // 本DO配置为外部启动
        temp_uint8 |= 0x08;  // 软件配置无启动继电器
    }

    DataRelay[5] = temp_uint8;

    // DO插件的逻辑状态
    for (iLoopByte = 0; iLoopByte < 2; iLoopByte++)
    {
        bit_map_8 = 1;
        for (iLoopBit = 0; iLoopBit < 8; iLoopBit++)
        {
            if (ST_DIO_RT_data_lib.Do_Slot_Data_logic_state[DO_slot_ID][iLoopByte * 8 + iLoopBit].val == SWITCH_ON)
            {
                DataLogic[iLoopByte] |= bit_map_8;
            }
            bit_map_8 = bit_map_8 * 2;
        }
    }
    // 本板启动逻辑状态
    temp_uint8 = 0;
    if (all_DIO_comm_state_monitor_inf.DO_slot_qd_realy_state[DO_slot_ID].DO_slot_qd_logic_state == SWITCH_ON)
    {
        temp_uint8 = 0x80;
    }
    DataLogic[5] = temp_uint8;

    // DO插件继电器节点状态
    memcpy(p_report_uint8, &DataRelay[0], 6);
    p_report_uint8 = p_report_uint8 + 6;
    // DO插件逻辑状态
    memcpy(p_report_uint8, &DataLogic[0], 6);
    p_report_uint8 = p_report_uint8 + 6;

    // 主控CPU的状态
    *p_report_uint8 = ST_DIO_RT_data_lib.total_doStateCSD[DO_slot_ID][0];
    p_report_uint8++;
    *p_report_uint8 = ST_DIO_RT_data_lib.total_doStateCSD[DO_slot_ID][1];
    p_report_uint8++;
    *p_report_uint8 = 0;
    p_report_uint8++;
    *p_report_uint8 = 0;
    p_report_uint8++;
    *p_report_uint8 = 0;
    p_report_uint8++;
    *p_report_uint8 = 0;
    p_report_uint8++;


//填写DO置位的GooseSub序号和APPID
	for(loop_slot=0;loop_slot<MAX_DO_NUM_IN_BOARD;loop_slot++)
	{
#ifdef	GOOSESUB_FUNC_RUN
		find_appid=0xff;
		p_each_DO_GooseSub_Appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[DO_slot_ID][loop_slot];
		for(iLoopByte=0;iLoopByte<all_ccd_GooseSub_inf.GooseSub_number;iLoopByte++)
		{
			if(p_each_DO_GooseSub_Appid->DO_Set_GooseSub_appid[iLoopByte]!=0)			//找到置位的APPID
			{
				find_appid =iLoopByte;
				break;
			}
		}
		if(find_appid==0xff)				//没有找到置位的APPID
		{
			*p_report_uint8 = 0;			//置序号
			p_report_uint8++;
			*p_report_uint8 = 0;			//置APPID
			p_report_uint8++;
			*p_report_uint8 = 0;
			p_report_uint8++;
		}
		else
		{
			*p_report_uint8 =pii_gooseSub[find_appid].Goosesub_net.GcbVport_A;			//网口序号
			p_report_uint8++;
			Appid =p_each_DO_GooseSub_Appid->DO_Set_GooseSub_appid[find_appid];
			*p_report_uint8 = Appid & 0xff;			//置APPID，低位
			p_report_uint8++;
			*p_report_uint8 = (Appid>>8) & 0xff;	//高位
			p_report_uint8++;
		}
#else	
		*p_report_uint8 = 0;			//置序号
		p_report_uint8++;
		*p_report_uint8 = 0;			//置APPID
		p_report_uint8++;
		*p_report_uint8 = 0;
		p_report_uint8++;
#endif
	}

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
#else
    return FALSE;
#endif
}

int8 input_st_2_tools_comm_GooseSubinf_6_3_1(uint8 *p_buff, uint32 *p_report_len)
{

    p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_buff[1]     = 0;
    *p_report_len = 2;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}
int8 input_st_2_tools_comm_GoosePubinf_6_4_1(uint8 *p_buff, uint32 *p_report_len)
{

    p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_buff[1]     = 0;
    *p_report_len = 2;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 启动继电器状态
int8 input_st_2_tools_comm_QdState_6_5_1(uint8 *p_buff, uint32 *p_report_len)
{
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    uint32 temp_uint32;
    uint8 *p_report_uint8;

    p_report_uint8 = p_buff;

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 1;  // 总通道个数
    p_report_uint8++;

    if (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state == SWITCH_ON)
    {  // 主控状态
        *p_report_uint8 = 1;
    }
    else
    {
        *p_report_uint8 = 0;
    }
    p_report_uint8++;
    if (all_DIO_comm_state_monitor_inf.qd_relay_state.DI_slot_qd_relay_state == SWITCH_ON)
    {  // 开入CPU启动继电器接点状态
        *p_report_uint8 = 1;
    }
    else
    {
        *p_report_uint8 = 0;
    }
    p_report_uint8++;
    if (all_DIO_comm_state_monitor_inf.qd_relay_state.DI_slot_qd_logic_state == SWITCH_ON)
    {  // DI插件的启动逻辑状态
        *p_report_uint8 = 1;
    }
    else
    {
        *p_report_uint8 = 0;
    }
    p_report_uint8++;
    // 主控CPU启动变位次数
    temp_uint32     = all_DIO_comm_state_monitor_inf.qd_relay_state.st_qd_change_number;
    *p_report_uint8 = temp_uint32 & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (temp_uint32 >> 8) & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (temp_uint32 >> 16) & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (temp_uint32 >> 24) & 0xff;
    p_report_uint8++;
    // DI插件启动变位次数
    temp_uint32     = all_DIO_comm_state_monitor_inf.qd_relay_state.DI_qd_change_number;
    *p_report_uint8 = temp_uint32 & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (temp_uint32 >> 8) & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (temp_uint32 >> 16) & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (temp_uint32 >> 24) & 0xff;
    p_report_uint8++;

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
#else
    return FALSE;
#endif
}

int8 input_st_2_tools_comm_AIValue_6_6_X(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef AI_SLOT_FUNC_RUN
    uint8                         *p_report_uint8;
    uint32                         AI_slot_ID;
    uint32                         cpu_ID;
    uint32                         loop_slot;
    uint32                         loop_road;
    EACH_CAN_PORT_COMM_INF_STRUCT *p_can_port_comm_inf;
    uint8                          com_state;
    float32                        temp_float32;
    float32                       *p_float32;
    uint32                        *p_uint32;
    uint32                         temp_uint32;
    uint32                         AI_road_num;
    uint32                         run_flag;
    uint32                         bit_map;

    AI_road_num = 14;
    if (monitor_tools_eth_check_send_report.sub2_ID != 1)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    // 命令码：调取总的槽位个数
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回投运信息
        p_report_uint8++;
        *p_report_uint8 = 10;  // 起始槽位序号，AI从10开始
        p_report_uint8++;
        run_flag = 0;
        bit_map  = 0x01;
        for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
            {
                bit_map = bit_map * 2;
                continue;
            }

            run_flag |= bit_map;
            bit_map = bit_map * 2;
        }
        *p_report_uint8 = run_flag & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 8) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 16) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 24) & 0xff;  // DI投运信息
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }

    // 命令码0x10：返回各槽位的AI实时采样值
    if (monitor_tools_eth_check_send_report.param[1] != 0x10)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }
    if (monitor_tools_eth_check_send_report.param[2] > MAX_AICPU_NUM)  // CPU序号
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    p_report_uint8 = p_buff;

    AI_slot_ID = 0xff;
    cpu_ID     = 0;
    for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {
            continue;
        }
        cpu_ID++;
        if (cpu_ID == monitor_tools_eth_check_send_report.param[2])
        {
            AI_slot_ID = loop_slot;  // 需要上送的DI插件序号
            break;
        }
    }
    if (AI_slot_ID == 0xff)
    {
        return FALSE;
    }

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 0x10;  // 命令码
    p_report_uint8++;
    *p_report_uint8 = AI_road_num;  // 总通道个数
    p_report_uint8++;
    *p_report_uint8 = cpu_ID;  // CPU序号
    p_report_uint8++;

    *p_report_uint8 = AI_slot_ID + 10;  // 与实际物理槽位一致：
    p_report_uint8++;

    *p_report_uint8 = AI_slot_ID + AI_BASE_CAN_ID;  // Can地址;	//Can地址
    p_report_uint8++;

    // 通讯状态
    p_can_port_comm_inf = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[AI_slot_ID].each_port_comm_inf;
    com_state           = 0;
    if ((p_can_port_comm_inf->CommErr[0] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can0断链
        *p_report_uint8 |= 1;
    }
    if ((p_can_port_comm_inf->CommErr[1] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can1断链
        *p_report_uint8 |= 2;
    }
    *p_report_uint8 = com_state;
    p_report_uint8++;
    // 告警状态
    *p_report_uint8 = ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[AI_slot_ID].slot_alm_state;
    p_report_uint8++;

    for (loop_road = 0; loop_road < AI_road_num; loop_road++)
    {
        temp_float32    = ST_DIO_RT_data_lib.AI_Slot_Data_Value[AI_slot_ID][loop_road].val_float;
        p_float32       = &temp_float32;
        p_uint32        = (uint32 *)p_float32;
        temp_uint32     = *p_uint32;
        *p_report_uint8 = (temp_uint32 & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
        p_report_uint8++;
    }

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
#else
    return FALSE;
#endif
}

int8 input_st_2_tools_comm_CpuValue_6_7_1(uint8 *p_buff, uint32 *p_report_len)
{
    p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_buff[1]     = 0;
    *p_report_len = 2;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 调取FT3Sub的实时数据
int8 input_st_2_tools_comm_FT3Sub_Value_6_8_1(uint8 *p_buff, uint32 *p_report_len)
{

#ifdef FT3_SUB_FUNC_RUN

    if (all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag == FT3_DOWN_MONITOR_ASK_CFG_CODE)
    {  // 上送FT3配置信息
        if (all_monitor_Geth_FT3_samp_val.monitor_samp_done_step == MONITOR_SCALE_UP_CFG_STEP)
        {
            if (input_monitor_FT3_cfg_prog(p_buff, p_report_len) == TRUE)
            {  // 填写各通道配置
                all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag = 0;
                all_monitor_Geth_FT3_samp_val.monitor_samp_done_step = 0;
                clear_eth_life_time();  // 发送完毕
            }
            return TRUE;
        }
    }


    if (all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag == FT3_DOWN_MONITOR_RE_IM_CODE)
    {  // 上送向量数据
        if (all_monitor_Geth_FT3_samp_val.monitor_samp_done_step == MONITOR_SCALE_CAL_STEP)
        {                                                                                                // 进入计算阶段
            cal_FT3Sub_monitor_phasor_prog();                                                            // 计算FT3Sub的有效值
            all_monitor_Geth_FT3_samp_val.monitor_samp_done_step = MONITOR_SCALE_UP_PHASOR_REPORT_STEP;  // 上送向量
        }
    }
    if (all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag == FT3_DOWN_MONITOR_RE_IM_CODE)
    {  // 上送向量数据
        if (all_monitor_Geth_FT3_samp_val.monitor_samp_done_step == MONITOR_SCALE_UP_PHASOR_REPORT_STEP)
        {  // 进入上送报文阶段
            if (input_monitor_FT3Sub_Re_Im_prog(p_buff, p_report_len) == TRUE)
            {  // 填写计算后的各通道向量
                all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag = 0;
                all_monitor_Geth_FT3_samp_val.monitor_samp_done_step = 0;
                clear_eth_life_time();  // 发送完毕
            }
            return TRUE;
        }
        return FALSE;
    }

#endif
    return FALSE;
}

// 调取千兆以太网实时数据
int8 input_st_2_tools_comm_GethPub_Value_6_8_2(uint8 *p_buff, uint32 *p_report_len)
{

    int8 ret_val = FALSE;
#ifdef GETH_SV_PUB_FUNC_RUN
    uint32                        loop_road;
    uint8                        *p_uint8_buff;
    uint8                         send_road_ID;
    REAL_IM_STRUCT               *p_Real_Im_value;
    EACH_MONITOR_ROAD_CFG_STRUCT *p_each_monitor_road_cfg;
	EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT	*p_each_time_Geth_pub_samp_src_lib;

    uint32   temp_uint32;
    float32 *p_float32;
    uint32  *p_uint32;
    uint32   max_each_send_road_num;


	max_each_send_road_num =7;				//每次最大发送通道个数

    ret_val       = TRUE;
    p_uint8_buff  = p_buff;
    *p_uint8_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号
    p_uint8_buff++;
    *p_uint8_buff = all_monitor_Geth_Ft3_road_cfg.road_number;  // 上送通道总个数
    p_uint8_buff++;

    // 第1帧，需要计算有效值
    if (monitor_tools_eth_check_send_report.send_report_seq == 0)  // 第1帧发送告警、有效信息
    {
		send_road_ID                                         = 0;
		input_monitor_Geth_cfg_prog();	 //获得千兆网配置信息
		cal_Geth_monitor_phasor_prog();  // 计算千兆网向量
        *p_uint8_buff = all_monitor_Geth_Ft3_road_cfg.port_ID;  // 端口序号,从开始
        p_uint8_buff++;
        *p_uint8_buff = all_monitor_Geth_Ft3_road_cfg.SFP_type;  // SFP类型
        p_uint8_buff++;
        *p_uint8_buff = all_monitor_Geth_Ft3_road_cfg.comm_state;  // 通讯状态
        p_uint8_buff++;
        temp_uint32   = all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.T_Delay_Rated_us;
        *p_uint8_buff = (uint8)(temp_uint32 & 0xff);  // Geth发送延时时间低
        p_uint8_buff++;
        *p_uint8_buff = (uint8)((temp_uint32 >> 8) & 0xff);  // Geth发送延时时间高
        p_uint8_buff++;
        // 备用
        *p_uint8_buff = 0;
        p_uint8_buff++;
        *p_uint8_buff = 0;
        p_uint8_buff++;

		p_each_time_Geth_pub_samp_src_lib =&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib.each_time_Geth_Pub_sv_lib_data[0];


        temp_uint32   = p_each_time_Geth_pub_samp_src_lib->Alm_State;
		*p_uint8_buff = (uint8)(temp_uint32 & 0xff);  // Geth发送告警低
        p_uint8_buff++;
        *p_uint8_buff = (uint8)((temp_uint32 >> 8) & 0xff);  // Geth发送告警
        p_uint8_buff++;
        *p_uint8_buff = (uint8)((temp_uint32 >> 16) & 0xff);  // Geth发送告警
        p_uint8_buff++;
        *p_uint8_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // Geth发送告警高
        p_uint8_buff++;
        // 有效状态

        for (loop_road = 0; loop_road < 2; loop_road++)
        {
            temp_uint32   = p_each_time_Geth_pub_samp_src_lib->Invalid_flag[loop_road];
            *p_uint8_buff = (uint8)(temp_uint32 & 0xff);  // Geth发送有效状态低
            p_uint8_buff++;
            *p_uint8_buff = (uint8)((temp_uint32 >> 8) & 0xff);  // Geth发送有效状态
            p_uint8_buff++;
            *p_uint8_buff = (uint8)((temp_uint32 >> 16) & 0xff);  // Geth发送有效状态
            p_uint8_buff++;
            *p_uint8_buff = (uint8)((temp_uint32 >> 24) & 0xff);  // Geth发送有效状态
            p_uint8_buff++;
        }
        loop_road = 0;  // 为了判断是否为末尾帧用到
        ret_val   = TRUE;
    }
    else  // 其它帧
    {
        send_road_ID = (monitor_tools_eth_check_send_report.send_report_seq - 1) * max_each_send_road_num;

        for (loop_road = 0; loop_road < max_each_send_road_num; loop_road++)
        {  // 每帧发送通道数
            if ((send_road_ID + loop_road) >= all_monitor_Geth_Ft3_road_cfg.road_number)
            {  // 到通道个数
                p_buff[0] |= 0x80;
                ret_val = TRUE;
                break;
            }
            p_each_monitor_road_cfg = &all_monitor_Geth_Ft3_road_cfg.road_cfg[loop_road + send_road_ID];

            // 通道名称
            *p_uint8_buff = p_each_monitor_road_cfg->road_name_code;
            p_uint8_buff++;
            // 通道性质
            *p_uint8_buff = p_each_monitor_road_cfg->road_property;
            p_uint8_buff++;
            // 通道备用
            *p_uint8_buff = 0;
            p_uint8_buff++;
            // 通道有效标志
            *p_uint8_buff = p_each_monitor_road_cfg->Invalid_flag;
            p_uint8_buff++;
            // 有效值
            p_Real_Im_value = &all_monitor_Geth_FT3_phasor_val.Geth_monitor_phasor.phasor[loop_road + send_road_ID];

            p_float32     = &p_Real_Im_value->val;  // 幅值
            p_uint32      = (uint32 *)p_float32;
            temp_uint32   = *p_uint32;
            *p_uint8_buff = temp_uint32 & 0xff;  // 低位
            p_uint8_buff++;
            *p_uint8_buff = (temp_uint32 >> 8) & 0xff;
            p_uint8_buff++;
            *p_uint8_buff = (temp_uint32 >> 16) & 0xff;
            p_uint8_buff++;
            *p_uint8_buff = (temp_uint32 >> 24) & 0xff;  // 高位
            p_uint8_buff++;
			p_float32 = &all_monitor_Geth_FT3_phasor_val.Geth_monitor_phasor.code_average_val[loop_road+send_road_ID];						//幅值
			p_uint32 =(uint32 *)p_float32;
			temp_uint32 = *p_uint32;
			*p_uint8_buff = temp_uint32 & 0xff;						//低位
			p_uint8_buff++;
			*p_uint8_buff = (temp_uint32>>8) & 0xff;
			p_uint8_buff++;
			*p_uint8_buff = (temp_uint32>>16) & 0xff;
			p_uint8_buff++;
			*p_uint8_buff = (temp_uint32>>24) & 0xff;				//高位
			p_uint8_buff++;

            p_float32     = &p_Real_Im_value->angle;  // 角度
            p_uint32      = (uint32 *)p_float32;
            temp_uint32   = *p_uint32;
            *p_uint8_buff = temp_uint32 & 0xff;  // 低位
            p_uint8_buff++;
            *p_uint8_buff = (temp_uint32 >> 8) & 0xff;
            p_uint8_buff++;
            *p_uint8_buff = (temp_uint32 >> 16) & 0xff;
            p_uint8_buff++;
            *p_uint8_buff = (temp_uint32 >> 24) & 0xff;  // 高位
            p_uint8_buff++;
        }
    }

    monitor_tools_eth_check_send_report.send_report_seq++;

    if ((send_road_ID + loop_road) >= all_monitor_Geth_Ft3_road_cfg.road_number)
    {  // 到通道个数
        p_buff[0] |= 0x80;
        clear_eth_life_time();  // 发送完毕
        all_monitor_Geth_FT3_samp_val.monitor_samp_done_step     = 0;
        all_monitor_Geth_FT3_samp_val.monitor_samp_done_flag     = 0;
    }
    *p_report_len = p_uint8_buff - p_buff;
#else
    clear_eth_life_time();  // 发送完毕
#endif
    return ret_val;
}

int8 input_st_2_tools_comm_FT3Pub_Value_6_8_3(uint8 *p_buff, uint32 *p_report_len)
{
//仿照FT3Sub 编写程序
	return FALSE;
}

// 装置的运行信息
int8 input_st_2_tools_comm_Runinf_6_9_1(uint8 *p_buff, uint32 *p_report_len)
{
    uint8  *p_report_uint8;
    float32 temp_float32;
    uint32  temp_uint32;
	float32 AD_temp_float_5VA;
	float32 AD_temp_float_5VB;

    p_report_uint8  = p_buff;
    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 11;  // 总通道个数
    p_report_uint8++;
    *p_report_uint8 = 1;  // 插件序号
    p_report_uint8++;
    *p_report_uint8 = ST_MAIN_CTRL_CORE1_CAN_ID;  // Can地址;	//Can地址
    p_report_uint8++;

    // 通讯状态
    *p_report_uint8 = 0;
    p_report_uint8++;
    // 告警状态
    *p_report_uint8 = 0;
    p_report_uint8++;

    // 主控插件温度
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_SLOT_TEMPERATURE_VALUE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // A53温度
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE1_VALUE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // DDR controller温度
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE2_VALUE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // FPGA温度
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_FPGA_TEMPERATURE_VALUE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

	AD_temp_float_5VA=Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_5V_VALUE].value;
	AD_temp_float_5VB=Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_5V_VALUE].value;
#if	((defined	KAIPU_TEST_MODE)&&(defined AD_SAMP_FUNC_RUN))
	AD_temp_float_5VA=cpu_AD_samp_Value.value_5va;
	AD_temp_float_5VB=cpu_AD_samp_Value.value_5vb;
#endif
    // AD采集5VA
    temp_float32    =AD_temp_float_5VA;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // AD采集5VB
    temp_float32    =AD_temp_float_5VB;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // 5V
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_5V_VALUE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // 3.3V
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_33V_VALUE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // 2.5V
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_25V_VAULE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // 1.8V-1
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_18V_VAULE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    // DI插件24V电压
    temp_float32    = Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_24V_VAULE].value;
    temp_uint32     = *((uint32 *)&temp_float32);
    *p_report_uint8 = (temp_uint32 & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
    p_report_uint8++;

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 光功率监视数据
int8 input_st_2_tools_comm_Optical_6_10_1(uint8 *p_buff, uint32 *p_report_len)
{

    uint32        MAX_CHANNEL;  // 每帧最大通道数
    uint32        loop_i;
    uint8        *p_report_uint8;
    float32       temp_float32;
    uint32        temp_uint32;
    static uint32 send_SFP_port_ID = 0;  // 已发送SFP的序号
    uint32        send_SFP_port_ID_start;
    uint32        send_over_flag;
    uint32        total_send_socket_num;
    uint32        have_send_road_number;
    uint32        Src_SFP_type;
    uint32        Convert_SFP_type;

    // 命令码：调取总的槽位个数
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回总的槽位数
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 总的槽位个数为1
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }
    // 命令码：返回各槽位的光功率

    // 获得网口总个数以太网和FT3
    total_send_socket_num = 0;
    for (loop_i = 0; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {

        if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_run_cfg != SWITCH_ON)
        {
            continue;
        }
        if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_i].SFP_Type == 0)
        {
            continue;
        }

        total_send_socket_num++;
    }

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {                          // 第0帧
        send_SFP_port_ID = 0;  // SFP序号为0
    }

    p_report_uint8  = p_buff;
    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq;
    p_report_uint8++;
    *p_report_uint8 = 0x10;  // 命令码：调取光功率
    p_report_uint8++;
    *p_report_uint8 = 0x01;  // 当前槽位序号，CPE只有1个槽位
    p_report_uint8++;

    *p_report_uint8 = total_send_socket_num;  // 总通道个数
    p_report_uint8++;

    MAX_CHANNEL            = 10;  // 每帧发送10个端口数据
    have_send_road_number  = 0;
    send_SFP_port_ID_start = send_SFP_port_ID;
    for (loop_i = send_SFP_port_ID_start; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {
        if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[send_SFP_port_ID].SFP_run_cfg != SWITCH_ON)
        {
            send_SFP_port_ID++;
            continue;
        }
        if (Equ_G1_cfg_inf.Eth_SFP_Net_Inf[send_SFP_port_ID].SFP_Type == 0)
        {
            send_SFP_port_ID++;
            continue;
        }

        // 光口序号
        *p_report_uint8 = send_SFP_port_ID + 1;
        p_report_uint8++;

        // SFP类型
        Src_SFP_type = Equ_G1_cfg_inf.Eth_SFP_Net_Inf[send_SFP_port_ID].SFP_Type;
        if (Src_SFP_type == ETH_SFP_METH_R_TYPE || Src_SFP_type == ETH_SFP_METH_A_TYPE || Src_SFP_type == ETH_SFP_METH_PSCODE_TYPE)
        {
            Convert_SFP_type = 0x1; // 百兆
        }
        else if(Src_SFP_type == ETH_SFP_GETH_SV_TYPE || Src_SFP_type == ETH_SFP_GETH_TYPE)
        {
            Convert_SFP_type = 0x2; // 千兆
        }
        else
        {
            Convert_SFP_type = Src_SFP_type;
        }
        *p_report_uint8 = Convert_SFP_type;
        p_report_uint8++;

        // 接收光功率
        temp_float32    = Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].rec_optical_power_val;
        temp_uint32     = *((uint32 *)&temp_float32);
        *p_report_uint8 = (temp_uint32 & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
        p_report_uint8++;

        // 发送光功率
        temp_float32    = Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].send_optical_power_val;
        temp_uint32     = *((uint32 *)&temp_float32);
        *p_report_uint8 = (temp_uint32 & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = ((temp_uint32 >> 24) & 0xff);
        p_report_uint8++;
		if(equ_func_define.OpticPower_Alm_flag!=SWITCH_ON)				//判光功率功能退出
		{
			*p_report_uint8 =0xFF;		//不显示越限状态
		}
		else				//判光功率功能投入
		{
			// 光口告警状态
			*p_report_uint8 = 0x00;
			if(Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].rec_optical_power_val<-90.0f)
			{
				*p_report_uint8 |=0x0A;			//1010
			}
			else
			{			
				if (Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag == SWITCH_ON)
				{
					*p_report_uint8 |= 0x01;		//0001
				}
				if (Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag == SWITCH_ON)
				{
					*p_report_uint8 |= 0x04;		//0100
				}
			}
			if(Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].send_optical_power_val<-90.0f)
			{
				*p_report_uint8 |=0xA0;			//1010
			}
			else
			{
				if (Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag == SWITCH_ON)
				{
					*p_report_uint8 |= 0x10;			//0x0001
				}
				if (Equ_Run_Inf_DB_Lib.optical_power_inf[0][send_SFP_port_ID].Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag == SWITCH_ON)
				{
					*p_report_uint8 |= 0x40;			//0x0100
				}
			}
		}
        p_report_uint8++;
        send_SFP_port_ID++;
        if (send_SFP_port_ID >= MAX_ETH_NETPORT_NUMBER)
        {
            break;
        }
        have_send_road_number++;
        if (have_send_road_number >= MAX_CHANNEL)
        {  // 已发送10个端口
            break;
        }
    }

    send_over_flag = 0;
    if (send_SFP_port_ID >= MAX_ETH_NETPORT_NUMBER)
    {
        send_over_flag = SWITCH_ON;
    }
    if ((have_send_road_number + (MAX_CHANNEL * monitor_tools_eth_check_send_report.send_report_seq)) >= total_send_socket_num)  // 扫到最后一个SFP口
    {
        send_over_flag = SWITCH_ON;
    }
    if (send_over_flag == SWITCH_ON)
    {
        // 发送完毕
        p_buff[0] |= 0x80;
        clear_eth_life_time();  // 发送完毕
    }
    *p_report_len = p_report_uint8 - p_buff;
    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    return TRUE;
}

// 操作插件遥信状态上送
int8 input_st_2_tools_comm_OPState_6_11_X(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef OP_SLOT_FUNC_RUN
    uint32                         iLoopByte;
    uint32                         iLoopBit;
    uint8                          Data[6];
    uint8                          bit_map_8;
    uint8                         *p_report_uint8;
    uint32                         cpu_ID;
    uint32                         loop_slot;
    uint32                         OP_slot_ID;
    EACH_CAN_PORT_COMM_INF_STRUCT *p_can_port_comm_inf;
    uint8                          com_state;
    uint32                         run_flag;
    uint32                         bit_map;

    if (monitor_tools_eth_check_send_report.sub2_ID != 1)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    // 命令码：调取总的槽位个数
    if (monitor_tools_eth_check_send_report.param[1] == 0x01)
    {
        p_report_uint8  = p_buff;
        *p_report_uint8 = 0x80;  // 就一帧
        p_report_uint8++;
        *p_report_uint8 = 0x01;  // 命令码，返回投运信息
        p_report_uint8++;
        *p_report_uint8 = 13;  // 起始槽位序号
        p_report_uint8++;
        run_flag = 0;
        bit_map  = 0x01;
        for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
            {
                bit_map = bit_map * 2;
                continue;
            }

            run_flag |= bit_map;
            bit_map = bit_map * 2;
        }
        *p_report_uint8 = run_flag & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 8) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 16) & 0xff;  // DI投运信息
        p_report_uint8++;
        *p_report_uint8 = (run_flag >> 24) & 0xff;  // DI投运信息
        p_report_uint8++;
        clear_eth_life_time();  // 发送完毕
        *p_report_len = p_report_uint8 - p_buff;
        return TRUE;
    }

    // 命令码0x10：返回各槽位的OP遥信状态
    if (monitor_tools_eth_check_send_report.param[1] != 0x10)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    if (monitor_tools_eth_check_send_report.param[2] > MAX_OPCPU_NUM)
    {
        clear_eth_life_time();  // 发送完毕
        return FALSE;
    }

    p_report_uint8 = p_buff;

    OP_slot_ID = 0xff;
    cpu_ID     = 0;
    for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {

            continue;
        }
        cpu_ID++;
        if (cpu_ID == monitor_tools_eth_check_send_report.param[2])
        {
            OP_slot_ID = loop_slot;  // 需要上送的DI插件序号
            break;
        }
    }
    if (OP_slot_ID == 0xff)
    {
        return FALSE;
    }

    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_report_uint8++;
    *p_report_uint8 = 0x10;  // 命令码
    p_report_uint8++;
    *p_report_uint8 = 27;  // 总通道个数
    p_report_uint8++;
    *p_report_uint8 = cpu_ID;  // CPU序号
    p_report_uint8++;
    *p_report_uint8 = OP_slot_ID + 13;  // 槽位序号，从slot13开始
	if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].OP_slot_quit_flag==SWITCH_ON)			//该插件为B套，OP插件退出，槽位序号最高为置“1”
	{
		*p_report_uint8 |=0x80;
	}
    p_report_uint8++;
    *p_report_uint8 = OP_slot_ID + OP_BASE_CAN_ID;  // Can地址
    p_report_uint8++;
    // 通讯状态
    p_can_port_comm_inf = &all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[OP_slot_ID].each_port_comm_inf;
    com_state           = 0;
    if ((p_can_port_comm_inf->CommErr[0] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can0断链
        *p_report_uint8 |= 1;
    }
    if ((p_can_port_comm_inf->CommErr[1] == SWITCH_ON) || (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON))
    {  // Can1断链
        *p_report_uint8 |= 2;
    }

    *p_report_uint8 = com_state;
    p_report_uint8++;
    // 告警状态
    *p_report_uint8 = ST_DIO_RT_data_lib.OP_Slot_Group[OP_slot_ID].slot_alm_state;
    p_report_uint8++;
    memset(&Data, 0, sizeof(Data));

    for (iLoopByte = 0; iLoopByte < 4; iLoopByte++)
    {
        bit_map_8 = 1;
        for (iLoopBit = 0; iLoopBit < 8; iLoopBit++)
        {
            if (ST_DIO_RT_data_lib.OP_Slot_Data_state[OP_slot_ID][iLoopByte * 8 + iLoopBit].val == SWITCH_ON)
            {
                Data[iLoopByte] |= bit_map_8;
            }
            bit_map_8 = bit_map_8 * 2;
        }
    }

    *p_report_uint8 = Data[0];  // 开入状态1
    p_report_uint8++;
    *p_report_uint8 = Data[1];  // 开入状态2
    p_report_uint8++;
    *p_report_uint8 = Data[2];  // 开入状态3
    p_report_uint8++;
    *p_report_uint8 = Data[3];  // 开入状态4
    p_report_uint8++;
    *p_report_uint8 = Data[4];  // 开入状态5
    p_report_uint8++;
    *p_report_uint8 = 0;  // 开入状态6,启动状态
    p_report_uint8++;

    *p_report_uint8 = 0;  // 24V 放大5倍
    p_report_uint8++;

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
#else
    return FALSE;
#endif
}

// ###################################################################
//		显示对时信息区程序区
// ###################################################################
uint8 *input_uint32_buff(uint8 **p_uint32, uint32 data_uint32)
{
    uint8 *p_report_uint8;

    p_report_uint8 = *p_uint32;

    *p_report_uint8 = data_uint32 & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (data_uint32 >> 8) & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (data_uint32 >> 16) & 0xff;
    p_report_uint8++;
    *p_report_uint8 = (data_uint32 >> 24) & 0xff;
    p_report_uint8++;

    return p_report_uint8;
}

// 对时整体信息
int8 input_st_2_tools_comm_TimeInf_7_1_1(uint8 *p_buff, uint32 *p_report_len)
{
    TIME_TEST_INF_STRUCT Share_Ram_Time_test_inf;
    uint8               *p_report_uint8;
    uint32               temp_uint32;

    Read_ShareRam_Time_test_inf(&Share_Ram_Time_test_inf);

    temp_uint32    = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
    p_report_uint8 = p_buff;

    *p_report_uint8 = 0x80;  // 序号
    p_report_uint8++;
    *p_report_uint8 = (uint8)(temp_uint32 & 0xff);  // 大秒数低
    p_report_uint8++;
    *p_report_uint8 = (uint8)((temp_uint32 >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = (uint8)((temp_uint32 >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = (uint8)((temp_uint32 >> 24) & 0xff);  // 大秒数高
    p_report_uint8++;

    *p_report_uint8 = (uint8)Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_CURRENT_SYNC_MODE];  // B码对时模式 (从32位调试信息33索引获取)
    p_report_uint8++;
    *p_report_uint8 = (uint8)gps_sync_inf.Irigb_Clk_Time_Edge.nTimeAlarm;  // 对时告警
    p_report_uint8++;
    *p_report_uint8 = (uint8)gps_sync_inf.Irigb_Clk_Time_Edge.nTimeQuality;  // 时间质量
    p_report_uint8++;
    *p_report_uint8 = (uint8)gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState;  // 对时状态
    p_report_uint8++;
    // 跟踪状态的时长
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_FOLLOW_TIME_SEC]);
    // 守时状态时长
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_KEEP_TIME_SEC]);
    // 失步状态的时长
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_LOST_TIME_SEC]);
    // 接收B码PPS秒沿次数
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_PPS_OK_NUMBER]);
    // 接收B码UTC不连续次数
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_UTC_NOT_CONTINUE_NUMBER]);
    // 接收B码沿出错计数
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_NEDGE_ERR_NUMBER]);
    // 接收B码出错计数
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_ERR_NUMBER]);
    // 接收B码出错定位
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_ERR_LOCATION]);
    // 接收整个B码正确次数
    p_report_uint8 = input_uint32_buff(&p_report_uint8, Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_ALL_IRIGB_OK_NUMBER]);

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 对时Bit信息
int8 input_st_2_tools_comm_Irigb_bit_inf_7_1_2(uint8 *p_buff, uint32 *p_report_len)
{
    TIME_TEST_INF_STRUCT Share_Ram_Time_test_inf;
    uint8               *p_report_uint8;

    Read_ShareRam_Time_test_inf(&Share_Ram_Time_test_inf);

    p_report_uint8 = p_buff;

    *p_report_uint8 = 0x80;  // 序号
    p_report_uint8++;
    *p_report_uint8 = 32;  // 总的通道个数
    p_report_uint8++;

    *p_report_uint8 = (uint8)(Share_Ram_Time_test_inf.time_test_bit_state & 0xff);  // 低
    p_report_uint8++;
    *p_report_uint8 = (uint8)((Share_Ram_Time_test_inf.time_test_bit_state >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = (uint8)((Share_Ram_Time_test_inf.time_test_bit_state >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = (uint8)((Share_Ram_Time_test_inf.time_test_bit_state >> 24) & 0xff);
    p_report_uint8++;

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// 组织Irigb的调试信息
void input_Irigb_test_uint32_inf(uint32 *p_uint32)
{
    TIME_TEST_INF_STRUCT Share_Ram_Time_test_inf;
    uint32              *p_uint_uint32;

    Read_ShareRam_Time_test_inf(&Share_Ram_Time_test_inf);
    // 填写Irigb的uint32的调试信息
    p_uint_uint32  = p_uint32;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_NO_IDLE_STATE_NUMBER];  // 0--3 接收B码没有idle状态计数
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf
                         .time_test_inf[TEST_INF_UINT32_MAX_REC_IRIGB_NO_SINGLE_TIME_250US];  // 1-- 4 10秒内最大接收B码无信号计时,计时单位为250us
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_REC_IRIGB_NEDGE_OK_NUMBER];  // 2-- 6 接收B码码元正确次数
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_MAX_IRIGB_WIDTH_SHAKE_TIME_125M];  // 3-- 10 最大脉宽抖动125M计数值
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_IRIGB_WIDTH_SHAKE_NUMBER];  // 4--11 Irigb脉宽抖动超标计数
    p_uint_uint32++;
    *p_uint_uint32 =
        Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_MAX_PPS_OUT_IRIGB_NEDGE_DIFF_125M];  // 5-- 12 PPS输出的沿与B码秒沿的最大误差
    p_uint_uint32++;
    *p_uint_uint32 =
        Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_MAX_PPS_OUT_CNT0_INT_DIFF_125M];  // 6-- 13 PPS输出的沿与CNT=0中断沿最大误差
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_FPGA_PPS_EDGE_DIFF_ERR_NUMBER];  // 7-- 14 pps秒沿偏差超标计数
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_FPGA_PPS_EDGE_DIFF_OK_NUMBER];  // 8-- 15 pps秒沿正确计数
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_LOCATE_PPS_JUMP_UTC];  // 9-- 19 PPS输出跳变UTC时间
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_SRC_ALIFE_UTC];  // 10-- 20	B码接入UTC时间
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_LOST_2_FOLLOW_UTC];  // 11 --21 从失步到跟随相对于B码接入时间s
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_KEEP_2_LOST_UTC];  // 12-- 22 从守时到失步相对于B码接入时间s
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_MAX_HARD_INT_PERIOD];  // 13-- 23 最大硬中断间隔
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_MIN_HARD_INT_PERIOD];  // 14-- 24 最小硬中断间隔
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_PPS_OUT_FRC_CNT_NOT_ZERO_NUMBER];  // 15-- 25 PPS沿输出时不是硬中断序号不等于0的计数值
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_READ_INT_FPGA_COUNT_FALSE_NUMBER];  // 16-- 26 读中断沿出错计数值
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_IRIGB_SRC_JUMP_NUMBER];  // 17-- 27 B码跳变源头累计和PPS秒沿跳变次数
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_CORE0_SEND_FPGA_SRC_VALID_NUMBER];  // 18--33 向FPGA发送B码可信次数
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_CURRENT_SYNC_MODE];	//19--34 当前对时模式,1仅IRIGB 2仅SNTP 3优先IRIGB其次SNTP
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INF_UINT32_IRIGB_CFG_ERR_INF];  // 20--35 B码配置异常信息,次数*100+定位
    p_uint_uint32++;
    *p_uint_uint32 = Share_Ram_Time_test_inf.time_test_inf[TEST_INf_UINT32_IRIGB_PPS_JUMP_NUMBER];  // 21--36 B码和PPS沿跳变次数,B码*105+PPS
    p_uint_uint32++;
    *p_uint_uint32 = tools_monitor_run_inf.Irigb_sync_delay_time_s;  // 22 --同步过程延时
    p_uint_uint32++;
}

// 对时uint32调试信息
int8 input_st_2_tools_comm_Irigb_uint32_inf_7_1_3(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_uint8;
    uint32 loop_i;
    uint32 test_uint32_inf[24];
    uint32 temp_uint32;

    memset(&test_uint32_inf[0], 0, sizeof(test_uint32_inf));
    input_Irigb_test_uint32_inf(&test_uint32_inf[0]);
    p_report_uint8  = p_buff;
    *p_report_uint8 = 0x80;  // 序号
    p_report_uint8++;
    *p_report_uint8 = 24;  // 通道个数
    p_report_uint8++;
    for (loop_i = 0; loop_i < 24; loop_i++)
    {
        temp_uint32     = test_uint32_inf[loop_i];
        *p_report_uint8 = (uint8)(temp_uint32 & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((temp_uint32 >> 8) & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((temp_uint32 >> 16) & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((temp_uint32 >> 24) & 0xff);  // 低
        p_report_uint8++;
    }

    *p_report_len = p_report_uint8 - p_buff;
    clear_eth_life_time();  // 发送完毕
    return TRUE;
}

// ##################################################################################################
#ifndef WINNT
// 检查RAM是否在合理范围，
// TRUE--在合理范围之内
int8 check_ram_area_ok_TI6442(uint32 *p_uint32)
{
    uint8  ret_val = FALSE;
    uint8  loop_i;
    uint32 ram_addr;

    ram_addr = (uint32)p_uint32;
    if (TI6442_ram_addr_c1.RamNum >= RAM_MAX_NUM)
    {
        return ret_val;
    }
    for (loop_i = 0; loop_i < TI6442_ram_addr_c1.RamNum; loop_i++)
    {
        if (loop_i >= RAM_MAX_NUM)
        {
            break;
        }
        if ((ram_addr >= TI6442_ram_addr_c1.each_ram_addr[loop_i].start_addr) && (ram_addr < TI6442_ram_addr_c1.each_ram_addr[loop_i].end_addr))
        {
            ret_val = TRUE;
            break;
        }
    }

    return ret_val;
}
#endif


// 调取内存数据
int8 input_st_2_tools_upload_memory_content_report_8_X_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32        iLoop;
    uint8        *p_report_uint8;
    uint32       *p_uint32_addr;
    static uint32 start_addr;  // 起始地址
    static uint32 ram_length;  // 调取长度
    uint32        ram_content;
    uint32        send_first_addr;

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {
        if (monitor_tools_eth_check_send_report.param[0] == 0x01)
        {  // 调取内存
            // 内存长度
            ram_length = monitor_tools_eth_check_send_report.param[4];
            ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[3];
            ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[2];
            ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[1];

            // 起始地址
            start_addr = monitor_tools_eth_check_send_report.param[8];
            start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[7];
            start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[6];
            start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[5];
            start_addr = start_addr & 0xFFFFFFFC;  // 4字节对齐
        }
        else
        {
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
    }

    send_first_addr = monitor_tools_eth_check_send_report.send_report_seq * 24 + start_addr;

    // 1帧传输24个uint32
    p_report_uint8 = p_buff;
    // 填帧序号
    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq;
    if ((((uint32)(monitor_tools_eth_check_send_report.send_report_seq + 1)) * 24) >= ram_length)
    {  // 大于等于发送长度 则为末尾帧
        *p_report_uint8 |= 0x80;
    }

    p_report_uint8++;

    *p_report_uint8 = 0x01;  // 调取内存
    p_report_uint8++;

    // 填写起始地址
    *p_report_uint8 = (send_first_addr & 0xff);  // 起始地址低位
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 24) & 0xff);  // 高位
    p_report_uint8++;

    p_uint32_addr = (uint32 *)send_first_addr;
    // 装置调试信息
    for (iLoop = 0; iLoop < 24; iLoop++)
    {

        if (check_ram_area_ok_TI6442(p_uint32_addr) == FALSE)
        {
            ram_content = 0xDEADDEAD;
        }
        else
        {
            ram_content = *p_uint32_addr;
        }

        *p_report_uint8 = (uint8)(ram_content & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 24) & 0xff);  // 高
        p_report_uint8++;

        p_uint32_addr++;
    }

    *p_report_len = p_report_uint8 - p_buff;

    monitor_tools_eth_check_send_report.send_report_seq++;
    if ((monitor_tools_eth_check_send_report.send_report_seq * 24) >= ram_length)
    {                           // 大于等于发送长度 则为末尾帧,发送完毕
        clear_eth_life_time();  // 发送完毕
    }
    return TRUE;
}

// 连续调取内存数据，报文长度为1024Byte
int8 input_st_2_tools_upload_continue_memory_content_report_8_X_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32        iLoop;
    uint8        *p_report_uint8;
    uint32       *p_uint32_addr;
    static uint32 start_addr;  // 起始地址
    static uint32 ram_length;  // 调取长度
    uint32        ram_content;
    uint32        send_first_addr;

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {
        if (monitor_tools_eth_check_send_report.param[0] == 0x01)
        {  // 调取内存
            // 内存长度
            ram_length = monitor_tools_eth_check_send_report.param[4];
            ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[3];
            ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[2];
            ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[1];

            // 起始地址
            start_addr = monitor_tools_eth_check_send_report.param[8];
            start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[7];
            start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[6];
            start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[5];
            start_addr = start_addr & 0xFFFFFFFC;  // 4字节对齐
			monitor_tools_eth_check_send_report.send_continue_ram_flag =SWITCH_ON;
        }
        else
        {
            clear_eth_life_time();  // 发送完毕
            return FALSE;
        }
    }

    send_first_addr = monitor_tools_eth_check_send_report.send_report_seq * 256 + start_addr;

    // 1帧传输256个uint32
    p_report_uint8 = p_buff;
    // 填帧序号
    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq;
    if ((((uint32)(monitor_tools_eth_check_send_report.send_report_seq + 1)) * 256) >= ram_length)
    {  // 大于等于发送长度 则为末尾帧
        *p_report_uint8 |= 0x80;
    }

    p_report_uint8++;

    *p_report_uint8 = 0x01;  // 调取内存
    p_report_uint8++;

    // 填写起始地址
    *p_report_uint8 = (send_first_addr & 0xff);  // 起始地址低位
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 24) & 0xff);  // 高位
    p_report_uint8++;

    p_uint32_addr = (uint32 *)send_first_addr;
    // 装置调试信息
    for (iLoop = 0; iLoop < 256; iLoop++)
    {
		if((monitor_tools_eth_check_send_report.send_report_seq * 256 +iLoop)>ram_length)		//填写完毕
		{
			break;
		}
        if (check_ram_area_ok_TI6442(p_uint32_addr) == FALSE)
        {
            ram_content = 0xDEADDEAD;
        }
        else
        {
            ram_content = *p_uint32_addr;
        }

        *p_report_uint8 = (uint8)(ram_content & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 24) & 0xff);  // 高
        p_report_uint8++;

        p_uint32_addr++;
    }

    *p_report_len = p_report_uint8 - p_buff;

    monitor_tools_eth_check_send_report.send_report_seq++;
    if ((monitor_tools_eth_check_send_report.send_report_seq * 256) >= ram_length)
    {                           // 大于等于发送长度 则为末尾帧,发送完毕
        clear_eth_life_time();  // 发送完毕
    }
    return TRUE;
}

// ###################################################################################################

static uint16 tools_monitor_read_u16_le(const uint8 *p_data)
{
    return (uint16)(((uint16)p_data[1] << 8) | (uint16)p_data[0]);
}

static uint32 tools_monitor_read_u32_le(const uint8 *p_data)
{
    return ((uint32)p_data[3] << 24) |
           ((uint32)p_data[2] << 16) |
           ((uint32)p_data[1] << 8) |
           (uint32)p_data[0];
}

int32 CallReportIndex_Index(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count)
{
    // uint32	current_report_index;
    uint32 report_Code;
    uint8  current_FindIndex_num;
    uint32 current_Loop;
    uint32 max_report_num;
    uint8  p_report_content[MAX_REPORT_LENGTH];

    if (0 == report_index_send_count)  // 第一次，先扫描，够10个先发10个
    {
        if (0x30 == report_type)
        {  // 动作报文
            // current_report_index = iCurrentIndex_Active;
            report_Code    = REPORT_ACTIVE_TYPE_ID;
            max_report_num = MAX_ACTIVE_REPORT_NUM;
        }
        else if (0x20 == report_type)
        {  // 操作报文
            // current_report_index = iCurrentIndex_Oper;
            report_Code    = REPORT_OPERATE_TYPE_ID;
            max_report_num = MAX_OPERATE_REPORT_NUM;
        }
        else if (0x10 == report_type)
        {  // 告警报文
            // current_report_index = iCurrentIndex_Alm;
            report_Code    = REPORT_ALM_TYPE_ID;
            max_report_num = MAX_ALM_REPORT_NUM;
        }
        else if (0x40 == report_type)
        {  // SOE报文
            // current_report_index = iCurrentIndex_SOE;
            report_Code    = REPORT_SOE_TYPE_ID;
            max_report_num = MAX_SOE_REPORT_NUM;
        }
        else
        {
            return FALSE;
        }
        current_FindIndex_num = 0;
        current_Loop          = 0;
        while (current_FindIndex_num < count)
        {
            if (TRUE == Read_Report_Content(report_Code, current_Loop + index_offset, p_report_content))
            {
                current_FindIndex_num++;
                index_content_found[current_Loop].Index_ID = current_Loop + index_offset;
                index_content_found[current_Loop].Soc_Time = tools_monitor_read_u32_le(p_report_content + 3);
                index_content_found[current_Loop].us_time  = tools_monitor_read_u16_le(p_report_content + 13);
                current_Loop++;
                if (current_Loop >= max_report_num)
                {
                    break;
                }
            }
            else  // 返回错误，证明读的参数已经越界了
            {
                break;
            }
        }
        index_found_count = current_FindIndex_num;
        if (0 == index_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            *p_report_len           = 2;
            index_found_count       = 0;
            report_index_send_count = 0;
        }
        else if ((MAX_REPORT_INDEX_NUM_ONE_FRAME >= index_found_count) & (0 < index_found_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_found_count & 0xff);
            if (count <= index_found_count)
                p_buff[1] = p_buff[1] & 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_found_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop].us_time >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * index_found_count;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            index_found_count       = 0;
            report_index_send_count = 0;
        }
        else if (MAX_REPORT_INDEX_NUM_ONE_FRAME < index_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_found_count & 0xff);
            if (count <= index_found_count)
                p_buff[1] = p_buff[1] & 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop].us_time >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
    }
    else
    {
        if (MAX_REPORT_INDEX_NUM_ONE_FRAME < (index_found_count - report_index_send_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_found_count & 0xff);
            if (count <= index_found_count)
                p_buff[1] = p_buff[1] & 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop + report_index_send_count].us_time >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
        else
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_found_count & 0xff);
            if (count <= index_found_count)
                p_buff[1] = p_buff[1] & 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_found_count - report_index_send_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop + report_index_send_count].us_time >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_send_count = 0;
            *p_report_len           = 2 + 1 + 8 * current_Loop;
            clear_eth_life_time();
        }
    }
    return TRUE;
}
int32 CallReportIndex_Time(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count)
{
    // uint32	current_report_index;
    uint32 report_Code;
    uint8  current_FindIndex_num;
    uint32 current_Loop;
    uint32 max_report_num;
    uint8  p_report_content[MAX_REPORT_LENGTH];
    uint32 start_utc_time;
    uint32 end_utc_time;
    uint32 Soc_Time;

    start_utc_time = ((monitor_tools_eth_check_send_report.param[8] << 24) | (monitor_tools_eth_check_send_report.param[7] << 16) |
                      (monitor_tools_eth_check_send_report.param[6] << 8) | (monitor_tools_eth_check_send_report.param[5]));
    end_utc_time   = ((monitor_tools_eth_check_send_report.param[12] << 24) | (monitor_tools_eth_check_send_report.param[11] << 16) |
                      (monitor_tools_eth_check_send_report.param[10] << 8) | (monitor_tools_eth_check_send_report.param[9]));
    if (0 == report_index_send_count)  // 第一次，先扫描，够10个先发10个
    {
        if (0x30 == report_type)
        {  // 动作报文
            // current_report_index = iCurrentIndex_Active;
            report_Code    = REPORT_ACTIVE_TYPE_ID;
            max_report_num = MAX_ACTIVE_REPORT_NUM;
        }
        else if (0x20 == report_type)
        {  // 操作报文
            // current_report_index = iCurrentIndex_Oper;
            report_Code    = REPORT_OPERATE_TYPE_ID;
            max_report_num = MAX_OPERATE_REPORT_NUM;
        }
        else if (0x10 == report_type)
        {  // 告警报文
            // current_report_index = iCurrentIndex_Alm;
            report_Code    = REPORT_ALM_TYPE_ID;
            max_report_num = MAX_ALM_REPORT_NUM;
        }
        else if (0x40 == report_type)
        {  // SOE报文
            // current_report_index = iCurrentIndex_SOE;
            report_Code    = REPORT_SOE_TYPE_ID;
            max_report_num = MAX_SOE_REPORT_NUM;
        }
        else
        {
            return FALSE;
        }
        current_FindIndex_num = 0;
        current_Loop          = 0;
        while (current_FindIndex_num < count)
        {
            if (TRUE == Read_Report_Content(report_Code, current_Loop + index_offset, p_report_content))
            {
                Soc_Time = tools_monitor_read_u32_le(p_report_content + 3);
                if ((start_utc_time <= Soc_Time) && (end_utc_time >= Soc_Time))
                {
                    index_content_found[current_Loop].Index_ID = current_Loop + index_offset;
                    index_content_found[current_Loop].Soc_Time = Soc_Time;
                    index_content_found[current_Loop].us_time  = tools_monitor_read_u16_le(p_report_content + 13);
                    current_FindIndex_num++;
                }
                current_Loop++;
                if (current_Loop >= max_report_num)
                {
                    break;
                }
            }
            else  // 返回错误，证明读的参数已经越界了
            {
                break;
            }
        }
        index_found_count = current_FindIndex_num;
        if (0 == index_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            *p_report_len           = 2;
            index_found_count       = 0;
            report_index_send_count = 0;
        }
        else if ((MAX_REPORT_INDEX_NUM_ONE_FRAME >= index_found_count) & (0 < index_found_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_found_count & 0xff);
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_found_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop].us_time >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * index_found_count;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            index_found_count       = 0;
            report_index_send_count = 0;
        }
        else if (MAX_REPORT_INDEX_NUM_ONE_FRAME < index_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_found_count & 0xff);
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop].us_time >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
    }
    else
    {
        if (MAX_REPORT_INDEX_NUM_ONE_FRAME < (index_found_count - report_index_send_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_found_count & 0xff);
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop + report_index_send_count].us_time >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
        else
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_found_count & 0xff);
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_found_count - report_index_send_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Index_ID & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Index_ID >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].Soc_Time & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 8) & 0xff);
                p_buff[7 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 16) & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((index_content_found[current_Loop + report_index_send_count].Soc_Time >> 24) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (index_content_found[current_Loop + report_index_send_count].us_time & 0xff);
                p_buff[10 + 8 * current_Loop] = ((index_content_found[current_Loop + report_index_send_count].us_time >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_send_count = 0;
            *p_report_len           = 2 + 1 + 8 * current_Loop;
            clear_eth_life_time();
        }
    }
    return TRUE;
}
int32 CallReportIndex_Index_Ex(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count)
{
    // uint32	current_report_index;
    uint32 report_Code;
    uint8  current_Find_SOC_num;
    uint32 current_Loop;
    uint32 max_report_num;
    uint8  p_report_content[MAX_REPORT_LENGTH];
    uint32 SocTimeCurrent;
    uint32 SocTimeLast;

    if (0 == report_index_soc_block_send_count)  // 第一次，先扫描，够10个先发10个
    {
        if (0x30 == report_type)
        {  // 动作报文
            // current_report_index = iCurrentIndex_Active;
            report_Code    = REPORT_ACTIVE_TYPE_ID;
            max_report_num = MAX_ACTIVE_REPORT_NUM;
        }
        else if (0x20 == report_type)
        {  // 操作报文
            // current_report_index = iCurrentIndex_Oper;
            report_Code    = REPORT_OPERATE_TYPE_ID;
            max_report_num = MAX_OPERATE_REPORT_NUM;
        }
        else if (0x10 == report_type)
        {  // 告警报文
            // current_report_index = iCurrentIndex_Alm;
            report_Code    = REPORT_ALM_TYPE_ID;
            max_report_num = MAX_ALM_REPORT_NUM;
        }
        else if (0x40 == report_type)
        {  // SOE报文
            // current_report_index = iCurrentIndex_SOE;
            report_Code    = REPORT_SOE_TYPE_ID;
            max_report_num = MAX_SOE_REPORT_NUM;
        }
        else
        {
            return FALSE;
        }
        current_Find_SOC_num = 0;
        current_Loop         = 0;
        SocTimeCurrent       = 0;
        SocTimeLast          = 0;
        while (current_Find_SOC_num < count)
        {
            if (TRUE == Read_Report_Content(report_Code, current_Loop + index_offset, p_report_content))
            {
                SocTimeCurrent = tools_monitor_read_u32_le(p_report_content + 3);
                if (SocTimeCurrent != SocTimeLast)
                {
                    SOC_block_index_content_found[current_Find_SOC_num].Soc_Time    = SocTimeCurrent;
                    SOC_block_index_content_found[current_Find_SOC_num].Start_Index = current_Loop + index_offset;
                    SOC_block_index_content_found[current_Find_SOC_num].count       = 1;
                    current_Find_SOC_num++;
                    SocTimeLast = SocTimeCurrent;
                }
                else
                {
                    if (current_Find_SOC_num >= 1)
                        SOC_block_index_content_found[current_Find_SOC_num - 1].count++;
                }
            }
            current_Loop++;
            if (current_Loop >= max_report_num)
            {
                break;
            }
        }
        index_soc_block_found_count = current_Find_SOC_num;
        if (0 == index_soc_block_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            *p_report_len                     = 2;
            index_soc_block_found_count       = 0;
            report_index_soc_block_send_count = 0;
        }
        else if ((MAX_REPORT_INDEX_NUM_ONE_FRAME >= index_soc_block_found_count) & (0 < index_soc_block_found_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_soc_block_found_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop].count >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * index_soc_block_found_count;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            index_soc_block_found_count       = 0;
            report_index_soc_block_send_count = 0;
        }
        else if (MAX_REPORT_INDEX_NUM_ONE_FRAME < index_soc_block_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop].count >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_soc_block_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
    }
    else
    {
        if (MAX_REPORT_INDEX_NUM_ONE_FRAME < (index_soc_block_found_count - report_index_soc_block_send_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_soc_block_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
        else
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_soc_block_found_count - report_index_soc_block_send_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_soc_block_send_count = 0;
            *p_report_len                     = 2 + 1 + 8 * current_Loop;
            clear_eth_life_time();
        }
    }
    return TRUE;
}
int32 CallReportIndex_Time_Ex(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count)
{
    uint32 report_Code;
    uint8  current_Find_SOC_num;
    uint32 current_Loop;
    uint32 max_report_num;
    uint8  p_report_content[MAX_REPORT_LENGTH];
    uint32 start_utc_time;
    uint32 end_utc_time;
    uint32 SocTimeCurrent;
    uint32 SocTimeLast;

    start_utc_time = ((monitor_tools_eth_check_send_report.param[8] << 24) | (monitor_tools_eth_check_send_report.param[7] << 16) |
                      (monitor_tools_eth_check_send_report.param[6] << 8) | (monitor_tools_eth_check_send_report.param[5]));
    end_utc_time   = ((monitor_tools_eth_check_send_report.param[12] << 24) | (monitor_tools_eth_check_send_report.param[11] << 16) |
                      (monitor_tools_eth_check_send_report.param[10] << 8) | (monitor_tools_eth_check_send_report.param[9]));
    if (0 == report_index_soc_block_send_count)  // 第一次，先扫描，够10个先发10个
    {
        if (0x30 == report_type)
        {  // 动作报文
            report_Code    = REPORT_ACTIVE_TYPE_ID;
            max_report_num = MAX_ACTIVE_REPORT_NUM;
        }
        else if (0x20 == report_type)
        {  // 操作报文
            report_Code    = REPORT_OPERATE_TYPE_ID;
            max_report_num = MAX_OPERATE_REPORT_NUM;
        }
        else if (0x10 == report_type)
        {  // 告警报文
            report_Code    = REPORT_ALM_TYPE_ID;
            max_report_num = MAX_ALM_REPORT_NUM;
        }
        else if (0x40 == report_type)
        {  // SOE报文
            report_Code    = REPORT_SOE_TYPE_ID;
            max_report_num = MAX_SOE_REPORT_NUM;
        }
        else
        {
            return FALSE;
        }
        current_Find_SOC_num = 0;
        current_Loop         = 0;
        SocTimeCurrent       = 0;
        SocTimeLast          = 0;
        while (current_Find_SOC_num < count)
        {
            if (TRUE == Read_Report_Content(report_Code, current_Loop + index_offset, p_report_content))
            {
                SocTimeCurrent = tools_monitor_read_u32_le(p_report_content + 3);
                if ((start_utc_time <= SocTimeCurrent) && (end_utc_time >= SocTimeCurrent))
                {
                    if (SocTimeCurrent != SocTimeLast)
                    {
                        SOC_block_index_content_found[current_Find_SOC_num].Soc_Time    = SocTimeCurrent;
                        SOC_block_index_content_found[current_Find_SOC_num].Start_Index = current_Loop + index_offset;
                        SOC_block_index_content_found[current_Find_SOC_num].count       = 1;
                        current_Find_SOC_num++;
                        SocTimeLast = SocTimeCurrent;
                    }
                    else
                    {
                        if (current_Find_SOC_num >= 1)
                            SOC_block_index_content_found[current_Find_SOC_num - 1].count++;
                    }
                }
            }
            current_Loop++;
            if (current_Loop >= max_report_num)
            {
                break;
            }
        }
        index_soc_block_found_count = current_Find_SOC_num;
        if (0 == index_soc_block_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            *p_report_len                     = 2;
            index_soc_block_found_count       = 0;
            report_index_soc_block_send_count = 0;
        }
        else if ((MAX_REPORT_INDEX_NUM_ONE_FRAME >= index_soc_block_found_count) & (0 < index_soc_block_found_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_soc_block_found_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop].count >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * index_soc_block_found_count;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            clear_eth_life_time();                                  // 发送完毕
            index_soc_block_found_count       = 0;
            report_index_soc_block_send_count = 0;
        }
        else if (MAX_REPORT_INDEX_NUM_ONE_FRAME < index_soc_block_found_count)
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop]  = ((SOC_block_index_content_found[current_Loop].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop].count >> 8) & 0xff);
            }
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_soc_block_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
    }
    else
    {
        if (MAX_REPORT_INDEX_NUM_ONE_FRAME < (index_soc_block_found_count - report_index_soc_block_send_count))
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < MAX_REPORT_INDEX_NUM_ONE_FRAME; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_soc_block_send_count += MAX_REPORT_INDEX_NUM_ONE_FRAME;
            *p_report_len = 2 + 1 + 8 * MAX_REPORT_INDEX_NUM_ONE_FRAME;
        }
        else
        {
            p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
            p_buff[1] = (index_soc_block_found_count & 0xff);
            if (count <= index_soc_block_found_count)
                p_buff[1] = p_buff[1] | 0x80;
            p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x08);
            for (current_Loop = 0; current_Loop < index_soc_block_found_count - report_index_soc_block_send_count; current_Loop++)
            {
                p_buff[3 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time & 0xff);
                p_buff[4 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 8) & 0xff);
                p_buff[5 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 16) & 0xff);
                p_buff[6 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Soc_Time >> 24) & 0xff);
                p_buff[7 + 8 * current_Loop] = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index & 0xff);
                p_buff[8 + 8 * current_Loop] =
                    ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].Start_Index >> 8) & 0xff);
                p_buff[9 + 8 * current_Loop]  = (SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count & 0xff);
                p_buff[10 + 8 * current_Loop] = ((SOC_block_index_content_found[current_Loop + report_index_soc_block_send_count].count >> 8) & 0xff);
            }
            monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
            report_index_soc_block_send_count = 0;
            *p_report_len                     = 2 + 1 + 8 * current_Loop;
            clear_eth_life_time();
        }
    }
    return TRUE;
}

int32 CallReportDat(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 report_index)
{
    // uint32	current_report_index;
    uint32 report_Code;
    // uint32	max_report_num;
    uint8 p_report_content[MAX_REPORT_LENGTH];

    if (0x30 == report_type)
    {  // 动作报文
        //			current_report_index = iCurrentIndex_Active;
        report_Code = REPORT_ACTIVE_TYPE_ID;
        //			max_report_num=MAX_ACTIVE_REPORT_NUM;
    }
    else if (0x20 == report_type)
    {  // 操作报文
        //			current_report_index = iCurrentIndex_Oper;
        report_Code = REPORT_OPERATE_TYPE_ID;
        //			max_report_num=MAX_OPERATE_REPORT_NUM;
    }
    else if (0x10 == report_type)
    {  // 告警报文
        //			current_report_index = iCurrentIndex_Alm;
        report_Code = REPORT_ALM_TYPE_ID;
        //			max_report_num=MAX_ALM_REPORT_NUM;
    }
    else if (0x40 == report_type)
    {  // SOE报文
        //			current_report_index = iCurrentIndex_SOE;
        report_Code = REPORT_SOE_TYPE_ID;
        //			max_report_num=MAX_SOE_REPORT_NUM;
    }
    else
    {
        return FALSE;
    }
    p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
    p_buff[2] = ((monitor_tools_eth_check_send_report.param[2] & 0xf0) | 0x09);
    p_buff[3] = (report_index & 0xff);
    p_buff[4] = ((report_index >> 8) & 0xff);
    if (TRUE == Read_Report_Content(report_Code, report_index, p_report_content))
    {
        p_buff[1] = 1;
        memcpy(p_buff + 5, p_report_content, MAX_REPORT_LENGTH);
        *p_report_len = 128 + 5;
    }
    else
    {
        p_buff[1]     = 0;
        *p_report_len = 2;
    }
    clear_eth_life_time();
    return TRUE;
}

int8 input_st_2_tools_report_9_X_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32 iCallReportNum;
    uint32 CallReportType;
    uint32 CallCmdType;
    uint32 IndexOffset;

    iCallReportNum = monitor_tools_eth_check_send_report.param[1];         // 最多32帧
    CallReportType = monitor_tools_eth_check_send_report.param[2] & 0xf0;  // 0x10 告警;0x20 操作;0x30 动作;0x40 SOE
    CallCmdType    = monitor_tools_eth_check_send_report.param[2] & 0x0f;  // 0x01 按索引序号调取;0x02 按时间间隔调取;0x03 调取报文内容;
    IndexOffset    = ((monitor_tools_eth_check_send_report.param[4] & 0x0f) << 8) | monitor_tools_eth_check_send_report.param[3];
    switch (CallCmdType)
    {
    case 0x01:
        CallReportIndex_Index_Ex(p_buff, p_report_len, CallReportType, IndexOffset, iCallReportNum);  // 按索引序号调取
        break;
    case 0x02:
        CallReportIndex_Time_Ex(p_buff, p_report_len, CallReportType, IndexOffset, iCallReportNum);  // 按时间间隔调取
        break;
    case 0x03:
        CallReportDat(p_buff, p_report_len, CallReportType, IndexOffset);  // 调取报文内容
        break;
    default:
        *p_report_len = 0;
        clear_eth_life_time();
        break;
    }
    return TRUE;
}
// ##############################################################################################
//		出错信息
// #############################################################################################
int8 input_st_2_tools_FileErr_inf_10_X_X(uint8 *p_buff, uint32 *p_report_len)
{
    EACH_TYPE_ALM_STRUCT *p_each_type_alm;
    static uint32         last_send_Loop = 0;
    uint32                total_send_socket_num;
    uint8                *p_report_buff;

    if ((monitor_tools_eth_check_send_report.sub1_ID == 1) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // cfg出错信息
        p_each_type_alm = &ccd_cfg_setting_alm_inf.cfg_file_alm;
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 2) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // CCD出错信息
        p_each_type_alm = &ccd_cfg_setting_alm_inf.ccd_file_alm;
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 3) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // 定值文件 出错信息
        p_each_type_alm = &ccd_cfg_setting_alm_inf.setting_file_alm;
    }
    else if ((monitor_tools_eth_check_send_report.sub1_ID == 4) && (monitor_tools_eth_check_send_report.sub2_ID == 1))
    {  // 其它出错信息
        p_each_type_alm = &ccd_cfg_setting_alm_inf.other_alm;
    }
    else
    {
        return FALSE;
    }

    *p_report_len = 0;
    // 获得总的发送个数
    total_send_socket_num = p_each_type_alm->alm_item_number;

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧开始填写
        last_send_Loop = 0;
    }
    // 填写帧序号
    if (total_send_socket_num == 0)
    {                                                                                // 没有需要发送的帧
        p_buff[0]     = monitor_tools_eth_check_send_report.send_report_seq | 0x80;  // 帧序号
        p_buff[1]     = 0;                                                           // 总的帧数
        *p_report_len = 2;
        clear_eth_life_time();  // 发送完毕Add by jin-chx at 25.01.09
        last_send_Loop = 0;     // Add by jin-chx at 25.01.10
        return TRUE;
    }

    p_buff[1] = total_send_socket_num;  // 总的出错条数

    p_report_buff = &p_buff[2];
    // Title 字段1
    memcpy(p_report_buff, p_each_type_alm->alm_describe[last_send_Loop].string_title, 24);
    p_report_buff += 24;
    *p_report_buff = 0;
    p_report_buff++;
    // Title 字段2
    memcpy(p_report_buff, p_each_type_alm->alm_describe[last_send_Loop].string_line1, 24);
    p_report_buff += 24;
    *p_report_buff = 0;
    p_report_buff++;
    // Title 字段3
    memcpy(p_report_buff, p_each_type_alm->alm_describe[last_send_Loop].string_line2, 24);
    p_report_buff += 24;
    *p_report_buff = 0;
    p_report_buff++;
    // 参数1
    *p_report_buff = p_each_type_alm->alm_describe[last_send_Loop].param1;
    p_report_buff++;
    // 参数2
    *p_report_buff = p_each_type_alm->alm_describe[last_send_Loop].param2;
    p_report_buff++;
    // 参数3
    *p_report_buff = p_each_type_alm->alm_describe[last_send_Loop].param3;
    p_report_buff++;

    last_send_Loop++;
    // 填写帧序号
    if (last_send_Loop >= total_send_socket_num)
    {  // 发送完毕
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        clear_eth_life_time();  // 发送完毕
        last_send_Loop = 0;     // Add by jin-chx at 25.01.11
    }
    else
    {
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
    }
    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    *p_report_len = p_report_buff - p_buff;
    return TRUE;
}

// ##############################################################################################
//		自定义程序区
// #############################################################################################
// 显示装置所有告警信息
int8 input_st_2_tools_self_defined_alarm_11_1_1(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_buff;
    uint32 loop_i;
    uint32 loop_j;
    uint8  bit_map;
    uint8  temp_uint8;

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 1;  // 每个信息的数据类型
    p_report_buff++;
    *p_report_buff = 128;  // 总的通道个数
    p_report_buff++;

    // 共128个告警
    for (loop_i = 0; loop_i < 16; loop_i++)
    {
        temp_uint8 = 0;
        bit_map    = 1;
        for (loop_j = 0; loop_j < 8; loop_j++)
        {
            if (DevAlmState[(8 * loop_i) + loop_j] == SWITCH_ON)
            {  // 该状态告警
                temp_uint8 |= bit_map;
            }
            bit_map = bit_map * 2;
        }
        *p_report_buff = temp_uint8;
        p_report_buff++;
    }

    *p_report_len = p_report_buff - p_buff;
    clear_eth_life_time();
    return TRUE;
}

// 显示功能投入equ_func_define的状态
int8 input_st_2_tools_self_defined_equ_func_define_11_1_2(uint8 *p_buff, uint32 *p_report_len)
{
    uint8  *p_report_buff;
    uint8  *p_uint8;

    uint32 loop_i;
    uint32 item1_len;
    uint32 item2_len;
    uint32 item3_len;

    uint32 report_bit_index;
    uint32 report_byte_index;
    uint32 report_bit_offset;

    uint8 core_boot_status[5];

    item1_len = sizeof(equ_func_define);
    item2_len = sizeof(sharecfg_equ_func_define);
    item3_len = 5;    // 5个核心的启动状态

    p_report_buff = p_buff;

    /* 帧序号 */
    *p_report_buff++ = 0x80;

    /* 每个信息的数据类型 */
    *p_report_buff++ = 1;

    /*
     * 总的状态个数
     */
    *p_report_buff++ =
        (uint8)(item1_len + item2_len + item3_len);

    /*
     * 从整个数据区的 bit0 开始连续排列
     */
    report_bit_index = 0;

    /**********************************************************
     * 1. equ_func_define
     **********************************************************/
    p_uint8 = (uint8 *)&equ_func_define;

    for (loop_i = 0; loop_i < item1_len; loop_i++)
    {
        if (p_uint8[loop_i] == SWITCH_ON)
        {
            report_byte_index = report_bit_index / 8U;
            report_bit_offset = report_bit_index % 8U;

            p_report_buff[report_byte_index] |=
                (uint8)(1U << report_bit_offset);
        }

        report_bit_index++;
    }

    /**********************************************************
     * 2. sharecfg_equ_func_define
     **********************************************************/
    p_uint8 = (uint8 *)&sharecfg_equ_func_define;

    for (loop_i = 0; loop_i < item2_len; loop_i++)
    {
        if (p_uint8[loop_i] == SWITCH_ON)
        {
            report_byte_index = report_bit_index / 8U;
            report_bit_offset = report_bit_index % 8U;

            p_report_buff[report_byte_index] |=
                (uint8)(1U << report_bit_offset);
        }

        report_bit_index++;
    }

    /**********************************************************
     * 3. 5个核心启动状态
     **********************************************************/
    core_boot_status[0] = Share_Cfg.Sbl_Cfg.R0_Boot;
    core_boot_status[1] = Share_Cfg.Sbl_Cfg.R1_Boot;
    core_boot_status[2] = Share_Cfg.Sbl_Cfg.R2_Boot;
    core_boot_status[3] = Share_Cfg.Sbl_Cfg.R3_Boot;
    core_boot_status[4] = Share_Cfg.Sbl_Cfg.A53_Boot;

    for (loop_i = 0; loop_i < item3_len; loop_i++)
    {
        if (core_boot_status[loop_i] == SWITCH_ON)
        {
            report_byte_index = report_bit_index / 8U;
            report_bit_offset = report_bit_index % 8U;

            p_report_buff[report_byte_index] |=
                (uint8)(1U << report_bit_offset);
        }

        report_bit_index++;
    }

    /*
     * 总共占用多少个字节
     */
    p_report_buff += (report_bit_index + 7U) / 8U;

    *p_report_len = (uint32)(p_report_buff - p_buff);

    clear_eth_life_time();

    return TRUE;
}

// 显示宏定义状态
int8 input_st_2_tools_self_defined_Macro_define_11_1_3(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_buff;

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 1;  // 每个信息的数据类型
    p_report_buff++;
    *p_report_buff = 48;  // 总的通道个数
    p_report_buff++;

// 宏定义
    *p_report_buff = tools_monitor_run_inf.base.Macro_Define_Func_state_flag & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = (tools_monitor_run_inf.base.Macro_Define_Func_state_flag >> 8) & 0xff;
    p_report_buff++;
    *p_report_buff = (tools_monitor_run_inf.base.Macro_Define_Func_state_flag >> 16) & 0xff;
    p_report_buff++;
    *p_report_buff = (tools_monitor_run_inf.base.Macro_Define_Func_state_flag >> 24) & 0xff;  // 高位
    p_report_buff++;
//抗风暴定义
    *p_report_buff = tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = (tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag >> 8) & 0xff;
    p_report_buff++;
    *p_report_buff = (tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag >> 16) & 0xff;
    p_report_buff++;
    *p_report_buff = (tools_monitor_run_inf.base.Net_Storm_define_Func_state_flag >> 24) & 0xff;  // 高位
    p_report_buff++;

    *p_report_len = p_report_buff - p_buff;
    clear_eth_life_time();
    return TRUE;
}

// 显示智能终端逻辑状态
int8 input_st_2_tools_self_defined_st_Logic_define_11_1_4(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef OP_SLOT_FUNC_RUN
    uint8 *p_report_buff;
    uint32 temp_uint32;
    uint32 loop_i;
    uint32 start_bit_map;
    uint32 OP_slot_ID;

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 1;  // 每个信息的数据类型
    p_report_buff++;
    *p_report_buff = 32;  // 总的通道个数
    p_report_buff++;

    temp_uint32 = 0;

    // 第一组逻辑结果
    // 第一组操作插件投运标志
    start_bit_map = 0;
    OP_slot_ID    = Logic_Slot_def[0].OP_slot_ID;  // 操作插件序号
    if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag == SWITCH_ON)
    {  // 该操作插件没有投运
        temp_uint32 |= (1 << start_bit_map);
    }
    start_bit_map++;
    for (loop_i = 0; loop_i < MAX_ST_LOGIC_RESULT_NUMBER; loop_i++)
    {
        if (Group_Logic_result[0].g_LogicResult[loop_i].LogicState == SWITCH_ON)
        {
            temp_uint32 |= (1 << (loop_i + start_bit_map));
        }
    }
    // 第二组逻辑结果
    start_bit_map = 8;
    OP_slot_ID    = Logic_Slot_def[1].OP_slot_ID;  // 操作插件序号
    if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag == SWITCH_ON)
    {  // 该操作插件没有投运
        temp_uint32 |= (1 << start_bit_map);
    }
    start_bit_map++;
    for (loop_i = 0; loop_i < MAX_ST_LOGIC_RESULT_NUMBER; loop_i++)
    {
        if (Group_Logic_result[1].g_LogicResult[loop_i].LogicState == SWITCH_ON)
        {
            temp_uint32 |= (1 << (loop_i + start_bit_map));
        }
    }
    // 第三组逻辑结果
    start_bit_map = 16;
    OP_slot_ID    = Logic_Slot_def[2].OP_slot_ID;  // 操作插件序号
    if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag == SWITCH_ON)
    {  // 该操作插件没有投运
        temp_uint32 |= (1 << start_bit_map);
    }
    start_bit_map++;
    for (loop_i = 0; loop_i < MAX_ST_LOGIC_RESULT_NUMBER; loop_i++)
    {
        if (Group_Logic_result[2].g_LogicResult[loop_i].LogicState == SWITCH_ON)
        {
            temp_uint32 |= (1 << (loop_i + start_bit_map));
        }
    }

    // 逻辑结果总
    start_bit_map = 24;
    for (loop_i = 0; loop_i < MAX_ST_LOGIC_RESULT_NUMBER; loop_i++)
    {
        if (g_LogicResult_Total[loop_i].LogicState == SWITCH_ON)
        {
            temp_uint32 |= (1 << (loop_i + start_bit_map));
        }
    }

    *p_report_buff = temp_uint32 & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = (temp_uint32 >> 8) & 0xff;
    p_report_buff++;
    *p_report_buff = (temp_uint32 >> 16) & 0xff;
    p_report_buff++;
    *p_report_buff = (temp_uint32 >> 24) & 0xff;  // 高位
    p_report_buff++;

    *p_report_len = p_report_buff - p_buff;
#endif
    clear_eth_life_time();
    return TRUE;
}

// ################################################################################
//		自检信息
// ################################################################################
// 自检告警信息
int8 input_st_2_tools_self_def_self_check_alarm_state_11_2_1(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_buff;

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 1;  // 每个信息的数据类型
    p_report_buff++;
    *p_report_buff = 32;  // 总的通道个数
    p_report_buff++;

    // 宏定义
    *p_report_buff = all_self_check_self_sum_inf.self_check_alarm_state_flag & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = (all_self_check_self_sum_inf.self_check_alarm_state_flag >> 8) & 0xff;
    p_report_buff++;
    *p_report_buff = (all_self_check_self_sum_inf.self_check_alarm_state_flag >> 16) & 0xff;
    p_report_buff++;
    *p_report_buff = (all_self_check_self_sum_inf.self_check_alarm_state_flag >> 24) & 0xff;  // 高位
    p_report_buff++;

    *p_report_len = p_report_buff - p_buff;
    clear_eth_life_time();
    return TRUE;
}

void input_self_check_test_inf(void)
{
//装置重启原因
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_CORE1_WATCHDOG_SRC]=watchdog_monitor.watchdog_restart_src;
//内存程序初始化校验和
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_CORE1_RAM_PROG_INIT_SUM]=all_self_check_self_sum_inf.prog_sum_inf.unloadcfg_init_prog_sum;
//内存程序校验和出错次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_CORE1_RAM_PROG_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.prog_sum_inf.sum_error_number;
//Equ_all_setting定值校验和出错次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_EQU_ALL_SETTING_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.Equ_all_setting_sum_inf.sum_err_number;

//G1.cfg装置配置校验和出错次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_EQU_G1_CFG_INF_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.sum_err_number;
//SV来源配置校验和出错次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_ALL_SRC_SV_CFG_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.sum_err_number;
//pii_GooseSub配置校验和出错次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_PII_GOOSESUB_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.pii_gooseSub_sum_inf.sum_err_number;
//pii_GoosePub配置校验和出错次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_PII_GOOSEPUB_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.pii_goosePub_sum_inf.sum_err_number;
//equ_func_define-校验次数
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_EQU_FUNC_DEFINE_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.equ_func_define_sum_inf.sum_err_number;
//sharecfg_equ_func_define-校验次数
        all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_SHARECFG_EQU_FUNC_DEFINE_SUM_ERR_NUMBER]=all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.sum_err_number;
}

// 自检调试信息
int8 input_st_2_tools_self_def_self_check_test_inf_11_2_2(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_buff;
    uint32 loop_i;

    // 使用启动时已校验的留存快照；实时自检计数不能覆盖上一轮故障参数。

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 4;  // 每个信息的数据类型
    p_report_buff++;
    *p_report_buff = 24;  // 总通道数不变：时间、原因、参数数量、参数；剩余补零
    p_report_buff++;


#ifdef	KAIPU_TEST_MODE

	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_UNIFY_VER]=PROCESS_LEVEL_UNIFY_VER;			//统一版本号
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_UNIFY_YEAR]=PROCESS_LEVEL_UNIFY_YEAR;			//统一年
	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_UNIFY_DATE]=PROCESS_LEVEL_UNIFY_DATE;			//统一日

    for (loop_i = 0; loop_i < 24; loop_i++)
    {
        *p_report_buff = all_self_check_self_sum_inf.self_check_test_inf[loop_i] & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = (all_self_check_self_sum_inf.self_check_test_inf[loop_i] >> 8) & 0xff;
        p_report_buff++;
        *p_report_buff = (all_self_check_self_sum_inf.self_check_test_inf[loop_i] >> 16) & 0xff;
        p_report_buff++;
        *p_report_buff = (all_self_check_self_sum_inf.self_check_test_inf[loop_i] >> 24) & 0xff;  // 高位
        p_report_buff++;
    }
#else
    for (loop_i = 0; loop_i < 24; loop_i++)
    {
        *p_report_buff = all_self_check_self_sum_inf.self_restart_test_inf[loop_i] & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = (all_self_check_self_sum_inf.self_restart_test_inf[loop_i] >> 8) & 0xff;
        p_report_buff++;
        *p_report_buff = (all_self_check_self_sum_inf.self_restart_test_inf[loop_i] >> 16) & 0xff;
        p_report_buff++;
        *p_report_buff = (all_self_check_self_sum_inf.self_restart_test_inf[loop_i] >> 24) & 0xff;  // 高位
        p_report_buff++;
    }
#endif	
	

    *p_report_len = p_report_buff - p_buff;
    clear_eth_life_time();
    return TRUE;
}


//对时管理信息
int8 input_st_2_tools_self_def_self_time_manage_inf_11_2_3(uint8 *p_buff, uint32 *p_report_len)
{
#ifdef	KAIPU_TEST_MODE
    uint8 *p_report_buff;
    uint32 loop_i;

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 4;  // 每个信息的数据类型
    p_report_buff++;
    *p_report_buff = 10;  // 总的通道个数
    p_report_buff++;

    for (loop_i = 0; loop_i < 10; loop_i++)
    {
        *p_report_buff = Goose_Time_manage_inf.monitor_time_manage_inf[loop_i] & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = (Goose_Time_manage_inf.monitor_time_manage_inf[loop_i] >> 8) & 0xff;
        p_report_buff++;
        *p_report_buff = (Goose_Time_manage_inf.monitor_time_manage_inf[loop_i] >> 16) & 0xff;
        p_report_buff++;
        *p_report_buff = (Goose_Time_manage_inf.monitor_time_manage_inf[loop_i] >> 24) & 0xff;  // 高位
        p_report_buff++;
    }

    *p_report_len = p_report_buff - p_buff;
    clear_eth_life_time();
    return TRUE;
#else
	 *p_report_len = 0;
     clear_eth_life_time();
	 return FALSE;
#endif
}



// #########################################################################
//		FPGA的信息
// #########################################################################



void input_FPGA_Gen_test_inf(void)
{
uint32	loop_i;
APP_FPGA_MONITOR_INF_STRUCT		*p_each_app_FPGA_monitor_inf_dest;
fpga_gen_com_monitor_inf_t		*p_each_fpga_gen_com_monitor_inf_src;

#ifndef WINNT
    cache_inv_com(&all_fpga_monitor_inf, sizeof(fpga_monitor_inf_t), CacheP_TYPE_ALL);
#endif

	memset(&app_fpga_monitor_inf,0,sizeof(app_fpga_monitor_inf));
	for(loop_i=0;loop_i<10;loop_i++)
	{
		p_each_fpga_gen_com_monitor_inf_src =&all_fpga_monitor_inf.fpga_gen_monitor[loop_i];
		p_each_app_FPGA_monitor_inf_dest=&app_fpga_monitor_inf[loop_i];
		p_each_app_FPGA_monitor_inf_dest->slot_ID=p_each_fpga_gen_com_monitor_inf_src->slot_ID;
		p_each_app_FPGA_monitor_inf_dest->fpga_err_locate=p_each_fpga_gen_com_monitor_inf_src->fpga_err_locate;
		p_each_app_FPGA_monitor_inf_dest->fpga_err_cnt=p_each_fpga_gen_com_monitor_inf_src->fpga_err_cnt;
	}

	//V14协议：非端口数据按 data_id 存放在 fpga_gen_monitor[2*data_id]/[2*data_id+1]
	//第一段 app[0..9] 已映射 data_id 0~4（GOOSE/SV/MMS/单播多播过滤+流控）
	//第二段映射 data_id 16~20（索引车/CAN0~2），src[32..41] → app[10..19]，上位机通道 11~20
	for(loop_i=0;loop_i<10;loop_i++)
	{
		p_each_fpga_gen_com_monitor_inf_src =&all_fpga_monitor_inf.fpga_gen_monitor[32+loop_i];
		p_each_app_FPGA_monitor_inf_dest=&app_fpga_monitor_inf[10+loop_i];
		p_each_app_FPGA_monitor_inf_dest->slot_ID=p_each_fpga_gen_com_monitor_inf_src->slot_ID;
		p_each_app_FPGA_monitor_inf_dest->fpga_err_locate=p_each_fpga_gen_com_monitor_inf_src->fpga_err_locate;
		p_each_app_FPGA_monitor_inf_dest->fpga_err_cnt=p_each_fpga_gen_com_monitor_inf_src->fpga_err_cnt;
	}

	//第三段映射 data_id 24~32（AD/百兆/MLVDS0~6），src[48..65] → app[20..37]，上位机通道 21~38
	//跳过 src[42..47]（data_id 21~23 备用，页面不显示）
	for(loop_i=0;loop_i<18;loop_i++)
	{
		p_each_fpga_gen_com_monitor_inf_src =&all_fpga_monitor_inf.fpga_gen_monitor[48+loop_i];
		p_each_app_FPGA_monitor_inf_dest=&app_fpga_monitor_inf[20+loop_i];
		p_each_app_FPGA_monitor_inf_dest->slot_ID=p_each_fpga_gen_com_monitor_inf_src->slot_ID;
		p_each_app_FPGA_monitor_inf_dest->fpga_err_locate=p_each_fpga_gen_com_monitor_inf_src->fpga_err_locate;
		p_each_app_FPGA_monitor_inf_dest->fpga_err_cnt=p_each_fpga_gen_com_monitor_inf_src->fpga_err_cnt;
	}
}

//FPGA非端口信息

int8 input_FPGA_Gen_Test_inf_13_1_1(uint8 *p_buff, uint32 *p_report_len)
{
    uint32                       iLoop;
    uint8                       *p_report_uint8;
    APP_FPGA_MONITOR_INF_STRUCT		*p_each_app_FPGA_monitor_inf_src;
    uint32                       total_send_road_num;
    uint32                       each_socket_send_road_num;



	if(monitor_tools_eth_check_send_report.send_report_seq==0)			//第0帧，填写信息缓存区
	{
		input_FPGA_Gen_test_inf();
	}

    each_socket_send_road_num = 16;  // 每次发送通道个数
    total_send_road_num       = 38;		//总通道个数
    p_report_uint8            = p_buff;
    if (((monitor_tools_eth_check_send_report.send_report_seq + 1) * each_socket_send_road_num) >= total_send_road_num)
    {
        *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;  // 最后一帧
    }
    else
    {
        *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq;
    }
    p_report_uint8++;
    *p_report_uint8 = total_send_road_num;  // 总的发送通道个数
    p_report_uint8++;

    // 装置调试信息
	p_each_app_FPGA_monitor_inf_src =&app_fpga_monitor_inf[monitor_tools_eth_check_send_report.send_report_seq*each_socket_send_road_num];

    for (iLoop = 0; iLoop < each_socket_send_road_num; iLoop++)
    {

        // 定位信息
        *p_report_uint8 = (uint8)(p_each_app_FPGA_monitor_inf_src[iLoop].fpga_err_locate & 0xff);
        p_report_uint8++;

        // 计数值
        *p_report_uint8 = (uint8)(p_each_app_FPGA_monitor_inf_src[iLoop].fpga_err_cnt & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_each_app_FPGA_monitor_inf_src[iLoop].fpga_err_cnt >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_each_app_FPGA_monitor_inf_src[iLoop].fpga_err_cnt >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_each_app_FPGA_monitor_inf_src[iLoop].fpga_err_cnt >> 24) & 0xff);  // 高
        p_report_uint8++;

        if ((monitor_tools_eth_check_send_report.send_report_seq * each_socket_send_road_num + iLoop + 1) >= total_send_road_num)
        {
            break;  // 发送完毕
        }
    }

    *p_report_len = p_report_uint8 - p_buff;
    monitor_tools_eth_check_send_report.send_report_seq++;
    if ((monitor_tools_eth_check_send_report.send_report_seq * each_socket_send_road_num) >= total_send_road_num)
    {                           // 为最后一帧
        clear_eth_life_time();  // 发送完毕
    }
    return TRUE;
}


// FPGA的以太网监视信息
int8 input_FPGA_Com_all_Inf_13_2_eth_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32                       iLoop;
    uint8                        *p_report_uint8;
    uint32                       total_send_road_num;
    uint32                       each_socket_send_road_num;
    fpga_gen_com_monitor_inf_t	 *p_fpga_port_monitor;
	
#ifndef WINNT
    cache_inv_com(&all_fpga_monitor_inf, sizeof(fpga_monitor_inf_t), CacheP_TYPE_ALL);
#endif

    total_send_road_num       = MAX_FPGA_COM_MONITOR_NUMBER/2;
    each_socket_send_road_num = 10;  // 每帧发送端口数

	p_fpga_port_monitor = &all_fpga_monitor_inf.fpga_port_monitor[2 * monitor_tools_eth_check_send_report.send_report_seq * each_socket_send_road_num];
 

    if ((monitor_tools_eth_check_send_report.send_report_seq *  each_socket_send_road_num) >= total_send_road_num)
    {
        return FALSE;
    }

    p_report_uint8 = p_buff;
 
    p_report_uint8 = p_buff;
    if (((monitor_tools_eth_check_send_report.send_report_seq + 1) * each_socket_send_road_num) >= total_send_road_num)
    {
        *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq | 0x80;  // 最后一帧
    }
    else
    {
        *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq;
    }
    p_report_uint8++;
    *p_report_uint8 = total_send_road_num;  // 通道个数
    p_report_uint8++;


    for (iLoop = 0; iLoop < each_socket_send_road_num; iLoop++)
    {
        // 通讯槽位号
        *p_report_uint8 = 1;			//(uint8)(p_fpga_port_monitor[2*iLoop].slot_ID & 0xff);
        p_report_uint8++;

		//SFP类型
        *p_report_uint8 = (uint8)(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[monitor_tools_eth_check_send_report.send_report_seq *  each_socket_send_road_num+iLoop].SFP_Type);
        p_report_uint8++;
		
        // 端口1定位
        *p_report_uint8 = (uint8)(p_fpga_port_monitor[2*iLoop].fpga_err_locate & 0xff);
        p_report_uint8++;
        // 端口1出错计数
        *p_report_uint8 = (uint8)(p_fpga_port_monitor[2*iLoop].fpga_err_cnt & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_fpga_port_monitor[2*iLoop].fpga_err_cnt >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_fpga_port_monitor[2*iLoop].fpga_err_cnt >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_fpga_port_monitor[2*iLoop].fpga_err_cnt >> 24) & 0xff);  // 高
        p_report_uint8++;

        // 端口2定位
        *p_report_uint8 = (uint8)(p_fpga_port_monitor[2*iLoop+1].fpga_err_locate & 0xff);
        p_report_uint8++;
        // 端口2出错计数
        *p_report_uint8 = (uint8)(p_fpga_port_monitor[2*iLoop+1].fpga_err_cnt & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_fpga_port_monitor[2*iLoop+1].fpga_err_cnt >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_fpga_port_monitor[2*iLoop+1].fpga_err_cnt >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((p_fpga_port_monitor[2*iLoop+1].fpga_err_cnt >> 24) & 0xff);  // 高
        p_report_uint8++;

        if ((monitor_tools_eth_check_send_report.send_report_seq * each_socket_send_road_num + iLoop + 1) >= total_send_road_num)
        {
            break;  // 发送完毕
        }
    }

	*p_report_len = p_report_uint8 - p_buff;
    monitor_tools_eth_check_send_report.send_report_seq++;
    if ((monitor_tools_eth_check_send_report.send_report_seq * each_socket_send_road_num) >= total_send_road_num)
    {                           // 为最后一帧
        clear_eth_life_time();  // 发送完毕
    }
    return TRUE;
}


// CPU侧的FPGA返校信息
int8 input_CPU_Ret_FPGA_inf_13_3_1(uint8 *p_buff, uint32 *p_report_len)
{
#ifndef WINNT
    uint8                          *p_report_buff;
    extern spi_cfg_status_monitor_t spi_cfg_status_monitor;

    p_report_buff  = p_buff;
    *p_report_buff = 0x80;  // 帧序号
    p_report_buff++;

    *p_report_buff = 4;  // 每个信息的数据类型:uint32_t
    p_report_buff++;

    *p_report_buff = spi_cfg_status_monitor.channel_num / 4;  // 总的通道个数：22个4字节
    p_report_buff++;

    // 填写告警状态
    // 根据SPI配置周期状态填写
#define INPUT_CPU_RET_FPGA_PUT_U32(value)                    \
    do                                                       \
    {                                                        \
        uint32 temp_u32 = (uint32)(value);                   \
        *p_report_buff++ = (uint8)(temp_u32 & 0xff);         \
        *p_report_buff++ = (uint8)((temp_u32 >> 8) & 0xff);  \
        *p_report_buff++ = (uint8)((temp_u32 >> 16) & 0xff); \
        *p_report_buff++ = (uint8)((temp_u32 >> 24) & 0xff); \
    } while (0)

    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.sys_cfg_status);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.init_cfg_status);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.feth_lan_cfg_status);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.cfg_file_status);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.netstorm_cfg_enable);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.netstorm_cfg_status);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.mu_resamp_cfg_enable);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.mu_resamp_cfg_status);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.mu_send_port_cfg_enable);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.mu_send_port_cfg_status);

    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.feth_cfg_num);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.feth_ok_count);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.feth_err_port_bit);

    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.geth_cfg_num);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.geth_ok_count);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.geth_err_port_bit);

    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.aurora_cfg_num);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.aurora_ok_count);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.aurora_err_port_bit);

    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.ft3_cfg_num);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.ft3_ok_count);
    INPUT_CPU_RET_FPGA_PUT_U32(spi_cfg_status_monitor.ft3_err_port_bit);

#undef INPUT_CPU_RET_FPGA_PUT_U32

    *p_report_len = p_report_buff - p_buff;

    clear_eth_life_time();
    return TRUE;
#else
    return FALSE;
#endif
}

// CPU侧的FPGA列车信息
int8 input_FPGA_2_CPU_PCIe_train_13_3_2(uint8 *p_buff, uint32 *p_report_len)
{
#ifndef	WINNT
    uint8           *p_report_buff;
    uint8            len;
    static uint32    last_send_cnt = 0;
    extern uint32_t  core0_blk_debug_info[16];
    extern gpio_isr_errs_t gpio_isr_errs;
    extern CORE_CAN_QUEUE_MONITOR_INF_STRUCT Core_Can_queue_monitor_inf;

    p_report_buff = p_buff;
    p_report_buff++;
    *p_report_buff = 4;  // 每个信息的数据类型:uint32_t
    p_report_buff++;
    len            = 38;
    *p_report_buff = len;  // 总的通道个数：38个4字节
    p_report_buff++;

#define INPUT_FPGA_PCIE_TRAIN_PUT_U32(value)                  \
    do                                                        \
    {                                                         \
        uint32 temp_u32 = (uint32)(value);                    \
        *p_report_buff++ = (uint8)(temp_u32 & 0xff);          \
        *p_report_buff++ = (uint8)((temp_u32 >> 8) & 0xff);   \
        *p_report_buff++ = (uint8)((temp_u32 >> 16) & 0xff);  \
        *p_report_buff++ = (uint8)((temp_u32 >> 24) & 0xff);  \
    } while (0)

    switch (last_send_cnt)
    {
        case 0:
            // Core0 g_train_rx[2] + Core1 hwi_swi_errs + Core1 g_train_rx[0]: 24个通道
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[0]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[1]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[2]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[3]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[4]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[5]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[6]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[7]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[8]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[9]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[10]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[11]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[12]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[13]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[14]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(core0_blk_debug_info[15]);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(gpio_isr_errs.hwi_cycle_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(gpio_isr_errs.hwi_reentry_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(gpio_isr_errs.hwi_timeout_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(gpio_isr_errs.swi_timeout_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].sum_err_cnt_header);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].sum_err_cnt_car);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].header->irq_time_stamp);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].header->Samp_Hard_Int_Cnt);
            break;
        case 1:
            // Core1 g_train_rx[0]: 8个通道
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].heart_beat_sotp_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].car_num_over_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].fpga_core_vcc_alarm_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].car_len_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[0].can_port_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(Core_Can_queue_monitor_inf.Can0_fifo_full_number);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(Core_Can_queue_monitor_inf.Can1_fifo_full_number);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(Core_Can_queue_monitor_inf.Can2_fifo_full_number);
            // Core1 g_train_rx[1]: 6个通道
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[1].sum_err_cnt_header);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[1].sum_err_cnt_car);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[1].header->irq_time_stamp);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[1].heart_beat_sotp_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[1].car_num_over_errs);
            INPUT_FPGA_PCIE_TRAIN_PUT_U32(g_train_rx[1].car_len_errs);
            break;
     }

#undef INPUT_FPGA_PCIE_TRAIN_PUT_U32

    last_send_cnt++;
    // 填写帧序号
    if (last_send_cnt >= 2)
    {  // 发送完毕
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        clear_eth_life_time();  // 发送完毕
        last_send_cnt = 0;
    }
    else
    {
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
    }
    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    *p_report_len = p_report_buff - p_buff;
#endif
    return TRUE;
}


// CPU侧的FPGA快速端口状态信息
int8 input_FPGA_2_CPU_Fast_Portstate_13_3_3(uint8 *p_buff, uint32 *p_report_len)
{
#ifndef	WINNT
    uint8           *p_report_buff;
    uint8            len;
    static uint32    last_send_cnt = 0;

    p_report_buff = p_buff;
    p_report_buff++;
    *p_report_buff = 3;  // 每个信息的数据类型:uint32_t
    p_report_buff++;
    len            = 64;
    *p_report_buff = len;  // 总的通道个数：64个2字节
    p_report_buff++;

#define INPUT_FPGA_PCIE_TRAIN_PUT_U16(value)                  \
    do                                                        \
    {                                                         \
        uint16 temp_u16 = (uint16)(value);                    \
        *p_report_buff++ = (uint8)(temp_u16 & 0xff);          \
        *p_report_buff++ = (uint8)((temp_u16 >> 8) & 0xff);   \
    } while (0)

    switch (last_send_cnt)
    {
    case 0:
        // 48通道
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp1_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp1_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp2_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp2_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp3_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp3_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp4_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp4_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp5_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp5_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp6_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp6_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp7_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp7_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp8_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp8_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp9_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp9_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp10_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp10_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp11_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp11_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp12_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp12_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp13_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp13_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp14_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp14_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp15_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp15_1_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp16_0_state);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_train_rx[0].solt1_port_fast_state.bits.sfp16_1_state); 
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp1_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp1_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp2_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp2_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp3_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp3_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp4_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp4_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp5_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp5_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp6_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp6_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp7_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp7_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp8_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp8_1_state_err_cnts);
        break;
    case 1:
        // 16通道
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp9_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp9_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp10_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp10_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp11_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp11_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp12_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp12_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp13_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp13_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp14_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp14_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp15_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp15_1_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp16_0_state_err_cnts);
        INPUT_FPGA_PCIE_TRAIN_PUT_U16(g_slot_port_fast_state_monitor.sfp16_1_state_err_cnts);
        break;
    }

#undef INPUT_FPGA_PCIE_TRAIN_PUT_U32

    last_send_cnt++;
    // 填写帧序号
    if (last_send_cnt >= 2)
    {  // 发送完毕
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq | 0x80;
        clear_eth_life_time();  // 发送完毕
        last_send_cnt = 0;
    }
    else
    {
        p_buff[0] = monitor_tools_eth_check_send_report.send_report_seq;
    }
    monitor_tools_eth_check_send_report.send_report_seq++;  // 发送帧序号
    *p_report_len = p_report_buff - p_buff;
#endif
    return TRUE;
}
// ########################################################################
//		其它子程序区
// ########################################################################

// 填配置文件出错信息
void input_cfg_ini_err_ccd_sub(uint8       error_flag,
                               const int8 *string_title,
                               const int8 *string_line1,
                               const int8 *string_line2,
                               uint8       col_ID,
                               uint8       depth_ID,
                               uint8       line_ID)
{
    EACH_TYPE_ALM_STRUCT *p_type_alm;
    ALM_DESCRIBE_STRUCT  *p_alm_describe;
    uint32                loop_i;
    uint32                len;

    switch (error_flag)
    {
    case FILE_CCD_ERROR_FLAG:  // CCD文件的Goose部分出错
        p_type_alm = &ccd_cfg_setting_alm_inf.ccd_file_alm;
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ST_FILE_CCD_ERROR);
        break;
    case FILE_CFG_ERROR_FLAG:  ////CFG文件的Goose部分出错
        p_type_alm = &ccd_cfg_setting_alm_inf.cfg_file_alm;
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ST_FILE_CFG_ERROR);
        break;
    case ST_SETTING_ERROR_FLAG:  // 定值智能终端部分出错
        p_type_alm = &ccd_cfg_setting_alm_inf.setting_file_alm;
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ST_SETTING_ERR_ALM);
        break;
    case OTHER_ERROR_FLAG:  // 其它出错信息
        p_type_alm = &ccd_cfg_setting_alm_inf.other_alm;
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ST_OTHER_ERR_ALM);
        break;

    default:
        return;
    }

    if (p_type_alm->alm_item_number >= MAX_CFG_ALM_ITEM - 2)
    {
        p_type_alm->alm_item_number = MAX_CFG_ALM_ITEM - 2;
    }

    p_alm_describe = &p_type_alm->alm_describe[p_type_alm->alm_item_number];
    memcpy(&p_alm_describe->string_title, string_title, 24);
    len = strlen(p_alm_describe->string_title);
    for (loop_i = len; loop_i < 24; loop_i++)
    {
        p_alm_describe->string_title[loop_i] = 0;
    }
    memcpy(&p_alm_describe->string_line1, string_line1, 24);
    len = strlen(p_alm_describe->string_line1);
    for (loop_i = len; loop_i < 24; loop_i++)
    {
        p_alm_describe->string_line1[loop_i] = 0;
    }
    memcpy(&p_alm_describe->string_line2, string_line2, 24);
    len = strlen(p_alm_describe->string_line2);
    for (loop_i = len; loop_i < 24; loop_i++)
    {
        p_alm_describe->string_line2[loop_i] = 0;
    }
    p_alm_describe->param1 = col_ID;
    p_alm_describe->param2 = depth_ID;
    p_alm_describe->param3 = line_ID;
    p_alm_describe->param4 = 0;
    p_alm_describe->param5 = 0;

    p_type_alm->alm_item_number++;
    if (p_type_alm->alm_item_number >= MAX_CFG_ALM_ITEM - 2)
    {
        p_type_alm->alm_item_number = MAX_CFG_ALM_ITEM - 2;
    }
}

int8 input_temp_report_X_X_X(uint8 *p_buff, uint32 *p_report_len)
{

    clear_eth_life_time();  // 发送完毕
    return FALSE;
}
