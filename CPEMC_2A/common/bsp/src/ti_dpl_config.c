/******************************************************************************
*@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
*@file       ti_dpl_config.c
*@author     wenjunf
*@date       2025.08.18
*@brief      dpl初始化
*@par        History
*Date        Version   Author     Description
*2025.08.18  1.0       wenjunf    初始版本
******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "ti_dpl_config.h"
#include "CacheP.h"
#include "platform.h"
#include "file_system.h"
#include "ipc_data_drv.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/* ----------- HwiP ----------- */
HwiP_Config gHwiConfig = {
    .intcBaseAddr = 0x2FFF0000u,
};

/* ----------- 1ms-Tick-ClockP ----------- */
ClockP_Config gClockConfig = {
#ifdef CORE_R5F0
    .timerBaseAddr       = TIMER8_BASE_ADDR,
    .timerHwiIntNum      = 160,
#endif  /* #ifdef CORE_R5F0 */
#ifdef CORE_R5F1
    .timerBaseAddr       = TIMER9_BASE_ADDR,
    .timerHwiIntNum      = 161,
#endif  /* #ifdef CORE_R5F1 */
#ifdef CORE_R5F2
    .timerBaseAddr       = TIMER10_BASE_ADDR,
    .timerHwiIntNum      = 162,
#endif  /* #ifdef CORE_R5F2 */
#ifdef CORE_R5F3
    .timerBaseAddr       = TIMER11_BASE_ADDR,
    .timerHwiIntNum      = 163,
#endif  /* #ifdef CORE_R5F3 */
    .timerInputClkHz     = 25000000,
    .timerInputPreScaler = 1,
    .usecPerTick         = 1000,
};

/* Shared memory log base address, logs of each CPUs are put one after other in the below region.
 *
 * IMPORTANT: Make sure of below,
 * - The section defined below should be placed at the exact same location in memory for all the CPUs
 * - The memory should be marked as non-cached for all the CPUs
 * - The section should be marked as NOLOAD in all the CPUs linker command file
 */
char gDebugMemLog[DebugP_MEM_LOG_SIZE] __attribute__((section(".bss.debug_mem_trace_buf"), aligned(128)));
uint32_t gDebugMemLogSize = DebugP_MEM_LOG_SIZE;

/* 共享内存打印的内存区域 */
DebugP_ShmLog gDebugShmLog[CSL_CORE_ID_MAX] __attribute__((aligned(128), section(".bss.log_shared_mem")));

// 主控软件版本号
SoftVerInfo_t gSoftVerInfo = {0};
SoftVerInfo_t gSoftVerInfo_shm __attribute__((aligned(128), section(".bss.softver_shared_mem"), used));
const char MAINCTRL_CORE0_PROG_VER_ASC_R0[32] = "D";			        // 主控R0核非标版本
const char MAINCTRL_CORE1_PROG_VER_ASC_R1[32] = "D";			        // 主控R1核非标版本
const char MAINCTRL_CORE2_PROG_VER_ASC_R2[32] = "D";			        // 主控R2核非标版本
const char MAINCTRL_CORE3_PROG_VER_ASC_R3[32] = "D";			        // 主控R3核非标版本
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void load_image_and_cfg_crc(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
#ifdef CORE_R5F0
void putchar_(char character)
{
    /* Output to CCS console */
//        putchar(character);
    /* Output to UART console */
    DebugP_uartLogWriterPutChar(character);
    /* Output to shared memory */
    //    DebugP_shmLogWriterPutChar(character);
}
#endif  /* #ifdef CORE_R5F0 */
#ifdef CORE_R5F1
void putchar_(char character)
{
    /* Output to CCS console */
    //    putchar(character);
    /* Output to UART console */
    DebugP_uartLogWriterPutChar(character);
    /* Output to shared memory */
    //    DebugP_shmLogWriterPutChar(character);
}
#endif  /* #ifdef CORE_R5F1 */
#ifdef CORE_R5F2
void putchar_(char character)
{
    /* Output to CCS console */
    //    putchar(character);
    /* Output to UART console */
    DebugP_uartLogWriterPutChar(character);
    /* Output to shared memory */
    //    DebugP_shmLogWriterPutChar(character);
}
#endif  /* #ifdef CORE_R5F2 */
#ifdef CORE_R5F3
void putchar_(char character)
{
    /* Output to CCS console */
//    putchar(character);
    /* Output to UART console */
//    DebugP_uartLogWriterPutChar(character);
    /* Output to shared memory */
    DebugP_shmLogWriterPutChar(character);
}
#endif  /* #ifdef CORE_R5F3 */

void Dpl_init(void)
{
    /* initialize Hwi but keep interrupts disabled */
    HwiP_init();

    /* init debug log zones early */
    /* Debug log init */
    DebugP_logZoneEnable(DebugP_LOG_ZONE_ERROR);
    DebugP_logZoneEnable(DebugP_LOG_ZONE_WARN);
    DebugP_logZoneEnable(DebugP_LOG_ZONE_INFO);
    /* UART console to use for reading input */
    DebugP_uartSetDrvIndex(0);

#ifdef CORE_R5F0
    /* Initialize shared memory reader on this CPU */
    DebugP_shmLogReaderInit(gDebugShmLog, CSL_CORE_ID_MAX);
    /* Initialize shared memory Writer on this CPU */
//    DebugP_shmLogWriterInit(&gDebugShmLog[CSL_CORE_ID_R5FSS0_0], CSL_CORE_ID_R5FSS0_0);
    /* Initialize linux trace log writer */
//    DebugP_memLogWriterInit(CSL_CORE_ID_R5FSS0_0);

	/* set timer clock source */
    SOC_controlModuleUnlockMMR(SOC_DOMAIN_ID_MAIN, 2);
    *(volatile uint32_t *)(TIMER8_CLOCK_SRC_MUX_ADDR) = TIMER8_CLOCK_SRC_MCU_HFOSC0;
    SOC_controlModuleLockMMR(SOC_DOMAIN_ID_MAIN, 2);
#endif  /* #ifdef CORE_R5F0 */

#ifdef CORE_R5F1
    /* Initialize shared memory reader on this CPU */
//    DebugP_shmLogReaderInit(gDebugShmLog, CSL_CORE_ID_MAX);
    /* Initialize shared memory Writer on this CPU */
    DebugP_shmLogWriterInit(&gDebugShmLog[CSL_CORE_ID_R5FSS0_1], CSL_CORE_ID_R5FSS0_1);
    /* Initialize linux trace log writer */
//    DebugP_memLogWriterInit(CSL_CORE_ID_R5FSS0_0);

    /* set timer clock source */
    SOC_controlModuleUnlockMMR(SOC_DOMAIN_ID_MAIN, 2);
    *(volatile uint32_t *)(TIMER9_CLOCK_SRC_MUX_ADDR) = TIMER9_CLOCK_SRC_MCU_HFOSC0;
    SOC_controlModuleLockMMR(SOC_DOMAIN_ID_MAIN, 2);

#endif  /* #ifdef CORE_R5F1 */

#ifdef CORE_R5F2
    /* Initialize shared memory reader on this CPU */
//    DebugP_shmLogReaderInit(gDebugShmLog, CSL_CORE_ID_MAX);
    /* Initialize shared memory Writer on this CPU */
    DebugP_shmLogWriterInit(&gDebugShmLog[CSL_CORE_ID_R5FSS1_0], CSL_CORE_ID_R5FSS1_0);
    /* Initialize linux trace log writer */
//    DebugP_memLogWriterInit(CSL_CORE_ID_R5FSS0_0);
#endif  /* #ifdef CORE_R5F2 */

#ifdef CORE_R5F3
    /* Initialize shared memory reader on this CPU */
//    DebugP_shmLogReaderInit(gDebugShmLog, CSL_CORE_ID_MAX);
    /* Initialize shared memory Writer on this CPU */
    DebugP_shmLogWriterInit(&gDebugShmLog[CSL_CORE_ID_R5FSS1_1], CSL_CORE_ID_R5FSS1_1);
    /* Initialize linux trace log writer */
//    DebugP_memLogWriterInit(CSL_CORE_ID_R5FSS0_0);
#endif  /* #ifdef CORE_R5F3 */

    /* initialize Clock */
    ClockP_init();
    /* Enable interrupt handling */
    HwiP_enable();
}

static void load_image_and_cfg_crc(void)
{
    const char image_name[4][32] = {
        {"R5F0.appimage.hs_fs"},
        {"R5F1.appimage.hs_fs"},
        {"R5F2.appimage.hs_fs"},
        {"R5F3.appimage.hs_fs"},
    };
    int32_t fileHandle = 0;
    uint8_t retval = 0;

    fileHandle = file_open("irigb_ip.cfg", FAT_MODE_R_OPEN);
    FILE_INFO r0_cfg_info = {0};
    retval = file_info_read(fileHandle, &r0_cfg_info);
    if (retval == 1)
    {
        gSoftVerInfo.MC_R0_CfgCRC = r0_cfg_info.File_Sum;
    }
    else
    {
        gSoftVerInfo.MC_R0_CfgCRC = 0xFFFF;
    }
    file_close(fileHandle, 0);

    for (size_t i = 0; i < sizeof(image_name)/sizeof(image_name[0]); i++)
    {
        fileHandle = file_open(image_name[i], FAT_MODE_R_OPEN);
        FILE_INFO image_info = {0};
        retval = file_info_read(fileHandle, &image_info);
        if (retval == 1)
        {
            gSoftVerInfo.MC_ImageCRC[i] = image_info.File_Sum;
        }
        else
        {
            gSoftVerInfo.MC_ImageCRC[i] = 0xFFFF;
        }
        file_close(fileHandle, 0);
    }
}

void inline init_core_softver(void)
{
#ifdef CORE_R5F0
    sscanf(MC_HW_VER, "%hhu.%hhu", &gSoftVerInfo.MCHwVer[0], &gSoftVerInfo.MCHwVer[1]);
    gSoftVerInfo.MCLowLibVer = APP_VSC_VERSION;
    gSoftVerInfo.MCAppVer[0] = APP_VSC_VERSION;
    gSoftVerInfo.MC_R0_Ver[0] = MAINCTRL_CORE0_PROG_VER_H;
    gSoftVerInfo.MC_R0_Ver[1] = MAINCTRL_CORE0_PROG_VER_L;
    memcpy(gSoftVerInfo.MC_R0_Ver_ASC, MAINCTRL_CORE0_PROG_VER_ASC_R0, sizeof(MAINCTRL_CORE0_PROG_VER_ASC_R0));
    gSoftVerInfo.MC_R0_buildtime[0] = APP_BUILD_YEAR;
    gSoftVerInfo.MC_R0_buildtime[1] = APP_BUILD_MONTH;
    gSoftVerInfo.MC_R0_buildtime[2] = APP_BUILD_DAY;

    load_image_and_cfg_crc();

    sscanf(MC_FW_RELEASE_R0_VER, "%hhu.%hhu.%hhu.%hhu", &gSoftVerInfo.MCFwReleaseVer[0].major[0], &gSoftVerInfo.MCFwReleaseVer[0].major[1],
           &gSoftVerInfo.MCFwReleaseVer[0].minor[0], &gSoftVerInfo.MCFwReleaseVer[0].minor[1]);
    sscanf(MC_FW_RELEASE_R1_VER, "%hhu.%hhu.%hhu.%hhu", &gSoftVerInfo.MCFwReleaseVer[1].major[0], &gSoftVerInfo.MCFwReleaseVer[1].major[1],
           &gSoftVerInfo.MCFwReleaseVer[1].minor[0], &gSoftVerInfo.MCFwReleaseVer[1].minor[1]);
    sscanf(MC_FW_RELEASE_R2_VER, "%hhu.%hhu.%hhu.%hhu", &gSoftVerInfo.MCFwReleaseVer[2].major[0], &gSoftVerInfo.MCFwReleaseVer[2].major[1],
           &gSoftVerInfo.MCFwReleaseVer[2].minor[0], &gSoftVerInfo.MCFwReleaseVer[2].minor[1]);
    sscanf(MC_FW_RELEASE_R3_VER, "%hhu.%hhu.%hhu.%hhu", &gSoftVerInfo.MCFwReleaseVer[3].major[0], &gSoftVerInfo.MCFwReleaseVer[3].major[1],
           &gSoftVerInfo.MCFwReleaseVer[3].minor[0], &gSoftVerInfo.MCFwReleaseVer[3].minor[1]);
    gSoftVerInfo.versionflag |= 0x3; // bit0,bit1 are valid
#endif
#ifdef CORE_R5F1
    gSoftVerInfo.MCAppVer[1] = APP_VSC_VERSION;
    gSoftVerInfo.MC_R1_Ver[0] = MAINCTRL_CORE1_PROG_VER_H;
    gSoftVerInfo.MC_R1_Ver[1] = MAINCTRL_CORE1_PROG_VER_L;
    gSoftVerInfo.versionflag |= 0x4; // bit2 is valid
#endif
#ifdef CORE_R5F2
    gSoftVerInfo.MCAppVer[2] = APP_VSC_VERSION;
    gSoftVerInfo.MC_R2_Ver[0] = MAINCTRL_CORE2_PROG_VER_H;
    gSoftVerInfo.MC_R2_Ver[1] = MAINCTRL_CORE2_PROG_VER_L;
    memcpy(gSoftVerInfo.MC_R2_Ver_ASC, MAINCTRL_CORE2_PROG_VER_ASC_R2, sizeof(MAINCTRL_CORE2_PROG_VER_ASC_R2));
    gSoftVerInfo.MC_R2_buildtime[0] = APP_BUILD_YEAR;
    gSoftVerInfo.MC_R2_buildtime[1] = APP_BUILD_MONTH;
    gSoftVerInfo.MC_R2_buildtime[2] = APP_BUILD_DAY;
    gSoftVerInfo.versionflag |= 0x8; // bit3 is valid
    ipc_data_drv_write(256, (uint8_t *)&gSoftVerInfo, sizeof(gSoftVerInfo));
#endif
#ifdef CORE_R5F3
    gSoftVerInfo.MCAppVer[3] = APP_VSC_VERSION;
    gSoftVerInfo.MC_R3_Ver[0] = MAINCTRL_CORE3_PROG_VER_H;
    gSoftVerInfo.MC_R3_Ver[1] = MAINCTRL_CORE3_PROG_VER_L;
    memcpy(gSoftVerInfo.MC_R3_Ver_ASC, MAINCTRL_CORE3_PROG_VER_ASC_R3, sizeof(MAINCTRL_CORE3_PROG_VER_ASC_R3));
    gSoftVerInfo.MC_R3_buildtime[0] = APP_BUILD_YEAR;
    gSoftVerInfo.MC_R3_buildtime[1] = APP_BUILD_MONTH;
    gSoftVerInfo.MC_R3_buildtime[2] = APP_BUILD_DAY;
    gSoftVerInfo.versionflag |= 0x10; // bit4 is valid
    ipc_data_drv_write(256, (uint8_t *)&gSoftVerInfo, sizeof(gSoftVerInfo));
#endif

    // 打印编译时间：年月日时分秒
    DebugP_log("[R%d] Build Time: %d-%d-%d, %d:%d:%d\r\n", getCoreNr(), APP_BUILD_YEAR, APP_BUILD_MONTH, APP_BUILD_DAY, APP_BUILD_HOUR, APP_BUILD_MINUTE, APP_BUILD_SECOND);
}

bool inline get_fpga_version(uint16_t *fpga_softver, uint8_t  *fpga_funver)
{
    // gSoftVerInfo_shm.versionflag bit5 valid
    CacheP_inv(&gSoftVerInfo_shm, sizeof(gSoftVerInfo_shm), CacheP_TYPE_ALLD);
    if (gSoftVerInfo_shm.versionflag & 0x20)
    {
        *fpga_softver = gSoftVerInfo_shm.FPGASoftVer;
        *fpga_funver = gSoftVerInfo_shm.FPGAFunVer;
        return true;
    }
    else
    {
        return false;
    }
}

#ifdef CORE_R5F0
/**
 * @brief R0收集所有核的版本信息，并放到共享内存
 */
void get_softver_all(void)
{
    SoftVerInfo_t    temp           = {0};
    static uint8_t   all_ok_flag    = 0x3f;

    if(all_ok_flag)
    {
        if (all_ok_flag & 0x03)
        {
            if (gSoftVerInfo.versionflag & 0x03)
            {
                // 肯定是R0先执行拷贝逻辑
                memcpy((uint8_t *)&gSoftVerInfo_shm, (uint8_t *)&gSoftVerInfo, sizeof(gSoftVerInfo));
                gSoftVerInfo_shm.versionflag |= 0x03;
                all_ok_flag &= ~0x03;
            }
        }

        if (all_ok_flag & 0x24)
        {
            memset(&temp, 0, sizeof(temp));
            ipc_data_drv_read(r1, 256, (uint8_t *)&temp, sizeof (temp));
            if (temp.versionflag & 0x24)
            {
                gSoftVerInfo_shm.MCAppVer[1]  = temp.MCAppVer[1];
                gSoftVerInfo_shm.MC_R1_Ver[0] = temp.MC_R1_Ver[0];
                gSoftVerInfo_shm.MC_R1_Ver[1] = temp.MC_R1_Ver[1];
                gSoftVerInfo_shm.FPGASoftVer  = temp.FPGASoftVer;
                gSoftVerInfo_shm.FPGAFunVer   = temp.FPGAFunVer;
                gSoftVerInfo_shm.pcie_ver     = temp.pcie_ver;
                gSoftVerInfo_shm.soft_code    = temp.soft_code;
                gSoftVerInfo_shm.versionflag |= 0x24;
                all_ok_flag &= ~0x24;
            }
        }

        if (all_ok_flag & 0x08)
        {
            memset(&temp, 0, sizeof(temp));
            ipc_data_drv_read(r2, 256, (uint8_t *)&temp, sizeof (temp));
            if (temp.versionflag & 0x08)
            {
                gSoftVerInfo_shm.MCAppVer[2]  = temp.MCAppVer[2];
                gSoftVerInfo_shm.MC_R2_Ver[0] = temp.MC_R2_Ver[0];
                gSoftVerInfo_shm.MC_R2_Ver[1] = temp.MC_R2_Ver[1];
                memcpy(gSoftVerInfo_shm.MC_R2_Ver_ASC, temp.MC_R2_Ver_ASC, sizeof(temp.MC_R2_Ver_ASC));
                gSoftVerInfo_shm.MC_R2_buildtime[0] = temp.MC_R2_buildtime[0];
                gSoftVerInfo_shm.MC_R2_buildtime[1] = temp.MC_R2_buildtime[1];
                gSoftVerInfo_shm.MC_R2_buildtime[2] = temp.MC_R2_buildtime[2];
                gSoftVerInfo_shm.versionflag |= 0x08;
                all_ok_flag &= ~0x08;
            }
        }

        if (all_ok_flag & 0x10)
        {
            memset(&temp, 0, sizeof(temp));
            ipc_data_drv_read(r3, 256, (uint8_t *)&temp, sizeof (temp));
            if (temp.versionflag & 0x10)
            {
                gSoftVerInfo_shm.MCAppVer[3]  = temp.MCAppVer[3];
                gSoftVerInfo_shm.MC_R3_Ver[0] = temp.MC_R3_Ver[0];
                gSoftVerInfo_shm.MC_R3_Ver[1] = temp.MC_R3_Ver[1];
                memcpy(gSoftVerInfo_shm.MC_R3_Ver_ASC, temp.MC_R3_Ver_ASC, sizeof(temp.MC_R3_Ver_ASC));
                gSoftVerInfo_shm.MC_R3_buildtime[0] = temp.MC_R3_buildtime[0];
                gSoftVerInfo_shm.MC_R3_buildtime[1] = temp.MC_R3_buildtime[1];
                gSoftVerInfo_shm.MC_R3_buildtime[2] = temp.MC_R3_buildtime[2];
                gSoftVerInfo_shm.versionflag |= 0x10;
                all_ok_flag &= ~0x10;
            }
        }

        CacheP_wb(&gSoftVerInfo_shm, sizeof(gSoftVerInfo_shm), CacheP_TYPE_ALLD);
    }
}
#endif