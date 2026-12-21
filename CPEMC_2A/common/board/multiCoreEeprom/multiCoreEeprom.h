/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       multiCoreEeprom.h
 *@author     jinyangh
 *@date       2025.04.23
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.04.23  1.0       jinyangh   This file provides an interface for multi-core access to EEPROM.
 *                                 I2C0/I2C1 and EEPROM have been initialized and enabled in the R0 core.
 *                                 Other cores only need to read and write.
 *                                 Notice:
 *                                 It is only applicable to the blocking plus polling mode in the controller state.
 ******************************************************************************/
#ifndef _MULTICOREEEPROM_H
#define _MULTICOREEEPROM_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <string.h>
#include <ti_board_open_close.h>
#include <ti_drivers_open_close.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/* For offset more than this, the I2C address needs to be incremented */
#define EEPROM_AT24C_WRAP_OFFSET  (64U * 1024U)

#define I2C_WRITE_BUS_BUSY_SHIFT  ((uint8_t)0U)
#define I2C_WRITE_BUS_BUSY_MASK   (0x01U)  // I2C写时总线繁忙
#define I2C_WRITE_T_READY_SHIFT   ((uint8_t)1U)
#define I2C_WRITE_T_READY_MASK    (0x02U)  // I2C写数据时传输等待
#define I2C_WRITE_REG_READY_SHIFT ((uint8_t)2U)
#define I2C_WRITE_REG_READY_MASK  (0x04U)  // I2C写数据完后等待寄存器访问就绪
#define I2C_WRITE_STOP_SHIFT      ((uint8_t)3U)
#define I2C_WRITE_STOP_MASK       (0x08U)  // I2C写完数据后不需要读时，发送stop等待
#define I2C_READ_BUS_BUSY_SHIFT   ((uint8_t)4U)
#define I2C_READ_BUS_BUSY_MASK    (0x10U)  // I2C读时总线繁忙
#define I2C_READ_R_READY_SHIFT    ((uint8_t)5U)
#define I2C_READ_R_READY_MASK     (0x20U)  // I2C读数据时接收完成
#define I2C_READ_REG_READY_SHIFT  ((uint8_t)6U)
#define I2C_READ_REG_READY_MASK   (0x40U)  // I2C读数据完后等待寄存器访问就绪
#define I2C_READ_STOP_SHIFT       ((uint8_t)7U)
#define I2C_READ_STOP_MASK        (0x80U)  // I2C读完数据后，发送stop等待

#define I2C_STATUS_W_BUS_BUSY     (-11)
#define I2C_STATUS_W_T_READY      (-12)
#define I2C_STATUS_W_REG_READY    (-13)
#define I2C_STATUS_W_STOP         (-14)
#define I2C_STATUS_R_BUS_BUSY     (-15)
#define I2C_STATUS_R_R_READY      (-16)
#define I2C_STATUS_R_REG_READY    (-17)
#define I2C_STATUS_R_STOP         (-18)
#define I2C_STATUS_WAIT_TIMEOUT   (-19)

#define I2C_WAIT_TIMEOUT          (2000U)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
// i2c_v0.c
void I2C_udelay(uint32_t delay);
bool I2C_checkTimeout(uint32_t *pUsecCnt);
// multiCoreEeprom.c
uint32_t MultiCoreI2C_waitForPin(uint32_t I2C_BaseAddr, uint32_t flag, uint32_t *pTimeout);
int32_t  MultiCoreEeprom_AT24C_read(uint32_t offset, uint8_t *buf, uint32_t len);
int32_t  MultiCoreEeprom_AT24C_write(uint32_t offset, const uint8_t *buf, uint32_t len);
int32_t  MultiCoreI2C_transfer(uint32_t I2C_Config, I2C_Transaction *transaction);
int32_t  MultiCoreI2C_primeTransfer(uint32_t I2C_Config, I2C_Transaction *transaction);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _MULTICOREEEPROM_H */