/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       multiCoreEeprom.c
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
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "multiCoreEeprom.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// I2C状态标记i2c_status_wait:
// 0x01:  I2C写时总线繁忙
// 0x02:  I2C写数据时传输等待
// 0x04:  I2C写数据完后等待寄存器访问就绪
// 0x08:  I2C写完数据后不需要读时，发送stop等待
// 0x10:  I2C读时总线繁忙
// 0x20:  I2C读数据时接收完成
// 0x40:  I2C读数据完后等待寄存器访问就绪
// 0x80:  I2C读完数据后，发送stop等待
uint8_t  i2c_status_wait  = 0;
uint8_t  i2c0_status_wait = 0;  // I2C0驱动的状态标记
uint8_t  i2c1_status_wait = 0;  // I2C1驱动的状态标记
uint32_t i2c_wait_timeout =
    0;  // 此变量用于判断是否在同一个地方等待时间太长，如果i2c_wait_timeout等待时间太长，则返回错误时解锁
uint32_t i2c0_wait_timeout = 0;
uint32_t i2c1_wait_timeout = 0;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
void sfp_pwr_lock(void);
void sfp_pwr_unlock(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
uint32_t MultiCoreI2C_waitForPin(uint32_t I2C_BaseAddr, uint32_t flag, uint32_t *pTimeout)
{
    uint32_t status;
    uint32_t timeout     = *pTimeout;
    uint32_t uSecTimeout = 0U;

    if (timeout > 0U)
    {
        status = I2CControllerIntRawStatus(I2C_BaseAddr);
        while ((uint32_t)0U == (status & flag))
        {
            if ((uint32_t)0U != timeout)
            {
                I2C_udelay(250);
                if (I2C_checkTimeout(&uSecTimeout))
                {
                    timeout--;
                }
                status = I2CControllerIntRawStatus(I2C_BaseAddr);
            }
            else
            {
                break;
            }
        }

        if (timeout == 0U)
        {
            I2CControllerIntClearEx(I2C_BaseAddr, I2C_INT_ALL);
        }
    }

    return (timeout);
}

// 这个I2C驱动在原有的函数基础上添加了I2C调度逻辑，目的是不会阻塞等待，但是操作E2时，目前还是让他阻塞等待，后续可以根据实际情况修改
// For those smaller than 64KB, read len bytes directly
int32_t MultiCoreEeprom_AT24C_read(uint32_t offset, uint8_t *buf, uint32_t len)
{
    int32_t         status = SystemP_SUCCESS;
    int32_t         retVal = I2C_STS_ERR;
    EEPROM_Attrs   *attrs;
    I2C_Transaction i2cTransaction;
    uint32_t        i2cAddress;
    uint32_t        readLen, remainderLen;
    uint32_t        readOffset, remainderOffset;
    uint8_t         offsetBuf[2U];

    if (NULL == buf)
    {
        status = SystemP_FAILURE;
    }
    else
    {
        attrs = gEepromConfig->attrs;
        /* Validate address input */
        if ((offset + len) > attrs->size)
        {
            status = SystemP_FAILURE;
        }
    }

    if (i2c0_status_wait != 0x00)
    {
        // 判断这个状态的原因：是因为此函数调用I2C是阻塞的，所以要当I2C空闲时才能调用，如果状态不为0，说明其他地方正在用
        return -20;
    }

    sfp_pwr_lock();

    if (status == SystemP_SUCCESS)
    {
        i2cAddress = gEepromParams->i2cAddress;

        /* Calculate params for 64KB boundary crossing */
        readLen         = 0U;
        readOffset      = 0U;
        remainderOffset = offset;
        if (offset < EEPROM_AT24C_WRAP_OFFSET)
        {
            readLen = len;
            /* For crossing wrap boundary */
            if ((readLen + offset) > EEPROM_AT24C_WRAP_OFFSET)
            {
                readLen = (EEPROM_AT24C_WRAP_OFFSET - offset);
            }
            readOffset      = offset;
            remainderOffset = EEPROM_AT24C_WRAP_OFFSET;
        }
        remainderLen = len - readLen;

        /* Handle reads for less than 64KB boundary - if any */
        if (readLen != 0U)
        {
            /* Perform dummy write to set the right offset and read data */
            offsetBuf[0U] = (readOffset & 0xFF00U) >> 8U;
            offsetBuf[1U] = (readOffset & 0x00FFU);
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.writeBuf      = &offsetBuf[0U];
            i2cTransaction.writeCount    = 2U;
            i2cTransaction.readBuf       = buf;
            i2cTransaction.readCount     = readLen;
            i2cTransaction.targetAddress = i2cAddress;
            while (1)  // 这里只能用while，不能用for然后给个循环的最大值，因为不确定要读多少个字节
            {
                retVal = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
                lld_delay_us(5);
                if (retVal >= -9)
                {
                    break;
                }
            }
            status += retVal;
        }

        /* Handle reads for more than 64KB boundary - if any */
        if ((status == SystemP_SUCCESS) && (remainderLen != 0U))
        {
            /* For offset more than 64KB we need to perform seperate read
             * operation with I2C device address as +1 -> Bit 1 (A16) set to 1 */
            i2cAddress++;

            /* Perform dummy write operation to set the right offset */
            offsetBuf[0U] = (remainderOffset & 0xFF00U) >> 8U;
            offsetBuf[1U] = (remainderOffset & 0x00FFU);
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.writeBuf      = &offsetBuf[0U];
            i2cTransaction.writeCount    = 2U;
            i2cTransaction.targetAddress = i2cAddress;
            i2cTransaction.readBuf       = buf + readLen;
            i2cTransaction.readCount     = remainderLen;
            while (1)  // 这里只能用while，不能用for然后给个循环的最大值，因为不确定要读多少个字节
            {
                retVal = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
                lld_delay_us(5);
                if (retVal >= -9)
                {
                    break;
                }
            }
            status += retVal;
        }
    }

    sfp_pwr_unlock();

    return (status);
}

// 这个I2C驱动在原有的函数基础上添加了I2C调度逻辑，目的是不会阻塞等待，但是操作E2时，目前还是让他阻塞等待，后续可以根据实际情况修改
// For write operations, only page writing is allowed.
// If the first place to write is in the middle of a page,
// then you can only finish writing all the rest of this page before moving on to the next one.
int32_t MultiCoreEeprom_AT24C_write(uint32_t offset, const uint8_t *buf, uint32_t len)
{
    int32_t         status = SystemP_SUCCESS;
    int32_t         retVal = I2C_STS_ERR;
    EEPROM_Attrs   *attrs;
    I2C_Transaction i2cTransaction;
    uint32_t        i2cAddress;
    uint32_t        curWriteLen, curOffset, bytesWritten;
    uint8_t         pageWrBuf[EEPROM_WR_BUF_SIZE], dummyRead;

    if (NULL == buf)
    {
        status = SystemP_FAILURE;
    }
    else
    {
        attrs = gEepromConfig->attrs;
        /* Validate address input */
        if ((offset + len) > attrs->size)
        {
            status = SystemP_FAILURE;
        }
    }

    if (i2c0_status_wait != 0x00)
    {
        // 判断这个状态的原因：是因为此函数调用I2C是阻塞的，所以要当I2C空闲时才能调用，如果状态不为0，说明其他地方正在用
        return -20;
    }

    sfp_pwr_lock();

    if (status == SystemP_SUCCESS)
    {
        /* Perform page by page write operation */
        curOffset    = offset;
        bytesWritten = 0U;
        while (len > 0)
        {
            /* For offset more than 64KB we need to perform seperate write
             * operation with I2C device address as +1 -> Bit 1 (A16) set to 1 */
            i2cAddress = gEepromParams->i2cAddress;
            if (curOffset >= EEPROM_AT24C_WRAP_OFFSET)
            {
                i2cAddress++;
            }

            /* Calculate num bytes to write for this iteration */
            curWriteLen = attrs->pageSize;
            if (curOffset % attrs->pageSize)
            {
                /* For first non-page boundary writes */
                curWriteLen = attrs->pageSize - (curOffset % attrs->pageSize);
            }
            /* Adjust for last chunk */
            if (curWriteLen > len)
            {
                curWriteLen = len;
            }

            /* Perform dummy write operation to set the right offset */
            pageWrBuf[0U] = (curOffset & 0xFF00U) >> 8U;
            pageWrBuf[1U] = (curOffset & 0x00FFU);
            memcpy(&pageWrBuf[2U], buf + bytesWritten, curWriteLen);
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.writeBuf      = pageWrBuf;
            i2cTransaction.writeCount    = 2U + curWriteLen;
            i2cTransaction.targetAddress = i2cAddress;
            /* Perform write operation */
            while (1)  // 这里只能用while，不能用for然后给个循环的最大值，因为不确定要写多少个字节
            {
                retVal = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
                lld_delay_us(5);
                if (retVal >= -9)
                {
                    break;
                }
            }
            status += retVal;

            if (SystemP_SUCCESS != status)
            {
                /* return if the write operation is not successful. */
                break;
            }

            /* After write operation flash will not respond for write cycle time.
             * This is approximately 4ms (min). */
            lld_delay_us(4000);

            /* Wait for write to finish */
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.writeBuf      = pageWrBuf;
            i2cTransaction.writeCount    = 2U;
            i2cTransaction.readBuf       = &dummyRead;
            i2cTransaction.readCount     = 1U;
            i2cTransaction.targetAddress = i2cAddress;
            while (1U)  // 这里只能用while，不能用for然后给个循环的最大值，因为不确定要写多少个字节
            {
                retVal = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
                lld_delay_us(5);
                if (retVal >= -9)
                {
                    break;
                }
            }
            status += retVal;

            len -= curWriteLen;
            curOffset += curWriteLen;
            bytesWritten += curWriteLen;
        }
    }

    sfp_pwr_unlock();

    return (status);
}

// 注意：这个I2C驱动在原有的函数基础上添加了I2C调度逻辑，目的在于避免CPU一直等待I2C，使用时请务必小心！！！！！
// I2C的调度逻辑：当I2C需要等待时，就记录现场信息（执行到什么地方了），然后CPU退出去执行其他逻辑，等下一次再回到上一次等待的地方。
// It is only applicable to the blocking plus polling mode in the controller state.
int32_t MultiCoreI2C_transfer(uint32_t I2C_Config, I2C_Transaction *transaction)
{
    int32_t            status       = SystemP_SUCCESS;
    int32_t            retVal       = I2C_STS_ERR;
    uint8_t            ret_flag     = 0U;
    I2C_HwAttrs const *hwAttrs      = NULL;
    uint32_t           I2C_BaseAddr = 0;

    if (I2C_Config == CONFIG_I2C0)
    {
        i2c_status_wait  = i2c0_status_wait;
        i2c_wait_timeout = i2c0_wait_timeout;
    }
    else if (I2C_Config == CONFIG_I2C1)
    {
        i2c_status_wait  = i2c1_status_wait;
        i2c_wait_timeout = i2c1_wait_timeout;
    }

    if (i2c_status_wait)
    {
        goto i2c_transfer;
    }

    /* Spin till lock is acquired */
    while (1U)
    {
        if (I2C_Config == CONFIG_I2C0)
        {
            status = Spinlock_lock(CSL_SPINLOCK0_BASE, I2C0_SPINK_LOCK_ID);
        }
        else if (I2C_Config == CONFIG_I2C1)
        {
            status = Spinlock_lock(CSL_SPINLOCK0_BASE, I2C1_SPINK_LOCK_ID);
        }
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }

    if (transaction != NULL)
    {
        /* Get the pointer to the hwAttrs */
        hwAttrs      = (I2C_HwAttrs const *)gI2cConfig[I2C_Config].hwAttrs;
        I2C_BaseAddr = (uint32_t)AddrTranslateP_getLocalAddr(hwAttrs->baseAddr);

        if (transaction->timeout == 0U)
        {
            /* timeout cannot be NO_WAIT, set it to default value */
            transaction->timeout = SystemP_WAIT_FOREVER;
        }
    }
    else
    {
        ret_flag = 1U;
    }

    if ((ret_flag == 0U) && ((transaction->writeCount != 0U) || (transaction->readCount != 0U)))
    {
        /*
         * Clear the RX + TX FIFOs. If the previous transfer failed due to an error,
         * there's a possibility data could still be in the FIFO.
         */
        // 清除RX + TX fifo。如果先前的传输由于错误而失败，则有可能数据仍在FIFO中。
        I2CFIFOClear(I2C_BaseAddr, I2C_TX_MODE);
        I2CFIFOClear(I2C_BaseAddr, I2C_RX_MODE);

    i2c_transfer:
        retVal = MultiCoreI2C_primeTransfer(I2C_Config, transaction);  // I2C传输
        if (retVal <= -11 && retVal >= -18)
        {
            // 说明此时是需要等待I2C释放总线或读写完成，下一次还需回到上一次退出的地方，所以不解锁
            goto wait;
        }

        // I2C出错/超时或I2C读写成功
        i2c_status_wait = 0;
        i2c_wait_timeout = 0;  // 如果出错或超时，让i2c_wait_timeout为0，下一次重新从头开始操作MultiCoreI2C_transfer
    }

    if (I2C_Config == CONFIG_I2C0)
    {
        Spinlock_unlock(CSL_SPINLOCK0_BASE, I2C0_SPINK_LOCK_ID);
    }
    else if (I2C_Config == CONFIG_I2C1)
    {
        Spinlock_unlock(CSL_SPINLOCK0_BASE, I2C1_SPINK_LOCK_ID);
    }

wait:
    if (I2C_Config == CONFIG_I2C0)
    {
        i2c0_status_wait  = i2c_status_wait;
        i2c0_wait_timeout = i2c_wait_timeout;
    }
    else if (I2C_Config == CONFIG_I2C1)
    {
        i2c1_status_wait  = i2c_status_wait;
        i2c1_wait_timeout = i2c_wait_timeout;
    }

    return (retVal);
}

// 注意：这个I2C驱动在原有的函数基础上添加了I2C调度逻辑，目的在于避免CPU一直等待I2C，使用时请务必小心！！！！！
// I2C的调度逻辑：当I2C需要等待时，就记录现场信息（执行到什么地方了），然后CPU退出去执行其他逻辑，等下一次再回到上一次等待的地方。
// It is only applicable to the blocking plus polling mode in the controller state.
int32_t MultiCoreI2C_primeTransfer(uint32_t I2C_Config, I2C_Transaction *transaction)
{
    I2C_HwAttrs const *hwAttrs      = NULL;
    uint32_t           I2C_BaseAddr = 0;
    static int32_t     status       = I2C_STS_SUCCESS;
    static uint32_t    errStat = 0, fatalError = 0;
    static uint32_t    regVal;
    static uint32_t    xsa;
    static uint32_t    write_num = 0;  // 已经写了多少个字节
    static uint32_t    read_num  = 0;  // 已经读了多少个字节
    uint8_t            debug     = 0;  // 用于调试，可以控制程序是否进I2C调度逻辑

    /* Get the pointer to the hwAttrs */
    hwAttrs      = (I2C_HwAttrs const *)gI2cConfig[I2C_Config].hwAttrs;
    I2C_BaseAddr = (uint32_t)AddrTranslateP_getLocalAddr(hwAttrs->baseAddr);

    if (i2c_status_wait)
    {
        if (i2c_status_wait & I2C_WRITE_BUS_BUSY_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto write_bus_busy;
        }
        else if (i2c_status_wait & I2C_WRITE_T_READY_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto write_transmit_ready;
        }
        else if (i2c_status_wait & I2C_WRITE_REG_READY_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto write_register_ready;
        }
        else if (i2c_status_wait & I2C_WRITE_STOP_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto write_stop;
        }
        else if (i2c_status_wait & I2C_READ_BUS_BUSY_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto read_bus_busy;
        }
        else if (i2c_status_wait & I2C_READ_R_READY_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto read_receive_ready;
        }
        else if (i2c_status_wait & I2C_READ_REG_READY_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto read_register_ready;
        }
        else if (i2c_status_wait & I2C_READ_STOP_MASK)
        {
            i2c_wait_timeout++;
            if (i2c_wait_timeout > I2C_WAIT_TIMEOUT)
            {
                return I2C_STATUS_WAIT_TIMEOUT;
            }
            goto read_stop;
        }
    }

    // 执行到此处说明I2C要重新开始新的一轮数据传输，所以需要对数据进行初始化
    errStat    = 0;
    fatalError = 0;
    write_num  = 0;
    read_num   = 0;
    status     = I2C_STS_SUCCESS;

    /* clear all interrupts */
    I2CControllerIntClearEx(I2C_BaseAddr, I2C_INT_ALL);

    if (transaction->controllerMode)
    {
        if (transaction->expandSA == (bool)true)
        {
            /* enable the 10-bit address mode */
            xsa = I2C_CFG_10BIT_TARGET_ADDR;
        }
        else
        {
            /* enable the 7-bit address mode */
            xsa = I2C_CFG_7BIT_TARGET_ADDR;
        }

        /* In controller mode, set the I2C target address */
        I2CControllerTargetAddrSet(I2C_BaseAddr, transaction->targetAddress);

        if ((uint32_t)transaction->writeCount != 0U)
        {
            /* set number of bytes to write */
            I2CSetDataCount(I2C_BaseAddr, (uint32_t)transaction->writeCount);

            /* set to controller transmitter mode */
            regVal = I2C_CFG_MST_TX | xsa;
            if ((gI2cParams[I2C_Config].bitRate == I2C_1P0MHZ) || (gI2cParams[I2C_Config].bitRate == I2C_3P4MHZ))
            {
                regVal |= I2C_CFG_HS_MOD;
            }

            /* wait for bus busy */
        write_bus_busy:
            if ((I2CControllerBusBusy(I2C_BaseAddr) == 1) || debug)
            {
                i2c_status_wait |= 0x01 << I2C_WRITE_BUS_BUSY_SHIFT;
                return I2C_STATUS_W_BUS_BUSY;
            }
            i2c_status_wait &= ~(0x01 << I2C_WRITE_BUS_BUSY_SHIFT);
            i2c_wait_timeout = 0;

            I2CControllerControl(I2C_BaseAddr, regVal);

            /* generate start */
            I2CControllerStart(I2C_BaseAddr);

            while ((uint32_t)transaction->writeCount != 0U)
            {
            write_transmit_ready:
                /* wait for transmit ready or error */
                if (((I2CControllerIntRawStatusEx(I2C_BaseAddr, I2C_INT_TRANSMIT_READY) == 0U) &&
                     (I2CControllerIntRawStatusEx(I2C_BaseAddr,
                                                  I2C_INT_ARBITRATION_LOST | I2C_INT_NO_ACK | I2C_INT_ACCESS_ERROR |
                                                      I2C_INT_STOP_CONDITION) == 0U)) ||
                    debug)
                {
                    i2c_status_wait |= 0x01 << I2C_WRITE_T_READY_SHIFT;
                    return I2C_STATUS_W_T_READY;
                }
                i2c_status_wait &= ~(0x01 << I2C_WRITE_T_READY_SHIFT);
                i2c_wait_timeout = 0;

                errStat = I2CControllerIntRawStatusEx(I2C_BaseAddr,
                                                      I2C_INT_ARBITRATION_LOST | I2C_INT_NO_ACK | I2C_INT_ACCESS_ERROR);

                /* if we get an error, do a stop and return failure */
                if (errStat != 0U)
                /* if we get an error, do a stop and return failure */
                {
                    fatalError = 1U;
                    break;
                }
                /* write byte and increase data pointer to next byte */
                I2CControllerDataPut(I2C_BaseAddr, *((uint8_t *)transaction->writeBuf + write_num));
                write_num++;

                /* clear transmit ready interrupt */
                I2CControllerIntClearEx(I2C_BaseAddr, I2C_INT_TRANSMIT_READY);

                if (write_num >= (uint32_t)transaction->writeCount)
                {
                    break;
                }
            }

            if (fatalError == 0U)
            {
            write_register_ready:
                /* wait for register access ready */
                if (((I2CControllerIntRawStatus(I2C_BaseAddr) & I2C_INT_ADRR_READY_ACESS) == 0) || debug)
                {
                    i2c_status_wait |= 0x01 << I2C_WRITE_REG_READY_SHIFT;
                    return I2C_STATUS_W_REG_READY;
                }
                i2c_status_wait &= ~(0x01 << I2C_WRITE_REG_READY_SHIFT);
                i2c_wait_timeout = 0;
            }

            if ((errStat & I2C_INT_ARBITRATION_LOST) == I2C_INT_ARBITRATION_LOST)
            {
                status = I2C_STS_ERR_ARBITRATION_LOST;
            }
            else if ((errStat & I2C_INT_NO_ACK) == I2C_INT_NO_ACK)
            {
                status = I2C_STS_ERR_NO_ACK;
            }
            else if ((errStat & I2C_INT_ACCESS_ERROR) == I2C_INT_ACCESS_ERROR)
            {
                status = I2C_STS_ERR_ACCESS_ERROR;
            }
            else
            {
                status = I2C_STS_SUCCESS;
            }

            if ((uint32_t)transaction->readCount == 0U)
            {
                /* generate stop when there is no read following by write */
                I2CControllerStop(I2C_BaseAddr);

                if (fatalError == 0U)
                {
                write_stop:
                    /* wait for stop to happen and wait for register access ready */
                    if ((((I2CControllerIntRawStatus(I2C_BaseAddr) & I2C_INT_STOP_CONDITION) == 0) ||
                         ((I2CControllerIntRawStatus(I2C_BaseAddr) & I2C_INT_ADRR_READY_ACESS) == 0)) ||
                        debug)
                    {
                        i2c_status_wait |= 0x01 << I2C_WRITE_STOP_SHIFT;
                        return I2C_STATUS_W_STOP;
                    }
                    i2c_status_wait &= ~(0x01 << I2C_WRITE_STOP_SHIFT);
                    i2c_wait_timeout = 0;
                }
            }
        }

        if (((uint32_t)transaction->readCount != 0U) && (status == I2C_STS_SUCCESS))
        {
            /* clear all interrupts */
            I2CControllerIntClearEx(I2C_BaseAddr, I2C_INT_ALL);

            /* set number of bytes to read */
            I2CSetDataCount(I2C_BaseAddr, (uint32_t)transaction->readCount);

            /* set to controller receiver mode */
            regVal = I2C_CFG_MST_RX | xsa;
            if ((gI2cParams[I2C_Config].bitRate == I2C_1P0MHZ) || (gI2cParams[I2C_Config].bitRate == I2C_3P4MHZ))
            {
                regVal |= I2C_CFG_HS_MOD;
            }

            /* wait for bus not busy.
             * Check bus busy for read-only transfers to support
             * repeat start condition during write address and read data.
             */
            if (((uint8_t *)transaction->writeBuf) == NULL)
            {
            read_bus_busy:
                if ((I2CControllerBusBusy(I2C_BaseAddr) == 1) || debug)
                {
                    i2c_status_wait |= 0x01 << I2C_READ_BUS_BUSY_SHIFT;
                    return I2C_STATUS_R_BUS_BUSY;
                }
                i2c_status_wait &= ~(0x01 << I2C_READ_BUS_BUSY_SHIFT);
                i2c_wait_timeout = 0;
            }

            I2CControllerControl(I2C_BaseAddr, regVal);

            /* generate start */
            I2CControllerStart(I2C_BaseAddr);

            while ((uint32_t)transaction->readCount != 0U)
            {
            read_receive_ready:
                /* wait for receive ready or error */
                if (((I2CControllerIntRawStatusEx(I2C_BaseAddr, I2C_INT_RECV_READY) == 0U) &&
                     (I2CControllerIntRawStatusEx(
                          I2C_BaseAddr, I2C_INT_ARBITRATION_LOST | I2C_INT_NO_ACK | I2C_INT_ACCESS_ERROR) == 0U)) ||
                    debug)
                {
                    i2c_status_wait |= 0x01 << I2C_READ_R_READY_SHIFT;
                    return I2C_STATUS_R_R_READY;
                }
                i2c_status_wait &= ~(0x01 << I2C_READ_R_READY_SHIFT);
                i2c_wait_timeout = 0;

                errStat = I2CControllerIntRawStatusEx(I2C_BaseAddr,
                                                      I2C_INT_ARBITRATION_LOST | I2C_INT_NO_ACK | I2C_INT_ACCESS_ERROR);

                /* if we get an error, do a stop and return failure */
                if (errStat != 0U)
                {
                    fatalError = 1U;
                    break;
                }

                /* read byte and increase data pointer to next byte */
                *((uint8_t *)transaction->readBuf + read_num) = (uint8_t)I2CControllerDataGet(I2C_BaseAddr);
                read_num++;

                /* clear receive ready interrupt */
                I2CControllerIntClearEx(I2C_BaseAddr, I2C_INT_RECV_READY);

                if (read_num >= (uint32_t)transaction->readCount)
                {
                    break;
                }
            }

            if (fatalError == 0U)
            {
            read_register_ready:
                /* wait for register access ready */
                if (((I2CControllerIntRawStatus(I2C_BaseAddr) & I2C_INT_ADRR_READY_ACESS) == 0) || debug)
                {
                    i2c_status_wait |= 0x01 << I2C_READ_REG_READY_SHIFT;
                    return I2C_STATUS_R_REG_READY;
                }
                i2c_status_wait &= ~(0x01 << I2C_READ_REG_READY_SHIFT);
                i2c_wait_timeout = 0;
            }

            if ((errStat & I2C_INT_ARBITRATION_LOST) == I2C_INT_ARBITRATION_LOST)
            {
                status = I2C_STS_ERR_ARBITRATION_LOST;
            }
            else if ((errStat & I2C_INT_NO_ACK) == I2C_INT_NO_ACK)
            {
                status = I2C_STS_ERR_NO_ACK;
            }
            else if ((errStat & I2C_INT_ACCESS_ERROR) == I2C_INT_ACCESS_ERROR)
            {
                status = I2C_STS_ERR_ACCESS_ERROR;
            }
            else
            {
                status = I2C_STS_SUCCESS;
            }

            /* generate stop when requested */
            I2CControllerStop(I2C_BaseAddr);

            if (fatalError == 0U)
            {
            read_stop:
                /* wait for stop to happen and wait for register access ready */
                if ((((I2CControllerIntRawStatus(I2C_BaseAddr) & I2C_INT_STOP_CONDITION) == 0) ||
                     ((I2CControllerIntRawStatus(I2C_BaseAddr) & I2C_INT_ADRR_READY_ACESS) == 0)) ||
                    debug)
                {
                    i2c_status_wait |= 0x01 << I2C_READ_STOP_SHIFT;
                    return I2C_STATUS_R_STOP;
                }
                i2c_status_wait &= ~(0x01 << I2C_READ_STOP_SHIFT);
                i2c_wait_timeout = 0;
            }
        }
    }

    return status;
}