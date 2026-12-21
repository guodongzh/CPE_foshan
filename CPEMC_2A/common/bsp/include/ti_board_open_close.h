/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ti_board_open_close.h
 *@author     wenjunf
 *@date       2025.08.18
 *@brief      板载外设驱动初始化
 *@par        History
 *Date        Version   Author     Description
 *2025.08.18  1.0       wenjunf    初始版本
 ******************************************************************************/

#ifndef TI_BOARD_OPEN_CLOSE_H_
#define TI_BOARD_OPEN_CLOSE_H_

#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
/*
 * EEPROM
 */
#include <board/eeprom.h>
#include <board/eeprom/eeprom_at24c.h>
/*
 * FLASH
 */
#include <board/flash.h>
#include "drivers/spinlock/v0/spinlock.h"
#include "drivers/hw_include/am64x_am243x/cslr_soc_baseaddress.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/* EEPROM Instance Macros */
#define CONFIG_EEPROM0              (0U)
#define CONFIG_EEPROM_NUM_INSTANCES (1U)

/* FLASH Instance Macros */
#define CONFIG_FLASH0               (0U)
#define CONFIG_FLASH_NUM_INSTANCES  (1U)

/* FLASH CS Macros */
#define FLASH0_CS0                  OSPI_CS0
#define FLASH1_CS1                  OSPI_CS1
#define FLASH2_CS2                  OSPI_CS2

/**
 * PCA9555(I2C to IO)
 */
#define PCA9555_I2C1_SFP_ADDR        (0x20)
#define PCA9555_I2C0_BK_SLOT_ID_ADDR (0x20)
#define PCA9555_I2C0_BID_ADDR        (0x21)

#define PCA9555_CMD_BYTE_REG0        (0x00U)
#define PCA9555_CMD_BYTE_REG1        (0x01U)
#define PCA9555_CMD_BYTE_REG2        (0x02U)
#define PCA9555_CMD_BYTE_REG3        (0x03U)
#define PCA9555_CMD_BYTE_REG4        (0x04U)
#define PCA9555_CMD_BYTE_REG5        (0x05U)
#define PCA9555_CMD_BYTE_REG6        (0x06U)
#define PCA9555_CMD_BYTE_REG7        (0x07U)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
/**
 * drivers init flag(shared memory flag)
 */
typedef struct _drv_init_flag
{
    uint8_t gFlashOpenFlag;
    uint8_t gPcieOpenFlag;
    uint8_t gEepromOpenFlag;
} drv_init_flag_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/* Shared driver init flag */
extern drv_init_flag_t drv_init_flag;

/* read pca9555 boardid, slotid */
extern uint16_t GPEMCBoardInfo;
extern uint8_t  GPEMCSlotID;

/* EEPROM Driver handles */
extern EEPROM_Handle gEepromHandle[CONFIG_EEPROM_NUM_INSTANCES];
/* EEPROM Attrs */
extern EEPROM_Attrs gEepromAttrs_AT24C;
/* EEPROM params */
extern EEPROM_Params gEepromParams[CONFIG_EEPROM_NUM_INSTANCES];
/* EEPROM Config */
extern EEPROM_Config gEepromConfig[CONFIG_EEPROM_NUM_INSTANCES];

/* FLASH Driver handles */
extern Flash_Handle gFlashHandle[CONFIG_FLASH_NUM_INSTANCES];
/* FLASH Attrs */
extern Flash_Attrs gFlashAttrs_IS25LP128F;
/* FLASH DevConfig */
extern Flash_DevConfig gFlashDevCfg_IS25LP128F;
/* FLASH Config */
extern Flash_Config gFlashConfig[CONFIG_FLASH_NUM_INSTANCES];

int32_t Board_driversOpen(void);
#ifdef CORE_R5F0
int32_t Board_I2C0_eepromOpen(void);
int32_t Board_I2C0_PCA9555Open(void);
int32_t Board_flashOpen(void);
#else
void MultiCoreDriversReady(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* TI_BOARD_OPEN_CLOSE_H_ */