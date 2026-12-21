/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_config.h
 *@brief      Debug-tool monitor common-module private feature switches.
 ******************************************************************************/
#ifndef __TOOLS_MONITOR_CONFIG_H_
#define __TOOLS_MONITOR_CONFIG_H_ 1

/*
 * Source of original feature macros:
 *   CPEMC_APP/R5F1/app/app_common_prog/must_all_include.h
 *   CPEMC_2A/optional_lib/DIO_lib_prog/include/all_DIO_include.h
 *
 * Reason for this header:
 *   tools_monitor common code must not include application aggregate headers such
 *   as must_all_include.h. The common scheduler only uses private TOOLS_MONITOR_CFG_*
 *   switches. Product/application projects may override these values with build
 *   options when integrating or when building the common code as a library.
 *
 * Default policy:
 *   The defaults below follow the current Core1 project configuration so the
 *   first migration keeps all existing monitor functions compiled in. Later
 *   products can turn a feature off explicitly at build time.
 */
#ifndef TOOLS_MONITOR_CFG_WATCHDOG_ENABLE
#define TOOLS_MONITOR_CFG_WATCHDOG_ENABLE 1
#endif

#ifndef TOOLS_MONITOR_CFG_KAIPU_TEST_MODE
#define TOOLS_MONITOR_CFG_KAIPU_TEST_MODE 1
#endif

#ifndef TOOLS_MONITOR_CFG_DIO_FORWARD_ENABLE
#define TOOLS_MONITOR_CFG_DIO_FORWARD_ENABLE 1
#endif

#ifndef TOOLS_MONITOR_CFG_AD_SAMP_ENABLE
#define TOOLS_MONITOR_CFG_AD_SAMP_ENABLE 1
#endif

#ifndef TOOLS_MONITOR_CFG_FT3_SUB_ENABLE
#define TOOLS_MONITOR_CFG_FT3_SUB_ENABLE 1
#endif

#ifndef TOOLS_MONITOR_CFG_SV_PUB_ENABLE
#define TOOLS_MONITOR_CFG_SV_PUB_ENABLE 1
#endif

#ifndef TOOLS_MONITOR_CFG_PLATFORM_TI829
#define TOOLS_MONITOR_CFG_PLATFORM_TI829 0
#endif

/*
 * Source:
 *   CPEMC_APP/R5F1/app/app_common_prog/app_init_prog.h
 *   CPEMC_APP/R5F1/app/app_mu_prog/app_mu_lib_prog.h
 * Reason:
 *   These capacities shape the common base object embedded by the application.
 *   They are kept as TOOLS_MONITOR_CFG_* values so common does not include
 *   application aggregate headers when built as source or later as a library.
 */
#ifndef TOOLS_MONITOR_CFG_MAX_ETH_NETPORT_NUMBER
#define TOOLS_MONITOR_CFG_MAX_ETH_NETPORT_NUMBER 16
#endif

#ifndef TOOLS_MONITOR_CFG_MAX_FT3_PORT_NUMBER
#define TOOLS_MONITOR_CFG_MAX_FT3_PORT_NUMBER 16
#endif

#endif
