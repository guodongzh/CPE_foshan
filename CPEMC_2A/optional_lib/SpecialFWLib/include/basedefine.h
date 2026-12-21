/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       basedefine.h
 *@author     wenjunf
 *@date       2023.11.27
 *@brief      基础宏函数定义
 *@par        History
 *Date        Version   Author     Description
 *2023.11.27  1.0       wenjunf    初始版本
 *2024.07.08  2.0       wenjunf    add GetUsecTime function
 *2025.08.20  2.1       wenjunf    delete GetUsecTime function
 ******************************************************************************/
#ifndef _BASEDEFINE_H_
#define _BASEDEFINE_H_

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "ClockP_nortos_priv.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define SPECIALFW_PRINTF_DEBUG_RUN 1
#define EEPROM_DEBUG               0
#define FT3_DEBUG                  1
#define QPRO_DEBUG                 1
#define STATCOM_DEBUG              1
#define SCADA_DEBUG                0

#if (SPECIALFW_PRINTF_DEBUG_RUN == 1)
#define FW_RUN_PRINT(x) x
#else
#define FW_RUN_PRINT(x)
#endif

#if (EEPROM_DEBUG == 1)
#define EEPROM_RUN(x) FW_RUN_PRINT(x)
#else
#define EEPROM_RUN(x)
#endif

#if (FT3_DEBUG == 1)
#define FT3_RUN(x) FW_RUN_PRINT(x)
#else
#define FT3_RUN(x)
#endif

#if (QPRO_DEBUG == 1)
#define QPRO_RUN(x) FW_RUN_PRINT(x)
#else
#define QPRO_RUN(x)
#endif

#if (STATCOM_DEBUG == 1)
#define STATCOM_RUN(x) FW_RUN_PRINT(x)
#else
#define STATCOM_RUN(x)
#endif

#if (SCADA_DEBUG == 1)
#define SCADA_RUN(x) FW_RUN_PRINT(x)
#else
#define SCADA_RUN(x)
#endif

#define EEPROM_log(fmt, ...)  EEPROM_RUN(DebugP_log(fmt, ##__VA_ARGS__))
#define FT3_log(fmt, ...)     FT3_RUN(DebugP_log(fmt, ##__VA_ARGS__))
#define QPRO_log(fmt, ...)    QPRO_RUN(DebugP_log(fmt, ##__VA_ARGS__))
#define STATCOM_log(fmt, ...) STATCOM_RUN(DebugP_log(fmt, ##__VA_ARGS__))
#define SCADA_log(fmt, ...)   SCADA_RUN(DebugP_log(fmt, ##__VA_ARGS__))

#define SAFE_TRUE             (0x5A)
#define SAFE_FALSE            (0xA5)

#define RTN_TYPE              int

// 一维数组
#define ARRAYSIZEOF(a)        (sizeof(a) / sizeof(a[0]))

// 生成系统默认类型支持的各位
#define MAKEBIT(n)            (1 << (n))

// 整数除，余数进一，a为被除数，b为除数
#define MAKEDIVISOR(a, b)     (((a) + (((b) + 1) / 2)) / (b))

#define SETFLAG(pVal, num)                                                                                             \
    do                                                                                                                 \
    {                                                                                                                  \
        ((uint8_t *)pVal)[(num) >> 3] |= MAKEBIT((num) & 0x07);                                                        \
    } while (0)

#define CLRFLAG(pVal, num)                                                                                             \
    do                                                                                                                 \
    {                                                                                                                  \
        ((uint8_t *)pVal)[(num) >> 3] &= ~MAKEBIT((num) & 0x07);                                                       \
    } while (0)

#define GETFLAG(pVal, num) (((uint8_t *)pVal)[(num) >> 3] & MAKEBIT((num) & 0x07))

#define SET32FLAG(pVal, num)                                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        ((uint32_t *)pVal)[(num) >> 5] |= MAKEBIT((num) & 0x1f);                                                       \
    } while (0)

#define CLR32FLAG(pVal, num)                                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        ((uint32_t *)pVal)[(num) >> 5] &= ~MAKEBIT((num) & 0x1f);                                                      \
    } while (0)

#define GET32FLAG(pVal, num)    (((uint32_t *)pVal)[(num) >> 5] & MAKEBIT((num) & 0x1f))

/**
 * 跟参数添加引号
 * 比如：#define sssss(x) #x
 * string p = sssss(a); 转换为 string p = "a";
 */
// 生成WORD，a为低字节，b为高字节
#define MAKEWORD(a, b)          (((uint16_t)(a) & 0xff) + (((uint16_t)(b) & 0xff) << 8))
// #define MAKEDWORD(a,b,c,d)
// (((uint32_t)MAKEWORD(a,b)&0xffff)+(((uint32_t)MAKEWORD(c,d)&0xffff)<<16))
#define MAKEDWORD(a, b)         (((uint32_t)(a) & 0xffff) + (((uint32_t)(b) & 0xffff) << 16))

#define HIBYTE(uint16_t)        ((uint8_t)(((uint16_t)(uint16_t)) >> 8))
#define LOBYTE(uint16_t)        ((uint8_t)(((uint16_t)(uint16_t)) & 0x00FFU))
#define HIWORD(uint32_t)        ((uint16_t)(((uint32_t)(uint32_t)) >> 16))
#define LOWORD(uint32_t)        ((uint16_t)(((uint32_t)(uint32_t)) & 0x0000FFFFUL))

#define BYTE_TO_WORD(a)         (((a) + 1) >> 1)
#define BYTE_TO_DWORD(a)        (((a) + 3) >> 2)

#define LEN8_TO_SIZE32(a)       (((a) + 3) >> 2)
#define SIZE_32BIT_TO_32BYTE(a) (((a) + 7) >> 3)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
static inline void ptr_write_u16_unaligned(void *dst, uint16_t value);
static inline uint16_t ptr_read_u16_unaligned(const void *src);
static inline void ptr_write_u32_unaligned(void *dst, uint32_t value);
static inline uint32_t ptr_read_u32_unaligned(const void *src);

/**
 * @brief 向任意字节对齐地址写入小端16位数据。
 * @note 使用volatile字节访问，避免-O2将连续写入合并成非对齐半字写入。
 */
static inline void ptr_write_u16_unaligned(void *dst, uint16_t value)
{
    volatile uint8_t *byte_dst = (volatile uint8_t *)dst;

    byte_dst[0] = (uint8_t)(value);
    byte_dst[1] = (uint8_t)(value >> 8U);
}

/**
 * @brief 从任意字节对齐地址读取小端16位数据。
 * @note 使用volatile字节访问，避免-O2生成非对齐LDRH。
 */
static inline uint16_t ptr_read_u16_unaligned(const void *src)
{
    const volatile uint8_t *byte_src = (const volatile uint8_t *)src;

    return ((uint16_t)byte_src[0]) |
           ((uint16_t)byte_src[1] << 8U);
}

/**
 * @brief 向任意字节对齐地址写入小端32位数据。
 * @note 使用volatile字节访问，避免-O2将连续写入合并成STR/STRD。
 */
static inline void ptr_write_u32_unaligned(void *dst, uint32_t value)
{
    volatile uint8_t *byte_dst = (volatile uint8_t *)dst;

    byte_dst[0] = (uint8_t)(value);
    byte_dst[1] = (uint8_t)(value >> 8U);
    byte_dst[2] = (uint8_t)(value >> 16U);
    byte_dst[3] = (uint8_t)(value >> 24U);
}

/**
 * @brief 从任意字节对齐地址读取小端32位数据。
 * @note 使用volatile字节访问，避免-O2生成非对齐LDR/LDRD。
 */
static inline uint32_t ptr_read_u32_unaligned(const void *src)
{
    const volatile uint8_t *byte_src = (const volatile uint8_t *)src;

    return ((uint32_t)byte_src[0]) |
           ((uint32_t)byte_src[1] << 8U) |
           ((uint32_t)byte_src[2] << 16U) |
           ((uint32_t)byte_src[3] << 24U);
}
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _BASEDEFINE_H_ */