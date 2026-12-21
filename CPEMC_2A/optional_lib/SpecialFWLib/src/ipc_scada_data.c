/**
 *************************************************************************
 * @file      ipc_scada_data.c
 * @author    zht
 * @date      2023/11/08
 * @brief     ipc for scada data
 * @attention None
 *************************************************************************
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "ipc_scada_data.h"

#define IPC_YX_MAX_NUM (IPC_YX_MAX_BUF_SIZE_WORDS * 16)  // 1024
#define IPC_YK_MAX_NUM (IPC_YK_MAX_BUF_SIZE_WORDS * 8)   // 512
#define IPC_YC_MAX_NUM (IPC_YC_MAX_BUF_SIZE_FLOAT)       // 512
#define IPC_YT_MAX_NUM (IPC_YT_MAX_BUF_SIZE_FLOAT)       // 256
/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

// share memory data definition
IPC_SCADA_CFG_t gIpcScadaCfg __attribute__((aligned(128), section(".bss.ipc_scada_cfg"), used));  // 128,
uint16_t        gIpcYxData[IPC_YX_MAX_BUF_SIZE_WORDS]
    __attribute__((aligned(128), section(".bss.ipc_yx_data"), used));  // 128,  256
uint16_t gIpcYxDataBak[IPC_YX_MAX_BUF_SIZE_WORDS];                     // 128,  256
// YK数组大小+1是因为A核下发的起始索引为1，所以+1，每个YK占两个bit，
// 相当于gIpcYkData[0]的bit0~1不用，gIpcYkData[IPC_YK_MAX_BUF_SIZE_WORDS]的bit2~bit15不用
uint16_t gIpcYkData[IPC_YK_MAX_BUF_SIZE_WORDS + 1]
    __attribute__((aligned(128), section(".bss.ipc_yk_data"), used));  // 128,  384
float gIpcYcData[IPC_YC_MAX_BUF_SIZE_FLOAT]
    __attribute__((aligned(128), section(".bss.ipc_yc_data"), used));  // 2048, 2432
// YT数组大小+1是因为A核下发的起始索引为1，所以+1，相当于gIpcYtData[0]不用
float gIpcYtData[IPC_YT_MAX_BUF_SIZE_FLOAT + 1]
    __attribute__((aligned(128), section(".bss.ipc_yt_data"), used));  // 1024, 3456
// 每个YT点位对应的有效状态，每个核独立的，因为YT点位也是每个核独立的
// 相当于gIpcYtData_flag[0]的bit0不用，gIpcYtData_flag[32]的bit1~bit7不用
uint8_t gIpcYtData_flag[IPC_YT_MAX_BUF_SIZE_FLOAT / 8 + 1] = {0};
/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
/********算法库调用接口*********/

/*********************************************************************************
 * 函数：scada_cfg_init
 * 描述：四遥信息初始化，设置四遥的点个数, 由可视化算法块调用
 * 输入：yxNum, ycNum, ytNum, ykNum;
    其中 yxNum, ykNum: 取16对齐;
         ycNum, ytNum: 取8对齐;
 * 输出：N/A
 * 返回：无
 **********************************************************************************/
void scada_cfg_init(uint16_t yxNum, uint16_t ykNum, uint16_t ycNum, uint16_t ytNum)
{
    void *start = &gIpcScadaCfg;
    memset(start, 0, 0x40000);
    memset(gIpcYxDataBak, 0, sizeof(gIpcYxDataBak));
    // yx, 16对齐
    if (yxNum & 0x0F)
    {
        yxNum = (((yxNum >> 4) + 1) << 4);
    }
    if (yxNum > IPC_YX_MAX_NUM)
    {
        yxNum = IPC_YX_MAX_NUM;
    }
    gIpcScadaCfg.yx_num = yxNum;

    // yk
    if (ykNum & 0x0F)
    {
        ykNum = (((ykNum >> 4) + 1) << 4);
    }
    if (ykNum > IPC_YK_MAX_NUM)
    {
        ykNum = IPC_YK_MAX_NUM;
    }
    gIpcScadaCfg.yk_num = ykNum + 1;

    // yc, 8对齐
    if (ycNum & 0x07)
    {
        ycNum = (((ycNum >> 3) + 1) << 3);
    }
    if (ycNum > IPC_YC_MAX_NUM)
    {
        ycNum = IPC_YC_MAX_NUM;
    }
    gIpcScadaCfg.yc_num = ycNum;

    // yt
    if (ytNum & 0x07)
    {
        ytNum = (((ytNum >> 3) + 1) << 3);
    }
    if (ytNum > IPC_YT_MAX_NUM)
    {
        ytNum = IPC_YT_MAX_NUM;
    }
    gIpcScadaCfg.yt_num = ytNum + 1;
}

/*********************************************************************************
 * 函数：get_scada_cfg
 * 描述：获取该核的四遥点数, 由可视化算法块调用
 * 输入：无
 * 输出：yxNum, ykNum, ycNum, ytNum
 * 返回：无
 **********************************************************************************/
void get_scada_cfg(uint16_t *yxNum, uint16_t *ykNum, uint16_t *ycNum, uint16_t *ytNum)
{
    *yxNum = gIpcScadaCfg.yx_num;
    *ykNum = gIpcScadaCfg.yk_num;
    *ycNum = gIpcScadaCfg.yc_num;
    *ytNum = gIpcScadaCfg.yt_num;
}

/*********************************************************************************
 * 函数：write_yx_1b
 * 描述：写遥信1个点, 由可视化算法块调用
 * 输入：ofs, bitNo, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yx_1b(uint16_t ofs, uint8_t bitNo, uint8_t v1)
{
    uint16_t yxGrp = gIpcScadaCfg.yx_num >> 4;

    if (ofs >= yxGrp || bitNo >= 16)
    {
        return;
    }

    if (v1 != 0)  // 变1
    {
        gIpcYxData[ofs] |= (0x0001 << bitNo);
    }
    else  // 变0
    {
        gIpcYxData[ofs] &= (uint16_t)(~(0x0001 << bitNo));
    }
}

/*********************************************************************************
 * 函数：write_yx_1w
 * 描述：用1个word写遥信16个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yx_1w(uint16_t ofs, uint16_t v1)
{
    uint16_t yxGrp = gIpcScadaCfg.yx_num >> 4;

    if (ofs >= yxGrp)
    {
        return;
    }

    gIpcYxData[ofs] = v1;
}

/*********************************************************************************
 * 函数：write_yx_16b
 * 描述：写遥信16个点, 由可视化算法块调用
 * 输入：ofs, v1~v16
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yx_16b(uint16_t ofs,
                  uint8_t  v1,
                  uint8_t  v2,
                  uint8_t  v3,
                  uint8_t  v4,
                  uint8_t  v5,
                  uint8_t  v6,
                  uint8_t  v7,
                  uint8_t  v8,
                  uint8_t  v9,
                  uint8_t  v10,
                  uint8_t  v11,
                  uint8_t  v12,
                  uint8_t  v13,
                  uint8_t  v14,
                  uint8_t  v15,
                  uint8_t  v16)
{
    uint16_t yxGrp = gIpcScadaCfg.yx_num >> 4;

    if (ofs >= yxGrp)
    {
        return;
    }

    gIpcYxData[ofs] =
        (((uint16_t)(v1 & 0x0001) << 0) | ((uint16_t)(v2 & 0x0001) << 1) | ((uint16_t)(v3 & 0x0001) << 2) |
         ((uint16_t)(v4 & 0x0001) << 3) | ((uint16_t)(v5 & 0x0001) << 4) | ((uint16_t)(v6 & 0x0001) << 5) |
         ((uint16_t)(v7 & 0x0001) << 6) | ((uint16_t)(v8 & 0x0001) << 7) | ((uint16_t)(v9 & 0x0001) << 8) |
         ((uint16_t)(v10 & 0x0001) << 9) | ((uint16_t)(v11 & 0x0001) << 10) | ((uint16_t)(v12 & 0x0001) << 11) |
         ((uint16_t)(v13 & 0x0001) << 12) | ((uint16_t)(v14 & 0x0001) << 13) | ((uint16_t)(v15 & 0x0001) << 14) |
         ((uint16_t)(v16 & 0x0001) << 15));
}

/*********************************************************************************
 * 函数：write_yc_1r
 * 描述：写遥测1个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yc_1r(uint16_t ofs, float v1)
{
    if (ofs < gIpcScadaCfg.yc_num)
    {
        gIpcYcData[ofs] = v1;
#ifdef CORE_R5F1
        CacheP_wb(&gIpcYcData[ofs], 4u, CacheP_TYPE_ALL);
#endif
    }
}

/*********************************************************************************
 * 函数：write_yc_3r
 * 描述：写遥测3个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yc_3r(uint16_t ofs, float v1, float v2, float v3)
{
    if (ofs + 2 < gIpcScadaCfg.yc_num)
    {
        gIpcYcData[ofs]     = v1;
        gIpcYcData[ofs + 1] = v2;
        gIpcYcData[ofs + 2] = v3;
#ifdef CORE_R5F1
        CacheP_wb(&gIpcYcData[ofs], 12u, CacheP_TYPE_ALL);
#endif
    }
}

/*********************************************************************************
 * 函数：write_yc_6r
 * 描述：写遥测6个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yc_6r(uint16_t ofs, float v1, float v2, float v3, float v4, float v5, float v6)
{
    if (ofs + 5 < gIpcScadaCfg.yc_num)
    {
        gIpcYcData[ofs]     = v1;
        gIpcYcData[ofs + 1] = v2;
        gIpcYcData[ofs + 2] = v3;
        gIpcYcData[ofs + 3] = v4;
        gIpcYcData[ofs + 4] = v5;
        gIpcYcData[ofs + 5] = v6;
#ifdef CORE_R5F1
        CacheP_wb(&gIpcYcData[ofs], 24u, CacheP_TYPE_ALL);
#endif
    }
}

/*********************************************************************************
 * 函数：write_yc_8r
 * 描述：写遥测8个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void write_yc_8r(uint16_t ofs, float v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8)
{
    if (ofs + 7 < gIpcScadaCfg.yc_num)
    {
        gIpcYcData[ofs]     = v1;
        gIpcYcData[ofs + 1] = v2;
        gIpcYcData[ofs + 2] = v3;
        gIpcYcData[ofs + 3] = v4;
        gIpcYcData[ofs + 4] = v5;
        gIpcYcData[ofs + 5] = v6;
        gIpcYcData[ofs + 6] = v7;
        gIpcYcData[ofs + 7] = v8;
#ifdef CORE_R5F1
        CacheP_wb(&gIpcYcData[ofs], 32u, CacheP_TYPE_ALL);
#endif
    }
}

/*********************************************************************************
 * 函数：read_yt_1r
 * 描述：读遥调1个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：v1
 * 返回：无
 **********************************************************************************/
void read_yt_1r(uint16_t ofs, float *v1, uint8_t *isvalid)
{
    if (ofs < gIpcScadaCfg.yt_num)
    {
        *v1 = gIpcYtData[ofs];
        *isvalid = (gIpcYtData_flag[ofs / 8] & (1 << (ofs % 8))) >> (ofs % 8);
    }
}

/*********************************************************************************
 * 函数：read_yt_8r
 * 描述：读遥调8个点, 由可视化算法块调用
 * 输入：ofs, v1~v8
 * 输出：v1~v8
 * 返回：无
 **********************************************************************************/
void read_yt_8r(uint16_t ofs, float *v1, float *v2, float *v3, float *v4, float *v5, float *v6, float *v7, float *v8,
                uint8_t *isvalid1, uint8_t *isvalid2, uint8_t *isvalid3, uint8_t *isvalid4,
                uint8_t *isvalid5, uint8_t *isvalid6, uint8_t *isvalid7, uint8_t *isvalid8)
{
    if (ofs + 7 < gIpcScadaCfg.yt_num)
    {
        *v1 = gIpcYtData[ofs];
        *v2 = gIpcYtData[ofs + 1];
        *v3 = gIpcYtData[ofs + 2];
        *v4 = gIpcYtData[ofs + 3];
        *v5 = gIpcYtData[ofs + 4];
        *v6 = gIpcYtData[ofs + 5];
        *v7 = gIpcYtData[ofs + 6];
        *v8 = gIpcYtData[ofs + 7];
        *isvalid1 = (gIpcYtData_flag[(ofs) / 8]      & (1 << ((ofs) % 8)     )) >> ((ofs) % 8)     ;
        *isvalid2 = (gIpcYtData_flag[(ofs + 1 ) / 8] & (1 << ((ofs + 1 ) % 8))) >> ((ofs + 1 ) % 8);
        *isvalid3 = (gIpcYtData_flag[(ofs + 2 ) / 8] & (1 << ((ofs + 2 ) % 8))) >> ((ofs + 2 ) % 8);
        *isvalid4 = (gIpcYtData_flag[(ofs + 3 ) / 8] & (1 << ((ofs + 3 ) % 8))) >> ((ofs + 3 ) % 8);
        *isvalid5 = (gIpcYtData_flag[(ofs + 4 ) / 8] & (1 << ((ofs + 4 ) % 8))) >> ((ofs + 4 ) % 8);
        *isvalid6 = (gIpcYtData_flag[(ofs + 5 ) / 8] & (1 << ((ofs + 5 ) % 8))) >> ((ofs + 5 ) % 8);
        *isvalid7 = (gIpcYtData_flag[(ofs + 6 ) / 8] & (1 << ((ofs + 6 ) % 8))) >> ((ofs + 6 ) % 8);
        *isvalid8 = (gIpcYtData_flag[(ofs + 7 ) / 8] & (1 << ((ofs + 7 ) % 8))) >> ((ofs + 7 ) % 8);
    }
}

/*********************************************************************************
 * 函数：read_yk
 * 描述：读遥控1个点, 由可视化算法块调用
 * 输入：ofs, v1
 * 输出：无
 * 返回：无
 **********************************************************************************/
void read_yk(uint16_t ptNr, uint8_t *open, uint8_t *close)
{
    uint16_t ofs;
    uint8_t  bitNo;

    if (ptNr >= gIpcScadaCfg.yk_num)
    {
        *open  = 0;
        *close = 0;
        return;
    }

    ofs   = ptNr / 8;
    bitNo = (ptNr % 8) * 2;

    *close  = ((gIpcYkData[ofs] & (1 << bitNo)) >> bitNo);              // 合指令, 5s脉冲
    *open = ((gIpcYkData[ofs] & (1 << (bitNo + 1))) >> (bitNo + 1));    // 分指令, 5s脉冲
}
/********算法库调用接口*********/