#include "must_all_include.h"

GPS_SYNC_INF_STRUCT   gps_sync_inf;    // 对时信息



void GetRtTimeSocUtcTime(UTC_TIME *pDestUtcTime)
{
    uint32 data_tmp;

    pDestUtcTime->utc_secs = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;

    data_tmp = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt * 0x1000;  // 0x1000 000
    data_tmp = ((data_tmp / 10000) * 0x1000);   // 1000

    pDestUtcTime->fraction = data_tmp;  // 转换为1/0x1000000为单位
    pDestUtcTime->uSec_100 = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
}

void get_soc_time(uint32 *p_soc,uint32 *p_100us)
{
		*p_soc   = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
		*p_100us = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
}

// 获得Goose发布的时间品质
uint8 get_time_quitity(void)
{
    uint8 time_quitity;
    uint8 nTimeState;

    nTimeState   = gps_sync_inf.Irigb_Clk_Time_Edge.nTimeState;
    time_quitity = 0x0a;
    if (equ_func_define.Mu_time_keep_10min_run_flag == SWITCH_ON)
    {  // 有守时能力的装置
        if ((nTimeState & (IRIGB_SYNC_FPGA_FOLLOW_STATE | IRIGB_SYNC_KEEP_STATE)) != 0)
        {
            time_quitity = 0x0a;  // 对时信号正常且同步
        }
        else if (((nTimeState & IRIGB_SYNC_SRC_OK) == IRIGB_SYNC_SRC_OK) && ((nTimeState & (IRIGB_SYNC_FPGA_FOLLOW_STATE | IRIGB_SYNC_KEEP_STATE)) == 0))
        {
            time_quitity = 0x2a;  // 对时信号正常且失步
        }
        else if (((nTimeState & IRIGB_SYNC_SRC_OK) == 0) && ((nTimeState & IRIGB_SYNC_KEEP_STATE) == IRIGB_SYNC_KEEP_STATE))
        {
            time_quitity = 0x4a;  // 对时信号异常且守时
        }
        else
        {  // 无时钟源、失步状态
            time_quitity = 0x6a;
        }
    }
    else
    {  // 无守时能力
        if ((nTimeState & IRIGB_SYNC_SRC_OK) == 0)
        {                         // 没有对时源
            time_quitity = 0x6a;  // 失步
        }
        else
        {
            time_quitity = 0x0a;  // 同步
        }
    }

    return time_quitity;
}

// 将UTC时间转换为年月日十分秒
void GooseSub_UtcTime_To_StruTime(UTC_TIME *pUtcTime_src, StruTime *pStruTime_dest)
{
    double dFraction;
    uint32 Secs;
    uint32 year_elapsed = 0;
    int    i            = 0;
    uint32 day_elapsed, tmp1, tmp2;
    uint32 sec_elapsed;


	Secs = pUtcTime_src->utc_secs + (gps_sync_inf.Irigb_Clk_Time_Edge.sTimeZone_min *60) - BASE_SECOND2;
  

    if ((pUtcTime_src->qflags & 0x80) == 0x80)
    {  // 闰秒
        Secs -= 1;
    }

    day_elapsed          = Secs / 86400L;                                     // day elapsed from 2000/1/1/00:00:00
    sec_elapsed          = Secs - day_elapsed * 86400L;                       // seconds elapsed from 00:00:00 of today
    pStruTime_dest->Hour = sec_elapsed / 3600;                                // hours elapsed from 0 o'clock of today
    pStruTime_dest->Min  = (sec_elapsed - pStruTime_dest->Hour * 3600) / 60;  // Minites elapsed from this hour
    pStruTime_dest->Sec  = sec_elapsed - pStruTime_dest->Hour * 3600 - pStruTime_dest->Min * 60;

    tmp1 = tmp2 = 0;
    if (day_elapsed >= 366)  // added by XiaoZQ ,2009-9-28
    {
        for (i = 0; i < 150; i++)  // count year_elapsed from 2000
        {
            if (day_elapsed < tmp1)
            {
                break;
            }
            if (i == ((i / 4) * 4))
            {  // 闰年 366
                if ((day_elapsed - tmp1) < 366)
                {
                    break;
                }
            }
            else
            {  // 其它为365

                if ((day_elapsed - tmp1) < 365)
                {
                    break;
                }
            }
            if (i == ((i / 4) * 4))
            {
                tmp1++;  // leap year 2009-10-8 17:00:07 hx chg
            }
            tmp1 += 365;  // on more year elapsed
        }
    }
    year_elapsed         = i;
    pStruTime_dest->Year = i + 2000;
    day_elapsed -= tmp1;  // day elapsed from the beginning of this year

    tmp1 = 0;
    for (i = 1; i <= 12; i++)  // count month_elapsed from the beginning of this year
    {
        if ((i == 1) || (i == 3) || (i == 5) || (i == 7) || (i == 8) || (i == 10) || (i == 12))
        {
            tmp2 = 31;
        }
        else if (i == 2)
        {
            if (year_elapsed == ((year_elapsed / 4) * 4))
            {  // leap year
                tmp2 = 29;
            }
            else
            {
                tmp2 = 28;
            }
        }
        else
        {
            tmp2 = 30;
        }
        if (day_elapsed < (tmp2 + tmp1))
        {
            break;
        }
        tmp1 += tmp2;  // a month passed
    }
    pStruTime_dest->Month = i;
    day_elapsed -= tmp1;
    pStruTime_dest->Date = day_elapsed + 1;

    dFraction                = (double)pUtcTime_src->fraction / (double)0x01000000;
    pStruTime_dest->uSec_100 = (uint32)(dFraction * 10000);
    pStruTime_dest->uSec_100 = pStruTime_dest->uSec_100 % 10000;  // 100us为单位

    if (pStruTime_dest->Year >= 2100)
    {
        pStruTime_dest->Year = pStruTime_dest->Year % 2100;
    }
    if (pStruTime_dest->Month > 12)
    {
        pStruTime_dest->Month = pStruTime_dest->Month % 12;
    }
    if (pStruTime_dest->Date > 31)
    {
        pStruTime_dest->Date = pStruTime_dest->Date % 31;
    }
    if (pStruTime_dest->Hour >= 24)
    {
        pStruTime_dest->Hour = pStruTime_dest->Hour % 24;
    }
    if (pStruTime_dest->Min >= 60)
    {
        pStruTime_dest->Min = pStruTime_dest->Min % 60;
    }
    if ((pUtcTime_src->qflags & 0x80) == 0x80)
    {  // 闰秒
        pStruTime_dest->Sec++;
    }
    if (pStruTime_dest->Sec >= 60)
    {
        if ((pUtcTime_src->qflags & 0x80) != 0x80)
        {
            pStruTime_dest->Sec = pStruTime_dest->Sec % 59;
        }
    }
}

// 将年月日时分秒转成UTC时间
void StruTime_To_UtcTime(StruTime *pStruTime_src, UTC_TIME *pUtcTime_dest)
{
    uint16 j, day_diff = 0;
    uint16 year_diff;
    uint32 soe_time_s, time_ms, time_s;
    uint32 data_tmp;

    year_diff = pStruTime_src->Year % 100;  // year diff from 2000

    for (j = 0; j < year_diff; j++)  // counte day_diff from 2000 to the beginning of this year
    {
        day_diff += 365;  // non-leap year
        if (j == ((j / 4) * 4))
        {
            day_diff++;  // leap year
        }
    }

    for (j = 1; j < pStruTime_src->Month; j++)
    {
        // counte day_diff from this year's beginning to the end of last month
        if ((j == 1) || (j == 3) || (j == 5) || (j == 7) || (j == 8) || (j == 10) || (j == 12))
        {
            day_diff += 31;  // 31 days in a month
        }
        else if (j == 2)
        {
            if (year_diff == ((year_diff / 4) * 4))
            {                    // this year is a leap year
                day_diff += 29;  // 29 days in Feb.
            }
            else
            {
                day_diff += 28;
            }
        }
        else
        {
            day_diff += 30;  // 30 days in a month
        }
    }
    day_diff += pStruTime_src->Date - 1;
    // days diff from 2000/1/1 till yesterday
    time_ms = pStruTime_src->uSec_100 / 10;  // ms数
    time_s  = pStruTime_src->Sec;

    // Millisecond elapsed from the beginning of a second
    soe_time_s =
        T_1970_2000 + day_diff * 86400L + pStruTime_src->Hour * 3600 + pStruTime_src->Min * 60 + time_s  - (gps_sync_inf.Irigb_Clk_Time_Edge.sTimeZone_min * 60);
    // seconds elapsed from 00:00:00 GMT 1970/1/1 till now
    pUtcTime_dest->utc_secs = soe_time_s;

    // pUtcTime->fraction = time_ms%1000;
    // pUtcTime->fraction = 1<<23;
    data_tmp = time_ms * 0x10000;  // 0x1000 000
    //   data_tmp = (gps_sync_inf.time_ms%1000) * 0x10000; //0x1000 000
    data_tmp = ((data_tmp / 1000) * 0x100);  // 1000
    //    data_tmp &= 0xFFFFFF00;
    //    data_tmp=data_tmp>>8;

    pUtcTime_dest->fraction = data_tmp;
    pUtcTime_dest->uSec_100 = pStruTime_src->uSec_100;

    pUtcTime_dest->qflags = get_time_quitity();
}

void RTSocCntUtc_2_GooseUtc_100us(uint32 utc_secs, uint32 uSec_100, UTC_TIME *p_DestUtcTime)
{
    uint32 data_tmp;

    // seconds elapsed from 00:00:00 GMT 1970/1/1 till now
    p_DestUtcTime->utc_secs = utc_secs;
    p_DestUtcTime->uSec_100 = uSec_100;
    data_tmp                = uSec_100 * 0x10000;            // 0x1000 000
    data_tmp                = ((data_tmp / 10000) * 0x100);  // 以100us为单位
    p_DestUtcTime->fraction = data_tmp;

    p_DestUtcTime->qflags = get_time_quitity();

    if ((gps_sync_inf.Irigb_Clk_Time_Edge.nLeapSecond & 0x04) == 0x04)  // 闰秒
    {
        p_DestUtcTime->qflags |= 0x80;
    }
}

//以1us为单位
void RTSocCntUtc_2_GooseUtc_1us(uint32 utc_secs, uint32 uSec_1, UTC_TIME *p_DestUtcTime)
{
    uint32 data_tmp;

    // seconds elapsed from 00:00:00 GMT 1970/1/1 till now
    p_DestUtcTime->utc_secs = utc_secs;
    p_DestUtcTime->uSec_100 = uSec_1*100;
    data_tmp                = uSec_1 * 0x1000;            // 0x1000 000
    data_tmp                = ((data_tmp / 1000000) * 0x1000);  // 以100us为单位
    p_DestUtcTime->fraction = data_tmp;

    p_DestUtcTime->qflags = get_time_quitity();

    if ((gps_sync_inf.Irigb_Clk_Time_Edge.nLeapSecond & 0x04) == 0x04)  // 闰秒
    {
        p_DestUtcTime->qflags |= 0x80;
    }
}

//
void DIO_choice_soe_time(uint32 *p_sel_soc, uint32 *p_sel_100us, uint32 rec_soc, uint32 rec_100us)
{
uint32 delta_utc;

	if(gps_sync_inf.Irigb_Clk_Time_Edge.nUTC>rec_soc)
	{
		delta_utc = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC-rec_soc;
	}
	else
	{
		delta_utc = rec_soc-gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
	}

    if (((rec_100us & 0x8000) == 0x8000)&&(delta_utc<3))
    {  // DIO插件与主控CPU对上时
        *p_sel_soc   = rec_soc;
        *p_sel_100us = (rec_100us & 0x7fff) % 10000;  // 删除最高位		
    }
    else
    {  // 与主控CPU没有对时
        *p_sel_soc   = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
        *p_sel_100us = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
    }
}
