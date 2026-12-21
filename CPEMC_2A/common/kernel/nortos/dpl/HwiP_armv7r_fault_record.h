/**
 * @file    HwiP_armv7r_fault_record.h
 * @brief   ARMv7-R同步异常现场保留接口
 * @author  LiuZhiJia
 * @date
 * @version 1.2
 *
 * @details Core0~Core3异常现场分别保存在PRU_ICSSG0 Shared RAM的独立区域，
 *          用于跨MAIN域热复位留存。异常信息由C处理函数采集，应用层可通过
 *          弱回调向记录内的applicationData区域补充业务数据。
 */
#ifndef HWIP_ARMV7R_FAULT_RECORD_H
#define HWIP_ARMV7R_FAULT_RECORD_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HWIP_FAULT_RECORD_MAGIC             (0x544C5246u) /* "FRLT"，有效故障记录 */
#define HWIP_FAULT_RECORD_VERSION           (3u)
#define HWIP_FAULT_APP_DATA_MAGIC           (0x44505041u) /* "APPD"，应用扩展数据 */
#define HWIP_FAULT_STACK_WORD_COUNT         (16u)
#define HWIP_FAULT_APP_DATA_WORD_COUNT      (14u)
/* PRU_ICSSG0 Shared RAM首地址为0x30010000，按Core0~Core3顺序各预留4KB。 */
#define HWIP_CORE0_PRU_FAULT_RECORD_ADDR    (0x30010000u)
#define HWIP_CORE1_PRU_FAULT_RECORD_ADDR    (0x30011000u)
#define HWIP_CORE2_PRU_FAULT_RECORD_ADDR    (0x30012000u)
#define HWIP_CORE3_PRU_FAULT_RECORD_ADDR    (0x30013000u)

/*
 * 当前CPE板卡的外部看门狗仍连接冷复位输入。为避免冷复位清除PRU Shared RAM，
 * 异常现场提交完成后由故障核主动触发MAIN域软件热复位。硬件改版为RESET_REQZ
 * 热复位后，注释掉下行宏即可改为异常核挂起并等待外部看门狗复位。
 */
#define HWIP_FAULT_USE_SOFTWARE_WARM_RESET

typedef enum HwiP_FaultRecordExceptionType_e
{
    HWIP_FAULT_RECORD_EXCEPTION_UNDEFINED      = 1u,
    HWIP_FAULT_RECORD_EXCEPTION_PREFETCH_ABORT = 2u,
    HWIP_FAULT_RECORD_EXCEPTION_DATA_ABORT     = 3u,
    HWIP_FAULT_RECORD_EXCEPTION_SVC            = 4u,
    HWIP_FAULT_RECORD_EXCEPTION_LOGIC          = 5u,
} HwiP_FaultRecordExceptionType;

typedef enum HwiP_FaultRecordFlags_e
{
    HWIP_FAULT_RECORD_FLAG_COMPLETE          = (1u << 0),
    HWIP_FAULT_RECORD_FLAG_NESTED            = (1u << 1),
    HWIP_FAULT_RECORD_FLAG_CAPTURED_IN_C      = (1u << 2),
    HWIP_FAULT_RECORD_FLAG_REGISTERS_PARTIAL  = (1u << 3),
    HWIP_FAULT_RECORD_FLAG_STACK_VALID        = (1u << 4),
} HwiP_FaultRecordFlags;

/**
 * @brief 应用层可写入的故障扩展数据。
 * @details 回调只填写wordCount和words；validMagic与checksum由框架在回调返回后提交。
 */
typedef struct HwiP_FaultRecordAppData_s
{
    uint32_t validMagic;
    uint32_t wordCount;
    uint32_t words[HWIP_FAULT_APP_DATA_WORD_COUNT];
    uint32_t checksum;
} HwiP_FaultRecordAppData;

/**
 * @brief C异常处理函数可可靠取得的上下文。
 * @details stackPointer指向C异常处理函数当前异常模式栈，不等同于异常发生前任务栈；
 *          stackWords指向已复制到PRU Shared RAM中的栈快照。
 */
typedef struct HwiP_FaultCallbackContext_s
{
    uint32_t coreId;
    HwiP_FaultRecordExceptionType exceptionType;
    uintptr_t stackPointer;
    const volatile uint32_t *stackWords;
    uint32_t stackWordCount;
    uint32_t spsr;
    uint32_t faultPc;
    uint32_t exceptionLr;
    uint32_t faultStatus;
    uint32_t faultAddress;
} HwiP_FaultCallbackContext;

/**
 * @brief 同步异常时由C处理函数写入的留存记录。
 * @details validMagic在基础字段、栈快照和checksum写完后最后提交。由于不再使用
 *          汇编保存入口现场，r[0]~r[14]保留为0，并通过REGISTERS_PARTIAL标志说明。
 */
typedef struct HwiP_FaultRecord_s
{
    uint32_t validMagic;
    uint16_t version;
    uint16_t size;
    uint32_t exceptionType;
    uint32_t coreId;
    uint32_t flags;
    uint32_t spsr;
    uint32_t faultPc;
    uint32_t exceptionLr;
    uint32_t r[15];
    uint32_t dfsr;
    uint32_t dfar;
    uint32_t ifsr;
    uint32_t ifar;
    uint32_t stackPointer;
    uint32_t stackWordCount;
    uint32_t stackWords[HWIP_FAULT_STACK_WORD_COUNT];
    uint32_t checksum;
    HwiP_FaultRecordAppData applicationData;
} HwiP_FaultRecord;

void HwiP_faultRecordCaptureInC(
    HwiP_FaultRecordExceptionType exceptionType,
    uintptr_t stackPointer,
    uint32_t exceptionLr,
    uint32_t spsr);

/**
 * @brief 应用层同步异常扩展数据回调。
 * @param stackPointer C异常处理函数当前异常模式栈指针。
 * @param exceptionType 异常类型，见HwiP_FaultRecordExceptionType。
 * @param context 框架已采集的只读异常上下文。
 * @param applicationData 记录内的应用扩展区；应用只填写wordCount和words。
 * @retval 无。
 *
 * @note 框架提供弱默认空实现，应用层可定义同名强符号覆盖。该函数运行于同步异常
 *       上下文，禁止printf、阻塞、加锁、动态内存分配以及任何可能再次触发异常的访问。
 */
void HwiP_faultRecordAppCallback(
    uintptr_t stackPointer,
    HwiP_FaultRecordExceptionType exceptionType,
    const HwiP_FaultCallbackContext *context,
    volatile HwiP_FaultRecordAppData *applicationData);

/**
 * @brief 校验应用层故障扩展数据。
 * @param applicationData 待校验的应用扩展数据。
 * @retval true 魔数、长度和扩展区校验和均有效。
 * @retval false 扩展区未提交或内容损坏。
 */
bool HwiP_faultRecordAppDataIsValid(
    const volatile HwiP_FaultRecordAppData *applicationData);

/**
 * @brief 校验指定地址处的异常记录。
 * @param record 待校验的异常记录地址。
 * @retval true  魔数、版本、长度、完整标志和校验和均有效。
 * @retval false 记录为空、不完整或已损坏。
 */
bool HwiP_faultRecordIsValidAt(const volatile HwiP_FaultRecord *record);

/**
 * @brief 判断本核PRU Shared RAM中的异常记录是否完整有效。
 * @retval true  存在当前版本的有效记录。
 * @retval false 无记录、记录不完整或当前核心未启用该功能。
 */
bool HwiP_faultRecordIsValid(void);

/**
 * @brief 获取本核最近一次同步异常记录。
 * @retval 非NULL 只读的异常记录地址。
 * @retval NULL    无有效记录。
 */
const volatile HwiP_FaultRecord *HwiP_faultRecordGet(void);

/**
 * @brief 显式清除本核异常记录。
 * @details 仅在正常运行上下文调用，禁止在异常入口或ISR中调用。
 * @retval 无。
 */
void HwiP_faultRecordClear(void);

/**
 * @brief 通过已初始化的DebugP串口打印本核最近一次异常现场。
 * @details 仅在正常任务上下文调用；存在有效记录时打印，打印后不清除记录。
 * @retval 无。
 */
void HwiP_faultRecordPrint(void);

/**
 * @brief 打印指定地址处的异常现场。
 * @param record 待打印的异常记录地址。
 * @retval 无。
 *
 * @note 仅在正常任务上下文且DebugP串口初始化完成后调用。
 */
void HwiP_faultRecordPrintAt(const volatile HwiP_FaultRecord *record);

#ifdef __cplusplus
}
#endif

#endif /* HWIP_ARMV7R_FAULT_RECORD_H */
