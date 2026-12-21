/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       led.c
 *@author     jinyangh
 *@date       2025.08.12
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.08.12  1.0       jinyangh    example
 ******************************************************************************/
#ifdef CORE_R5F1
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "led.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
uint8_t continue_flag_led          = 0; //记录下一次操作led灯时应该继续的位置
uint8_t continue_flag_pca9555_led  = 0; //记录下一次操作pca9555控制的led灯时应该继续的位置
uint8_t gpio_led_pin[GPIO_LED_NUM] = {M_GPIO_LED0_PIN, M_GPIO_LED1_PIN, M_GPIO_LED2_PIN, M_GPIO_LED3_PIN, M_GPIO_LED4_PIN};
uint8_t pca9555_led[4]             = {0xff, 0xff, 0xff, 0xff}; //用于记录pca9555控制的led灯状态值，1为灭，0为亮（0-1表示底板，2-3表示子板）
uint8_t led_id_map[31]             = {0, 1, 2, 3, 4, 0, 5, 1, 6, 2, 7, 3, 8, 4, 9,
               7, 6, 5, 4, 3, 2, 1, 0, 15, 14, 12, 13, 10, 11, 9, 8};

extern uint8_t  i2c1_status_wait;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static int32_t pca9555_led_set(uint8_t led_id, led_state led_status, board_id board);
static int32_t gpio_led_init(void);
static int32_t gpio_led_set(uint8_t gpio_led_id, led_state led_status);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * @brief         : led初始化，让所有led熄灭
 * @return        : 状态码
 *               0: 正确
 *         -1 ~ -9: I2C错误码
 *             -11: I2C写时总线繁忙
 *             -12: I2C写数据时传输等待
 *             -13: I2C写数据完后等待寄存器访问就绪
 *             -14: I2C写完数据后不需要读时，发送stop等待
 *             -15: I2C读时总线繁忙
 *             -16: I2C读数据时接收等待
 *             -17: I2C读数据完后等待寄存器访问就绪
 *             -18: I2C读完数据后，发送stop等待
 *             -19: I2C等待超时
 *             -20: I2C不空闲，其他地方正在用
 */
int32_t led_init(void)
{
    uint8_t         txBuffer[3];
    int32_t         status = SystemP_SUCCESS;
    uint8_t         deviceAddress[2] = {MC_PCA9555_LED_ADDR, CSA_PCA9555_LED_ADDR};
    I2C_Transaction i2cTransaction;

    gpio_led_init();

    memset(pca9555_led, 0xFF, sizeof(pca9555_led));

    if (i2c1_status_wait != 0x00)
    {
        // 判断这个状态的原因：是因为此函数调用I2C是阻塞的，所以要当I2C空闲时才能调用，如果状态不为0，说明其他地方正在用
        return -20;
    }

    for (uint8_t j = 0; j < 2; j++)
    {
        if (status == SystemP_SUCCESS)
        {
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.writeBuf      = txBuffer;
            i2cTransaction.writeCount    = 3;
            i2cTransaction.targetAddress = deviceAddress[j];
            txBuffer[0]                  = PCA9555_CMD_BYTE_REG6;
            txBuffer[1]                  = 0x00;
            txBuffer[2]                  = 0x00; //输出模式
            for (uint32_t i = 0; i < LED_BLOCK_TIMEOUT_MAX; i++)
            {
                status = MultiCoreI2C_transfer(CONFIG_I2C1, &i2cTransaction);
                if (status > -11 || status < -18)
                {
                    // I2C成功或出错或超时
                    break;
                }
            }
        }

        if (status == SystemP_SUCCESS)
        {
            I2C_Transaction_init(&i2cTransaction);
            i2cTransaction.writeBuf      = txBuffer;
            i2cTransaction.writeCount    = 3;
            i2cTransaction.targetAddress = deviceAddress[j];
            txBuffer[0]                  = PCA9555_CMD_BYTE_REG2;
            txBuffer[1]                  = 0xFF;
            txBuffer[2]                  = 0xFF; //输出高电平，熄灭LED
            for (uint32_t i = 0; i < LED_BLOCK_TIMEOUT_MAX; i++)
            {
                status = MultiCoreI2C_transfer(CONFIG_I2C1, &i2cTransaction);
                if (status > -11 || status < -18)
                {
                    // I2C成功或出错或超时
                    break;
                }
            }
        }
    }
    return status;
}

/**
 * @brief             : 设置led模式
 * @param led_id      : led编号（取值范围：2~32，和机箱上导光柱的数字对应，1为电源灯，7,9,11,13是4个R核运行状态指示灯）
 * @param led_status  : led_on：亮，led_off：灭
 * @return            : 状态码
 *                   0: 正确
 *             -1 ~ -9: I2C错误码
 *                 -10: led编号超出范围
 *                 -11: I2C写时总线繁忙
 *                 -12: I2C写数据时传输等待
 *                 -13: I2C写数据完后等待寄存器访问就绪
 *                 -14: I2C写完数据后不需要读时，发送stop等待
 *                 -15: I2C读时总线繁忙
 *                 -16: I2C读数据时接收等待
 *                 -17: I2C读数据完后等待寄存器访问就绪
 *                 -18: I2C读完数据后，发送stop等待
 *                 -19: I2C等待超时
 */
int32_t led_set(uint8_t led_id, led_state led_status)
{
    int32_t status = SystemP_SUCCESS;
    uint8_t led_board = 0;

    if (led_id < 2 || led_id > 32 || led_id == 7 || led_id == 9 || led_id == 11 || led_id == 13)
    {
        return -10;
    }

    // 将机箱led id转换成原理图led id顺序
    led_board = led_id_map[led_id - 2];

    if (continue_flag_led & LED_MASK_MC)
    {
        goto mc_pca9555_led;
    }
    else if(continue_flag_led & LED_MASK_CSA)
    {
        goto csa_pca9555_led;
    }

    if (led_id <= 16) //底板led
    {
        if (led_id == 15) //gpio控制的led
        {
            status = gpio_led_set(led_board, led_status);
        }
        else //pca9555控制的led
        {
        mc_pca9555_led:
            status = pca9555_led_set(led_board, led_status, mc);
            if (status <= -11 && status >= -18)
            {
                continue_flag_led |= 0x01 << LED_SHIFT_MC;
                return status;
            }
            continue_flag_led &= ~(0x01 << LED_SHIFT_MC);
        }
    }
    else //子板led
    {
    csa_pca9555_led:
        status = pca9555_led_set(led_board, led_status, csa);
        if (status <= -11 && status >= -18)
        {
            continue_flag_led |= 0x01 << LED_SHIFT_CSA;
            return status;
        }
        continue_flag_led &= ~(0x01 << LED_SHIFT_CSA);
    }

    return status;
}

/**
 * @brief             : 设置pca9555控制的led模式
 * @param led_id      : led编号，和原理图上的顺序对应（mc板取值范围：0~9，csa板取值范围：0~15）
 * @param led_status  : led_on：亮，led_off：灭
 * @param board       : 板ID（mc：底板，csa：子板）
 * @return            : 状态码
 *                   0: 正确
 *             -1 ~ -9: I2C错误码
 *                 -10: led编号超出范围
 *                 -11: I2C写时总线繁忙
 *                 -12: I2C写数据时传输等待
 *                 -13: I2C写数据完后等待寄存器访问就绪
 *                 -14: I2C写完数据后不需要读时，发送stop等待
 *                 -15: I2C读时总线繁忙
 *                 -16: I2C读数据时接收等待
 *                 -17: I2C读数据完后等待寄存器访问就绪
 *                 -18: I2C读完数据后，发送stop等待
 *                 -19: I2C等待超时
 */
static int32_t pca9555_led_set(uint8_t led_id, led_state led_status, board_id board)
{
    int32_t                status = SystemP_SUCCESS;
    uint8_t                led_id_max = 9;
    uint8_t                targetAddress_led = MC_PCA9555_LED_ADDR;
    static uint8_t         txBuffer[2];
    static I2C_Transaction i2cTransaction;

    if (board == csa)
    {
        led_id_max = 15;
        targetAddress_led = CSA_PCA9555_LED_ADDR;
    }
    if (led_id > led_id_max)
    {
        return -10;
    }

    if (continue_flag_pca9555_led & PCA9555_LED_MASK)
    {
        goto pca9555_led;
    }

    if (led_id <= 7)
    {
        txBuffer[0] = PCA9555_CMD_BYTE_REG2;
        txBuffer[1] = (pca9555_led[board * 2] & (~(1 << led_id))) | (led_status << led_id);
    }
    else
    {
        txBuffer[0] = PCA9555_CMD_BYTE_REG3;
        txBuffer[1] = (pca9555_led[board * 2 + 1] & (~(1 << (led_id-8)))) | (led_status << (led_id-8));
    }

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 2;
    i2cTransaction.targetAddress = targetAddress_led;
pca9555_led:
    status = MultiCoreI2C_transfer(CONFIG_I2C1, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_pca9555_led |= 0x01 << PCA9555_LED_SHIFT;
            return status;
        }

        continue_flag_pca9555_led &= ~(0x01 << PCA9555_LED_SHIFT);
        return status;
    }
    continue_flag_pca9555_led &= ~(0x01 << PCA9555_LED_SHIFT);
    pca9555_led[board * 2 + (led_id > 7)] = txBuffer[1]; // 更新led状态

    return status;
}

/**
 * @brief         : 初始化gpio控制的led，全熄灭
 * @return        : 0: 初始化正确，-1: 初始化失败
 */
static int32_t gpio_led_init(void)
{
    int32_t  status = SystemP_SUCCESS;
    uint32_t baseAddr;

    baseAddr = (uint32_t) AddrTranslateP_getLocalAddr(CSL_GPIO1_BASE);
    for (uint8_t i = 4; i < GPIO_LED_NUM; i++) //因为前4个LED是被用作4个R核的运行状态指示
    {
        GPIO_setDirMode(baseAddr, gpio_led_pin[i], GPIO_DIRECTION_OUTPUT);
        status = gpio_led_set(i, led_off);
        if (status != SystemP_SUCCESS)
        {
            return status;
        }
    }
    return status;
}

/**
 * @brief             : 设置gpio控制的led模式
 * @param gpio_led_id : led编号（取值范围：0~4，和原理图上的顺序对应）
 * @param led_status  : led_on：亮，led_off：灭
 * @return            : 状态码
 *                   0: 正确
 *                 -10: led编号超出范围
 */
static int32_t gpio_led_set(uint8_t gpio_led_id, led_state led_status)
{
    if (gpio_led_id >= GPIO_LED_NUM)
    {
        return -10;
    }

    if (led_status == led_on)
    {
        GPIO_pinWriteLow((uint32_t)AddrTranslateP_getLocalAddr(CSL_GPIO1_BASE), gpio_led_pin[gpio_led_id]);
    }
    else
    {
        GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(CSL_GPIO1_BASE), gpio_led_pin[gpio_led_id]);
    }

    return SystemP_SUCCESS;
}
#endif