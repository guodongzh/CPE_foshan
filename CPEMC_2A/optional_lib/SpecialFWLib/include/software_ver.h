/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       software_ver.h
 *@author     wenjunf
 *@date       2024.07.29
 *@brief      板卡软件版本号获取
 *@par        History
 *Date        Version   Author     Description
 *2024.07.29  1.0       wenjunf    初始版本
 *2024.09.27  1.1       wenjunf    合并所有软件版本号为一个结构体，并指定一个section存储
 ******************************************************************************/
#ifndef _SOFTWARE_VER_H
#define _SOFTWARE_VER_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "CacheP.h"
#include "ti_drivers_open_close.h"
#include "all_DIO_include.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define MAX_NODE_NUM    10 /* 根据实际情况调整 */
#define INVALID_NODE(n) ((n) >= MAX_NODE_NUM)

/* 把源结构体信息拷到 softver_t（每种槽位版本信息结构必须字段一致） */
#define FILL_SOFTVER_FROM(src, slotType, dst)                                                                                                        \
    do                                                                                                                                               \
    {                                                                                                                                                \
        (dst)->type      = (slotType);                                                                                                               \
        (dst)->ver_high  = (src).Prog_Ver_High;                                                                                                      \
        (dst)->ver_low   = (src).Prog_Ver_Low;                                                                                                       \
        (dst)->ver_ascii = (src).Prog_Ver_Ascii;                                                                                                     \
        (dst)->year      = (src).Prog_year;                                                                                                          \
        (dst)->mon       = (src).Prog_mon;                                                                                                           \
        (dst)->date      = (src).Prog_date;                                                                                                          \
        (dst)->vlt_lvl   = (src).Yaoxin_Volage_Level;                                                                                                \
        (dst)->sum       = (src).Prog_sum;                                                                                                           \
    } while (0)

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
uint8_t get_CanDIDO_SoftVer(uint8_t   node,
                            uint8_t  *type,
                            uint8_t  *ver_high,
                            uint8_t  *ver_low,
                            uint8_t  *ver_ascii,
                            uint8_t  *year,
                            uint8_t  *mon,
                            uint8_t  *data,
                            uint8_t  *vlt_lvl,
                            uint16_t *sum);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _SOFTWARE_VER_H */