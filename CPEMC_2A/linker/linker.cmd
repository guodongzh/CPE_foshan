#include "linker_defines.h"

/* This is the stack that is used by code running within main()
 * In case of NORTOS,
 * - This means all the code outside of ISR uses this stack
 * In case of FreeRTOS
 * - This means all the code until vTaskStartScheduler() is called in main()
 *   uses this stack.
 * - After vTaskStartScheduler() each task created in FreeRTOS has its own stack
 */
--stack_size=32768
/* This is the heap size for malloc() API in NORTOS and FreeRTOS
 * This is also the heap used by pvPortMalloc in FreeRTOS
 */
--heap_size=34816
-e_vectors  /* This is the entry of the application, _vector MUST be plabed starting address 0x0 */

/* This is the size of stack when R5 is in IRQ mode
 * In NORTOS,
 * - Here interrupt nesting is disabled as of now
 * - This is the stack used by ISRs registered as type IRQ
 * In FreeRTOS,
 * - Here interrupt nesting is enabled
 * - This is stack that is used initally when a IRQ is received
 * - But then the mode is switched to SVC mode and SVC stack is used for all user ISR callbacks
 * - Hence in FreeRTOS, IRQ stack size is less and SVC stack size is more
 */
__IRQ_STACK_SIZE = 32768;
/* This is the size of stack when R5 is in IRQ mode
 * - In both NORTOS and FreeRTOS nesting is disabled for FIQ
 */
__FIQ_STACK_SIZE = 256;
__SVC_STACK_SIZE = 32768; /* This is the size of stack when R5 is in SVC mode */
__ABORT_STACK_SIZE = 256;  /* This is the size of stack when R5 is in ABORT mode */
__UNDEFINED_STACK_SIZE = 256;  /* This is the size of stack when R5 is in UNDEF mode */

/*
NOTE: Below memory is reserved for DMSC usage
 - During Boot till security handoff is complete
   0x701E0000 - 0x701FFFFF (128KB)
 - After "Security Handoff" is complete (i.e at run time)
   0x701FC000 - 0x701FFFFF (16KB)

 Security handoff is complete when this message is sent to the DMSC,
   TISCI_MSG_SEC_HANDOVER

 This should be sent once all cores are loaded and all application
 specific firewall calls are setup.
*/

MEMORY
{
    /*=================== MCU R5F TCM Local View ======================*/
    MCU_R5F_TCMA_VECS  : ORIGIN = 0x00000000 , LENGTH = 0x00000040
    MCU_R5F_TCMA       : ORIGIN = 0x00000040 , LENGTH = 0x00007FC0   /* 32KB-64B=0x7FC0 */
    MCU_R5F_TCMB       : ORIGIN = 0x41010000 , LENGTH = 0x00008000   /* 32KB */
    
//    MCU_R5F_TCMB          (RWIX)   : ORIGIN = 0x78500000 , LENGTH = 0x00004000  /* 16KB */
//    MCU_R5F_TCMB_OpenMPC  (RWIX)   : ORIGIN = 0x41014000 , LENGTH = 0x00004000  /* 16KB */

    /* when using multi-core application's i.e more than one R5F/M4F active, make sure
    * this memory does not overlap with other R5F's
    */
    /*===================== MSRAM Locations =======================*/
    MSRAM_FAST_CORE_SPACE(RWIX)	 : ORIGIN = MSRAM_START  LENGTH = MSRAM_FOR_R5F_SIZE

    /*-------------- Multiple R5 Core IPC Fast Data Access Region --------------------*/
    R0_FAST_DATA_SPACE  (RWIX)	 : ORIGIN = R0_FAST_DATA_START   LENGTH = FAST_DATA_SIZE
    R1_FAST_DATA_SPACE  (RWIX)	 : ORIGIN = R1_FAST_DATA_START   LENGTH = FAST_DATA_SIZE
    R2_FAST_DATA_SPACE  (RWIX)	 : ORIGIN = R2_FAST_DATA_START   LENGTH = FAST_DATA_SIZE
    R3_FAST_DATA_SPACE  (RWIX)	 : ORIGIN = R3_FAST_DATA_START   LENGTH = FAST_DATA_SIZE

    /*===================== DDR Locations =======================*/
    /* when using multi-core application's i.e more than one R5F/M4F active, make sure
     * this memory does not overlap with other R5F's
     */
    /*---------------------------------- IPC TO LINUX Region -----------------------------*/
    R0_IPC_LINUX_DDR_SPACE         (RWIX)	 : ORIGIN = R0_IPC_LINUX_START             LENGTH = IPC_LINUX_SIZE
    R1_IPC_LINUX_DDR_SPACE         (RWIX)	 : ORIGIN = R1_IPC_LINUX_START             LENGTH = IPC_LINUX_SIZE
    R2_IPC_LINUX_DDR_SPACE         (RWIX)	 : ORIGIN = R2_IPC_LINUX_START             LENGTH = IPC_LINUX_SIZE
    R3_IPC_LINUX_DDR_SPACE         (RWIX)	 : ORIGIN = R3_IPC_LINUX_START             LENGTH = IPC_LINUX_SIZE

    /*---------------------------------- LINUX RESOURCE TABLE Region -----------------------------*/
    R0_RESOURCE_TABLE_DDR_SPACE  (RWIX)	 : ORIGIN = R0_BOOT_RESOURCE_TABLE_START   LENGTH = BOOT_RESOURCE_TABLE_SIZE
    R1_RESOURCE_TABLE_DDR_SPACE  (RWIX)	 : ORIGIN = R1_BOOT_RESOURCE_TABLE_START   LENGTH = BOOT_RESOURCE_TABLE_SIZE
    R2_RESOURCE_TABLE_DDR_SPACE  (RWIX)	 : ORIGIN = R2_BOOT_RESOURCE_TABLE_START   LENGTH = BOOT_RESOURCE_TABLE_SIZE
    R3_RESOURCE_TABLE_DDR_SPACE  (RWIX)	 : ORIGIN = R3_BOOT_RESOURCE_TABLE_START   LENGTH = BOOT_RESOURCE_TABLE_SIZE

    /*---------------------------------- MAIN R5FSS0 CORE0 ------------------------------*/
    R0_DDR_SPACE    (RWIX)	 : ORIGIN = R0_ALLOCATED_START   LENGTH = CORE_SINGLE_SIZE
    /*---------------------------------- MAIN R5FSS0 CORE1 ------------------------------*/
    R1_DDR_SPACE    (RWIX)	 : ORIGIN = R1_ALLOCATED_START   LENGTH = CORE_SINGLE_SIZE
    /*---------------------------------- MAIN R5FSS1 CORE0 ------------------------------*/
    R2_DDR_SPACE    (RWIX)	 : ORIGIN = R2_ALLOCATED_START   LENGTH = CORE_SINGLE_SIZE
    /*---------------------------------- MAIN R5FSS1 CORE1 -----------------------------*/
    R3_DDR_SPACE    (RWIX)	 : ORIGIN = R3_ALLOCATED_START   LENGTH = CORE_SINGLE_SIZE

    /*---------------------------------- Four Remote data Region -----------------------------*/
    SCADA_CFG_SPACE (RWIX): ORIGIN = SCADA_CFG_START   LENGTH = CORE_4RMT_DATA_SIZE
    YX_DATA_SPACE (RWIX)	 : ORIGIN = YX_DATA_START   LENGTH = CORE_4RMT_DATA_SIZE
    YK_DATA_SPACE (RWIX)	 : ORIGIN = YK_DATA_START   LENGTH = CORE_4RMT_DATA_SIZE
    YC_DATA_SPACE (RWIX)	 : ORIGIN = YC_DATA_START   LENGTH = CORE_4RMT_DATA_SIZE
    YT_DATA_SPACE (RWIX)	 : ORIGIN = YT_DATA_START   LENGTH = CORE_4RMT_DATA_SIZE

    /*---------------------------------- TFR data Region -----------------------------*/
    R2_TFR_DDR_SPACE    (RWIX)	 : ORIGIN = R2_TFR_ALLOCATED_START      LENGTH = TFR_SPACE_SIZE
    R3_TFR_DDR_SPACE    (RWIX)	 : ORIGIN = R3_TFR_ALLOCATED_START      LENGTH = TFR_SPACE_SIZE

    /*---------------------------------- ALL R5 CORE Shared Region----------------------------------------*/
    FW_FILE_BUF_SPACE    (RWIX)	: ORIGIN = FW_FILE_BUF_SPACE_START  LENGTH = FW_FILE_BUF_SPACE_SIZE  /* FW Uniflash */

    /*---------------------------------- Other R5 CORE Shared Region ----------------------------------------*/
    /* shared memory segments */
    /* On R5F,
     * - make sure there is a MPU entry which maps below regions as non-cache
     */
    SOFTVER_SHM_MEM         (RWIX) : ORIGIN = SOFTVER_SHM_MEM_START      LENGTH = SOFTWARE_VER_SIZE         /* 1KB */
    DRV_SYNC_SHM_MEM 	    (RWIX) : ORIGIN = DRV_SYNC_SHM_MEM_START     LENGTH = DRV_SYNC_SHM_MEM_SIZE     /* 1KB */
    IPC_INFO_SHM_MEM 	    (RWIX) : ORIGIN = ETH_SHM_INFO_START         LENGTH = ETH_SHM_INFO_SIZE         /* 2KB */
    FT3_CFG_SHM_MEM 	    (RWIX) : ORIGIN = FT3_CFG_SHM_START          LENGTH = FT3_CFG_SHM_MEM_SIZE      /* 1KB */
    GETH_REG_SHM_MEM 	    (RWIX) : ORIGIN = GETH_REG_SHM_START         LENGTH = GETH_REG_SHM_MEM_SIZE     /* 4KB */
    R1_CFG_PRASE_SHM_MEM    (RWIX) : ORIGIN = R1_CFG_PRASE_START         LENGTH = R1_CFG_PRASE_SHM_SIZE     /* 1KB */
    USER_SHM_MEM            (RWIX) : ORIGIN = R5_USER_SHM_MEM_START      LENGTH = USER_SHM_MEM_SIZE         /* 11KB */
    LOG_SHM_MEM             (RWIX) : ORIGIN = R5_LOG_SHM_MEM_START       LENGTH = LOG_SHM_MEM_SIZE          /* 16KB */
    RTOS_NORTOS_IPC_SHM_MEM (RWIX) : ORIGIN = R5_IPC_SHM_MEM_START       LENGTH = R5_IPC_SHM_MEM_SIZE       /* 32KB */

    /*-------------------------------- Multiple R5 Core for OpenMPC variable Access Region ------------------------*/
    R0_OPENMPC_DBUG_VAR_SPACE  (RWIX)	 : ORIGIN = R0_OPENMPC_DBUG_VAR_START   LENGTH = OPENMPC_DBUG_VAR_SIZE
    R1_OPENMPC_DBUG_VAR_SPACE  (RWIX)	 : ORIGIN = R1_OPENMPC_DBUG_VAR_START   LENGTH = OPENMPC_DBUG_VAR_SIZE
    R2_OPENMPC_DBUG_VAR_SPACE  (RWIX)	 : ORIGIN = R2_OPENMPC_DBUG_VAR_START   LENGTH = OPENMPC_DBUG_VAR_SIZE
    R3_OPENMPC_DBUG_VAR_SPACE  (RWIX)	 : ORIGIN = R3_OPENMPC_DBUG_VAR_START   LENGTH = OPENMPC_DBUG_VAR_SIZE
    PSCODE_RES_SPACE           (RWIX)    : ORIGIN = PSCODE_RES_MEM_START        LENGTH = PSCODE_RES_MEM_SIZE
    PSCODE_WATCH_SPACE         (RWIX)    : ORIGIN = PSCODE_WATCH_MEM_START      LENGTH = PSCODE_WATCH_MEM_SIZE
    PSCODE_WATCH_DATA_SPACE    (RWIX)    : ORIGIN = PSCODE_WATCH_DATA_START     LENGTH = PSCODE_WATCH_DATA_SIZE
    PSCODE_VARS_SPACE          (RWIX)    : ORIGIN = PSCODE_VARS_MEM_START       LENGTH = PSCODE_VARS_MEM_SIZE
    PSCODE_FORCE_SPACE         (RWIX)    : ORIGIN = PSCODE_FORCE_MEM_START      LENGTH = PSCODE_FORCE_MEM_SIZE
    PSCODE_WAVE_LIST_SPACE     (RWIX)    : ORIGIN = PSCODE_WAVE_LIST_MEM_START  LENGTH = PSCODE_WAVE_LIST_MEM_SIZE
    PSCODE_WAVE_DATA_SPACE     (RWIX)    : ORIGIN = PSCODE_WAVE_DATA_MEM_START  LENGTH = PSCODE_WAVE_DATA_MEM_SIZE

    /*---------------------------------- PCIE Inbound data Region -----------------------------*/
    ANALOG_SHM_MEM          (RWIX)  : ORIGIN = ANALOG_DATA_SHM_START       LENGTH = ANALOG_DATA_SIZE         /* 1KB */
    INIT_PARAM_SHM_MEM      (RWIX)  : ORIGIN = INIT_PARAM_SHM_START        LENGTH = INIT_PARAM_SIZE          /* 1KB */
    REPORT_INFO_SHM_MEM     (RWIX)  : ORIGIN = REPORT_INFO_SHM_START       LENGTH = REPORT_INFO_SIZE         /* 1KB */
    IRIGB_SHM_MEM           (RWIX)  : ORIGIN = IRIGB_SHM_START             LENGTH = IRIGB_SHM_SIZE           /* 1KB */
    FPGA_MONITOR_SHM_MEM    (RWIX)  : ORIGIN = FPGA_MONITOR_SHM_START      LENGTH = FPGA_MONITOR_SHM_SIZE    /* 4KB */
    E2_SETTING_SHM_MEM      (RWIX)  : ORIGIN = E2_SETTING_START            LENGTH = E2_SETTING_SIZE          /* 32KB */
    SETTING_BAK_INFO_MEM    (RWIX)  : ORIGIN = SETTING_BAK_INFO_START      LENGTH = SETTING_BAK_INFO_SIZE    /* 1KB */
    SETTING_ERR_DATA_MEM    (RWIX)  : ORIGIN = SETTING_ERR_DATA_START      LENGTH = SETTING_ERR_DATA_SIZE    /* 3KB */
    WDG_SHM_MEM             (RWIX)  : ORIGIN = WDG_SHM_START               LENGTH = WDG_SHM_SIZE             /* 1KB */
    R0_IPC_DATA_DRV_MEM     (RWIX)  : ORIGIN = R0_IPC_DATA_DRV_START       LENGTH = IPC_DATA_DRV_SIZE        /* 32KB */
    R1_IPC_DATA_DRV_MEM     (RWIX)  : ORIGIN = R1_IPC_DATA_DRV_START       LENGTH = IPC_DATA_DRV_SIZE        /* 32KB */
    R2_IPC_DATA_DRV_MEM     (RWIX)  : ORIGIN = R2_IPC_DATA_DRV_START       LENGTH = IPC_DATA_DRV_SIZE        /* 32KB */
    R3_IPC_DATA_DRV_MEM     (RWIX)  : ORIGIN = R3_IPC_DATA_DRV_START       LENGTH = IPC_DATA_DRV_SIZE        /* 32KB */
    PCIE_IB_ALIGN_16MB_MEM  (RWIX)  : ORIGIN = PCIE_IB_ALIGN_MEM_START     LENGTH = PCIE_IB_ALIGN_SIZE
    PCIE_IB_SPACE           (RWIX)  : ORIGIN = IB_MEM_BASE                 LENGTH = IB_MEM_SIZE

    /*---------- (FPGA --Rx--> R0,R1,R2,R3,A53) Core for Enet IPC Access Region -----------*/
    ETH_RX_SHM_SPACE (RWIX) : ORIGIN = ETH_RX_SHM_START, LENGTH = ETH_RX_SHM_SIZE

    /*---------- (R1,R2,R3,A53 --Tx--> R0) Core for Enet IPC Access Region ----------------*/
    R1_TX_R0_ETH_MEM     (RWIX) : ORIGIN = R1_TX_R0_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE  * 2
    R2_TX_R0_ETH_MEM     (RWIX) : ORIGIN = R2_TX_R0_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE  * 2
    R3_TX_R0_ETH_MEM     (RWIX) : ORIGIN = R3_TX_R0_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE  * 2
    A53_TX_R0_ETH_MEM    (RWIX) : ORIGIN = A53_TX_R0_ETH_MEM_START,    LENGTH = A53_ETH_TX_BUF_SIZE
    A53_TX_R0_ETH_I_MEM  (RWIX) : ORIGIN = A53_TX_R0_ETH_I_MEM_START,  LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R0_MULTICAST_ETH_MEM (RWIX) : ORIGIN = R0_MULTICAST_ETH_MEM_START, LENGTH = R5_ETH_TX_BUF_SIZE

    /*---------- (R0,R2,R3,A53 --Tx--> R1) Core for Enet IPC Access Region ----------------*/
    R0_TX_R1_ETH_MEM     (RWIX) : ORIGIN = R0_TX_R1_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    R2_TX_R1_ETH_MEM     (RWIX) : ORIGIN = R2_TX_R1_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    R3_TX_R1_ETH_MEM     (RWIX) : ORIGIN = R3_TX_R1_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    A53_TX_R1_ETH_MEM    (RWIX) : ORIGIN = A53_TX_R1_ETH_MEM_START,    LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R1_MULTICAST_ETH_MEM (RWIX) : ORIGIN = R1_MULTICAST_ETH_MEM_START, LENGTH = R5_ETH_TX_BUF_SIZE

    /*---------- (R0,R1,R3,A53 --Tx--> R2) Core for Enet IPC Access Region ----------------*/
    R0_TX_R2_ETH_MEM     (RWIX) : ORIGIN = R0_TX_R2_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    R1_TX_R2_ETH_MEM     (RWIX) : ORIGIN = R1_TX_R2_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    R3_TX_R2_ETH_MEM     (RWIX) : ORIGIN = R3_TX_R2_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    A53_TX_R2_ETH_MEM    (RWIX) : ORIGIN = A53_TX_R2_ETH_MEM_START,    LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R2_MULTICAST_ETH_MEM (RWIX) : ORIGIN = R2_MULTICAST_ETH_MEM_START, LENGTH = R5_ETH_TX_BUF_SIZE

    /*---------- (R0,R1,R2,A53 --Tx--> R3) Core for Enet IPC Access Region ----------------*/
    R0_TX_R3_ETH_MEM     (RWIX) : ORIGIN = R0_TX_R3_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    R1_TX_R3_ETH_MEM     (RWIX) : ORIGIN = R1_TX_R3_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    R2_TX_R3_ETH_MEM     (RWIX) : ORIGIN = R2_TX_R3_ETH_MEM_START,     LENGTH = R5_ETH_TX_BUF_SIZE
    A53_TX_R3_ETH_MEM    (RWIX) : ORIGIN = A53_TX_R3_ETH_MEM_START,    LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R3_MULTICAST_ETH_MEM (RWIX) : ORIGIN = R3_MULTICAST_ETH_MEM_START, LENGTH = R5_ETH_TX_BUF_SIZE

    /*---------- (R0,R1,R2,R3 --Tx--> A53) Core for Enet IPC Access Region ----------------*/
    R0_TX_A53_ETH_MEM     (RWIX) : ORIGIN = R0_TX_A53_ETH_MEM_START,     LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R1_TX_A53_ETH_MEM     (RWIX) : ORIGIN = R1_TX_A53_ETH_MEM_START,     LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R2_TX_A53_ETH_MEM     (RWIX) : ORIGIN = R2_TX_A53_ETH_MEM_START,     LENGTH = A53_ETH_TX_BUF_SIZE / 2
    R3_TX_A53_ETH_MEM     (RWIX) : ORIGIN = R3_TX_A53_ETH_MEM_START,     LENGTH = A53_ETH_TX_BUF_SIZE / 2
    A53_MULTICAST_ETH_MEM (RWIX) : ORIGIN = A53_MULTICAST_ETH_MEM_START, LENGTH = A53_ETH_TX_BUF_SIZE / 2

    /*---------- (FPGA --Rx--> R0,R1,R2,R3,A53) Core for CAN IPC Access Region -----------*/
    CAN_RX_SHM_SPACE (RWIX)   : ORIGIN = CAN_RX_SHM_START, LENGTH = CAN_RX_SHM_SIZE
    /*---------- (FPGA --Rx--> R0,R1,R2,R3,A53) Core for CAN REG IPC Access Region -----------*/
    CAN_REG_RX_SHM_SPACE (RWIX)   : ORIGIN = CAN_REG_SHM_START, LENGTH = CAN_REG_SHM_SIZE

    /*---------- (R0,R2,R3 --Tx--> R1) Core for CAN IPC Access Region ----------------*/
    R0_TX_R1_CAN_MEM (RWIX)  : ORIGIN = R0_TX_R1_CAN_START, LENGTH = CAN_REG_SHM_SIZE
    R2_TX_R1_CAN_MEM (RWIX)  : ORIGIN = R2_TX_R1_CAN_START, LENGTH = CAN_REG_SHM_SIZE
    R3_TX_R1_CAN_MEM (RWIX)  : ORIGIN = R3_TX_R1_CAN_START, LENGTH = CAN_REG_SHM_SIZE

    /*---------------------------------- A53 Share Memory Region -----------------------------*/
    A53_SHARE_MEM (RWIX)     : ORIGIN = A53_SHARE_MEM_START, LENGTH = A53_SHARE_MEM_SIZE
}


SECTIONS
{
    /* This has the R5F entry point and vector table, this MUST be at 0x0 */
    .vectors:{} palign(8) > __VECS

    /* This has the R5F boot code until MPU is enabled,  this MUST be at a address < 0x80000000
     * i.e this cannot be placed in DDR
     */
    GROUP {
        .text.hwi: palign(8)
        .text.cache: palign(8)
        .text.mpu: palign(8)
        .text.boot: palign(8)
        .text:abort: palign(8) /* this helps in loading symbols when using XIP mode */
    } > __BOOT

#if 0
    fast_fun:
    {
//		Core2__VARs.o
		Core2_C2_AD_FBK.o
		Core2_C2_AF_CMD.o
		Core2_C2_AF_FBK.o
		Core2_C2_OC_CMD.o
		Core2_C2_OC_FBK.o
		Core2_C2_PU_FBK.o
		Core2_C2_SW_FBK.o
		Core2_HD_C2.o
		Core2_IPCC2_EXREAD.o
		Core2_IPCC2_EXSEND.o
		Core2_READDATA_CALC.o
		Core2_RECORD_C2.o
		Core2_SCADA_C2.o
		Core2.o
    } > MCU_R5F_TCMA
#endif

    /* This is rest of code. This can be placed in DDR if DDR is available and needed */
    GROUP {
        .text          : {} palign(8)   /* This is where code resides */
        RUN_START(__TEXT_START)
        RUN_END  (__TEXT_END)
        .rodata        : {} palign(8)   /* This is where const's go */
        RUN_START(__RODATA_START)
        RUN_END  (__RODATA_END)
    } > __CORE_DDR_SPACE

    GROUP {
            /* This is the resource table used by linux to know where the IPC "VRINGs" are located */
            .resource_table: {} palign(4096)
    } > __CORE_RESOURCE_TABLE_SPACE

    /* This is rest of initialized data. This can be placed in DDR if DDR is available and needed */
    GROUP {
        .data          : {} palign(8)   /* This is where initialized globals and static go */
        RUN_START(__DATA_START)
        RUN_END  (__DATA_END)
    } > __CORE_DDR_SPACE

    GROUP {
        .bss:    {} palign(8)   /* This is where uninitialized globals go */
        RUN_START(__BSS_START)
        RUN_END  (__BSS_END)
    } > __CORE_DDR_SPACE

    /* This is rest of uninitialized data. This can be placed in DDR if DDR is available and needed */
    GROUP {
        .sysmem: {} palign(8)   /* This is where the malloc heap goes */
        RUN_START(__SYSMEM_START)
        RUN_END(__SYSMEM_END)
        .stack:  {} palign(8)   /* This is where the main() stack goes */
        RUN_START(__MAIN_STACK_START)
        RUN_END(__MAIN_STACK_END)
    } > __CORE_DDR_SPACE (HIGH)

    /* This is where the stacks for different R5F modes go */
    GROUP {
        .irqstack: {. = . + __IRQ_STACK_SIZE;} align(8)
        RUN_START(__IRQ_STACK_START)
        RUN_END(__IRQ_STACK_END)
        .fiqstack: {. = . + __FIQ_STACK_SIZE;} align(8)
        RUN_START(__FIQ_STACK_START)
        RUN_END(__FIQ_STACK_END)
        .svcstack: {. = . + __SVC_STACK_SIZE;} align(8)
        RUN_START(__SVC_STACK_START)
        RUN_END(__SVC_STACK_END)
        .abortstack: {. = . + __ABORT_STACK_SIZE;} align(8)
        RUN_START(__ABORT_STACK_START)
        RUN_END(__ABORT_STACK_END)
        .undefinedstack: {. = . + __UNDEFINED_STACK_SIZE;} align(8)
        RUN_START(__UNDEFINED_STACK_START)
        RUN_END(__UNDEFINED_STACK_END)
    } > __CORE_DDR_SPACE (HIGH)

    /* this is used when Debug log's to shared memory are enabled, else this is not used */
    .bss.log_shared_mem  (NOLOAD) : {
        __BSS_LOG_SHARED_START = .;
        *(.bss.log_shared_mem)
        __BSS_LOG_SHARED_END = .;
    } > LOG_SHM_MEM
    /* this is used only when IPC RPMessage is enabled, else this is not used */
    .bss.ipc_vring_mem   (NOLOAD) : {
        __BSS_IPC_VRING_START = .;
        *(.bss.ipc_vring_mem)
        __BSS_IPC_VRING_END = .;
    } > RTOS_NORTOS_IPC_SHM_MEM

    /* 板卡软件版本号共享内存空间 */
    .bss.softver_shared_mem   (NOLOAD)   : {
        __BSS_SOFTVER_SHARED_START = .;
        *(.bss.softver_shared_mem)
        __BSS_SOFTVER_SHARED_END = .;
    } > SOFTVER_SHM_MEM
    .bss.analog_shared_mem   (NOLOAD)   : {
        __BSS_ANALOG_SHARED_START = .;
        *(.bss.analog_shared_mem)
        __BSS_ANALOG_SHARED_END = .;
    } > ANALOG_SHM_MEM
    .bss.user_shared_mem   (NOLOAD)   : {} > USER_SHM_MEM

    /* R核间用于驱动初始化完成的共享标志位数据 */
    .bss.flag_shared_mem   (NOLOAD)   : {
        __BSS_FLAG_SHARED_START = .;
        *(.bss.flag_shared_mem)
        __BSS_FLAG_SHARED_END = .;
    } > DRV_SYNC_SHM_MEM

    /* R核配置参数共享区域 */
    .bss.init_param_mem (NOLOAD) : {
        __BSS_INIT_PARAM_START = .;
        *(.bss.init_param_mem)
        __BSS_INIT_PARAM_END = .;
    } > INIT_PARAM_SHM_MEM

    /* SmartPLC Firmware Download Used For R0 */
    .bss.filebuf       (NOLOAD)   : {} > FW_FILE_BUF_SPACE
    .res_version       (NOLOAD)   : {} > PSCODE_RES_SPACE
    .watch_tables      (NOLOAD)   : {} > PSCODE_WATCH_SPACE
    .watch_data        (NOLOAD)   : {} > PSCODE_WATCH_DATA_SPACE
    .set_tables        (NOLOAD)   : {} > PSCODE_VARS_SPACE
    .force_table       (NOLOAD)   : {} > PSCODE_FORCE_SPACE
    .wave_list         (NOLOAD)   : {} > PSCODE_WAVE_LIST_SPACE
    .wave_data         (NOLOAD)   : {} > PSCODE_WAVE_DATA_SPACE

    /* this is used for ipc fast data */
    .bss.ipc_fast_data_R0 (NOLOAD)   : {} > R0_FAST_DATA_SPACE  /* R0 */
    .bss.ipc_fast_data_R1 (NOLOAD)   : {} > R1_FAST_DATA_SPACE  /* R1 */
    .bss.ipc_fast_data_R2 (NOLOAD)   : {} > R2_FAST_DATA_SPACE  /* R2 */
    .bss.ipc_fast_data_R3 (NOLOAD)   : {} > R3_FAST_DATA_SPACE  /* R3 */

    .pcie_ib_sram (NOLOAD) : {} > MSRAM_FAST_CORE_SPACE /* A53 PCIe mem region */

    /* this is used for ipc scada data data */
    .bss.ipc_scada_cfg (NOLOAD)   : {} > SCADA_CFG_SPACE
    .bss.ipc_yx_data (NOLOAD)   : {} > YX_DATA_SPACE
    .bss.ipc_yk_data (NOLOAD)   : {} > YK_DATA_SPACE
    .bss.ipc_yc_data (NOLOAD)   : {} > YC_DATA_SPACE
    .bss.ipc_yt_data (NOLOAD)   : {} > YT_DATA_SPACE

    /* this is used for ipc tfr data */
    .bss.ipc_tfr_mem_R2 (NOLOAD)   : {} > R2_TFR_DDR_SPACE   /* R2 */
    .bss.ipc_tfr_mem_R3 (NOLOAD)   : {} > R3_TFR_DDR_SPACE   /* R3 */

    .ft3_rx_cfg_shm (NOLOAD)      : {
        __FT3_RX_CFG_SHM_START = .;
        *(.ft3_rx_cfg_shm)
        __FT3_RX_CFG_SHM_END = .;
    } > FT3_CFG_SHM_MEM
    .comm_interface_share_shm (NOLOAD)    : {
        __COMM_FUNC_SHM_START = .;
        *(.comm_interface_share_shm)
        __COMM_FUNC_SHM_END = .;
    } > GETH_REG_SHM_MEM
    .r1_cfg_prase_info (NOLOAD)    : {
        __R1_CFG_PRASE_INFO_START = .;
        *(.r1_cfg_prase_info)
        __R1_CFG_PRASE_INFO_END = .;
    } > R1_CFG_PRASE_SHM_MEM

    /* IRIGB SHM Data */
    .irigb_shm_section (NOLOAD) : {
        __IRIGB_SHM_START = .;
        *(.irigb_shm_section)
        __IRIGB_SHM_END = .;
    } > IRIGB_SHM_MEM /* R0~R3 */

    /* FPGA Monitor SHM Data */
    .fpga_monitor_shm_section (NOLOAD) : {
        __FPGA_MONITOR_SHM_START = .;
        *(.fpga_monitor_shm_section)
        __FPGA_MONITOR_SHM_END = .;
    } > FPGA_MONITOR_SHM_MEM /* R0~R3 */

    /* E2 setpoint manager */
    .e2_setting_mem (NOLOAD) : {} > E2_SETTING_SHM_MEM

    /* setpoint bak info */
    .setting_bak_info_mem (NOLOAD) : {} > SETTING_BAK_INFO_MEM

    /* setpoint err data */
    .setting_err_data_mem (NOLOAD) : {} > SETTING_ERR_DATA_MEM

    /* wdg shared memory */
    .wdg_shm_mem (NOLOAD) : {
        __WDG_SHM_START = .;
        *(.wdg_shm_mem)
        __WDG_SHM_END = .;
    } > WDG_SHM_MEM

    /* ipc data driver memory */
    .r0_ipc_data_drv_mem (NOLOAD) : {
        __R0_IPC_DATA_DRV_START = .;
        *(.r0_ipc_data_drv_mem)
        __R0_IPC_DATA_DRV_END = .;
    } > R0_IPC_DATA_DRV_MEM
    .r1_ipc_data_drv_mem (NOLOAD) : {
        __R1_IPC_DATA_DRV_START = .;
        *(.r1_ipc_data_drv_mem)
        __R1_IPC_DATA_DRV_END = .;
    } > R1_IPC_DATA_DRV_MEM
    .r2_ipc_data_drv_mem (NOLOAD) : {
        __R2_IPC_DATA_DRV_START = .;
        *(.r2_ipc_data_drv_mem)
        __R2_IPC_DATA_DRV_END = .;
    } > R2_IPC_DATA_DRV_MEM
    .r3_ipc_data_drv_mem (NOLOAD) : {
        __R3_IPC_DATA_DRV_START = .;
        *(.r3_ipc_data_drv_mem)
        __R3_IPC_DATA_DRV_END = .;
    } > R3_IPC_DATA_DRV_MEM

    /* PCIe <----> Enet IPC Data */
    .pcie_ib (NOLOAD)     : {
        __PCIE_IB_START = .;
        *(.pcie_ib)
        __PCIE_IB_END = .;
    } > PCIE_IB_SPACE
    .ipc_shm_info         : {
        __IPC_SHM_INFO_START = .;
        *(.ipc_shm_info)
        __IPC_SHM_INFO_END = .;
    } > IPC_INFO_SHM_MEM
    .rx_enetque           : {
        __RX_ENETQUE_START = .;
        *(.rx_enetque)
        __RX_ENETQUE_END = .;
    } > ETH_RX_SHM_SPACE
    .r1_tx_r0_enetque     : {
        __R1_TX_RO_ENETQUE_START = .;
        *(.r1_tx_r0_enetque)
        __R1_TX_RO_ENETQUE_END = .;
    } > R1_TX_R0_ETH_MEM
    .r2_tx_r0_enetque     : {} > R2_TX_R0_ETH_MEM
    .r3_tx_r0_enetque     : {} > R3_TX_R0_ETH_MEM
    .a53_tx_r0_enetque    : {} > A53_TX_R0_ETH_MEM
    .a53_tx_r0_enetque_i  : {} > A53_TX_R0_ETH_I_MEM
    .r0_multicast_que     : {} > R0_MULTICAST_ETH_MEM

    .r0_tx_r1_enetque     : {} > R0_TX_R1_ETH_MEM
    .r2_tx_r1_enetque     : {} > R2_TX_R1_ETH_MEM
    .r3_tx_r1_enetque     : {} > R3_TX_R1_ETH_MEM
    .a53_tx_r1_enetque    : {} > A53_TX_R1_ETH_MEM
    .r1_multicast_que     : {} > R1_MULTICAST_ETH_MEM

    .r0_tx_r2_enetque     : {} > R0_TX_R2_ETH_MEM
    .r1_tx_r2_enetque     : {} > R1_TX_R2_ETH_MEM
    .r3_tx_r2_enetque     : {} > R3_TX_R2_ETH_MEM
    .a53_tx_r2_enetque    : {} > A53_TX_R2_ETH_MEM
    .r2_multicast_que     : {} > R2_MULTICAST_ETH_MEM

    .r0_tx_r3_enetque     : {} > R0_TX_R3_ETH_MEM
    .r1_tx_r3_enetque     : {} > R1_TX_R3_ETH_MEM
    .r2_tx_r3_enetque     : {} > R2_TX_R3_ETH_MEM
    .a53_tx_r3_enetque    : {} > A53_TX_R3_ETH_MEM
    .r3_multicast_que     : {} > R3_MULTICAST_ETH_MEM

    .r0_tx_a53_enetque    : {} > R0_TX_A53_ETH_MEM
    .r1_tx_a53_enetque    : {} > R1_TX_A53_ETH_MEM
    .r2_tx_a53_enetque    : {} > R2_TX_A53_ETH_MEM
    .r3_tx_a53_enetque    : {} > R3_TX_A53_ETH_MEM
    .a53_multicast_que    : {} > A53_MULTICAST_ETH_MEM

    /* PCIe <----> Can0_1_2 Rx IPC Data */
    .rx_can_que           : {
        __RX_CAN_QUE_START = .;
        *(.rx_can_que)
        __RX_CAN_QUE_END = .;
    } > CAN_RX_SHM_SPACE
    .rx_can_reg_que       : {
        __RX_CAN_REG_QUE_START = .;
        *(.rx_can_reg_que)
        __RX_CAN_REG_QUE_END = .;
    } > CAN_REG_RX_SHM_SPACE

    /* PCIe <----> Can0_1_2 Tx IPC Data */
    .r0_tx_r1_canque      : {
        __R0_TX_R1_CANQUE_START = .;
        *(.r0_tx_r1_canque)
        __R0_TX_R1_CANQUE_END = .;
    } > R0_TX_R1_CAN_MEM

    .r2_tx_r1_canque      : {} > R2_TX_R1_CAN_MEM
    .r3_tx_r1_canque      : {} > R3_TX_R1_CAN_MEM
}