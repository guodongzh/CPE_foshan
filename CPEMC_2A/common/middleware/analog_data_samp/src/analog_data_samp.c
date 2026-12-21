/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       analog_data_samp.c
 *@author     jinyangh
 *@date       2025.07.29
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.07.29  1.0       jinyangh    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "analog_data_samp.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// 记录下一次读模拟数据时，应该继续的位置
// 0x00001: csa子板光模块0的光功率
// 0x00002: csa子板光模块1的光功率
// 0x00004: csa子板光模块2的光功率
// 0x00008: csa子板光模块3的光功率
// 0x00010: csa子板光模块4的光功率
// 0x00020: csa子板光模块5的光功率
// 0x00040: csa子板光模块6的光功率
// 0x00080: csa子板光模块7的光功率
// 0x00100: 主控板的温度
// 0x00200: 主控板电源电压
// 0x00400: mc主控板光模块0的光功率
// 0x00800: mc主控板光模块1的光功率
// 0x01000: mc主控板光模块2的光功率
// 0x02000: mc主控板光模块3的光功率
// 0x04000: mc主控板光模块4的光功率
// 0x08000: mc主控板光模块5的光功率
// 0x10000: mc主控板光模块6的光功率
// 0x20000: mc主控板光模块7的光功率
uint32_t continue_flag_data = 0;

uint8_t no_sfp_flag = 0; // 用于标记此处正在操作的光笼子没有插入光模块

// CSA板的SFP光功率
// 0x02: 关闭pca9546通道的位置
// 0x04: 切换pca9546通道的位置
// 0x08: 读光模块的光功率的位置
uint8_t continue_flag_sfp = 0;   // 记录下一次读光功率时，应该继续的位置

// MC板的SFP光功率
// 0x02: 关闭pca9546通道的位置
// 0x04: 切换pca9546通道的位置
// 0x08: 读光模块的光功率的位置
uint8_t continue_flag_sfp_mc = 0;   // 记录下一次读光功率时，应该继续的位置

// 主控板的温度
// 0x01: 读取温度的位置
uint8_t continue_flag_tmp = 0;  // 记录下一次读温度时，应该继续的位置

// 主控板电源电压
uint8_t continue_flag_voltage = 0;  // 记录下一次读主控板电源电压时，应该继续的位置
uint8_t voltage_timeout       = 0;

uint8_t read_all_finish_flag                  = 0;    //用于表示是否已经读完一轮模拟数据了
uint8_t read_data_ok_flag                     = 0;    //用于表示是否已经读完一个完整的模拟数据了

analog_data_t g_analog_data __attribute__((aligned(128), section(".bss.analog_shared_mem"), used));

extern uint8_t  i2c1_status_wait;

// SOC温度（A53、DDR controller）
SDL_VTM_InstTs inst[2] = {SDL_VTM_INSTANCE_TS_0, SDL_VTM_INSTANCE_TS_1};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void    adcInit(uint32_t baseAddr);
static int32_t adcConfig(uint32_t baseAddr);
static int32_t adcStart(uint32_t baseAddr);
static int32_t adcStop(uint32_t baseAddr);
static uint8_t prvBcdToDec(uint8_t ucBcd);
static uint8_t prvDecToBcd(uint8_t ucDec);
static int32_t get_rtc_data(void);
static void    get_cpu_temp(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * @brief : 光功率相关的硬件锁
 *          因为光模块中E2的地址和板卡上E2的地址一样，
 *          在操作板卡E2读写数据时，将PCA9546关闭，禁止访问光模块中的E2
 */
void sfp_pwr_lock(void)
{
    int32_t status = SystemP_FAILURE;

    /* Spin till lock is acquired */
    while (1U)
    {
        status = Spinlock_lock(CSL_SPINLOCK0_BASE, SFP_PWR_SPINK_LOCK_ID);
        if (status == SPINLOCK_LOCK_STATUS_FREE)
        {
            break; /* Free and taken */
        }
    }
}

/**
 * @brief : 光功率相关的硬件锁
 *          因为光模块中E2的地址和板卡上E2的地址一样，
 *          在操作板卡E2读写数据时，将PCA9546关闭，禁止访问光模块中的E2
 */
void sfp_pwr_unlock(void)
{
    Spinlock_unlock(CSL_SPINLOCK0_BASE, SFP_PWR_SPINK_LOCK_ID);
}
#ifdef CORE_R5F0
/**
 * @brief         : 按通道号读取CSA板的SFP光功率: I2C0
 * @param channel : 通道号，范围0~7（此通道号以pca9546的通道号为准）
 * @return        : 状态码
 *               0: 正确
 *         -1 ~ -9: I2C错误码
 *             -10: 通道号错误（从-10开始是为了避开I2C_StatusCode）
 *             -11: I2C写时总线繁忙
 *             -12: I2C写数据时传输等待
 *             -13: I2C写数据完后等待寄存器访问就绪
 *             -14: I2C写完数据后不需要读时，发送stop等待
 *             -15: I2C读时总线繁忙
 *             -16: I2C读数据时接收等待
 *             -17: I2C读数据完后等待寄存器访问就绪
 *             -18: I2C读完数据后，发送stop等待
 *             -19: I2C等待超时
 */
int32_t csa_sfp_pwr(uint8_t channel)
{
    static uint8_t         txBuffer[1];
    static uint8_t         rxBuffer[4];
    static uint8_t         deviceAddress[2]   = {0x70, 0x72};
    static uint8_t         pca9546_channel[4] = {0x01, 0x02, 0x04, 0x08};  // 选择通道0~3
    static I2C_Transaction i2cTransaction;
    int32_t                status;

    if (channel < 0 || channel > 7)
    {
        return -10;
    }

    if (continue_flag_sfp)
    {
        if (continue_flag_sfp & AN_SFP_PWR_CH_CLOSE_MASK)
        {
            goto channel_close;
        }
        else if (continue_flag_sfp & AN_SFP_PWR_SW_CH_MASK)
        {
            goto switch_channel;
        }
        else if (continue_flag_sfp & AN_SFP_PWR_RD_DATA_MASK)
        {
            goto read_sfp_pwr;
        }
    }

    sfp_pwr_lock(); // 新的一个光模块读光功率时，禁止访问板卡的E2模块

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.targetAddress = deviceAddress[channel > 3];
    txBuffer[0]                  = pca9546_channel[channel % 4];
switch_channel:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_sfp |= 0x01 << AN_SFP_PWR_SW_CH_SHIFT;
            return status;
        }

        continue_flag_sfp &= ~(0x01 << AN_SFP_PWR_SW_CH_SHIFT);
        goto pca9546_close;
    }
    continue_flag_sfp &= ~(0x01 << AN_SFP_PWR_SW_CH_SHIFT);

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.readBuf       = rxBuffer;
    i2cTransaction.readCount     = 4;
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.targetAddress = (0xA2 >> 1);  // 监测寄存器
    txBuffer[0]                  = 0x66;         // 检测寄存器的102位置
    //    i2cTransaction.targetAddress = (0xA0 >> 1); //固定值寄存器
    //    txBuffer[0]                  = 0x38;        //读出一个固定值
    memset(rxBuffer, 0x00, 4);
read_sfp_pwr:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_sfp |= 0x01 << AN_SFP_PWR_RD_DATA_SHIFT;
            return status;
        }

        continue_flag_sfp &= ~(0x01 << AN_SFP_PWR_RD_DATA_SHIFT);
        if (I2C_STS_ERR_NO_ACK == status)
        {
            no_sfp_flag = 1;
        }
        goto pca9546_close;
    }
    else
    {
        g_analog_data.csa_sfp_avg_pwr[2 * channel]     = ((uint16_t)rxBuffer[0]) << 8 | rxBuffer[1];
        g_analog_data.csa_sfp_avg_pwr[2 * channel + 1] = ((uint16_t)rxBuffer[2]) << 8 | rxBuffer[3];
        cache_wb_com(&g_analog_data.csa_sfp_avg_pwr, sizeof(g_analog_data.csa_sfp_avg_pwr), CacheP_TYPE_ALL);
    }
    continue_flag_sfp &= ~(0x01 << AN_SFP_PWR_RD_DATA_SHIFT);

pca9546_close:
    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.targetAddress = deviceAddress[channel > 3];
    txBuffer[0]                  = 0x00;  // 关闭PCA9546的通道
channel_close:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_sfp |= 0x01 << AN_SFP_PWR_CH_CLOSE_SHIFT;
            return status;
        }

        continue_flag_sfp &= ~(0x01 << AN_SFP_PWR_CH_CLOSE_SHIFT);
        sfp_pwr_unlock();
        return status;
    }
    continue_flag_sfp &= ~(0x01 << AN_SFP_PWR_CH_CLOSE_SHIFT);

    sfp_pwr_unlock(); // 一个光功率完整读取完毕后，关闭了PCA9546，此时可以操作板卡的E2模块

    return SystemP_SUCCESS;
}

/**
 * @brief         : 按通道号读取mc板的SFP光功率: I2C0
 * @param channel : 通道号，范围0~7（此通道号以pca9546的通道号为准）
 * @return        : 状态码
 *               0: 正确
 *         -1 ~ -9: I2C错误码
 *             -10: 通道号错误（从-10开始是为了避开I2C_StatusCode）
 *             -11: I2C写时总线繁忙
 *             -12: I2C写数据时传输等待
 *             -13: I2C写数据完后等待寄存器访问就绪
 *             -14: I2C写完数据后不需要读时，发送stop等待
 *             -15: I2C读时总线繁忙
 *             -16: I2C读数据时接收等待
 *             -17: I2C读数据完后等待寄存器访问就绪
 *             -18: I2C读完数据后，发送stop等待
 *             -19: I2C等待超时
 */
int32_t mc_sfp_pwr(uint8_t channel)
{
    static uint8_t         txBuffer[1];
    static uint8_t         rxBuffer[4];
    static uint8_t         deviceAddress[2]   = {0x74, 0x75};
    static uint8_t         pca9546_channel[4] = {0x01, 0x02, 0x04, 0x08};  // 选择通道0~3
    static I2C_Transaction i2cTransaction;
    int32_t                status;

    if (channel < 0 || channel > 7)
    {
        return -10;
    }

    if (continue_flag_sfp_mc)
    {
        if (continue_flag_sfp_mc & AN_SFP_PWR_CH_CLOSE_MASK_MC)
        {
            goto channel_close;
        }
        else if (continue_flag_sfp_mc & AN_SFP_PWR_SW_CH_MASK_MC)
        {
            goto switch_channel;
        }
        else if (continue_flag_sfp_mc & AN_SFP_PWR_RD_DATA_MASK_MC)
        {
            goto read_sfp_pwr;
        }
    }

    sfp_pwr_lock(); // 新的一个光模块读光功率时，禁止访问板卡的E2模块

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.targetAddress = deviceAddress[channel > 3];
    txBuffer[0]                  = pca9546_channel[channel % 4];
switch_channel:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_sfp_mc |= 0x01 << AN_SFP_PWR_SW_CH_SHIFT_MC;
            return status;
        }

        continue_flag_sfp_mc &= ~(0x01 << AN_SFP_PWR_SW_CH_SHIFT_MC);
        goto pca9546_close;
    }
    continue_flag_sfp_mc &= ~(0x01 << AN_SFP_PWR_SW_CH_SHIFT_MC);

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.readBuf       = rxBuffer;
    i2cTransaction.readCount     = 4;
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.targetAddress = (0xA2 >> 1);  // 监测寄存器
    txBuffer[0]                  = 0x66;         // 检测寄存器的102位置
    //    i2cTransaction.targetAddress = (0xA0 >> 1); //固定值寄存器
    //    txBuffer[0]                  = 0x38;        //读出一个固定值
    memset(rxBuffer, 0x00, 4);
read_sfp_pwr:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_sfp_mc |= 0x01 << AN_SFP_PWR_RD_DATA_SHIFT_MC;
            return status;
        }

        continue_flag_sfp_mc &= ~(0x01 << AN_SFP_PWR_RD_DATA_SHIFT_MC);
        if (I2C_STS_ERR_NO_ACK == status)
        {
            no_sfp_flag = 1;
        }
        goto pca9546_close;
    }
    else
    {
        g_analog_data.mc_sfp_avg_pwr[2 * channel]     = ((uint16_t)rxBuffer[0]) << 8 | rxBuffer[1];
        g_analog_data.mc_sfp_avg_pwr[2 * channel + 1] = ((uint16_t)rxBuffer[2]) << 8 | rxBuffer[3];
        cache_wb_com(&g_analog_data.mc_sfp_avg_pwr, sizeof(g_analog_data.mc_sfp_avg_pwr), CacheP_TYPE_ALL);
    }
    continue_flag_sfp_mc &= ~(0x01 << AN_SFP_PWR_RD_DATA_SHIFT_MC);

pca9546_close:
    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.targetAddress = deviceAddress[channel > 3];
    txBuffer[0]                  = 0x00;  // 关闭PCA9546的通道
channel_close:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_sfp_mc |= 0x01 << AN_SFP_PWR_CH_CLOSE_SHIFT_MC;
            return status;
        }

        continue_flag_sfp_mc &= ~(0x01 << AN_SFP_PWR_CH_CLOSE_SHIFT_MC);
        sfp_pwr_unlock();
        return status;
    }
    continue_flag_sfp_mc &= ~(0x01 << AN_SFP_PWR_CH_CLOSE_SHIFT_MC);

    sfp_pwr_unlock(); // 一个光功率完整读取完毕后，关闭了PCA9546，此时可以操作板卡的E2模块

    return SystemP_SUCCESS;
}

/**
 * @brief         : 读取主控板的温度: I2C0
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
 */
int32_t mc_temperature(void)
{
    static uint8_t         txBuffer[1] = {0};
    static uint8_t         rxBuffer[2] = {0};
    static I2C_Transaction i2cTransaction;
    int16_t                temperature_temp;
    int32_t                status;

    if (continue_flag_tmp & AN_TMP_MASK)
    {
        goto read_temperature;
    }

    /* Select result register */
    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.readBuf       = rxBuffer;
    i2cTransaction.readCount     = 2;
    i2cTransaction.targetAddress = TMP75Q1_I2C0_ADDR;
    txBuffer[0]                  = TMP75Q1_RESULT_REG;
    rxBuffer[0] = rxBuffer[1] = 0;
read_temperature:
    status = MultiCoreI2C_transfer(CONFIG_I2C0, &i2cTransaction);
    if (status != SystemP_SUCCESS)
    {
        if (status <= -11 && status >= -18)
        {
            continue_flag_tmp |= 0x01 << AN_TMP_SHIFT;
            return status;
        }

        continue_flag_tmp &= ~(0x01 << AN_TMP_SHIFT);
        return status;
    }
    continue_flag_tmp &= ~(0x01 << AN_TMP_SHIFT);

    temperature_temp = ((uint16_t)rxBuffer[0] << 8) | (rxBuffer[1]);
    temperature_temp = temperature_temp >> 4;

    // 如果temperature的第12位设置为“1”（相当于读取的第一个字节的第8位），那么我们有一个2的补码负值，需要进行符号扩展
    if (rxBuffer[0] & 0x80)
    {
        temperature_temp |= 0xF000;
    }

    g_analog_data.temperature = (float)temperature_temp / 16.0f;
    cache_wb_com(&g_analog_data.temperature, sizeof(g_analog_data.temperature), CacheP_TYPE_ALL);

    return SystemP_SUCCESS;
}

/**
 * @brief     : 初始化主控板电源电压: ADC0
 * @return    : 0：初始化成功，-1：初始化出错
 * @attention : 初始化时并未使能ADC序列以及启用ADC
 */
int32_t mc_voltage_init(void)
{
    int32_t status;

    adcInit(CONFIG_ADC0_BASE_ADDR);
    status = adcConfig(CONFIG_ADC0_BASE_ADDR);

    return status;
}

/**
 * @brief    : 读主控板电源电压: ADC0
 * @return   : 状态码
 *          0: 正确
 *         -1: ADC FSM忙
 *         -2: 等待采样完成
 *         -3: 等待超时
 */
int32_t mc_voltage_sequence(void)
{
    int32_t  status;
    uint32_t loopcnt, fifoData, fifoWordCnt, voltageLvl;

    if (continue_flag_voltage & ADC0_START_FSM_WAIT_MASK)
    {
        voltage_timeout++;
        if (voltage_timeout > ADC0_TIMEOUT_MAX)
        {
            voltage_timeout       = 0;
            continue_flag_voltage = 0;
            return ADC0_WAIT_TIMEOUT;
        }
        goto voltage_start;
    }
    else if (continue_flag_voltage & ADC0_CONVERSION_MASK)
    {
        voltage_timeout++;
        if (voltage_timeout > ADC0_TIMEOUT_MAX)
        {
            voltage_timeout       = 0;
            continue_flag_voltage = 0;
            return ADC0_WAIT_TIMEOUT;
        }
        goto voltage_conversion;
    }
    else if (continue_flag_voltage & ADC0_STOP_FSM_WAIT1_MASK || continue_flag_voltage & ADC0_STOP_FSM_WAIT2_MASK)
    {
        voltage_timeout++;
        if (voltage_timeout > ADC0_TIMEOUT_MAX)
        {
            voltage_timeout       = 0;
            continue_flag_voltage = 0;
            return ADC0_WAIT_TIMEOUT;
        }
        goto voltage_stop;
    }

voltage_start:
    status = adcStart(CONFIG_ADC0_BASE_ADDR);
    if (status != SystemP_SUCCESS)
    {
        return status;
    }

voltage_conversion:
    status = ADCGetIntrStatus(CONFIG_ADC0_BASE_ADDR);
    if (!(status & 0x02))
    {
        continue_flag_voltage |= 0x01 << ADC0_CONVERSION_SHIFT;
        return ADC0_CONVERSION;
    }
    continue_flag_voltage &= ~(0x01 << ADC0_CONVERSION_SHIFT);
    voltage_timeout = 0;

    ADCClearIntrStatus(CONFIG_ADC0_BASE_ADDR, status);

    /* Set EOI to generate next interrupt if any */
    ADCWriteEOI(CONFIG_ADC0_BASE_ADDR);

    /* Get FIFO data */
    fifoWordCnt = ADCGetFIFOWordCount(CONFIG_ADC0_BASE_ADDR, ADC_FIFO_NUM_0);
    for (loopcnt = 0U; loopcnt < fifoWordCnt; loopcnt++)
    {
        fifoData   = ADCGetFIFOData(CONFIG_ADC0_BASE_ADDR, ADC_FIFO_NUM_0);
        fifoData   = ((fifoData & ADC_FIFODATA_ADCDATA_MASK) >> ADC_FIFODATA_ADCDATA_SHIFT);  // 因为ADC是12位的
        voltageLvl = fifoData * (uint32_t)APP_ADC_REF_VOLTAGE;
        voltageLvl /= (uint32_t)ADC_GET_RANGE(CONFIG_ADC0_NUM_BITS);
        g_analog_data.voltage_data[loopcnt] = voltageLvl;
        cache_wb_com(&g_analog_data.voltage_data, sizeof(g_analog_data.voltage_data), CacheP_TYPE_ALL);
    }

voltage_stop:
    status = adcStop(CONFIG_ADC0_BASE_ADDR);
    if (status != SystemP_SUCCESS)
    {
        return status;
    }

    return SystemP_SUCCESS;
}

/**
 * @brief         : 读模拟数据任务初始化
 * @return        : 0: 初始化成功，-1: 初始化出错
 * @attention     : 此函数会初始化ADC模块,并且读RTC时间
 */
int32_t read_analog_data_init(void)
{
    int32_t status = SystemP_SUCCESS;

    memset(&g_analog_data, 0, sizeof(g_analog_data));

    status = mc_voltage_init();
    if (status != SystemP_SUCCESS)
    {
        status = SystemP_FAILURE;
    }
    else
    {
        status = get_rtc_data();
    }

    // SOC温度（A53、DDR controller）
    SDL_VTM_configTs cfgTs;
    /* Set temp sensor for continuous mode */
    cfgTs.configTsCtrl           = SDL_VTM_VD_CONFIG_CTRL_SET_CTL;
    cfgTs.tsCtrl_cfg.valid_map   = SDL_VTM_TS_CTRL_MODE_VALID;
    cfgTs.tsCtrl_cfg.mode        = SDL_VTM_TS_CTRL_CONTINUOUS_MODE;
    for (uint8_t i = 0; i < 2; i++)
    {
        SDL_VTM_initTs(inst[i] , &cfgTs);
    }
    return status;
}

/**
 * @brief         : 依次读模拟数据
 * @return        : 0: 还没读完一轮模拟数据，1:已经读完一轮模拟数据了
 * @attention     : 此任务是依次读8个CSA子板光模块功率 + 1个温度传感器 + 1个ADC模块采样 + 8个MC主控板光模块功率的模拟数据值，对实时性要求不高
 */
uint8_t read_analog_data_task(void)
{
    int32_t        status;
    static uint8_t data_id  = 0;  // 用于标记此时该读哪个模拟数了
    static uint8_t index    = 0;  // 子板读光功率通道的下标
    static uint8_t index_mc = 0;  // 主控板读光功率通道的下标

    read_data_ok_flag    = 0; //表示继续读数据，或下一个模拟数开始读取
    read_all_finish_flag = 0; //表示这一轮还没将所有模拟数据读完，或新的一轮读模拟数又开始了

    if (continue_flag_data) //continue_flag_data不为0，说明上次有需要等待的地方，此次要重新回到上次等待的地方
    {
        if (continue_flag_data & (0x01 << ANALOG_DATA_T))  // 温度
        {
            status = mc_temperature();
            if (status <= -11 && status >= -18)
            {
                return 0;
            }
            continue_flag_data &= ~(0x01 << ANALOG_DATA_T);
        }
        else if (continue_flag_data & (0x01 << ANALOG_DATA_V))  // 主控板电源电压
        {
            status = mc_voltage_sequence();
            if (status != SystemP_SUCCESS)
            {
                return 0;
            }
            continue_flag_data &= ~(0x01 << ANALOG_DATA_V);
        }
        else if ((continue_flag_data <= (0x01 << ANALOG_DATA_SFP_PWR7_MC)) && (continue_flag_data >= (0x01 << ANALOG_DATA_SFP_PWR0_MC)))  // MC的SFP光功率
        {
            for (; index_mc < AN_SFP_PWR_NUM_MC; index_mc++)
            {
                if (continue_flag_data & (0x01 << (index_mc + 10)))
                {
                    status = mc_sfp_pwr(index_mc);
                    if (status <= -11 && status >= -18)
                    {
                        return 0;
                    }
                    continue_flag_data &= ~(0x01 << (index_mc + 10));

                    // 当没插光模块时
                    if (no_sfp_flag)
                    {
                        g_analog_data.mc_sfp_avg_pwr[2*index_mc]   = 0.000001;
                        g_analog_data.mc_sfp_avg_pwr[2*index_mc+1] = 0.000001;
                        cache_wb_com(&g_analog_data.mc_sfp_avg_pwr, sizeof(g_analog_data.mc_sfp_avg_pwr), CacheP_TYPE_ALL);
                        no_sfp_flag = 0;
                    }
                    break;
                }
            }
            index_mc = 0;
        }
        else  // CSA的SFP光功率
        {
            for (; index < AN_SFP_PWR_NUM; index++)
            {
                if (continue_flag_data & (0x01 << index))
                {
                    status = csa_sfp_pwr(index);
                    if (status <= -11 && status >= -18)
                    {
                        return 0;
                    }
                    continue_flag_data &= ~(0x01 << index);

                    // 当没插光模块时
                    if (no_sfp_flag)
                    {
                        g_analog_data.csa_sfp_avg_pwr[2*index]   = 0.000001;
                        g_analog_data.csa_sfp_avg_pwr[2*index+1] = 0.000001;
                        cache_wb_com(&g_analog_data.csa_sfp_avg_pwr, sizeof(g_analog_data.csa_sfp_avg_pwr), CacheP_TYPE_ALL);
                        no_sfp_flag = 0;
                    }
                    break;
                }
            }
            index = 0;
        }
        data_id = (data_id + 1) % ANALOG_DATA_NUM;
        read_data_ok_flag = 1; //表示一个完整的模拟数据读取完成或失败
        if (data_id == 0) //说明读完了所有模拟数据，即将开始下一轮的读取
        {
            get_cpu_temp();
            read_all_finish_flag = 1;
        }
        return read_all_finish_flag;
    }

    if (data_id >= ANALOG_DATA_SFP_PWR0 && data_id <= ANALOG_DATA_SFP_PWR7)
    {
        status = csa_sfp_pwr(data_id);
        if (status <= -11 && status >= -18)
        {
            continue_flag_data |= 0x01 << data_id;
            return 0;
        }
        // 当没插光模块时
        if (no_sfp_flag)
        {
            g_analog_data.csa_sfp_avg_pwr[2*data_id]   = 0.000001;
            g_analog_data.csa_sfp_avg_pwr[2*data_id+1] = 0.000001;
            cache_wb_com(&g_analog_data.csa_sfp_avg_pwr, sizeof(g_analog_data.csa_sfp_avg_pwr), CacheP_TYPE_ALL);
            no_sfp_flag = 0;
        }
    }
    else if (data_id >= ANALOG_DATA_SFP_PWR0_MC && data_id <= ANALOG_DATA_SFP_PWR7_MC)
    {
        status = mc_sfp_pwr(data_id - 10);
        if (status <= -11 && status >= -18)
        {
            continue_flag_data |= 0x01 << data_id;
            return 0;
        }
        // 当没插光模块时
        if (no_sfp_flag)
        {
            g_analog_data.mc_sfp_avg_pwr[2*(data_id-10)]   = 0.000001;
            g_analog_data.mc_sfp_avg_pwr[2*(data_id-10)+1] = 0.000001;
            cache_wb_com(&g_analog_data.mc_sfp_avg_pwr, sizeof(g_analog_data.mc_sfp_avg_pwr), CacheP_TYPE_ALL);
            no_sfp_flag = 0;
        }
    }
    else if (data_id == ANALOG_DATA_T)
    {
        status = mc_temperature();
        if (status <= -11 && status >= -18)
        {
            continue_flag_data |= 0x01 << ANALOG_DATA_T;
            return 0;
        }
    }
    else if (data_id == ANALOG_DATA_V)
    {
        status = mc_voltage_sequence();
        if (status != SystemP_SUCCESS)
        {
            continue_flag_data |= 0x01 << ANALOG_DATA_V;
            return 0;
        }
    }

    data_id = (data_id + 1) % ANALOG_DATA_NUM;
    read_data_ok_flag = 1; //表示一个完整的模拟数据读取完成或失败
    if (data_id == 0) //说明读完了所有模拟数据，即将开始下一轮的读取
    {
        get_cpu_temp();
        read_all_finish_flag = 1;
    }
    return read_all_finish_flag;
}

/**
 * @brief         : 判断读模拟数任务是否已经完整读出一个数据了
 * @return        : 0: 当前还在继续读模拟数，1: 读完了一个完整模拟数据
 */
uint8_t read_analog_data_ok(void)
{
    return read_data_ok_flag;
}

/**
 * @brief          : 初始化ADC0
 * @param baseAddr : ADC0的地址
 * @attention      : 此函数会使能ADC电源AFE，默认AFE处于关闭状态，软件必须开启电源，并等待4us后才能开始转换
 */
static void adcInit(uint32_t baseAddr)
{
    /* Clear All interrupt status */
    ADCClearIntrStatus(baseAddr, ADC_INTR_STATUS_ALL);

    /* Power up AFE */
    ADCPowerUp(baseAddr, TRUE);

    /* Wait for 4us at least */
    lld_delay_us(5U);

    /* Do the internal calibration */
    ADCInit(baseAddr, FALSE, 0U, 0U);
}

/**
 * @brief          : 配置ADC0
 * @param baseAddr : ADC0的地址
 * @return         : 0：配置成功，-1：配置出错
 * @attention      : 将ADC模式配置为软件使能的单发采样，目的是避免持续运行ADC，而导致耗时，需要的时候才触发采样
 */
static int32_t adcConfig(uint32_t baseAddr)
{
    int32_t         configStatus = SystemP_SUCCESS;
    uint32_t        chCnt, adcStep;
    adcStepConfig_t adcConfig;

    /* Enable interrupts */
    ADCEnableIntr(baseAddr, (ADC_INTR_SRC_END_OF_SEQUENCE | ADC_INTR_SRC_FIFO0_THRESHOLD |
                             ADC_INTR_SRC_FIFO0_OVERRUN | ADC_INTR_SRC_FIFO0_UNDERFLOW |
                             ADC_INTR_SRC_FIFO1_THRESHOLD | ADC_INTR_SRC_FIFO1_OVERRUN |
                             ADC_INTR_SRC_FIFO1_UNDERFLOW | ADC_INTR_SRC_OUT_OF_RANGE));

    /* Initialize ADC configuration params */
    adcConfig.mode             = ADC_OPERATION_MODE_SINGLE_SHOT;
    adcConfig.openDelay        = 0x1U;
    adcConfig.sampleDelay      = 0U;
    adcConfig.rangeCheckEnable = 0U;
    // 对采样数据进行平均的选项:如果选择16，那么ADC会在每一步对16个输入样本进行平均；如果选择1，那么就不会进行平均，每个样本都是独立的
    adcConfig.averaging = ADC_AVERAGING_16_SAMPLES;
    adcConfig.fifoNum   = ADC_FIFO_NUM_0;  // 选择FIFO 0或1保存数据

    /* Configure all required steps - Step 1 to N mapped to Channel 1 to N */
    for (chCnt = 0U; chCnt < APP_ADC_NUM_CH; chCnt++)
    {
        adcConfig.channel = ADC_CHANNEL_1 + chCnt;  // 通道
        adcStep           = ADC_STEP_1 + chCnt;     /* Step -> Channel one to one mapped */
        // 配置模拟到数字转换的步骤：为每一步骤配置ADC参数。因为可以设置一个掩码来定义哪些步骤被启用，ADC会按照这个掩码顺序进行转换。
        configStatus = ADCSetStepParams(baseAddr, adcStep, &adcConfig);
        if (configStatus != SystemP_SUCCESS)
        {
            return configStatus;
        }
    }

    ADCStepIdTagEnable(baseAddr, TRUE);                                         // 是否将步骤ID与ADC数据一起存储在FIFO中
    configStatus = ADCSetCPUFIFOThresholdLevel(baseAddr, ADC_FIFO_NUM_0, 40U);  // 为FIFO配置阈值
    if (configStatus != SystemP_SUCCESS)
    {
        return configStatus;
    }

    return configStatus;
}

/**
 * @brief          : 使能ADC序列以及启用ADC转换
 * @param baseAddr : ADC0的地址
 * @return         : 状态码
 *                0: 正确
 *               -1: 等待ADC FSM空闲
 */
static int32_t adcStart(uint32_t baseAddr)
{
    uint32_t             chCnt, adcStep;
    adcSequencerStatus_t status;

    if (continue_flag_voltage & ADC0_START_FSM_WAIT_MASK)
    {
        goto adc_start_wait;
    }

    /* Step enable */
    for (chCnt = 0U; chCnt < APP_ADC_NUM_CH; chCnt++)
    {
        adcStep = ADC_STEP_1 + chCnt; /* Step -> Channel one to one mapped */
        ADCStepEnable(baseAddr, adcStep, TRUE);
    }

adc_start_wait:
    /* Check if FSM is idle */
    ADCGetSequencerStatus(baseAddr, &status);
    while ((ADC_ADCSTAT_FSM_BUSY_IDLE != status.fsmBusy) &&
           ADC_ADCSTAT_STEP_ID_IDLE != status.stepId)
    {
        continue_flag_voltage |= 0x01 << ADC0_START_FSM_WAIT_SHIFT;
        return ADC0_FSM_BUSY;
    }
    continue_flag_voltage &= ~(0x01 << ADC0_START_FSM_WAIT_SHIFT);
    voltage_timeout = 0;

    /* Start ADC conversion */
    ADCStart(baseAddr, TRUE);

    return SystemP_SUCCESS;
}

/**
 * @brief          : 失能ADC序列以及停止ADC转换
 * @param baseAddr : ADC0的地址
 * @return         : 状态码
 *                0: 正确
 *               -1: 等待ADC FSM空闲
 */
static int32_t adcStop(uint32_t baseAddr)
{
    uint32_t             chCnt, adcStep;
    adcSequencerStatus_t status;

    if (continue_flag_voltage & ADC0_STOP_FSM_WAIT1_MASK)
    {
        goto adc_stop_wait1;
    }
    else if (continue_flag_voltage & ADC0_STOP_FSM_WAIT2_MASK)
    {
        goto adc_stop_wait2;
    }

    /* Disable all/enabled steps */
    for (chCnt = 0U; chCnt < APP_ADC_NUM_CH; chCnt++)
    {
        adcStep = ADC_STEP_1 + chCnt; /* Step -> Channel one to one mapped */
        ADCStepEnable(baseAddr, adcStep, FALSE);
    }

adc_stop_wait1:
    /* Wait for FSM to go IDLE */
    ADCGetSequencerStatus(baseAddr, &status);
    while ((ADC_ADCSTAT_FSM_BUSY_IDLE != status.fsmBusy) &&
           ADC_ADCSTAT_STEP_ID_IDLE != status.stepId)
    {
        continue_flag_voltage |= 0x01 << ADC0_STOP_FSM_WAIT1_SHIFT;
        return ADC0_FSM_BUSY;
    }
    continue_flag_voltage &= ~(0x01 << ADC0_STOP_FSM_WAIT1_SHIFT);
    voltage_timeout = 0;

    /* Stop ADC */
    ADCStart(baseAddr, FALSE);

adc_stop_wait2:
    /* Wait for FSM to go IDLE */
    ADCGetSequencerStatus(baseAddr, &status);
    while ((ADC_ADCSTAT_FSM_BUSY_IDLE != status.fsmBusy) &&
           ADC_ADCSTAT_STEP_ID_IDLE != status.stepId)
    {
        continue_flag_voltage |= 0x01 << ADC0_STOP_FSM_WAIT2_SHIFT;
        return ADC0_FSM_BUSY;
    }
    continue_flag_voltage &= ~(0x01 << ADC0_STOP_FSM_WAIT2_SHIFT);
    voltage_timeout = 0;

    return SystemP_SUCCESS;
}

/**
 * @brief       : BCD码转换成十进制
 * @param ucBcd : BCD码
 */
static uint8_t prvBcdToDec(uint8_t ucBcd)
{
    return ((ucBcd >> 4) * 10 + (ucBcd & 0x0F));
}

/**
 * @brief       : 十进制转换成BCD码
 * @param ucDec : 十进制
 */
static uint8_t prvDecToBcd(uint8_t ucDec)
{
    return ((((ucDec / 10) & 0x0F) << 4) + (ucDec % 10));
}

/**
 * @brief          : 读RTC时间: I2C1
 * @param rtc_time : rtc时间结构体变量
 * @return         : 状态码
 *                0: 正确
 *          -1 ~ -9: I2C错误码
 *              -19: I2C等待超时
 *              -20: I2C不空闲，其他地方正在用
 * @attention      : RTC时间只需要上电后读一次即可，所以此函数会等待I2C的传输时间（阻塞），直到全部数据读取完成或传输失败
 */
static int32_t get_rtc_data(void)
{
    // 32.768kHz

    // control register使用默认的数值

    // DS1338_REG_SECONDS的第8位必须为0，使能震荡器

    // DS1338寄存器中存放的是BCD码，所以需要十进制转换成BCD码

    uint8_t         txBuffer[1] = {0};
    uint8_t         rxBuffer[7] = {0};
    int32_t         status;
    I2C_Transaction i2cTransaction;

    if (i2c1_status_wait != 0x00)
    {
        // 判断这个状态的原因：是因为此函数调用I2C是阻塞的，所以要当I2C空闲时才能调用，如果状态不为0，说明其他地方正在用
        return -20;
    }

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 1;
    i2cTransaction.readBuf       = rxBuffer;
    i2cTransaction.readCount     = 7;
    i2cTransaction.targetAddress = DS1338_I2C1_ADDR;
    txBuffer[0]                  = DS1338_REG_SECONDS;
    memset(rxBuffer, 0, sizeof(rxBuffer));
    for (uint32_t i = 0; i < RTC_BLOCK_TIMEOUT_MAX; i++)
    {
        status = MultiCoreI2C_transfer(CONFIG_I2C1, &i2cTransaction);
        if (status > -11 || status < -18)
        {
            // I2C成功或出错或超时
            break;
        }
    }

    if (status == SystemP_SUCCESS)
    {
        g_analog_data.rtc_time_data.ucSec  = prvBcdToDec(rxBuffer[0]);
        g_analog_data.rtc_time_data.ucMin  = prvBcdToDec(rxBuffer[1]);
        g_analog_data.rtc_time_data.ucHour = prvBcdToDec(rxBuffer[2]);
        g_analog_data.rtc_time_data.ucDay  = prvBcdToDec(rxBuffer[3]);
        g_analog_data.rtc_time_data.ucDate = prvBcdToDec(rxBuffer[4]);
        g_analog_data.rtc_time_data.ucMon  = prvBcdToDec(rxBuffer[5]);
        g_analog_data.rtc_time_data.ucYear = prvBcdToDec(rxBuffer[6]);

        cache_wb_com(&g_analog_data.rtc_time_data, sizeof(g_analog_data.rtc_time_data), CacheP_TYPE_ALL);
    }

    return status;
}

/**
 * @brief          : 获取SOC温度（A53、DDR controller）
 */
void get_cpu_temp(void)
{
    SDL_VTM_Stat_read_ctrl readCtrl = SDL_VTM_TS_READ_DATA_OUT_VAL;
    SDL_VTM_Stat_val statusVal;
    int32_t cpu_temp;
    for (uint8_t i = 0; i < 2; i++)
    {
        SDL_VTM_getSensorStatus(inst[i], &readCtrl, &statusVal);
        SDL_VTM_tsConvADCToTemp (statusVal.data_out, inst[i], &cpu_temp);
        g_analog_data.cpu_temp[i] = (float)cpu_temp / 1000.0f;
    }
}

/**
 * @brief          : 设置RTC时间: I2C1
 * @param rtc_time : rtc时间结构体变量
 * @return         : 状态码
 *                0: 正确
 *          -1 ~ -9: I2C错误码
 *              -19: I2C等待超时
 * @attention      : 当GPS对时后，会向RTC写时间，要尽快写完，对实时性要求高，所以采用阻塞模式，直到I2C传输完成或出错
 */
int32_t set_rtc_data(DsTime_t *rtc_time)
{
    // 32.768kHz

    // control register使用默认的数值

    // DS1338_REG_SECONDS的第8位必须为0，使能震荡器

    // DS1338寄存器中存放的是BCD码，所以需要十进制转换成BCD码

    static uint8_t         txBuffer[8] = {0};
    static I2C_Transaction i2cTransaction;
    int32_t                status;

    if (i2c1_status_wait != 0x00)
    {
        // 判断这个状态的原因：是因为此函数调用I2C是阻塞的，所以要当I2C空闲时才能调用，如果状态不为0，说明其他地方正在用
        return -20;
    }

    rtc_time->ucSec  = prvDecToBcd(rtc_time->ucSec) & 0x7F;   // bit7为0确保使能震荡器
    rtc_time->ucMin  = prvDecToBcd(rtc_time->ucMin) & 0x7F;   // bit7无效
    rtc_time->ucHour = prvDecToBcd(rtc_time->ucHour) & 0x3F;  // bit7无效, bit6为0表示24小时制
    rtc_time->ucDay  = prvDecToBcd(rtc_time->ucDay) & 0x07;   // bit7 ~ bit3无效
    rtc_time->ucDate = prvDecToBcd(rtc_time->ucDate) & 0x3F;  // bit7 ~ bit6无效
    rtc_time->ucMon  = prvDecToBcd(rtc_time->ucMon) & 0x1F;   // bit7 ~ bit5无效
    rtc_time->ucYear = prvDecToBcd(rtc_time->ucYear) & 0xFF;

    I2C_Transaction_init(&i2cTransaction);
    i2cTransaction.writeBuf      = txBuffer;
    i2cTransaction.writeCount    = 8;
    i2cTransaction.targetAddress = DS1338_I2C1_ADDR;
    txBuffer[0]                  = DS1338_REG_SECONDS;
    txBuffer[1]                  = rtc_time->ucSec;
    txBuffer[2]                  = rtc_time->ucMin;
    txBuffer[3]                  = rtc_time->ucHour;
    txBuffer[4]                  = rtc_time->ucDay;
    txBuffer[5]                  = rtc_time->ucDate;
    txBuffer[6]                  = rtc_time->ucMon;
    txBuffer[7]                  = rtc_time->ucYear;
    for (uint32_t i = 0; i < RTC_BLOCK_TIMEOUT_MAX; i++)
    {
        status = MultiCoreI2C_transfer(CONFIG_I2C1, &i2cTransaction);
        if (status > -11 || status < -18)
        {
            // I2C成功或出错或超时
            break;
        }
    }

    return status;
}
#endif

/**
 * @brief           : 获取模拟数据的接口
 * @param temp_data : 获取模拟数据的指针
 */
void get_analog_data(analog_data_convert_t *temp_data)
{
#ifndef CORE_R5F0
    cache_inv_com(&g_analog_data, sizeof(g_analog_data), CacheP_TYPE_ALL);
#endif

    for (uint8_t i = 0; i < 2; i++)
    {
        // 把PCA9546通道顺序转换成子板光笼子顺序
        temp_data->csa_sfp_avg_pwr[0 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[2 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[1 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[3 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[2 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[0 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[3 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[1 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[4 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[6 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[5 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[7 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[6 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[4 + i * 8]) * 0.0001) * 10);
        temp_data->csa_sfp_avg_pwr[7 + i * 8] = (float)(log10((g_analog_data.csa_sfp_avg_pwr[5 + i * 8]) * 0.0001) * 10);
    }

    for (uint8_t i = 0; i < 2; i++)
    {
        // 把PCA9546通道顺序转换成主控板光笼子顺序
        temp_data->mc_sfp_avg_pwr[0 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[0 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[1 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[1 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[2 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[2 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[3 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[3 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[4 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[6 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[5 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[7 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[6 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[4 + i * 8]) * 0.0001) * 10);
        temp_data->mc_sfp_avg_pwr[7 + i * 8] = (float)(log10((g_analog_data.mc_sfp_avg_pwr[5 + i * 8]) * 0.0001) * 10);
    }

    temp_data->temperature = g_analog_data.temperature;

    // 因为ADC测的电压值是经过电阻分压的，所以最后的结果需要乘以倍数还原回去
    temp_data->voltage_data[0] = (((float)g_analog_data.voltage_data[0]) * 3.49) / 1000.0f;
    temp_data->voltage_data[1] = (((float)g_analog_data.voltage_data[1]) * 2)    / 1000.0f;
    temp_data->voltage_data[2] = (((float)g_analog_data.voltage_data[2]) * 1.5)  / 1000.0f;
    temp_data->voltage_data[3] = (((float)g_analog_data.voltage_data[3]) * 1.26) / 1000.0f;
    temp_data->voltage_data[4] = (((float)g_analog_data.voltage_data[4]) * 1.26) / 1000.0f;
    temp_data->voltage_data[5] = (((float)g_analog_data.voltage_data[5]) * 1) / 1000.0f;
    temp_data->voltage_data[6] = (((float)g_analog_data.voltage_data[6]) * 1) / 1000.0f;
    temp_data->voltage_data[7] = (((float)g_analog_data.voltage_data[7]) * 1) / 1000.0f;

    memcpy(&temp_data->rtc_time_data, &g_analog_data.rtc_time_data, sizeof(temp_data->rtc_time_data));

    memcpy(&temp_data->cpu_temp, &g_analog_data.cpu_temp, sizeof(temp_data->cpu_temp));
}