/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       software_ver.c
 *@author     wenjunf
 *@date       2024.07.29
 *@brief      板卡软件版本号获取
 *@par        History
 *Date        Version   Author     Description
 *2024.07.29  1.0       wenjunf    初始版本
 *2024.09.27  1.1       wenjunf    合并所有软件版本号为一个结构体，并指定一个section存储
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "software_ver.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
static inline void softver_clear(softver_t *dst)
{
    memset(dst, 0, sizeof(*dst));
}

uint8_t get_CanDIDO_SoftVer(uint8_t   node,
                            uint8_t  *type,
                            uint8_t  *ver_high,
                            uint8_t  *ver_low,
                            uint8_t  *ver_ascii,
                            uint8_t  *year,
                            uint8_t  *mon,
                            uint8_t  *date,
                            uint8_t  *vlt_lvl,
                            uint16_t *sum)
{
    softver_t tmp; /* 局部缓存 */
    softver_clear(&tmp);

    /* ---------- 参数检查 ---------- */
    if (INVALID_NODE(node) || Equ_all_slot_ver_inf.Equ_Slot_type[node].rec_flag != SWITCH_ON)
    {
        /* 直接返回清零结果 */
        goto copy_back;
    }

    /* ---------- 根据槽位类型填充 ---------- */
    switch (Equ_all_slot_ver_inf.Equ_Slot_type[node].slot_type)
    {
    case DI_SLOT_TYPE:
        FILL_SOFTVER_FROM(Equ_all_slot_ver_inf.DI_Slot_ver_inf[node], DI_SLOT_TYPE, &tmp);
        break;

    case DO_SLOT_TYPE:
        FILL_SOFTVER_FROM(Equ_all_slot_ver_inf.DO_Slot_ver_inf[node], DO_SLOT_TYPE, &tmp);
        break;

    case AI_SLOT_TYPE:
        FILL_SOFTVER_FROM(Equ_all_slot_ver_inf.AI_Slot_ver_inf[node], AI_SLOT_TYPE, &tmp);
        break;

    default:
        /* 非法类型保持清零状态 */
        break;
    }

copy_back:
    /* ---------- 统一拷贝到输出参数 ---------- */
    *type      = tmp.type;
    *ver_high  = tmp.ver_high;
    *ver_low   = tmp.ver_low;
    *ver_ascii = tmp.ver_ascii;
    *year      = tmp.year;
    *mon       = tmp.mon;
    *date      = tmp.date;
    *vlt_lvl   = tmp.vlt_lvl;
    *sum       = tmp.sum;

    /* 返回 1 表示有数据（type ≠ 0），0 表示失败 */
    return (tmp.type != 0);
}
