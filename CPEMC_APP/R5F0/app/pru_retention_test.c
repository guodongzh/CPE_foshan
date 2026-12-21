/**
 * @file    pru_retention_test.c
 * @brief   R5异常现场热复位留存初始化实现
 * @author  LiuZhiJia
 * @date
 * @version 2.1
 *
 * @details Core0通过SoC全局地址访问PRU_ICSSG0 Shared RAM，读取并清除
 *          Core0~Core3上一轮故障记录，然后由R5直接预置RESET_ISO_ACK。
 *          PRU0始终保持停止，不装载固件、不写IRAM。
 */

#include "pru_retention_test.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <kernel/dpl/DebugP.h>
#include <kernel/nortos/dpl/HwiP_armv7r_fault_record.h>
#include <drivers/soc.h>
#include <drivers/pruicss.h>
#include <drivers/hw_include/cslr.h>
#include <drivers/hw_include/am64x_am243x/cslr_psc.h>
#include <drivers/hw_include/am64x_am243x/csl_soc_psc.h>
#include <drivers/hw_include/am64x_am243x/cslr_soc_baseaddress.h>
#include <drivers/pruicss/g_v0/cslr_icss_g.h>

/* PRU_ICSSG0 Shared RAM为64KB，从首地址开始按核顺序划分四个4KB现场槽。 */
#define FAULT_RETENTION_CORE0_RECORD_ADDR       (HWIP_CORE0_PRU_FAULT_RECORD_ADDR)
#define FAULT_RETENTION_CORE1_RECORD_ADDR       (HWIP_CORE1_PRU_FAULT_RECORD_ADDR)
#define FAULT_RETENTION_CORE2_RECORD_ADDR       (HWIP_CORE2_PRU_FAULT_RECORD_ADDR)
#define FAULT_RETENTION_CORE3_RECORD_ADDR       (HWIP_CORE3_PRU_FAULT_RECORD_ADDR)
#define FAULT_RETENTION_RECORD_SLOT_SIZE        (0x1000U)
#define FAULT_RETENTION_R5_CORE_COUNT            (4U)
#define FAULT_RETENTION_REQ_CLEAR_WAIT_LOOPS    (10000U)

static const uintptr_t gFaultRetentionRecordAddress[FAULT_RETENTION_R5_CORE_COUNT] =
{
    FAULT_RETENTION_CORE0_RECORD_ADDR,
    FAULT_RETENTION_CORE1_RECORD_ADDR,
    FAULT_RETENTION_CORE2_RECORD_ADDR,
    FAULT_RETENTION_CORE3_RECORD_ADDR
};

/*
 * AM64x TRM PRU_ICSSG Reset Isolation：RSTISO_REG bit0为RESET_ISO_REQ（R/W1C），
 * bit1为RESET_ISO_ACK（写专用），bit2为RESET_EDGE。
 */
#define FAULT_RETENTION_RSTISO_REG_ADDR         \
    (CSL_PRU_ICSSG0_PR1_CFG_SLV_BASE + CSL_ICSSCFG_RESET_ISO_REG)
#define FAULT_RETENTION_RSTISO_REQ_MASK         \
    (CSL_ICSSCFG_RESET_ISO_REG_RESET_ISO_REQ_MASK)
#define FAULT_RETENTION_RSTISO_ACK_MASK         \
    (CSL_ICSSCFG_RESET_ISO_REG_RESET_ISO_ACK_MASK)
#define FAULT_RETENTION_RSTISO_EDGE_MASK        \
    (CSL_ICSSCFG_RESET_ISO_REG_RESET_ISO_EDGE_MASK)

/*
 * 当前工程未生成公共gPruIcssConfig，构造私有句柄仅用于停止PRU0并回读控制位；
 * 不对PRU0执行reset/enable，不访问PRU IRAM。
 */
extern PRUICSS_HwAttrs gPruIcssHwAttrs_ICSSG0;
static PRUICSS_Object gFaultRetentionPruObject;
static PRUICSS_Config gFaultRetentionPruConfig =
{
    &gFaultRetentionPruObject,
    &gPruIcssHwAttrs_ICSSG0
};

_Static_assert(sizeof(HwiP_FaultRecord) <= FAULT_RETENTION_RECORD_SLOT_SIZE,
               "R5异常记录超过PRU Shared RAM预留槽");
_Static_assert(FAULT_RETENTION_CORE0_RECORD_ADDR ==
               (CSL_PRU_ICSSG0_RAM_SLV_RAM_BASE + 0x0000U),
               "Core0异常记录地址与PRU Shared RAM布局不一致");
_Static_assert(FAULT_RETENTION_CORE1_RECORD_ADDR ==
               (CSL_PRU_ICSSG0_RAM_SLV_RAM_BASE + 0x1000U),
               "Core1异常记录地址与PRU Shared RAM布局不一致");
_Static_assert(FAULT_RETENTION_CORE2_RECORD_ADDR ==
               (CSL_PRU_ICSSG0_RAM_SLV_RAM_BASE + 0x2000U),
               "Core2异常记录地址与PRU Shared RAM布局不一致");
_Static_assert(FAULT_RETENTION_CORE3_RECORD_ADDR ==
               (CSL_PRU_ICSSG0_RAM_SLV_RAM_BASE + 0x3000U),
               "Core3异常记录地址与PRU Shared RAM布局不一致");

static void FaultRetention_dataSyncBarrier(void)
{
#if defined(__ARM_ARCH_7R__)
    __asm__ __volatile__("dsb sy" : : : "memory");
#endif
}

/**
 * @brief 打印PRU_ICSSG0对应PSC模块和电源域状态。
 * @param phase 当前采样阶段说明字符串。
 * @retval 无。
 *
 * @note AM6442 MAIN PSC0中PRU_ICSSG0对应PD6/LPSC30；MDCTL30 bit12为
 *       RESETISO，bits4:0为NEXT，定义见AM64x TRM PSC Module Control章节。
 */
static void FaultRetention_printPscState(const char *phase)
{
    uint32_t mdctlAddr = CSL_PSC0_BASE + CSL_PSC_MDCTL(CSL_MAIN_LPSC_ICSSG_0);
    uint32_t mdstatAddr = CSL_PSC0_BASE + CSL_PSC_MDSTAT(CSL_MAIN_LPSC_ICSSG_0);
    uint32_t pdctlAddr = CSL_PSC0_BASE + CSL_PSC_PDCTL(CSL_MAIN_PD_ICSSG_0);
    uint32_t pdstatAddr = CSL_PSC0_BASE + CSL_PSC_PDSTAT(CSL_MAIN_PD_ICSSG_0);
    uint32_t mdctl = CSL_REG32_RD(mdctlAddr);
    uint32_t mdstat = CSL_REG32_RD(mdstatAddr);

    DebugP_log("[FAULT_RETENTION][PSC] %s: MDCTL30=0x%08X, RSTISO=%u, NEXT=%u; "
               "MDSTAT30=0x%08X, STATE=%u\r\n",
               phase,
               mdctl,
               ((mdctl & CSL_PSC_MDCTL_RSTISO_MASK) != 0U) ? 1U : 0U,
               (mdctl & CSL_PSC_MDCTL_NEXT_MASK) >> CSL_PSC_MDCTL_NEXT_SHIFT,
               mdstat,
               (mdstat & CSL_PSC_MDSTAT_STATE_MASK) >> CSL_PSC_MDSTAT_STATE_SHIFT);
    DebugP_log("[FAULT_RETENTION][PSC] PDCTL6=0x%08X, PDSTAT6=0x%08X\r\n",
               CSL_REG32_RD(pdctlAddr),
               CSL_REG32_RD(pdstatAddr));
}

/**
 * @brief 置位PRU_ICSSG0对应PSC模块的热复位隔离位并验证回读。
 * @retval true MDCTL30.RESETISO已为1。
 * @retval false 写入后回读仍为0。
 *
 * @note 当前板卡DMSC 9.0.7实测虽接受TISCI DEVICE_RESET_ISO请求，但
 *       MDCTL30[12]未自动置位，因此保留R5直接RMW。寄存器定义见AM64x TRM
 *       14.2.2.2.2.21，复位隔离时序见5.3.4.2；只能在正常启动上下文调用。
 */
static bool FaultRetention_enablePscResetIsolation(void)
{
    uint32_t mdctlAddr = CSL_PSC0_BASE + CSL_PSC_MDCTL(CSL_MAIN_LPSC_ICSSG_0);
    uint32_t mdctl = CSL_REG32_RD(mdctlAddr);

    if ((mdctl & CSL_PSC_MDCTL_RSTISO_MASK) == 0U)
    {
        CSL_REG32_WR(mdctlAddr, mdctl | CSL_PSC_MDCTL_RSTISO_MASK);
        FaultRetention_dataSyncBarrier();
        mdctl = CSL_REG32_RD(mdctlAddr);
    }

    if ((mdctl & CSL_PSC_MDCTL_RSTISO_MASK) == 0U)
    {
        DebugP_log("[FAULT_RETENTION][FAIL] PSC0_MDCTL30.RESETISO enable failed.\r\n");
        return false;
    }

    DebugP_log("[FAULT_RETENTION][PASS] PSC0_MDCTL30.RESETISO=1.\r\n");
    return true;
}

/**
 * @brief 开启PRU_ICSSG0模块并请求热复位隔离属性。
 * @retval true 模块为ON且PSC RESETISO已置位。
 * @retval false Sciclient请求或寄存器验证失败。
 */
static bool FaultRetention_enableModuleResetIsolation(void)
{
    uint32_t moduleState = TISCI_MSG_VALUE_DEVICE_HW_STATE_TRANS;
    uint32_t resetState = 0U;
    uint32_t contextLossState = 0U;
    int32_t status;

    status = Sciclient_pmGetModuleState(TISCI_DEV_PRU_ICSSG0,
                                        &moduleState,
                                        &resetState,
                                        &contextLossState,
                                        SystemP_WAIT_FOREVER);
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("[FAULT_RETENTION][FAIL] Get PRU_ICSSG0 state failed, status=%d.\r\n",
                   status);
        return false;
    }

    DebugP_log("[FAULT_RETENTION] PRU_ICSSG0 before: state=%u, reset=0x%X, "
               "contextLoss=%u.\r\n",
               moduleState,
               resetState,
               contextLossState);
    FaultRetention_printPscState("before configure");

    /*
     * TISCI SET_DEVICE携带DEVICE_RESET_ISO请求复位隔离；AOP保持模块上电。
     * 随后的reset mask=0仅释放模块复位，不产生一次新的模块复位。
     */
    status = Sciclient_pmSetModuleState(TISCI_DEV_PRU_ICSSG0,
                                        TISCI_MSG_VALUE_DEVICE_SW_STATE_ON,
                                        (TISCI_MSG_FLAG_AOP |
                                         TISCI_MSG_FLAG_DEVICE_RESET_ISO),
                                        SystemP_WAIT_FOREVER);
    if (status == SystemP_SUCCESS)
    {
        status = Sciclient_pmSetModuleRst(TISCI_DEV_PRU_ICSSG0,
                                          0U,
                                          SystemP_WAIT_FOREVER);
    }
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("[FAULT_RETENTION][FAIL] Configure PRU reset isolation failed, "
                   "status=%d.\r\n",
                   status);
        return false;
    }

    if (!FaultRetention_enablePscResetIsolation())
    {
        return false;
    }

    status = Sciclient_pmGetModuleState(TISCI_DEV_PRU_ICSSG0,
                                        &moduleState,
                                        &resetState,
                                        &contextLossState,
                                        SystemP_WAIT_FOREVER);
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("[FAULT_RETENTION][FAIL] Verify PRU_ICSSG0 state failed, status=%d.\r\n",
                   status);
        return false;
    }

    FaultRetention_printPscState("after configure");
    DebugP_log("[FAULT_RETENTION] PRU_ICSSG0 after: state=%u, reset=0x%X, "
               "contextLoss=%u.\r\n",
               moduleState,
               resetState,
               contextLossState);
    return (moduleState == TISCI_MSG_VALUE_DEVICE_HW_STATE_ON);
}

/**
 * @brief 确保PRU0执行核停止，防止旧固件干扰R5直接ACK路径。
 * @retval true PRU0 PDSP_ENABLE为0。
 * @retval false PRU0仍在运行或驱动操作失败。
 *
 * @note 只清除PRU0控制寄存器PDSP_ENABLE位，不写IRAM、不复位、不启动PRU0；
 *       位定义见AM64x TRM PR1_PDSP0_IRAM_CONTROL章节。
 */
static bool FaultRetention_keepPru0Disabled(void)
{
    PRUICSS_Handle handle = &gFaultRetentionPruConfig;
    uint32_t controlAddr = (uint32_t)gPruIcssHwAttrs_ICSSG0.pru0CtrlRegBase +
                           CSL_ICSS_G_PR1_PDSP0_IRAM_CONTROL;
    uint32_t control;
    int32_t status = PRUICSS_disableCore(handle, PRUICSS_PRU0);

    control = CSL_REG32_RD(controlAddr);
    DebugP_log("[FAULT_RETENTION] PRU0_CONTROL=0x%08X, PDSP_ENABLE=%u.\r\n",
               control,
               ((control & CSL_ICSS_G_PR1_PDSP0_IRAM_CONTROL_PDSP_ENABLE_MASK) != 0U) ?
                   1U : 0U);

    return (status == SystemP_SUCCESS) &&
           ((control & CSL_ICSS_G_PR1_PDSP0_IRAM_CONTROL_PDSP_ENABLE_MASK) == 0U);
}

static void FaultRetention_printResetIsolationRegister(void)
{
    uint32_t value = CSL_REG32_RD(FAULT_RETENTION_RSTISO_REG_ADDR);

    DebugP_log("[FAULT_RETENTION] ICSSG0_RSTISO_REG(0x%08X)=0x%08X, "
               "REQ=%u, ACK(read)=%u, EDGE=%u.\r\n",
               (uint32_t)FAULT_RETENTION_RSTISO_REG_ADDR,
               value,
               ((value & FAULT_RETENTION_RSTISO_REQ_MASK) != 0U) ? 1U : 0U,
               ((value & FAULT_RETENTION_RSTISO_ACK_MASK) != 0U) ? 1U : 0U,
               ((value & FAULT_RETENTION_RSTISO_EDGE_MASK) != 0U) ? 1U : 0U);
}

static void FaultRetention_clearRecord(volatile HwiP_FaultRecord *record)
{
    record->validMagic = 0U;
    record->applicationData.validMagic = 0U;
    FaultRetention_dataSyncBarrier();
}

/**
 * @brief 打印并消费Core0~Core3上一轮留存记录。
 * @retval 无。
 *
 * @note 打印后清除魔数，确保后续启动不会把同一条旧记录重复报告为新故障。
 */
static void FaultRetention_readAndClearRecords(uint32_t coreId)
{
    bool anyValid = false;
    bool anyNonzeroMagic = false;

    if (coreId >= FAULT_RETENTION_R5_CORE_COUNT)
    {
        return;
    }

    volatile HwiP_FaultRecord *record =
        (volatile HwiP_FaultRecord *)gFaultRetentionRecordAddress[coreId];
    uint32_t validMagic = record->validMagic;
    bool structurallyValid = HwiP_faultRecordIsValidAt(record);

    if (structurallyValid && (record->coreId == coreId))
    {
        anyValid = true;
        DebugP_log("[FAULT_RETENTION] Core%u retained fault record:\r\n", coreId);
        HwiP_faultRecordPrintAt(record);
    }
    else if (validMagic != 0U)
    {
        anyNonzeroMagic = true;
        if (structurallyValid)
        {
            DebugP_log("[FAULT_RETENTION][WARN] Core%u slot contains Core%u record.\r\n",
                       coreId,
                       record->coreId);
        }
        else
        {
            DebugP_log("[FAULT_RETENTION][WARN] Core%u record is incomplete or damaged, "
                       "magic=0x%08X.\r\n",
                       coreId,
                       validMagic);
        }
    }

    FaultRetention_clearRecord(record);


    if (!anyValid && !anyNonzeroMagic)
    {
        DebugP_log("[FAULT_RETENTION] No retained R5 fault record.\r\n");
    }
}

/**
 * @brief Core0直接预置一次ICSSG RESET_ISO_ACK。
 * @retval true 旧REQ已清除且ACK写入动作已执行。
 * @retval false PRU0未停止或旧REQ无法清除。
 *
 * @note RSTISO_REG[0]为R/W1C，若上一轮REQ仍锁存则只写bit0清除；随后
 *       单独写bit1预置ACK，禁止把寄存器读值原样回写。ACK为写专用位，
 *       读回为0并不表示写入失败，最终以热复位后故障记录仍有效为判据。
 */
static bool FaultRetention_armR5DirectAck(void)
{
    uint32_t resetIso;
    uint32_t loop;

    if (!FaultRetention_keepPru0Disabled())
    {
        DebugP_log("[FAULT_RETENTION][FAIL] PRU0 could not be stopped.\r\n");
        return false;
    }

    resetIso = CSL_REG32_RD(FAULT_RETENTION_RSTISO_REG_ADDR);
    if ((resetIso & FAULT_RETENTION_RSTISO_REQ_MASK) != 0U)
    {
        /* RSTISO_REG[0] RESET_ISO_REQ为R/W1C，只写bit0清除上一轮请求。 */
        CSL_REG32_WR(FAULT_RETENTION_RSTISO_REG_ADDR,
                     FAULT_RETENTION_RSTISO_REQ_MASK);
        FaultRetention_dataSyncBarrier();

        for (loop = 0U; loop < FAULT_RETENTION_REQ_CLEAR_WAIT_LOOPS; loop++)
        {
            resetIso = CSL_REG32_RD(FAULT_RETENTION_RSTISO_REG_ADDR);
            if ((resetIso & FAULT_RETENTION_RSTISO_REQ_MASK) == 0U)
            {
                break;
            }
        }

        if ((resetIso & FAULT_RETENTION_RSTISO_REQ_MASK) != 0U)
        {
            DebugP_log("[FAULT_RETENTION][FAIL] RESET_ISO_REQ clear timeout, "
                       "value=0x%08X.\r\n",
                       resetIso);
            return false;
        }
    }

    /* RSTISO_REG[1] RESET_ISO_ACK为写专用位；Core0上电后只写一次。 */
    CSL_REG32_WR(FAULT_RETENTION_RSTISO_REG_ADDR,
                 FAULT_RETENTION_RSTISO_ACK_MASK);
    FaultRetention_dataSyncBarrier();

    DebugP_log("[FAULT_RETENTION][PASS] R5 direct RESET_ISO_ACK armed; "
               "PRU0 firmware is not used.\r\n");
    return true;
}

void FaultRetention_init(void)
{
    uint32_t mainResetCause = SOC_getWarmResetCauseMainDomain();
    uint32_t mcuResetCause = SOC_getWarmResetCauseMcuDomain();

    DebugP_log("[FAULT_RETENTION] reset cause: MAIN=0x%08X, MCU=0x%08X.\r\n",
               mainResetCause,
               mcuResetCause);

#if defined(HWIP_FAULT_USE_SOFTWARE_WARM_RESET)
    DebugP_log("[FAULT_RETENTION] reset policy: software MAIN warm reset "
               "after fault capture.\r\n");
#else
    DebugP_log("[FAULT_RETENTION] reset policy: wait for external watchdog "
               "RESET_REQZ after fault capture.\r\n");
#endif

    if (!FaultRetention_enableModuleResetIsolation())
    {
        DebugP_log("[FAULT_RETENTION][FAIL] Fault retention is not armed.\r\n");
        return;
    }

    FaultRetention_printResetIsolationRegister();
    FaultRetention_readAndClearRecords(0);

    if (!FaultRetention_armR5DirectAck())
    {
        DebugP_log("[FAULT_RETENTION][FAIL] Fault retention is not armed.\r\n");
        return;
    }

    DebugP_log("[FAULT_RETENTION][READY] Core0=0x%08X, Core1=0x%08X, "
               "Core2=0x%08X, Core3=0x%08X.\r\n",
               (uint32_t)FAULT_RETENTION_CORE0_RECORD_ADDR,
               (uint32_t)FAULT_RETENTION_CORE1_RECORD_ADDR,
               (uint32_t)FAULT_RETENTION_CORE2_RECORD_ADDR,
               (uint32_t)FAULT_RETENTION_CORE3_RECORD_ADDR);
}
