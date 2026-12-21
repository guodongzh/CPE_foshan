#include "../app_common_prog/must_all_include.h"
#include "tools_monitor/include/tools_monitor_comm.h"

/*
 * Source before migration:
 *   This file originally defined monitor_tools_eth_check_send_report,
 *   Send_Tools_many_eth(), life-time helpers, and Ethernet send statistics.
 *
 * Migration note:
 *   Those scheduler-level definitions now live in
 *   CPEMC_2A/common/middleware/tools_monitor/src/tools_monitor_send.c so all
 *   products share one debug-tool transport implementation. This application
 *   file intentionally keeps no symbols to avoid duplicate definitions while
 *   preserving the original source file in the CCS project tree.
 */
