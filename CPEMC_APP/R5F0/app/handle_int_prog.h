/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       handle_int_prog.h
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide application layer interruption templates.
 ******************************************************************************/
#ifndef _HANDLE_INT_PROG_H
#define _HANDLE_INT_PROG_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

// 中断间隔时间
#ifdef	CPU_PLATFORM_TI829
	#define		HARD_INT_TIME_US					500			//硬中断周期us数
	#define		SOFT_INT_TIME_US					1000			//软中断周期us数
#else
	#define		HARD_INT_TIME_US					100			//硬中断周期
	#define		SOFT_INT_TIME_US					1000			//软中断周期
#endif


/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
void handle_hard_int_prog(void* arg);
void handle_soft_int_prog(void *arg);

extern uint32 hard_int_count;

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _HANDLE_INT_PROG_H */