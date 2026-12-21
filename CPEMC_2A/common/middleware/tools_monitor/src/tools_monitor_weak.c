// FIXME ：@wenjunf 20260818 暂时屏蔽弱实现，后续需要修改固件更新工具将弱实现单独打包成lib库和强实现lib库区分开
#if 0
/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_weak.c
 *@brief      调试工具监视接口的 weak 默认实现。
 ******************************************************************************/
#include "tools_monitor/include/tools_menu_item.h"

/*
 * 解耦来源：
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
 *   CPEMC_APP/R5F1/app/app_tools_prog/memory_Falsify_prog.c
 *
 * common 中的函数表会引用所有调试工具菜单接口，因此在 common 独立编译或
 * 后续编译为 lib 时，必须保证每个接口名都有可链接的定义。真实监视数据
 * 仍由应用侧提供，本文件只提供“空响应”的 weak 默认实现：
 *   1. 应用侧实现同名普通函数时，链接器会选择应用强符号；
 *   2. 应用侧没有实现的页面，会落到这里并返回 FALSE、报文长度为 0；
 *   3. 这里不能包含 must_all_include.h，也不能访问应用结构体、全局变量或宏。
 */
static int8 tools_monitor_weak_empty_report(uint8 *p_buff, uint32 *p_report_len)
{
    if (p_report_len != (uint32 *)0)
    {
        *p_report_len = 0;
    }

    (void)p_buff;
    return FALSE;
}

#define TOOLS_MONITOR_WEAK_HANDLER(fn_name)                         \
    int8 __attribute__((weak)) fn_name(uint8 *p_buff, uint32 *p_report_len) \
    {                                                               \
        return tools_monitor_weak_empty_report(p_buff, p_report_len); \
    }

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_heart)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_DIO_cfg)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_1_1_1_ETH)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_1_1_2_CAN)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_1_1_3_FT3)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_GooseSub_1_2_5)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_GoosePub_1_2_6)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_SVSub_1_2_7)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_SVPub_1_2_8)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_FT3Sub_1_2_9)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_FT3Pub_1_2_10)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_CANMonitor_1_3_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_CANSend_1_3_2)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_KeyInf_AlmAll_2_1_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_KeyInf_TestAll_2_2_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_KeyInf_Restart_Inf_2_3_1)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_DC_Hand_Adj_3_1_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_DC_Auto_Adj_3_1_2)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_AC_Hand_Adj_3_2_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_AC_Auto_Adj_3_2_2)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_SettingValues_4_1_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_manual_Control_DO_State_5_1_X)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_DIState_6_1_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_DoState_6_2_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_GooseSubinf_6_3_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_GoosePubinf_6_4_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_QdState_6_5_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_AIValue_6_6_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_CpuValue_6_7_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_FT3Sub_Value_6_8_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_GethPub_Value_6_8_2)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_FT3Pub_Value_6_8_3);
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_Runinf_6_9_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_Optical_6_10_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_OPState_6_11_X)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_TimeInf_7_1_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_Irigb_bit_inf_7_1_2)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_comm_Irigb_uint32_inf_7_1_3)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_upload_memory_content_report_8_X_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_upload_continue_memory_content_report_8_X_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_report_9_X_X)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_FileErr_inf_10_X_X)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_defined_alarm_11_1_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_defined_equ_func_define_11_1_2)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_defined_Macro_define_11_1_3)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_defined_st_Logic_define_11_1_4)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_def_self_check_alarm_state_11_2_1)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_def_self_check_test_inf_11_2_2)
TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_self_def_self_time_manage_inf_11_2_3)

TOOLS_MONITOR_WEAK_HANDLER(input_st_2_tools_prog_ver_report_12_X_X)

TOOLS_MONITOR_WEAK_HANDLER(input_FPGA_Gen_Test_inf_13_1_1)
TOOLS_MONITOR_WEAK_HANDLER(input_FPGA_Com_all_Inf_13_2_eth_X)

TOOLS_MONITOR_WEAK_HANDLER(input_CPU_Ret_FPGA_inf_13_3_1)
TOOLS_MONITOR_WEAK_HANDLER(input_FPGA_2_CPU_PCIe_train_13_3_2)

TOOLS_MONITOR_WEAK_HANDLER(input_temp_report_X_X_X)

#undef TOOLS_MONITOR_WEAK_HANDLER
#endif