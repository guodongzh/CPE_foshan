/*
 *  Copyright (C) 2018-2023 Texas Instruments Incorporated
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * @file    HwiP_armv7r_handlers_nortos.c
 * @brief   ARMv7-R NoRTOS中断分发与四核同步异常现场采集
 * @author  LiuZhiJia
 * @date
 * @version 1.2
 *
 * @details Core0~Core3的Undefined、SVC、Prefetch Abort和Data Abort均在C入口
 *          中采集现场，并写入各自的PRU_ICSSG0 Shared RAM故障槽。
 */

#include <kernel/dpl/HwiP.h>
#include <kernel/dpl/DebugP.h>
#include <kernel/nortos/dpl/HwiP_armv7r_vim.h>
#include <kernel/nortos/dpl/HwiP_armv7r_fault_record.h>
#include <drivers/soc.h>
#include <drivers/hw_include/csl_types.h>
#include <arm_acle.h>
#include <stddef.h>
#include <string.h>

void __attribute__((interrupt("SWI"), section(".text.hwi"))) HwiP_svc_handler(void);

/* compile flag to enable or disable interrupt nesting */
#define HWIP_NESTED_INTERRUPTS_IRQ_ENABLE

/**
 * @brief 应用层异常扩展回调的弱默认实现。
 * @param stackPointer C异常处理函数当前异常模式栈指针。
 * @param exceptionType 异常类型。
 * @param context 框架采集的只读上下文。
 * @param applicationData 应用扩展数据区。
 * @retval 无。
 */
void __attribute__((weak)) HwiP_faultRecordAppCallback(
    uintptr_t stackPointer,
    HwiP_FaultRecordExceptionType exceptionType,
    const HwiP_FaultCallbackContext *context,
    volatile HwiP_FaultRecordAppData *applicationData)
{
    (void)stackPointer;
    (void)exceptionType;
    (void)context;
    (void)applicationData;
}

#if defined(CORE_R5F0) || defined(CORE_R5F1) || \
    defined(CORE_R5F2) || defined(CORE_R5F3)
#define HWIP_FAULT_RECORD_R5_ENABLED
#endif

#if defined(HWIP_FAULT_RECORD_R5_ENABLED)
#define HWIP_FAULT_CPSR_THUMB_MASK       (1u << 5)
#define HWIP_FAULT_CP15                  (15u)
#define HWIP_FAULT_APP_CHECKSUM_SEED     (0x41505043u) /* "APPC" */

_Static_assert(sizeof(uintptr_t) == sizeof(uint32_t), "R5异常记录要求32位指针");
_Static_assert(sizeof(HwiP_FaultRecord) == 252u, "异常记录结构体布局与约定不匹配");
_Static_assert(offsetof(HwiP_FaultRecord, checksum) == 180u, "基础校验和偏移异常");
_Static_assert(offsetof(HwiP_FaultRecord, applicationData) == 184u, "应用扩展区偏移异常");
_Static_assert(sizeof(HwiP_FaultRecord) <= 0x1000u, "R5异常记录超过单核4KB预留槽");

static volatile uint32_t gHwiPFaultCaptureInProgress;

static volatile HwiP_FaultRecord *HwiP_faultRecordStorage(void)
{
#if defined(CORE_R5F0)
    /* Core0使用PRU_ICSSG0 Shared RAM首个4KB记录槽。 */
    return (volatile HwiP_FaultRecord *)(uintptr_t)HWIP_CORE0_PRU_FAULT_RECORD_ADDR;
#elif defined(CORE_R5F1)
    /* Core1使用PRU_ICSSG0 Shared RAM第二个4KB记录槽。 */
    return (volatile HwiP_FaultRecord *)(uintptr_t)HWIP_CORE1_PRU_FAULT_RECORD_ADDR;
#elif defined(CORE_R5F2)
    /* Core2使用PRU_ICSSG0 Shared RAM第三个4KB记录槽。 */
    return (volatile HwiP_FaultRecord *)(uintptr_t)HWIP_CORE2_PRU_FAULT_RECORD_ADDR;
#elif defined(CORE_R5F3)
    /* Core3使用PRU_ICSSG0 Shared RAM第四个4KB记录槽。 */
    return (volatile HwiP_FaultRecord *)(uintptr_t)HWIP_CORE3_PRU_FAULT_RECORD_ADDR;
#else
#error "R5故障留存未配置当前核心的记录地址"
#endif
}

static void HwiP_faultRecordDataSyncBarrier(void)
{
    __dsb(0xFu);
}

/**
 * @brief 异常记录提交后执行当前产品配置对应的复位策略。
 * @retval 不返回。
 *
 * @note 运行于同步异常上下文。仅执行SoC控制MMR寄存器序列，不执行日志、
 *       延时、RTOS锁或动态内存操作；关闭宏后原地等待外部看门狗。
 */
static void __attribute__((noreturn, noinline, section(".text.hwi")))
HwiP_faultRecordResetOrHang(void)
{
    /* 先提交PRU Shared RAM故障记录，再处理热复位启动模式。 */
    HwiP_faultRecordDataSyncBarrier();

    /*
     * 无论当前由软件还是未来由外部RESET_REQZ发起MAIN热复位，都先恢复
     * POR锁存的启动模式，防止SBL为A53设置的eMMC DEVSTAT影响下一次ROM启动。
     */
    SOC_restoreBootModeFromBootCfg();
    HwiP_faultRecordDataSyncBarrier();

#if defined(HWIP_FAULT_USE_SOFTWARE_WARM_RESET)
    /* 当前板卡看门狗连接冷复位，改用MAIN域软件热复位保护PRU Shared RAM。 */
    SOC_generateSwWarmResetMainDomain();
#endif

    /* 软件复位接口异常返回，或关闭软件复位宏时，在此等待外部看门狗。 */
    for (;;)
    {
    }
}

static uint32_t HwiP_faultRecordCalculateChecksum(
    const volatile HwiP_FaultRecord *record)
{
    uint32_t checksum;
    uint32_t index;

    checksum = ((uint32_t)record->version) | ((uint32_t)record->size << 16u);
    checksum ^= record->exceptionType;
    checksum ^= record->coreId;
    checksum ^= record->flags;
    checksum ^= record->spsr;
    checksum ^= record->faultPc;
    checksum ^= record->exceptionLr;
    for (index = 0u; index < 15u; index++)
    {
        checksum ^= record->r[index];
    }
    checksum ^= record->dfsr;
    checksum ^= record->dfar;
    checksum ^= record->ifsr;
    checksum ^= record->ifar;
    checksum ^= record->stackPointer;
    checksum ^= record->stackWordCount;
    for (index = 0u; index < HWIP_FAULT_STACK_WORD_COUNT; index++)
    {
        checksum ^= record->stackWords[index];
    }

    return checksum;
}

/**
 * @brief 在首份基础记录已完整提交时补记嵌套异常标志。
 * @param record 当前核心的故障记录槽。
 * @retval 无。
 *
 * @note 仅更新已经通过魔数、版本、长度、完整标志和校验和检查的记录。
 *       若嵌套发生在首份记录提交之前，则保持记录无效并立即进入复位路径，
 *       避免把半成品误判为有效现场。
 */
static void HwiP_faultRecordMarkNestedIfCommitted(
    volatile HwiP_FaultRecord *record)
{
    if (HwiP_faultRecordIsValidAt(record))
    {
        /* validMagic最后提交，避免热复位后读到校验和更新中的中间状态。 */
        record->validMagic = 0u;
        HwiP_faultRecordDataSyncBarrier();
        record->flags |= HWIP_FAULT_RECORD_FLAG_NESTED;
        record->checksum = HwiP_faultRecordCalculateChecksum(record);
        HwiP_faultRecordDataSyncBarrier();
        record->validMagic = HWIP_FAULT_RECORD_MAGIC;
        HwiP_faultRecordDataSyncBarrier();
    }
}

static uint32_t HwiP_faultRecordCalculateAppChecksum(
    const volatile HwiP_FaultRecordAppData *applicationData)
{
    uint32_t checksum = HWIP_FAULT_APP_CHECKSUM_SEED ^ applicationData->wordCount;
    uint32_t index;

    for (index = 0u; index < applicationData->wordCount; index++)
    {
        checksum ^= applicationData->words[index];
    }

    return checksum;
}

bool HwiP_faultRecordAppDataIsValid(
    const volatile HwiP_FaultRecordAppData *applicationData)
{
    return (applicationData != NULL) &&
           (applicationData->validMagic == HWIP_FAULT_APP_DATA_MAGIC) &&
           (applicationData->wordCount <= HWIP_FAULT_APP_DATA_WORD_COUNT) &&
           (applicationData->checksum ==
            HwiP_faultRecordCalculateAppChecksum(applicationData));
}

bool HwiP_faultRecordIsValidAt(const volatile HwiP_FaultRecord *record)
{
    return (record != NULL) &&
           (record->validMagic == HWIP_FAULT_RECORD_MAGIC) &&
           (record->version == HWIP_FAULT_RECORD_VERSION) &&
           (record->size == sizeof(HwiP_FaultRecord)) &&
           (record->stackWordCount == HWIP_FAULT_STACK_WORD_COUNT) &&
           ((record->flags & HWIP_FAULT_RECORD_FLAG_COMPLETE) != 0u) &&
           (record->checksum == HwiP_faultRecordCalculateChecksum(record));
}

bool HwiP_faultRecordIsValid(void)
{
    return HwiP_faultRecordIsValidAt(HwiP_faultRecordStorage());
}

const volatile HwiP_FaultRecord *HwiP_faultRecordGet(void)
{
    const volatile HwiP_FaultRecord *record = NULL;

    if (HwiP_faultRecordIsValid())
    {
        record = HwiP_faultRecordStorage();
    }

    return record;
}

void HwiP_faultRecordClear(void)
{
    volatile HwiP_FaultRecord *record = HwiP_faultRecordStorage();

    record->validMagic = 0u;
    record->applicationData.validMagic = 0u;
    HwiP_faultRecordDataSyncBarrier();
}

void HwiP_faultRecordPrintAt(const volatile HwiP_FaultRecord *record)
{
    uint32_t index;

    if (!HwiP_faultRecordIsValidAt(record))
    {
        return;
    }

    DebugP_log("\r\n[FAULT_RECORD] valid: core=%u, exception=%u, flags=0x%08X\r\n",
                record->coreId, record->exceptionType, record->flags);
    DebugP_log("[FAULT_RECORD] PC=0x%08X, exceptionLR=0x%08X, SPSR=0x%08X\r\n",
                record->faultPc, record->exceptionLr, record->spsr);
    DebugP_log("[FAULT_RECORD] DFSR=0x%08X, DFAR=0x%08X, IFSR=0x%08X, IFAR=0x%08X\r\n",
                record->dfsr, record->dfar, record->ifsr, record->ifar);
    DebugP_log("[FAULT_RECORD] C-handler SP=0x%08X, stackWords=%u\r\n",
                record->stackPointer, record->stackWordCount);

    if ((record->flags & HWIP_FAULT_RECORD_FLAG_REGISTERS_PARTIAL) != 0u)
    {
        DebugP_log("[FAULT_RECORD] R0-R14 are unavailable in C-only capture mode.\r\n");
    }
    else
    {
        for (index = 0u; index < 15u; index += 3u)
        {
            DebugP_log("[FAULT_RECORD] R%u=0x%08X, R%u=0x%08X, R%u=0x%08X\r\n",
                        index, record->r[index],
                        index + 1u, record->r[index + 1u],
                        index + 2u, record->r[index + 2u]);
        }
    }

    for (index = 0u; index < record->stackWordCount; index += 4u)
    {
        DebugP_log("[FAULT_RECORD] STACK+0x%02X: %08X %08X %08X %08X\r\n",
                   index * (uint32_t)sizeof(uint32_t),
                   record->stackWords[index],
                   record->stackWords[index + 1u],
                   record->stackWords[index + 2u],
                   record->stackWords[index + 3u]);
    }

    if (HwiP_faultRecordAppDataIsValid(&record->applicationData))
    {
        DebugP_log("[FAULT_RECORD] applicationData words=%u\r\n",
                   record->applicationData.wordCount);
        for (index = 0u; index < record->applicationData.wordCount; index++)
        {
            DebugP_log("[FAULT_RECORD] APP[%u]=0x%08X\r\n",
                       index, record->applicationData.words[index]);
        }
    }
}

void HwiP_faultRecordPrint(void)
{
    HwiP_faultRecordPrintAt(HwiP_faultRecordGet());
}

static uint32_t HwiP_faultRecordCalculateFaultPc(
    HwiP_FaultRecordExceptionType exceptionType,
    uint32_t exceptionLr,
    uint32_t spsr)
{
    uint32_t faultPc;

    if (exceptionType == HWIP_FAULT_RECORD_EXCEPTION_DATA_ABORT)
    {
        faultPc = exceptionLr - 8u;
    }
    else if (exceptionType == HWIP_FAULT_RECORD_EXCEPTION_PREFETCH_ABORT)
    {
        faultPc = exceptionLr - 4u;
    }
    else if ((spsr & HWIP_FAULT_CPSR_THUMB_MASK) != 0u)
    {
        faultPc = exceptionLr - 2u;
    }
    else
    {
        faultPc = exceptionLr - 4u;
    }

    return faultPc;
}

/**
 * @brief 在C同步异常上下文采集故障信息并调用应用回调。
 * @param exceptionType 异常类型。
 * @param stackPointer C异常处理函数当前异常模式栈指针。
 * @param exceptionLr 异常模式LR。
 * @param spsr 异常发生前程序状态寄存器。
 * @retval 不返回。
 *
 * @note 本函数不调用日志、锁、延时或动态内存。CP15读取使用ACLE C内建函数；
 *       DFSR/DFAR/IFSR/IFAR定义参见Armv7-R故障状态与故障地址寄存器章节。
 */
void __attribute__((noreturn, noinline, section(".text.hwi")))
HwiP_faultRecordCaptureInC(
    HwiP_FaultRecordExceptionType exceptionType,
    uintptr_t stackPointer,
    uint32_t exceptionLr,
    uint32_t spsr)
{
    volatile HwiP_FaultRecord *record = HwiP_faultRecordStorage();
    const volatile uint32_t *stackSource =
        (const volatile uint32_t *)(uintptr_t)stackPointer;
    HwiP_FaultCallbackContext context;
    uint32_t index;

    if (gHwiPFaultCaptureInProgress != 0u)
    {
        /* 回调等路径再次异常时标记首份已提交记录，避免递归覆盖。 */
        HwiP_faultRecordMarkNestedIfCommitted(record);
        HwiP_faultRecordResetOrHang();
    }
    gHwiPFaultCaptureInProgress = 1u;

    record->validMagic = 0u;
    record->applicationData.validMagic = 0u;
    record->version = HWIP_FAULT_RECORD_VERSION;
    record->size = (uint16_t)sizeof(HwiP_FaultRecord);
    record->exceptionType = (uint32_t)exceptionType;
#if defined(CORE_R5F0)
    record->coreId = 0u;
#elif defined(CORE_R5F1)
    record->coreId = 1u;
#elif defined(CORE_R5F2)
    record->coreId = 2u;
#elif defined(CORE_R5F3)
    record->coreId = 3u;
#else
#error "R5故障留存未配置当前核心编号"
#endif
    record->flags = HWIP_FAULT_RECORD_FLAG_CAPTURED_IN_C |
                    HWIP_FAULT_RECORD_FLAG_REGISTERS_PARTIAL |
                    HWIP_FAULT_RECORD_FLAG_STACK_VALID;
    record->spsr = spsr;
    record->exceptionLr = exceptionLr;
    record->faultPc = HwiP_faultRecordCalculateFaultPc(exceptionType,
                                                        exceptionLr,
                                                        spsr);

    /* 纯C入口无法保证取得异常前R0~R14，必须清零并由flags明确标识为不完整。 */
    for (index = 0u; index < 15u; index++)
    {
        record->r[index] = 0u;
    }

    record->dfsr = __arm_mrc(HWIP_FAULT_CP15, 0, 5, 0, 0);
    record->dfar = __arm_mrc(HWIP_FAULT_CP15, 0, 6, 0, 0);
    record->ifsr = __arm_mrc(HWIP_FAULT_CP15, 0, 5, 0, 1);
    record->ifar = __arm_mrc(HWIP_FAULT_CP15, 0, 6, 0, 2);
    record->stackPointer = (uint32_t)stackPointer;
    record->stackWordCount = HWIP_FAULT_STACK_WORD_COUNT;
    for (index = 0u; index < HWIP_FAULT_STACK_WORD_COUNT; index++)
    {
        record->stackWords[index] = stackSource[index];
    }

    record->applicationData.wordCount = 0u;
    record->applicationData.checksum = 0u;
    for (index = 0u; index < HWIP_FAULT_APP_DATA_WORD_COUNT; index++)
    {
        record->applicationData.words[index] = 0u;
    }

    /* 先提交框架基础记录；即使应用回调再次异常，基础现场仍然有效。 */
    record->flags |= HWIP_FAULT_RECORD_FLAG_COMPLETE;
    record->checksum = HwiP_faultRecordCalculateChecksum(record);
    HwiP_faultRecordDataSyncBarrier();
    record->validMagic = HWIP_FAULT_RECORD_MAGIC;
    HwiP_faultRecordDataSyncBarrier();

    context.coreId = record->coreId;
    context.exceptionType = exceptionType;
    context.stackPointer = stackPointer;
    context.stackWords = record->stackWords;
    context.stackWordCount = record->stackWordCount;
    context.spsr = record->spsr;
    context.faultPc = record->faultPc;
    context.exceptionLr = record->exceptionLr;
    if (exceptionType == HWIP_FAULT_RECORD_EXCEPTION_DATA_ABORT)
    {
        context.faultStatus = record->dfsr;
        context.faultAddress = record->dfar;
    }
    else if (exceptionType == HWIP_FAULT_RECORD_EXCEPTION_PREFETCH_ABORT)
    {
        context.faultStatus = record->ifsr;
        context.faultAddress = record->ifar;
    }
    else
    {
        /* Undefined和SVC没有对应的故障状态/地址寄存器，禁止传递历史Abort值。 */
        context.faultStatus = 0u;
        context.faultAddress = 0u;
    }

    HwiP_faultRecordAppCallback(stackPointer,
                                exceptionType,
                                &context,
                                &record->applicationData);

    if (record->applicationData.wordCount > HWIP_FAULT_APP_DATA_WORD_COUNT)
    {
        record->applicationData.wordCount = HWIP_FAULT_APP_DATA_WORD_COUNT;
    }
    if (record->applicationData.wordCount > 0u)
    {
        record->applicationData.checksum =
            HwiP_faultRecordCalculateAppChecksum(&record->applicationData);
        HwiP_faultRecordDataSyncBarrier();
        record->applicationData.validMagic = HWIP_FAULT_APP_DATA_MAGIC;
        HwiP_faultRecordDataSyncBarrier();
    }

    HwiP_faultRecordResetOrHang();
}
#else
bool HwiP_faultRecordAppDataIsValid(
    const volatile HwiP_FaultRecordAppData *applicationData)
{
    (void)applicationData;
    return false;
}

bool HwiP_faultRecordIsValidAt(const volatile HwiP_FaultRecord *record)
{
    (void)record;
    return false;
}

bool HwiP_faultRecordIsValid(void)
{
    return false;
}

const volatile HwiP_FaultRecord *HwiP_faultRecordGet(void)
{
    return NULL;
}

void HwiP_faultRecordClear(void)
{
}

void HwiP_faultRecordPrint(void)
{
}

void HwiP_faultRecordPrintAt(const volatile HwiP_FaultRecord *record)
{
    (void)record;
}
#endif

/* IRQ handler starts execution in HwiP_irq_handler, defined in HwiP_armv7r_handlers_nortos_asm.S
 * After some initial assembly logic it then branches to this function.
 * After exiting this function it does some more assembly before exiting
 */
void __attribute__((section(".text.hwi"))) HwiP_irq_handler_c(void)
{
    int32_t status;
    uint32_t intNum;

    #ifndef HWIP_VIM_VIC_ENABLE
    volatile uint32_t dummy;

    /* Read to force prioritization logic to take effect, in non-VIC mode */
    dummy = HwiP_getIRQVecAddr();
    #endif

    status = HwiP_getIRQ(&intNum);
    if(status==SystemP_SUCCESS)
    {
        uint32_t isPulse = HwiP_isPulse(intNum);
        HwiP_FxnCallback isr;
        void *args;

        if(isPulse!=0U)
        {
            HwiP_clearInt(intNum);
        }

        isr = gHwiCtrl.isr[intNum];
        args = gHwiCtrl.isrArgs[intNum];

        #ifdef HWIP_NESTED_INTERRUPTS_IRQ_ENABLE
        /* allow nesting of interrupts */
        HwiP_enable();
        #endif

        if(isr!=NULL)
        {
            isr(args);
        }

        /* disallow nesting of interrupts */
        (void) HwiP_disable();

        if(isPulse==0U)
        {
            HwiP_clearInt(intNum);
        }
        HwiP_ackIRQ(intNum);
    }
    else
    {
        /* spurious interrupt */
        gHwiCtrl.spuriousIRQCount++;
        HwiP_ackIRQ(0);
    }
}

void __attribute__((interrupt("FIQ"), section(".text.hwi"))) HwiP_fiq_handler(void)
{
    int32_t status;
    uint32_t intNum;
    volatile uint32_t dummy;

    /* Read to force prioritization logic to take effect */
    dummy = HwiP_getFIQVecAddr();
    (void)dummy;

    status = HwiP_getFIQ(&intNum);
    if(status==SystemP_SUCCESS)
    {
        uint32_t isPulse = HwiP_isPulse(intNum);
        HwiP_FxnCallback isr;
        void *args;

        if(isPulse!=0U)
        {
            HwiP_clearInt(intNum);
        }

        isr = gHwiCtrl.isr[intNum];
        args = gHwiCtrl.isrArgs[intNum];

        #if 0   /* FIQ interrupt nesting not supported */
        /* allow nesting of interrupts */
        HwiP_enableFIQ();
        #endif

        if(isr!=NULL)
        {
            isr(args);
        }

        /* disallow nesting of interrupts */
        (void) HwiP_disableFIQ();

        if(isPulse==0U)
        {
            HwiP_clearInt(intNum);
        }
        HwiP_ackFIQ(intNum);
    }
    else
    {
        /* spurious interrupt */
        gHwiCtrl.spuriousFIQCount++;
        HwiP_ackFIQ(0);
    }
}

void __attribute__((interrupt("UNDEF"), section(".text.hwi"))) HwiP_reserved_handler(void)
{
    volatile uint32_t loop = 1;
    while(loop!=0U)
    {
        ;
    }
}

#if defined(HWIP_FAULT_RECORD_R5_ENABLED)
/**
 * @brief 未定义指令异常C入口。
 * @retval 不返回。
 * @note 运行于UND异常上下文，仅采集异常模式栈和可由C读取的状态。
 */
void __attribute__((interrupt("UNDEF"), section(".text.hwi"))) HwiP_undefined_handler(void)
{
    volatile uint32_t stackMarker = 0u;

    HwiP_faultRecordCaptureInC(
        HWIP_FAULT_RECORD_EXCEPTION_UNDEFINED,
        (uintptr_t)&stackMarker,
        (uint32_t)(uintptr_t)__builtin_return_address(0),
        __arm_rsr("spsr"));
}
#else
void __attribute__((interrupt("UNDEF"), section(".text.hwi"))) HwiP_undefined_handler(void)
{
    volatile uint32_t loop = 1;
    while(loop!=0U)
    {
        ;
    }
}
#endif

#if defined(HWIP_FAULT_RECORD_R5_ENABLED)
/**
 * @brief SVC同步异常C入口。
 * @retval 不返回。
 * @note 当前NoRTOS工程不使用SVC作为正常系统调用，因此进入该向量按故障处理。
 *       若后续引入使用SVC的RTOS或运行库，必须重新区分正常SVC和故障SVC。
 */
void __attribute__((interrupt("SWI"), section(".text.hwi"))) HwiP_svc_handler(void)
{
    volatile uint32_t stackMarker = 0u;

    HwiP_faultRecordCaptureInC(
        HWIP_FAULT_RECORD_EXCEPTION_SVC,
        (uintptr_t)&stackMarker,
        (uint32_t)(uintptr_t)__builtin_return_address(0),
        __arm_rsr("spsr"));
}
#else
void __attribute__((interrupt("SWI"), section(".text.hwi"))) HwiP_svc_handler(void)
{
    volatile uint32_t loop = 1;
    while(loop!=0U)
    {
        ;
    }
}
#endif

#if defined(HWIP_FAULT_RECORD_R5_ENABLED)
/**
 * @brief 预取异常C入口。
 * @retval 不返回。
 * @note 运行于ABT异常上下文，仅采集异常模式栈和可由C读取的状态。
 */
void __attribute__((interrupt("ABORT"), section(".text.hwi"))) HwiP_prefetch_abort_handler(void)
{
    volatile uint32_t stackMarker = 0u;

    HwiP_faultRecordCaptureInC(
        HWIP_FAULT_RECORD_EXCEPTION_PREFETCH_ABORT,
        (uintptr_t)&stackMarker,
        (uint32_t)(uintptr_t)__builtin_return_address(0),
        __arm_rsr("spsr"));
}

/**
 * @brief 数据访问异常C入口。
 * @retval 不返回。
 * @note 直接由异常向量进入ABT C函数，不再使用自定义汇编保存R0~R14。
 */
void __attribute__((interrupt("ABORT"), section(".text.hwi"))) HwiP_data_abort_handler(void)
{
    volatile uint32_t stackMarker = 0u;

    HwiP_faultRecordCaptureInC(
        HWIP_FAULT_RECORD_EXCEPTION_DATA_ABORT,
        (uintptr_t)&stackMarker,
        (uint32_t)(uintptr_t)__builtin_return_address(0),
        __arm_rsr("spsr"));
}
#else
void __attribute__((interrupt("ABORT"), section(".text.hwi"))) HwiP_prefetch_abort_handler(void)
{
    volatile uint32_t loop = 1;
    while(loop!=0U)
    {
        ;
    }
}

void __attribute__((interrupt("ABORT"), section(".text.hwi"),weak)) HwiP_data_abort_handler_c(void)
{
    volatile uint32_t loop = 1;
    while(loop!=0U)
    {
        ;
    }
}
#endif
