#ifndef __ALL_DIO_INCLUDE_H__
#define __ALL_DIO_INCLUDE_H__ 1

/* Common primitive aliases are library-owned; do not source them from app headers. */
#include "common_lib_base_types.h"
#ifdef		CPU_PLATFORM_TI6442	
#define		DI_SLOT_FUNC_RUN					// 2 DI插件功能
#define		DO_SLOT_FUNC_RUN					// 3 DO插件功能
#define		OP_SLOT_FUNC_RUN					// 4 操作插件功能
#define		AI_SLOT_FUNC_RUN					// 5 AI插件功能
#endif

#define Enet_htons(A) ((((uint16_t)(A) & 0xff00) >> 8) | (((uint16_t)(A) & 0x00ff) << 8))

// 长整型大小端互换
#define Enet_htonl(A)                                                                                                  \
    ((((uint32_t)(A) & 0xff000000) >> 24) | (((uint32_t)(A) & 0x00ff0000) >> 8) |                                      \
     (((uint32_t)(A) & 0x0000ff00) << 8) | (((uint32_t)(A) & 0x000000ff) << 24))

#define htons(s) Enet_htons(s)
#define htonl(l) Enet_htonl(l)

#define ntohs(s) Enet_htons(s)
#define ntohl(l) Enet_htonl(l)

#ifdef	WINNT
typedef char               bool;
typedef char               int8_t;
typedef unsigned char      uint8_t;
typedef short              int16_t;
typedef short              sint16_t;
typedef unsigned short     uint16_t;
typedef int                int32_t;
typedef int                sint32_t;
typedef unsigned int       uint32_t;
typedef long long          int64_t;
typedef unsigned long long uint64;
#endif

typedef float              float32_t;
typedef double             float64_t;



#ifndef SWITCH_ON
#define SWITCH_ON				0xaa
#endif

#ifndef SWITCH_OFF
#define SWITCH_OFF				0x55
#endif

/*
 * DIO 库历史上依赖应用层 must_all_include.h 提供这两个操作标志。
 * statcom_lite 当前构建路径里，DIO 库会独立参与编译，因此在库头内补
 * 一个兜底定义，避免 app 头文件是否间接包含导致的编译分叉。
 */
#ifndef DO_RESET_SWITCH_ON
#define DO_RESET_SWITCH_ON       0x11
#endif

#ifndef MCTRL_POWERUP_SWITCH_OFF
#define MCTRL_POWERUP_SWITCH_OFF 0x11
#endif
#ifndef true
#define true					1
#endif

#ifndef false
#define false					0
#endif

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "can_const_define.h"
#include "st_RT_data_lib.h"
#include "func_DIO_sub_prog.h"
#include "DIO_interface_prog.h"
#include "DIO_alarm_prog.h"

#ifdef		CPU_PLATFORM_TI6442	

#ifdef	WINNT
	#ifndef	SMARTDEV_FUNC
		#include	"win_DIO_prog.h"
	#else
		#include	"win_can_drv_prog.h"
	#endif
#else
	#include	"can_ipc.h"
#endif

#include "can_socket_sub_prog.h"

#include "DIO_queue_prog.h"
#include "st_can_receive.h"
#include "st_can_send.h"
#include "st_DO_state_reset.h"
#ifndef	SMARTDEV_FUNC
#include	"other_equ_app_prog.h"
#endif

#endif

#endif
