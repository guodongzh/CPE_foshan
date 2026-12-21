#ifndef __FUNC_DIO_SUB_PROG_H_
#define __FUNC_DIO_SUB_PROG_H_

// 各告警延时时间定义
#define ALARM_DELAY_LONG_120                 120  // 2分钟后告警，
#define ALARM_DELAY_LONG_145                 145  // 145秒后告警，用于单网断链
#define ALARM_DELAY_LONG_60                  60   // 1分钟后告警，
#define ALARM_DELAY_LONG_51                  51   // 51秒后告警，
#define ALARM_DELAY_MID_31                   31   // 31秒后告警，
#define ALARM_DELAY_MID_30                   30   // 30秒后告警，
#define ALARM_DELAY_SHORT_10                 10   // 10秒后告警，
#define ALARM_DELAY_SHORT_22                 22   // 22秒未收到can网报文
#define ALARM_DELAY_SHORT_5                  5    // 5秒后告警，
#define ALARM_DELAY_LONG_20                  20   // 20s后告警，
#define ALARM_DELAY_LONG_600                 600  // 10分钟后告警，


#define SYSTEM_CORE_CLOCK 800000000  // 系统时钟 800MHz

#define htons_86(x)       (uint16_t)(((((uint16_t)(x)) & 0x00ff) << 8) | ((((uint16_t)(x)) & 0xff00) >> 8))
#define htonl_86(x)                                                                                                                                  \
    (uint32_t)(((((uint32_t)(x)) & 0xff000000) >> 24) | ((((uint32_t)(x)) & 0x00ff0000) >> 8) | ((((uint32_t)(x)) & 0x0000ff00) << 8) |                      \
             ((((uint32_t)(x)) & 0x000000ff) << 24))

uint8_t  sys_CalcCheckSum_8(const uint8_t *dest, uint16_t u16len);
uint32_t sys_CalcCheckSum_32(uint32_t *p_start, uint32_t sum_len);
uint16_t sys_CalcArrayCrc_16_loop(const uint8_t *dest, uint32_t u32len, uint16_t u16crc);
uint16_t sys_CalcArrayCrc_16_Interrupt(const uint8_t *dest, uint32_t u32len, uint16_t u16crc);
uint32_t crcbyTable(uint32_t crc, uint8_t *data, int32_t length);
uint8_t GetByteFrmHex(uint8_t data);
void   delay_us_app(uint32_t xus);
void   delay_ms_app(uint32_t xms);

#endif