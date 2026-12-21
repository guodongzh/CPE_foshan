// ###########################################################################
//
//  File Name:   rxfb_api.c
//
//  Description: rxfb api.
//
//  Copyright:   Copyright (c) 2009
//               by Rongxin Power Electronic Co.Ltd China
//
// ###########################################################################
//
//  dd mmm yyyy | Who  | Description of changes
//  ============|======|===============================================
//  28 Sep 2022 | ZHT  | Add Descriptions.
//
// ###########################################################################
// #include    "oem/config.h"        /* configuration defines */
// #include    "oem/odk_prj.h"
// #include    "smartplc/odk_plc.h"
// #include    "smartplc/psc.h"
// #include    "smartplc/iec_fb.h"    /* infoteam firmware */
// #include	"oem/oem_fb.h"		/* OEM firmware*/
// #include    "smartplc/external.h"
// #include    "stdio.h"

#include "drivers/pmu/r5f/csl_arm_r5_pmu.h"
#include "stdio.h"
#include "string.h"
#include "rxfb_api.h"
#include "ClockP_nortos_priv.h"
uint32            g_fbSysTickCnt    = 0;  // system tick, schedual interrupt update
uint32            g_fbSysTickUs     = 100;

void fb_SetSysTick(uint32 tick)
{
    g_fbSysTickUs = tick;
}

uint32 fb_GetSysTick(void)
{
    return g_fbSysTickUs;
}

void fb_UpdateSysTick(void)
{
    g_fbSysTickCnt++;
}

uint32 fb_GetSysTickCnt(void)
{
    return g_fbSysTickCnt;
}

void fb_SetSysTickCnt(uint32 tick)
{
    g_fbSysTickCnt = tick;
}

uint32 fb_GetSysTickMsCnt(void)
{
    return (g_fbSysTickCnt * g_fbSysTickUs / 1000);
}

// 字符串转换为中断计数
// str_time: T#1us, T#1ms, T#1s, T#1min, T#1hour, T#1day
uint32 str_to_tickCnt(char *str_time)
{
    char   sUnit[10];
    int    ntm;
    uint32 tickCnt;

    sscanf(str_time, "T#%d%s", &ntm, sUnit);
    if (ntm < 0)
    {
        return 0;
    }

    if (strcmp(sUnit, "us") == 0)  // us
    {
        tickCnt = ntm / g_fbSysTickUs;
    }
    else if (strcmp(sUnit, "ms") == 0)  // ms
    {
        tickCnt = ntm * 1000 / g_fbSysTickUs;
    }
    else if (strcmp(sUnit, "s") == 0)  // s
    {
        tickCnt = ntm * 1000 * 1000 / g_fbSysTickUs;
    }
    else if (strcmp(sUnit, "min") == 0)  // min
    {
        tickCnt = ntm * 60 * 1000 * 1000 / g_fbSysTickUs;
    }
    else if (strcmp(sUnit, "hour") == 0)  // hour
    {
        tickCnt = ntm * 60 * 60 * 1000 * 1000 / g_fbSysTickUs;
    }
    else if (strcmp(sUnit, "day") == 0)  // day
    {
        tickCnt = ntm * 24 * 60 * 60 * 1000 * 1000 / g_fbSysTickUs;
    }
    else
    {
        tickCnt = 0;
    }

    return tickCnt;
}

// extern uint32 dsp_GetCpuCnt(void);
uint32 fb_GetCpuCnt(void)
{
    //    return getTimeUsec();
    //return ClockP_getTimeUsec();
    return TimerP_getCount(gClockCtrl.timerBaseAddr);
}

// extern uint32 dsp_SetCpuCnt(void);
uint32 fb_SetCpuCnt(void)
{
    // return dsp_SetCpuCnt();
    return 0u;
}

uint32 fb_GetSysTime(uint16 *year,
                     uint16 *mon,
                     uint16 *day,
                     uint16 *hour,
                     uint16 *min,
                     uint16 *sec,
                     uint16 *ms)
{
    *year = 2022;
    *mon  = 11;
    *day  = 22;
    *hour = 16;
    *min  = 37;
    *sec  = 34;
    *ms   = 300;
    return (0);
}

uint32_t *fb_getIsrTime(void)
{
    return (uint32_t *)&ISR_TimeValues[0];
}