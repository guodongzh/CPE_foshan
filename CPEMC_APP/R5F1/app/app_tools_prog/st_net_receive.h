#ifndef __ST_NET_RECEIVE_H_
#define __ST_NET_RECEIVE_H_ 1

/*
 * Source before migration:
 *   smartdev_mu_branch/Core1/app/app_tools_prog/st_net_receive.h
 *
 * Migration note:
 *   Public receive callback names are still the same, but their scheduler
 *   implementation is now in the common tools_monitor module. This wrapper keeps
 *   existing application include paths valid.
 */
#include "tools_monitor/include/tools_monitor_comm.h"

#endif
