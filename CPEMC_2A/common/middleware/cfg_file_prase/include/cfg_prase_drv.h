/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       cfg_prase_drv.h
 *@author     wenjunf
 *@date       2026.01.22
 *@brief      common 内唯一的 ini/cfg 底层解析器接口。
 ******************************************************************************/
#ifndef _CFG_PRASE_DRV_H
#define _CFG_PRASE_DRV_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/*
 * ini 底层解析器内部索引结构。
 * 这些结构只服务于历史 ini_GetVarStr()/ini_splitStr() 调用链，新代码优先使用
 * cfg_text_parse.h 中的 cfg_text_init()/cfg_text_get_value() 轻量接口。
 */
typedef struct _tIniS2
{
    char           *s2;
    int             ChildCount;
    char           *value;
    struct _tIniS2 *next;
} tIniS2;

typedef struct _tIniS1
{
    char           *s1;
    int             ChildCount;
    tIniS2         *pChildren;
    struct _tIniS1 *next;
} tIniS1;

typedef struct _tIniHandle
{
    const char *iniString;
    const char *iniLine;
    tIniS1     *s1List;
    int         ChildCount;
    char       *buff;
    int         buffFree;
} tIniHandle;

/* 从工作缓冲区中取得 32 位对齐地址。 */
void   *ini_GetAddr32(char *p, int *pSize8);

/* 读取一行配置文本，返回 1=段名、2=键值、0=结束、负数=异常。 */
int     ini_readLine(char **ppLine);

/* 将 key=value 字符串拆成 tIniS2 节点，返回逗号分隔字段个数。 */
int     ini_str2s2(char *str, tIniS2 *ps2);

/* 初始化 ini 解析环境，buff 由调用方提供，单位为 int 个数。 */
int     ini_Initialize(const char *pIniString, int *buff, int buffLength);

/* 按 section/key 读取原始字符串，无对应键值时返回 NULL。 */
int8_t *ini_GetVarStr(const char *s1, const char *s2, int32_t *pChildCount);

/* 按 section/key 读取整数或浮点数，缺失时返回 0/0.0。 */
int     ini_GetVarInt(const char *s1, const char *s2);
float   ini_GetVarFloat(const char *s1, const char *s2);

/* 释放当前解析环境引用，不释放调用方提供的工作缓冲区。 */
void    ini_Finalize(void);

/* 字符串数值转换工具，兼容历史配置字段写法。 */
int     ini_str2hex(const char *str);
int     ini_str_2_signed_int(const char *str);
float   ini_str2float(const char *str);

/* 读取被 split 分隔的第 n 个字段，返回指向原字符串内部的子串。 */
int8_t *ini_splitStr(const char *str, char split, int16_t n, int32_t *pLength);
int8_t *ini_splitStr_chinese(const char *str, char split, int16_t n, int32_t *pLength);

#ifdef __cplusplus
}
#endif

#endif
