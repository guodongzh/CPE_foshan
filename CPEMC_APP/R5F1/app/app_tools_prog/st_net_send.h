#ifndef __ST_NET_SEND_H_
#define __ST_NET_SEND_H_ 1

/*
 * Source before migration:
 *   smartdev_mu_branch/Core1/app/app_tools_prog/st_net_send.h
 *
 * Migration note:
 *   The debug-tool monitor send scheduler and monitor_tools_eth_check_send_report
 *   state are now owned by CPEMC_2A/common/middleware/tools_monitor. This wrapper
 *   keeps the original application include path valid while preventing duplicate
 *   protocol/type definitions in the application tree.
 */
#include "tools_monitor/include/tools_monitor_comm.h"

#endif
