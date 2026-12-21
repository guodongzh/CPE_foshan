/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_app_adapter.c
 *@brief      Weak default application adapters for tools_monitor common code.
 ******************************************************************************/
#include "tools_monitor/include/tools_monitor_app_adapter.h"

/*
 * These weak defaults are intentionally empty. Real implementations are owned by
 * each application project, for example Core1 app_tools_prog/st_net_receive.c or
 * app_tools_prog/memory_Falsify_prog.c. Keeping defaults here lets common build
 * as a library without pulling in application headers or data structures.
 */
int8 __attribute__((weak)) tools_monitor_app_watchdog_is_busy(void)
{
    return FALSE;
}

int8 __attribute__((weak)) tools_monitor_app_forward_tools_to_dio(uint8 *p_buff, uint8 des_can_id)
{
    (void)p_buff;
    (void)des_can_id;
    return FALSE;
}

int8 __attribute__((weak)) tools_monitor_app_manual_do_control(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

int8 __attribute__((weak)) tools_monitor_app_manual_reset(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

int8 __attribute__((weak)) tools_monitor_app_internal_command(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}


int32 __attribute__((weak)) tools_monitor_app_hand_set_dc_scale(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

int32 __attribute__((weak)) tools_monitor_app_auto_set_dc_scale(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

int32 __attribute__((weak)) tools_monitor_app_hand_set_ac_scale(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

int32 __attribute__((weak)) tools_monitor_app_auto_set_ac_scale(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

int32 __attribute__((weak)) tools_monitor_app_ft3Sub_rt_monitor(uint8 *p_buff)
{
    (void)p_buff;
    return FALSE;
}

void __attribute__((weak)) tools_monitor_app_geth_monitor_samp_start(void)
{
}
