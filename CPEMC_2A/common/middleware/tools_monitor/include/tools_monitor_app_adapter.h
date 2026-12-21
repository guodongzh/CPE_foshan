/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_app_adapter.h
 *@brief      Narrow application adapters used by the common monitor scheduler.
 ******************************************************************************/
#ifndef __TOOLS_MONITOR_APP_ADAPTER_H_
#define __TOOLS_MONITOR_APP_ADAPTER_H_ 1

#include "common_lib_base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_net_receive.c
 *   CPEMC_APP/R5F1/app/app_tools_prog/memory_Falsify_prog.c
 *   CPEMC_APP/R5F1/app/app_mu_prog/app_AD_src_prog/DC_scale_adjust.c
 *   CPEMC_APP/R5F1/app/app_mu_prog/app_AD_src_prog/AC_scale_adjust.c
 *   CPEMC_APP/R5F1/app/app_mu_prog/app_FT3_src_prog/FT3_Geth_cal_phasor_prog.c
 *
 * Reason:
 *   The common scheduler owns packet parsing and dispatch, but these operations
 *   still depend on product/application data. Applications provide strong
 *   implementations of these adapter functions; common supplies weak defaults so
 *   the library can link when a product does not support a feature.
 */
int8 tools_monitor_app_watchdog_is_busy(void);
int8 tools_monitor_app_forward_tools_to_dio(uint8 *p_buff, uint8 des_can_id);
int8 tools_monitor_app_manual_do_control(uint8 *p_buff);
int8 tools_monitor_app_manual_reset(uint8 *p_buff);
int8 tools_monitor_app_internal_command(uint8 *p_buff);
int32 tools_monitor_app_hand_set_dc_scale(uint8 *p_buff);
int32 tools_monitor_app_auto_set_dc_scale(uint8 *p_buff);
int32 tools_monitor_app_hand_set_ac_scale(uint8 *p_buff);
int32 tools_monitor_app_auto_set_ac_scale(uint8 *p_buff);
int32 tools_monitor_app_ft3Sub_rt_monitor(uint8 *p_buff);

#ifdef __cplusplus
}
#endif

#endif
