/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ipc_fast_data.c
 *@author     zht
 *@date       2023.11.08
 *@brief      ipc fast data, for control and protection data
 *@par        History
 *Date        Version   Author     Description
 *2023.11.08  1.0       zht        初始版本
 *2025.04.18  2.0       wenjunf    增加缓存刷新操作
 ******************************************************************************/

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "ipc_fast_data.h"

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

#define IPC_FAST_DATA_CORES_NUM      (4) /* Number of CPUs that are enabled for IPC fast data */

#define IPC_FAST_DATA_BLK_SIZE       (16) /* a block size in bytes */

#define IPC_FAST_DATA_MAX_BLK_NUM_R0 (128)   /* Max block number  */
#define IPC_FAST_DATA_MAX_SIZE_R0    (0x800) /* Max size in bytes */

#define IPC_FAST_DATA_MAX_BLK_NUM_R1 (128)   /* Max block number  */
#define IPC_FAST_DATA_MAX_SIZE_R1    (0x800) /* Max size in bytes */

#define IPC_FAST_DATA_MAX_BLK_NUM_R2 (128)   /* Max block number  */
#define IPC_FAST_DATA_MAX_SIZE_R2    (0x800) /* Max size in bytes */

#define IPC_FAST_DATA_MAX_BLK_NUM_R3 (128)   /* Max block number  */
#define IPC_FAST_DATA_MAX_SIZE_R3    (0x800) /* Max size in bytes */

#define IPC_CACHE_SIZE               (16u)  // 16Bytes

// data
uint8_t gIpcFastData_R0[IPC_FAST_DATA_MAX_SIZE_R0] __attribute__((aligned(128), section(".bss.ipc_fast_data_R0")));
uint8_t gIpcFastData_R1[IPC_FAST_DATA_MAX_SIZE_R1] __attribute__((aligned(128), section(".bss.ipc_fast_data_R1")));
uint8_t gIpcFastData_R2[IPC_FAST_DATA_MAX_SIZE_R2] __attribute__((aligned(128), section(".bss.ipc_fast_data_R2")));
uint8_t gIpcFastData_R3[IPC_FAST_DATA_MAX_SIZE_R3] __attribute__((aligned(128), section(".bss.ipc_fast_data_R3")));

static uint8_t s_blkNum[IPC_FAST_DATA_CORES_NUM] = {IPC_FAST_DATA_MAX_BLK_NUM_R0,
                                                    IPC_FAST_DATA_MAX_BLK_NUM_R1,
                                                    IPC_FAST_DATA_MAX_BLK_NUM_R2,
                                                    IPC_FAST_DATA_MAX_BLK_NUM_R3};

static uint8_t *s_pIPC[IPC_FAST_DATA_CORES_NUM] = {gIpcFastData_R0, gIpcFastData_R1, gIpcFastData_R2, gIpcFastData_R3};

// 各个核修改
#define MAX_BLK_NUM IPC_FAST_DATA_MAX_BLK_NUM_R0

#ifdef CORE_R5F0
static uint8_t *s_pCurIPC = gIpcFastData_R0;
#endif

#ifdef CORE_R5F1
static uint8_t *s_pCurIPC = gIpcFastData_R1;
#endif

#ifdef CORE_R5F2
static uint8_t *s_pCurIPC = gIpcFastData_R2;
#endif

#ifdef CORE_R5F3
static uint8_t *s_pCurIPC = gIpcFastData_R3;
#endif

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
/********算法库调用接口*********/

/*********************************************************************************
 * 函数：ipc_wr_dw
 * 描述：核间通讯根据blkNr写入4个dword
 * 调用：无
 * 被调用：由可视化算法块调用
 * 输入：blkNr, in1~in4
 * 输出：N/A
 * 返回：0: 失败; 1: 成功
 * 其他：
 **********************************************************************************/
uint8_t ipc_wr_dw(uint8_t blkNr, uint32_t in1, uint32_t in2, uint32_t in3, uint32_t in4)
{
    uint32_t  offset;
    uint32_t *pTemp;

    if (blkNr >= MAX_BLK_NUM)
    {
        return 0;
    }

    offset = blkNr * IPC_FAST_DATA_BLK_SIZE;
    pTemp  = (uint32_t *)(s_pCurIPC + offset);

    pTemp[0] = in1;
    pTemp[1] = in2;
    pTemp[2] = in3;
    pTemp[3] = in4;

    CacheP_wb(pTemp, IPC_CACHE_SIZE, CacheP_TYPE_ALL);

    return 1;
}

/*********************************************************************************
 * 函数：ipc_wr_w
 * 描述：核间通讯根据blkNr写入8个word
 * 调用：无
 * 被调用：由可视化算法块调用
 * 输入：blkNr, in1~in8
 * 输出：N/A
 * 返回：0: 失败; 1: 成功
 * 其他：
 **********************************************************************************/
uint8_t ipc_wr_w(uint8_t  blkNr,
                 uint16_t in1,
                 uint16_t in2,
                 uint16_t in3,
                 uint16_t in4,
                 uint16_t in5,
                 uint16_t in6,
                 uint16_t in7,
                 uint16_t in8)
{
    uint32_t  offset;
    uint16_t *pTemp;

    if (blkNr >= MAX_BLK_NUM)
    {
        return 0;
    }

    offset = blkNr * IPC_FAST_DATA_BLK_SIZE;
    pTemp  = (uint16_t *)(s_pCurIPC + offset);

    pTemp[0] = in1;
    pTemp[1] = in2;
    pTemp[2] = in3;
    pTemp[3] = in4;
    pTemp[4] = in5;
    pTemp[5] = in6;
    pTemp[6] = in7;
    pTemp[7] = in8;

    CacheP_wb(pTemp, IPC_CACHE_SIZE, CacheP_TYPE_ALL);

    return 1;
}

/*********************************************************************************
 * 函数：ipc_wr_real
 * 描述：核间通讯根据blkNr写入4个float
 * 调用：无
 * 被调用：由可视化算法块调用
 * 输入：blkNr, in1~in4
 * 输出：N/A
 * 返回：0: 失败; 1: 成功
 * 其他：
 **********************************************************************************/
uint8_t ipc_wr_real(uint8_t blkNr, float in1, float in2, float in3, float in4)
{
    uint32_t offset;
    float   *pTemp;

    if (blkNr >= MAX_BLK_NUM)
    {
        return 0;
    }

    offset = blkNr * IPC_FAST_DATA_BLK_SIZE;
    pTemp  = (float *)(s_pCurIPC + offset);

    pTemp[0] = in1;
    pTemp[1] = in2;
    pTemp[2] = in3;
    pTemp[3] = in4;

    CacheP_wb(pTemp, IPC_CACHE_SIZE, CacheP_TYPE_ALL);

    return 1;
}

/*********************************************************************************
 * 函数：ipc_rd_blk
 * 描述：核间通讯根据coreNr, blkNr获取block的地址
 * 调用：无
 * 被调用：由可视化算法块调用
 * 输入：coreNr, blkNr
 * 输出：N/A
 * 返回：0: 失败; 1: 成功
 * 其他：
 **********************************************************************************/
uint8_t *ipc_rd_blk(uint8_t coreNr, uint8_t blkNr)
{
    uint32_t offset;

    if (coreNr >= IPC_FAST_DATA_CORES_NUM || blkNr >= s_blkNum[coreNr])
    {
        return 0;
    }

    offset = blkNr * IPC_FAST_DATA_BLK_SIZE;

    CacheP_inv(s_pIPC[coreNr] + offset, IPC_CACHE_SIZE, CacheP_TYPE_ALL);

    return (s_pIPC[coreNr] + offset);
}
/********算法库调用接口*********/
