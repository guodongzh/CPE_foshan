/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       common_lib_base_types.h
 *@brief      Base types and constants shared by common library modules.
 ******************************************************************************/
#ifndef _COMMON_LIB_BASE_TYPES_H
#define _COMMON_LIB_BASE_TYPES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Source:
 *   CPEMC_APP/R5F0/app/must_all_include.h
 *   CPEMC_APP/R5F1/app/app_common_prog/must_all_include.h
 *
 * These primitive aliases and switch/boolean constants used to be provided by
 * each core application's aggregate include header. CPEMC_2A common code is
 * shared by multiple core/application projects and will later be compiled as a
 * standalone library, so only the stable project-wide base definitions are
 * centralized here. Do not add board, device-feature, or application-owned
 * declarations to this file; create a small module adapter header instead.
 */
typedef char               sint8;
typedef char               int8;
typedef unsigned char      uint8;
typedef short              int16;
typedef short              sint16;
typedef unsigned short     uint16;
typedef int                int32;
typedef int                sint32;
typedef unsigned int       uint32;
typedef long long          int64;
typedef unsigned long long uint64;
typedef float              float32;
typedef double             float64;

/*
 * Source:
 *   CPEMC_APP/R5F0/app/must_all_include.h
 *   CPEMC_APP/R5F1/app/app_common_prog/must_all_include.h
 *
 * Keep these numeric values aligned with the original application headers.
 * Many common-library state machines compare against the literal 0xaa/0x55
 * values, so changing them would be an ABI/behavior change for all cores.
 */
#ifndef SWITCH_ON
#define SWITCH_ON  0xaa
#endif

#ifndef SWITCH_OFF
#define SWITCH_OFF 0x55
#endif

/*
 * Source:
 *   CPEMC_APP/R5F0/app/must_all_include.h
 *   CPEMC_APP/R5F1/app/app_common_prog/must_all_include.h
 *
 * These macros are kept for legacy C modules that use TRUE/FALSE or true/false
 * without including <stdbool.h>. They are guarded because some application
 * projects may still define the same names before including common headers.
 */
#ifndef TRUE
#define TRUE  1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef true
#define true  1
#endif

#ifndef false
#define false 0
#endif

#ifdef __cplusplus
}
#endif

#endif
