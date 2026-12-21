/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_menu_item.h
 *@brief      调试工具监视功能的固定菜单表接口。
 ******************************************************************************/
#ifndef __TOOLS_MENU_ITEM_H_
#define __TOOLS_MENU_ITEM_H_ 1

#include "tools_monitor/include/tools_monitor_comm.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 解耦来源：
 *   CPEMC_APP/R5F1/app/app_tools_prog/tools_menu_item.h
 *
 * 这些尺寸属于调试工具与装置之间的菜单规约，[Main][Sub1][Sub2] 的三维
 * 下标含义由工具界面决定。放入 common 后，各装置共用同一套菜单框架，
 * 后续应用侧只需要按同名接口提供具体监视数据实现，不再各自维护一份表。
 */
#define MAX_MAIN_UI_COUNT 15
#define MAX_SUB1_UI_COUNT 16  /* chengenmin 2025-09-23 */
#define MAX_SUB2_UI_COUNT 12

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/tools_menu_item.h
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.h
 * Reason:
 *   The old application headers and the new common wrapper may be included by
 *   the same translation unit. Use one shared guard so the function pointer
 *   type remains source-compatible without causing duplicate typedef errors.
 */
#ifndef TOOLS_MONITOR_HANDLER_TYPE_DEFINED
#define TOOLS_MONITOR_HANDLER_TYPE_DEFINED 1
typedef int8 (*handler)(uint8 *p_buff, uint32 *p_report_len);
#endif

/*
 * 解耦来源：
 *   CPEMC_APP/R5F1/app/app_tools_prog/tools_menu_item.h
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
 *   CPEMC_APP/R5F1/app/app_tools_prog/memory_Falsify_prog.c
 *
 * common 只固化调试工具规约需要识别的接口名称和函数表声明，不包含
 * must_all_include.h，也不包含任何应用配置头。具体监视数据仍属于应用层：
 *   1. 普通产品由 app_tools_prog/st_monitor_sub.c 提供同名强实现；
 *   2. KAIPU_TEST_MODE 下，内存监视接口可由 memory_Falsify_prog.c 的同名
 *      强实现覆盖；
 *   3. 其他装置移植时，只要实现同名函数即可覆盖 common 中的 weak 默认实现。
 *
 * 若某个装置暂未实现某个页面，链接时会落到 tools_monitor_weak.c 中的弱定义，
 * 返回空响应，保证 common 独立编译或 lib 化时不会因缺少应用符号而失败。
 */
int8 input_st_2_tools_up_inf_main(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_heart(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_DIO_cfg(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_1_1_1_ETH(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_1_1_2_CAN(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_1_1_3_FT3(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_GooseSub_1_2_5(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_GoosePub_1_2_6(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_SVSub_1_2_7(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_SVPub_1_2_8(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_FT3Sub_1_2_9(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_FT3Pub_1_2_10(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_CANMonitor_1_3_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_CANSend_1_3_2(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_KeyInf_AlmAll_2_1_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_KeyInf_TestAll_2_2_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_KeyInf_Restart_Inf_2_3_1(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_DC_Hand_Adj_3_1_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_DC_Auto_Adj_3_1_2(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_AC_Hand_Adj_3_2_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_AC_Auto_Adj_3_2_2(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_SettingValues_4_1_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_manual_Control_DO_State_5_1_X(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_comm_DIState_6_1_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_DoState_6_2_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_GooseSubinf_6_3_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_GoosePubinf_6_4_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_QdState_6_5_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_AIValue_6_6_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_CpuValue_6_7_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_FT3Sub_Value_6_8_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_GethPub_Value_6_8_2(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_FT3Pub_Value_6_8_3(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_Runinf_6_9_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_Optical_6_10_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_OPState_6_11_X(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_comm_TimeInf_7_1_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_Irigb_bit_inf_7_1_2(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_Irigb_uint32_inf_7_1_3(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_upload_memory_content_report_8_X_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_upload_continue_memory_content_report_8_X_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_report_9_X_X(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_FileErr_inf_10_X_X(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_self_defined_alarm_11_1_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_self_defined_equ_func_define_11_1_2(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_self_defined_Macro_define_11_1_3(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_self_defined_st_Logic_define_11_1_4(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_self_def_self_check_alarm_state_11_2_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_self_def_self_check_test_inf_11_2_2(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_self_def_self_time_manage_inf_11_2_3(uint8 *p_buff, uint32 *p_report_len);

int8 input_st_2_tools_prog_ver_report_12_X_X(uint8 *p_buff, uint32 *p_report_len);

int8 input_FPGA_Gen_Test_inf_13_1_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_FPGA_Com_all_Inf_13_2_eth_X(uint8 *p_buff, uint32 *p_report_len);

int8 input_CPU_Ret_FPGA_inf_13_3_1(uint8 *p_buff, uint32 *p_report_len);
int8 input_FPGA_2_CPU_PCIe_train_13_3_2(uint8 *p_buff, uint32 *p_report_len);
int8 input_FPGA_2_CPU_Fast_Portstate_13_3_3(uint8 *p_buff, uint32 *p_report_len);

int8 input_temp_report_X_X_X(uint8 *p_buff, uint32 *p_report_len);

extern handler pToolFunCall[MAX_MAIN_UI_COUNT][MAX_SUB1_UI_COUNT][MAX_SUB2_UI_COUNT];

#ifdef __cplusplus
}
#endif

#endif