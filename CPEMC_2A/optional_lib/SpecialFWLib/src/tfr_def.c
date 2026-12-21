/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tfr_def.c
 *@author     zht
 *@date       2023.11.08
 *@brief      tfr process def, 录波数据定义及处理
 *@par        History
 *Date        Version   Author     Description
 *2023.11.08  1.0       zht        初始版本
 *2025.04.18  2.0       wenjunf    修改录波内存大小(32MB->80MB)
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/

#include "tfr_def.h"
#include "irig_b_interface.h"
#include <string.h>
#include <CacheP.h>
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// share memory data definition
#if defined(CORE_R5F2)

uint8_t g_TfrMem[MAX_TFR_SIZE_ONE_CORE]
    __attribute__((aligned(128), section(".bss.ipc_tfr_mem_R2"), used));
#define TFR_CUR_CORE_ID 2

#elif defined(CORE_R5F3)

uint8_t g_TfrMem[MAX_TFR_SIZE_ONE_CORE]
    __attribute__((aligned(128), section(".bss.ipc_tfr_mem_R3"), used)) = {0};
#define TFR_CUR_CORE_ID 3

#endif

#if defined(CORE_R5F2) || defined(CORE_R5F3)

TFR_INF_t *g_pTfrInfTbl[MAX_TFR_FILE_NUM_ONE_CORE] = {
    (TFR_INF_t *)&g_TfrMem[0],
    (TFR_INF_t *)&g_TfrMem[64]};                       // 128bytes for info
uint8_t *g_pTfrDatBuf = &g_TfrMem[MAX_TFR_INFO_SIZE];  //

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
static __attribute__((always_inline)) int32_t conv_f2i(float val)
{
    return ((val > 0) ? (int32_t)(val + 0.5F) : (int32_t)(val - 0.5F));
}

void tfr_init(uint8_t   id,
              uint8_t   nbuf,
              uint16_t  nAnaCh,
              uint16_t  nDigCh,
              uint32_t  preFault,
              uint32_t  postFault,
              uint32_t  samp_period,
              uint8_t  *errCode,
              uint32_t *samp_size,
              uint32_t *buf_size,
              uint32_t *tfr_size,
              uint32_t *ana_size,
              uint32_t *dig_size)
{
    uint16_t   dig_words, ana_words;
    uint32_t   sampSize, sampNum, bufSize, tfrSize, bufOfs;
    TFR_INF_t *pTfrInf;

    *errCode   = 0;
    *samp_size = 0;
    *buf_size  = 0;
    *tfr_size  = 0;

    memset(g_TfrMem, 0, sizeof(g_TfrMem));

    // 数字量16个bit一组
    if (nDigCh % 16 != 0)
        dig_words = nDigCh / 16 + 1;
    else
        dig_words = nDigCh / 16;

    if (dig_words % 4 != 0)  // 8字节对齐
        dig_words = (dig_words / 4 + 1) * 4;

    // 模拟量4个word一组, 8 字节对齐
    if (nAnaCh % 4 != 0)
        ana_words = (nAnaCh / 4 + 1) * 4;
    else
        ana_words = nAnaCh;

    sampSize = ana_words * 2 + dig_words * 2 + sizeof(SAMP_HDR_t);  // 单包大小
    if (sampSize % 8 != 0)                                          // 8字节对齐
    {
        sampSize = (sampSize / 8 + 1) * 8;
    }
    sampNum = MAX_TFR_DATA_BUF_SIZE / sampSize;  // 包数量
    bufSize = sampNum * sampSize;                // 所有包占据的大小

    // check
    if (id >= MAX_TFR_FILE_NUM_ONE_CORE)
    {
        *errCode = 1;
        return;
    }

    if (g_pTfrInfTbl[id]->used)
    {
        *errCode = 2;
        return;
    }

    if (bufSize > MAX_TFR_DATA_BUF_SIZE)
    {
        *errCode = 3;
        return;
    }

    g_pTfrInfTbl[id]->buf_size = bufSize;
    tfrSize                    = g_pTfrInfTbl[0]->buf_size + g_pTfrInfTbl[1]->buf_size;
    if (tfrSize > MAX_TFR_DATA_BUF_SIZE)
    {
        memset(g_pTfrInfTbl[id], 0, sizeof(TFR_INF_t));
        *errCode = 4;
        return;
    }

    if (id == 1)
    {
        bufOfs = g_pTfrInfTbl[0]->buf_size;
    }
    else
    {
        bufOfs = 0;
    }

    // config info
    pTfrInf = g_pTfrInfTbl[id];
    memset(pTfrInf, 0, sizeof(TFR_INF_t));

    pTfrInf->used         = 1;
    pTfrInf->tfr_id       = id;
    pTfrInf->cpu_id       = TFR_CUR_CORE_ID;
    pTfrInf->buf_num      = nbuf;
    pTfrInf->ana_chan_num = nAnaCh;
    pTfrInf->dig_chan_num = nDigCh;
    pTfrInf->pre_samp_num = preFault;
    pTfrInf->pos_samp_num = postFault;
    pTfrInf->samp_period  = samp_period;

    // caculation info
    pTfrInf->samp_size = sampSize;
    pTfrInf->samp_num  = sampNum;

    pTfrInf->buf_size = bufSize;
    pTfrInf->buf_ofs  = bufOfs;

    pTfrInf->ana_size = ana_words * 2;
    pTfrInf->ana_ofs  = bufOfs + sizeof(SAMP_HDR_t);

    pTfrInf->dig_size = dig_words * 2;
    pTfrInf->dig_ofs  = pTfrInf->ana_ofs + pTfrInf->ana_size;

    *samp_size = sampSize;
    *buf_size  = bufSize;
    *tfr_size  = tfrSize;

    *ana_size = pTfrInf->ana_size;
    *dig_size = pTfrInf->dig_size;
}

static __attribute__((always_inline)) TFR_INF_t *tfr_get_info(uint8_t id)
{
    if (id >= MAX_TFR_FILE_NUM_ONE_CORE)
        return 0;

    return g_pTfrInfTbl[id];
}

void tfr_update(uint8_t id)
{
    uint8_t             *datBuf;
    TFR_INF_t           *pTfrInf;
    volatile SAMP_HDR_t *pSampHdr;

    static TFR_DATE_t time = {
        .wYear  = 2024,
        .byMon  = 1,
        .byDay  = 10,
        .byHour = 0,
        .byMin  = 0,
        .wSec   = 0,
        .wMs    = 0,
        .wUs    = 0,
    };

    APP_UTC_TIME 	UtcTime_src = {0};
    APP_StruTime 	StruTime_dest = {0};

    cache_inv_com(&g_shm_irigb_info.Clk_time_Edge, sizeof(CLK_TIME_EDGE), CacheP_TYPE_ALL);
    UtcTime_src.utc_secs=g_shm_irigb_info.Clk_time_Edge.nUTC;
    UtcTime_src.fraction=g_shm_irigb_info.Clk_time_Edge.nFrc;
    UtcTime_src.uSec_100 = g_shm_irigb_info.Clk_time_Edge.uSec_100_cnt;
    UtcTime_To_StruTime_app(&UtcTime_src,&StruTime_dest, g_shm_irigb_info.Clk_time_Edge.sTimeZone_min);

    pTfrInf = tfr_get_info(id);
    if (pTfrInf == 0)
        return;

    if (pTfrInf->used == 0)
        return;

    // write back samp
    CacheP_wb(pTfrInf->curSamp, pTfrInf->samp_size, CacheP_TYPE_ALLD);

    // update write_pos, hdr, ana, dig address
    pTfrInf->write_pos++;
    if (pTfrInf->write_pos >= pTfrInf->samp_num)
        pTfrInf->write_pos = 0;

    datBuf           = g_pTfrDatBuf + pTfrInf->buf_ofs;                   // 数据区
    pTfrInf->curSamp = datBuf + pTfrInf->write_pos * pTfrInf->samp_size;  // 当前sampd地址

    // update time, 从FPGA读取time
    // gettime....
#if 1
    time.wYear = StruTime_dest.Year;
    time.byMon = StruTime_dest.Month;
    time.byDay = StruTime_dest.Date;
    time.byHour = StruTime_dest.Hour;
    time.byMin = StruTime_dest.Min;
    time.wSec = StruTime_dest.Sec;
    // StruTime_dest.uSec_100以100us为单位, 转换为1ms为单位
    time.wMs = StruTime_dest.uSec_100 / 10;
    time.wUs = StruTime_dest.uSec_100 * 100;
#else
    time.wUs += 100;
    if (time.wUs == 1000)
    {
        time.wUs = 0;
        time.wMs++;
        if (time.wMs == 1000)
        {
            time.wMs = 0;
            time.wSec++;
            if (time.wSec == 60)
            {
                time.wSec = 0;
                time.byMin++;
                if (time.byMin == 60)
                {
                    time.byMin = 0;
                    time.byHour++;
                    if (time.byHour == 24)
                    {
                        time.byHour = 0;
                    }
                }
            }
        }
    }
#endif

    pSampHdr = (SAMP_HDR_t *)pTfrInf->curSamp;
    if (pSampHdr)
    {
        pSampHdr->year  = time.wYear;
        pSampHdr->month = time.byMon;
        pSampHdr->day   = time.byDay;
        pSampHdr->hour  = time.byHour;
        pSampHdr->min   = time.byMin;
        pSampHdr->sec   = time.wSec;
        pSampHdr->us    = time.wUs + time.wMs * 1000;
    }
    // write back tfr info
    CacheP_wb(pTfrInf, 128, CacheP_TYPE_ALLD);
}

void tfr_trig(uint8_t id, uint8_t trig)
{
    TFR_INF_t           *pTfrInf;
    volatile SAMP_HDR_t *pSampHdr;

    pTfrInf = tfr_get_info(id);
    if (pTfrInf == 0)
        return;

    if (pTfrInf->used == 0)
        return;

    pSampHdr = (SAMP_HDR_t *)pTfrInf->curSamp;
    if (pSampHdr)
    {
        pSampHdr->trig = trig;
    }
}

void tfr_ana_4r(uint8_t id,
                uint8_t blkNr,
                float   k1,
                float   v1,
                float   k2,
                float   v2,
                float   k3,
                float   v3,
                float   k4,
                float   v4)
{
    volatile int16_t *pAna;
    TFR_INF_t        *pTfrInf;

    pTfrInf = tfr_get_info(id);
    if (pTfrInf == 0)
        return;

    if (pTfrInf->used == 0)
        return;

    if (pTfrInf->curSamp == 0)
        return;

    if ((blkNr + 1) * 2 * 4 > pTfrInf->ana_size)
        return;

    pAna = (int16_t *)(pTfrInf->curSamp + pTfrInf->ana_ofs + blkNr * 2 * 4);

    pAna[0] = (int16_t)conv_f2i(k1 * v1);
    pAna[1] = (int16_t)conv_f2i(k2 * v2);
    pAna[2] = (int16_t)conv_f2i(k3 * v3);
    pAna[3] = (int16_t)conv_f2i(k4 * v4);
}

void tfr_dig_1w(uint8_t id, uint8_t blkNr, uint16_t v1)
{
    volatile uint16_t *pDig;
    TFR_INF_t         *pTfrInf;

    pTfrInf = tfr_get_info(id);
    if (pTfrInf == 0)
        return;

    if (pTfrInf->used == 0)
        return;

    if (pTfrInf->curSamp == 0)
        return;

    if ((blkNr + 1) * 2 > pTfrInf->dig_size)
        return;

    pDig  = (uint16_t *)(pTfrInf->curSamp + pTfrInf->dig_ofs + blkNr * 2);
    *pDig = v1;
}

void tfr_dig_16b(uint8_t id,
                 uint8_t blkNr,
                 uint8_t v1,
                 uint8_t v2,
                 uint8_t v3,
                 uint8_t v4,
                 uint8_t v5,
                 uint8_t v6,
                 uint8_t v7,
                 uint8_t v8,
                 uint8_t v9,
                 uint8_t v10,
                 uint8_t v11,
                 uint8_t v12,
                 uint8_t v13,
                 uint8_t v14,
                 uint8_t v15,
                 uint8_t v16)
{
    volatile uint16_t *pDig;
    TFR_INF_t         *pTfrInf;

    pTfrInf = tfr_get_info(id);
    if (pTfrInf == 0)
        return;

    if (pTfrInf->used == 0)
        return;

    if (pTfrInf->curSamp == 0)
        return;

    if ((blkNr + 1) * 2 > pTfrInf->dig_size)
        return;

    pDig  = (uint16_t *)(pTfrInf->curSamp + pTfrInf->dig_ofs + blkNr * 2);
    *pDig = (((uint16_t)(v1 & 0x0001) << 0) | ((uint16_t)(v2 & 0x0001) << 1) |
             ((uint16_t)(v3 & 0x0001) << 2) | ((uint16_t)(v4 & 0x0001) << 3) |
             ((uint16_t)(v5 & 0x0001) << 4) | ((uint16_t)(v6 & 0x0001) << 5) |
             ((uint16_t)(v7 & 0x0001) << 6) | ((uint16_t)(v8 & 0x0001) << 7) |
             ((uint16_t)(v9 & 0x0001) << 8) | ((uint16_t)(v10 & 0x0001) << 9) |
             ((uint16_t)(v11 & 0x0001) << 10) | ((uint16_t)(v12 & 0x0001) << 11) |
             ((uint16_t)(v13 & 0x0001) << 12) | ((uint16_t)(v14 & 0x0001) << 13) |
             ((uint16_t)(v15 & 0x0001) << 14) | ((uint16_t)(v16 & 0x0001) << 15));
}

void getN_avgVal(float *pval)
{
    extern uint32_t g_N_avg;
    *pval = (float)((int32_t)(g_N_avg - 125000000u));
}

#endif