/******************************************************************************
 *@file       tools_monitor_state_weak.c
 *@brief      Registration state for the common debug-tool monitor scheduler.
 ******************************************************************************/
#include "tools_monitor_private.h"

/*
 * Source of the application objects:
 *   CPEMC_APP/R5F1/app/app_tools_prog/st_monitor_sub.c
 *     - tools_monitor_run_inf.base
 *     - all_comm_state_monitor_inf.base
 *
 * Reason:
 *   tools_monitor common code must not own weak copies of application state.
 *   The application owns the full objects and registers the embedded common
 *   base members after initialization. This keeps common independent from
 *   application struct layouts and prevents duplicate weak/strong ownership.
 */
TOOLS_MONITOR_RUN_INF_BASE        *g_tools_monitor_run_inf        = (TOOLS_MONITOR_RUN_INF_BASE *)0;
TOOLS_MONITOR_ALL_COMM_STATE_BASE *g_tools_monitor_all_comm_state = (TOOLS_MONITOR_ALL_COMM_STATE_BASE *)0;

void tools_monitor_register_run_info(TOOLS_MONITOR_RUN_INF_BASE *run_info)
{
    g_tools_monitor_run_inf = run_info;
}

void tools_monitor_register_comm_state(TOOLS_MONITOR_ALL_COMM_STATE_BASE *comm_state)
{
    g_tools_monitor_all_comm_state = comm_state;
}
