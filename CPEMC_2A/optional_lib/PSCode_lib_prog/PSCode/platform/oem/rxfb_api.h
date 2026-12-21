//###########################################################################
//
// File Name:   rxfb_api.h
//
// Description: rxfb api.
//
// Copyright:   Copyright (c) 2009
//              by Rongxin Power Electronic Co.Ltd China
//
//###########################################################################
//
// dd mmm yyyy | Who  | Description of changes
// ============|======|===============================================
// 28 Sep 2022 | ZHT  | Add Descriptions.
//
//###########################################################################

#ifndef _RXFB_API_H_
#define _RXFB_API_H_


/*---------------------------------------------------------------------------*/
/*                      Definition of data type                              */
/*---------------------------------------------------------------------------*/

typedef char            sint8;
typedef unsigned char   uint8;
typedef short           sint16;
typedef unsigned short  uint16;
typedef int             sint32;
typedef unsigned int    uint32;
typedef float           float32;
typedef double          float64;

typedef int             INTEGER;
typedef int             LOGICAL;
typedef double          REAL;

/*---------------------------------------------------------------------------*/
/*                        Definition of constants                            */
/*---------------------------------------------------------------------------*/






/*---------------------------------------------------------------------------*/
/*                        Definition of interface                            */
/*---------------------------------------------------------------------------*/
extern uint32_t ISR_TimeValues[4];

void   fb_SetSysTick(uint32 tick);
uint32 fb_GetSysTick(void);

void   fb_UpdateSysTick(void);

uint32 fb_GetSysTickCnt(void);
void   fb_SetSysTickCnt(uint32 tick);

uint32 fb_GetSysTickMsCnt(void);

uint32 str_to_tickCnt(char *str_time);

uint32 fb_GetCpuCnt(void);

uint32 fb_SetCpuCnt(void);

uint32 fb_GetSysTime(uint16 *year, uint16 *mon, uint16 *day, uint16 *hour, uint16 *min, uint16 *sec, uint16 *ms);

uint32_t *fb_getIsrTime(void);

uint32_t GetUsecTime(uint32_t count);
#endif  /* ifndef _RXFB_API_H_ */