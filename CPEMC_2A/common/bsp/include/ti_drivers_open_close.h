/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ti_drivers_open_close.h
 *@author     wenjunf
 *@date       2025.08.18
 *@brief      外设接口驱动初始化
 *@par        History
 *Date        Version   Author     Description
 *2025.08.18  1.0       wenjunf    初始版本
 ******************************************************************************/

#ifndef TI_DRVIERS_OPEN_CLOSE_H_
#define TI_DRVIERS_OPEN_CLOSE_H_

#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "CacheP.h"
#include <drivers/spinlock.h>
/*
 * I2C
 */
#include <drivers/i2c.h>
/*
 * OSPI
 */
#include <drivers/ospi.h>
#include <drivers/ospi/v0/dma/ospi_dma.h>

/*
 * MCSPI
 */
#include <drivers/mcspi.h>
#include <drivers/mcspi/v0/dma/mcspi_dma.h>

/*
 * GPIO
 */
#include <drivers/gpio.h>
#include <kernel/dpl/AddrTranslateP.h>
/*
 * IPC Notify
 */
#include <drivers/ipc_notify.h>
#include <drivers/ipc_notify/v0/ipc_notify_v0.h>

/*
 * IPC RPMessage
 */
#include <drivers/ipc_rpmsg.h>

/*
 * UDMA
 */
#include <drivers/udma.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#ifdef CORE_R5F0
#define SELF_CORE_ID CSL_CORE_ID_R5FSS0_0
#endif
#ifdef CORE_R5F1
#define SELF_CORE_ID CSL_CORE_ID_R5FSS0_1
#endif
#ifdef CORE_R5F2
#define SELF_CORE_ID CSL_CORE_ID_R5FSS1_0
#endif
#ifdef CORE_R5F3
#define SELF_CORE_ID CSL_CORE_ID_R5FSS1_1
#endif

/* I2C Instance Macros */
#define CONFIG_I2C0                   (0U)
#define CONFIG_I2C1                   (1U)
#define CONFIG_I2C_NUM_INSTANCES      (2U)

/* OSPI Instance Macros */
#define CONFIG_OSPI0                  (0U)
#define CONFIG_OSPI_NUM_INSTANCES     (1U)
#define CONFIG_OSPI_NUM_DMA_INSTANCES (0U)

/* MCSPI Instance Macros */
#define CONFIG_MCSPI0 (0U)
#define CONFIG_MCSPI_NUM_INSTANCES (1U)
#define CONFIG_MCSPI_NUM_DMA_INSTANCES (0U)
/* MCSPI Channel Macros */
#define CONFIG_MCSPI0_NUM_CH (1U)

/* GPIO PIN Macros */
// FPGA_PROG_B
#define F_CFG_PROG_B_B_BASE_ADDR      (CSL_GPIO0_BASE)
#define F_CFG_PROG_B_B_PIN            (85)
#define F_CFG_PROG_B_B_DIR            (GPIO_DIRECTION_OUTPUT)
#define F_CFG_PROG_B_B_TRIG_TYPE      (GPIO_TRIG_TYPE_NONE)
#define F_CFG_PROG_B_A_BASE_ADDR      (CSL_GPIO1_BASE)
#define F_CFG_PROG_B_A_PIN            (10)
#define F_CFG_PROG_B_A_DIR            (GPIO_DIRECTION_OUTPUT)
#define F_CFG_PROG_B_A_TRIG_TYPE      (GPIO_TRIG_TYPE_NONE)

// FPGA_FLASH_SEL
#define M_FPGA_FLASH_SEL_A_BASE_ADDR  (CSL_GPIO0_BASE)
#define M_FPGA_FLASH_SEL_A_PIN        (49)
#define M_FPGA_FLASH_SEL_A_DIR        (GPIO_DIRECTION_OUTPUT)
#define M_FPGA_FLASH_SEL_B_BASE_ADDR  (CSL_GPIO0_BASE)
#define M_FPGA_FLASH_SEL_B_PIN        (51)
#define M_FPGA_FLASH_SEL_B_DIR        (GPIO_DIRECTION_OUTPUT)

//电源告警
#define M_PWR0_EXT_BASE_ADDR (CSL_GPIO1_BASE)
#define M_PWR0_EXT_PIN (50)
#define M_PWR0_EXT_DIR (GPIO_DIRECTION_INPUT)
#define M_PWR0_FALA_BASE_ADDR (CSL_GPIO1_BASE)
#define M_PWR0_FALA_PIN (51)
#define M_PWR0_FALA_DIR (GPIO_DIRECTION_INPUT)
#define M_PWR1_EXT_BASE_ADDR (CSL_GPIO0_BASE)
#define M_PWR1_EXT_PIN (52)
#define M_PWR1_EXT_DIR (GPIO_DIRECTION_INPUT)
#define M_PWR1_FALA_BASE_ADDR (CSL_GPIO0_BASE)
#define M_PWR1_FALA_PIN (53)
#define M_PWR1_FALA_DIR (GPIO_DIRECTION_INPUT)

// PWR_FAILA and PWR_ALMA
#define M_PWR_FAILA_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_PWR_FAILA_PIN               (46)
#define M_PWR_FAILA_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_PWR_FAILB_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_PWR_FAILB_PIN               (47)
#define M_PWR_FAILB_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_PWR_ALMA_BASE_ADDR          (CSL_GPIO0_BASE)
#define M_PWR_ALMA_PIN                (54)
#define M_PWR_ALMA_DIR                (GPIO_DIRECTION_OUTPUT)
#define M_PWR_ALMB_BASE_ADDR          (CSL_GPIO0_BASE)
#define M_PWR_ALMB_PIN                (55)
#define M_PWR_ALMB_DIR                (GPIO_DIRECTION_OUTPUT)

// Watchdog Input
#define MCU_WDGINPUT_BASE_ADDR (CSL_GPIO1_BASE)
#define MCU_WDGINPUT_PIN (45)
#define MCU_WDGINPUT_DIR (GPIO_DIRECTION_OUTPUT)

// LED0-LED7
#define M_GPIO_LED0_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_GPIO_LED0_PIN               (12)
#define M_GPIO_LED0_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED1_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_GPIO_LED1_PIN               (0)
#define M_GPIO_LED1_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED2_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_GPIO_LED2_PIN               (19)
#define M_GPIO_LED2_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED3_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_GPIO_LED3_PIN               (4)
#define M_GPIO_LED3_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED4_BASE_ADDR         (CSL_GPIO1_BASE)
#define M_GPIO_LED4_PIN               (11)
#define M_GPIO_LED4_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED5_BASE_ADDR         (CSL_GPIO0_BASE)
#define M_GPIO_LED5_PIN               (56)
#define M_GPIO_LED5_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED6_BASE_ADDR         (CSL_GPIO0_BASE)
#define M_GPIO_LED6_PIN               (58)
#define M_GPIO_LED6_DIR               (GPIO_DIRECTION_OUTPUT)
#define M_GPIO_LED7_BASE_ADDR         (CSL_GPIO0_BASE)
#define M_GPIO_LED7_PIN               (59)
#define M_GPIO_LED7_DIR               (GPIO_DIRECTION_OUTPUT)

/*
 * CBASS-Qos and DDR Cos
 */
#define QOS_A53_CORE0_MEM_R_CBASS_MAP		(0x45D80500)
#define QOS_A53_CORE0_MEM_W_CBASS_MAP		(0x45D80900)
#define QOS_R5FSS0_CORE0_MEM_R_CBASS_MAP (0x45D82900)
#define QOS_R5FSS0_CORE0_MEM_W_CBASS_MAP (0x45D82D00)
#define QOS_R5FSS0_CORE1_MEM_R_CBASS_MAP (0x45D83D00)
#define QOS_R5FSS0_CORE1_MEM_W_CBASS_MAP (0x45D84100)
#define QOS_R5FSS1_CORE0_MEM_R_CBASS_MAP (0x45D85100)
#define QOS_R5FSS1_CORE0_MEM_W_CBASS_MAP (0x45D85500)
#define QOS_R5FSS1_CORE1_MEM_R_CBASS_MAP (0x45D86500)
#define QOS_R5FSS1_CORE1_MEM_W_CBASS_MAP (0x45D86900)

#define  COS_DDR16SS_V2A_R1_MAT_REG       (0x0F300024)
#define  COS_DDR16SS_V2A_R2_MAT_REG       (0x0F300028)
#define  COS_DDR16SS_V2A_R3_MAT_REG       (0x0F30002C)
#define  COS_DDR16SS_V2A_DEF_PRI_MAP_REG  (0x0F300030)
#define  COS_DDR16SS_V2A_R1_PRI_MAP_REG   (0x0F300034)
#define  COS_DDR16SS_V2A_R2_PRI_MAP_REG   (0x0F300038)
#define  COS_DDR16SS_V2A_R3_PRI_MAP_REG   (0x0F30003C)

#define DDR_PRIMAPx_VAL                      (0)
#define DDR_DEF_PRIMAPx_VAL                  (0x01234567)

#define QOS_A53_RW_MEM_EPRIORITY        (0x7U)
#define QOS_A53_RW_MEM_ORDERID          (0x0U)
#define QOS_R5_RW_MEM_MAP_EPRIORITY      (0x0U)
#define QOS_R5_RW_MEM_MAP_ORDERID        (0xFU)


#define write_reg(val, addr) (*(volatile uint32_t *)(addr) = (val))

#ifdef CORE_R5F0
#define SELF_CORE_LED_BASE_ADDR (M_GPIO_LED0_BASE_ADDR)
#define SELF_CORE_LED_PIN       (M_GPIO_LED0_PIN)
#define SELF_CORE_LED_DIR       (M_GPIO_LED0_DIR)
#define SELF_CORE_LED_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)
#endif

#ifdef CORE_R5F1
#define SELF_CORE_LED_BASE_ADDR (M_GPIO_LED1_BASE_ADDR)
#define SELF_CORE_LED_PIN       (M_GPIO_LED1_PIN)
#define SELF_CORE_LED_DIR       (M_GPIO_LED1_DIR)
#define SELF_CORE_LED_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)

// AT24C256_WP
#define M_AT24C256_WP_BASE_ADDR (CSL_GPIO1_BASE)
#define M_AT24C256_WP_PIN       (42)
#define M_AT24C256_WP_DIR       (GPIO_DIRECTION_OUTPUT)
#endif

#ifdef CORE_R5F2
#define SELF_CORE_LED_BASE_ADDR (M_GPIO_LED2_BASE_ADDR)
#define SELF_CORE_LED_PIN       (M_GPIO_LED2_PIN)
#define SELF_CORE_LED_DIR       (M_GPIO_LED2_DIR)
#define SELF_CORE_LED_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)
#endif

#ifdef CORE_R5F3
#define SELF_CORE_LED_BASE_ADDR (M_GPIO_LED3_BASE_ADDR)
#define SELF_CORE_LED_PIN       (M_GPIO_LED3_PIN)
#define SELF_CORE_LED_DIR       (M_GPIO_LED3_DIR)
#define SELF_CORE_LED_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)
#endif

/* Number of CPUs that are enabled for IPC RPMessage */
#define IPC_RPMESSAGE_NUM_CORES          (5U)
/* Number of VRINGs for the numner of CPUs that are enabled for IPC */
#define IPC_RPMESSAGE_NUM_VRINGS         (IPC_RPMESSAGE_NUM_CORES * (IPC_RPMESSAGE_NUM_CORES - 1))
/* Number of a buffers in a VRING, i.e depth of VRING queue */
#define IPC_RPMESSAGE_NUM_VRING_BUF      (8U)
/* Max size of a buffer in a VRING */
#define IPC_RPMESSAGE_MAX_VRING_BUF_SIZE (128U)
/* Size of each VRING is
 *     number of buffers x ( size of each buffer + space for data structures of one buffer (32B) )
 */
#define IPC_RPMESSAGE_VRING_SIZE         RPMESSAGE_VRING_SIZE(IPC_RPMESSAGE_NUM_VRING_BUF, IPC_RPMESSAGE_MAX_VRING_BUF_SIZE)

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct
{
    uint8_t  type;
    uint8_t  ver_high;
    uint8_t  ver_low;
    uint8_t  ver_ascii;
    uint8_t  year;
    uint8_t  mon;
    uint8_t  date;
    uint8_t  vlt_lvl;
    uint16_t sum;
} softver_t;

typedef enum
{
    FAIL_SPINK_LOCK_ID       = 4,
    ALM_SPINK_LOCK_ID        = 5,
    WATCH_DOG_SPINK_LOCK_ID  = 6,
} monitor_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/* I2C Driver handles */
extern I2C_Handle gI2cHandle[CONFIG_I2C_NUM_INSTANCES];
/* I2C atrributes */
extern I2C_HwAttrs gI2cHwAttrs[CONFIG_I2C_NUM_INSTANCES];
/* I2C Driver Parameters */
extern I2C_Params gI2cParams[CONFIG_I2C_NUM_INSTANCES];
/* I2C driver configuration */
extern I2C_Config gI2cConfig[CONFIG_I2C_NUM_INSTANCES];

/* OSPI Driver handles */
extern OSPI_Handle gOspiHandle[CONFIG_OSPI_NUM_INSTANCES];
/* OSPI Driver Parameters */
extern OSPI_Params gOspiParams[CONFIG_OSPI_NUM_INSTANCES];
/* OSPI attributes */
extern OSPI_Attrs gOspiAttrs[CONFIG_OSPI_NUM_INSTANCES];
/* OSPI driver configuration */
extern OSPI_Config gOspiConfig[CONFIG_OSPI_NUM_INSTANCES];

/* MCSPI Driver handles */
extern MCSPI_Handle gMcspiHandle[CONFIG_MCSPI_NUM_INSTANCES];
/* MCSPI Driver Open Parameters */
extern MCSPI_OpenParams gMcspiOpenParams[CONFIG_MCSPI_NUM_INSTANCES];
/* MCSPI Driver Channel Configurations */
extern MCSPI_ChConfig gConfigMcspi0ChCfg[CONFIG_MCSPI0_NUM_CH];

/* UDMA Driver Objects */
extern Udma_DrvObject gUdmaDrvObj;
/*
 * Common Functions
 */
void System_init(void);
void Pinmux_init(void);
void PowerClock_init(void);
void GPIO_init();
void lld_delay_us(uint32_t us);
void Drivers_open(void);
void watchdog_input(void);
void pwr_warning(uint8_t type, uint8_t enable);
#ifdef CORE_R5F0
void Drivers_i2cOpen(void);
void Drivers_ospiOpen(void);
#endif
#ifdef CORE_R5F1
void Drivers_mcspiOpen(void);
#endif
#ifdef __cplusplus
}
#endif

#endif /* TI_DRVIERS_OPEN_CLOSE_H_ */