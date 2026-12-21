/**
 * @file    fault_injection_test.c
 * @brief   Core1故障留存单次自测实现
 * @author  LiuZhiJia
 * @date
 * @version 2.0
 *
 * @details 仅在编译宏显式开启时，上电延时后从具名函数读取非法地址，
 *          用于验证Data Abort记录、软件MAIN热复位和跨热复位留存链路。
 */

#include "fault_injection_test.h"

#include <stdbool.h>
#include <kernel/dpl/DebugP.h>

#if (FAULT_RETENTION_SELF_TEST_ENABLE != 0U) && \
    (FAULT_RETENTION_SELF_TEST_ENABLE != 1U)
#error "FAULT_RETENTION_SELF_TEST_ENABLE must be 0U or 1U"
#endif

void __attribute__((noinline, used)) FaultRetentionSelfTest_triggerDataAbort(void)
{
    volatile const uint32_t *invalidAddress =
        (volatile const uint32_t *)(uintptr_t)
            FAULT_RETENTION_SELF_TEST_INVALID_ADDRESS;
    volatile uint32_t value;

    /* 故意读取未映射地址，仅用于验证Data Abort故障留存路径。 */
    value = *invalidAddress;
    (void)value;

    for (;;)
    {
    }
}

void FaultRetentionSelfTest_run1s(void)
{
    static uint32_t elapsedSeconds;
    static bool triggered;

    if (!triggered)
    {
        elapsedSeconds++;
        if (elapsedSeconds >= FAULT_RETENTION_SELF_TEST_DELAY_SECONDS)
        {
            triggered = true;
            DebugP_log("[FAULT_RETENTION][SELF_TEST] Trigger Core1 Data Abort "
                       "at 0x%08X.\r\n",
                       (uint32_t)FAULT_RETENTION_SELF_TEST_INVALID_ADDRESS);
            FaultRetentionSelfTest_triggerDataAbort();
        }
    }
}
