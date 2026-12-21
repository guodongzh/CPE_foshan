/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       gpio_intr.c
 *@author     wenjunf
 *@date       2025.03.17
 *@brief      FPGA->CPU同步GPIO主硬件中断底层接口
 *@par        History
 *Date        Version   Author     Description
 *2025.03.17  1.0       wenjunf    FPGA->CPU同步GPIO主硬件中断底层接口
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "gpio_intr.h"
#include "net_all_include.h"
#include "spi_fpga.h"
#include "wdg_monitor.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/**
 * 4个R核对应分配有4个GPIO中断引脚，A53核分配1个GPIO中断引脚，每个中断引脚对应1个中断号,中断引脚一共8个，对应中断编号为1-8
 * irq_num    gpio_pin_num        pin_name         bank_num
 *  1           GPIO0_42       PIN_GPMC0_CSn1 (R20)     bank2
 *  2           GPIO0_43       PIN_GPMC0_CSn2 (P19)     bank2
 *  3           GPIO0_44       PIN_GPMC0_CSn3 (R21)     bank2
 *  4           GPIO0_7        PIN_OSPI0_D4 (P21)       bank0
 *  5           GPIO0_8        PIN_OSPI0_D5 (P20)       bank0
 *  6           GPIO0_9        PIN_OSPI0_D6 (N18)       bank0
 *  7           GPIO0_10       PIN_OSPI0_D7 (M17)       bank0
 *  8           GPIO0_2        PIN_OSPI0_DQS (N19)      bank0
 */
static Pinmux_PerCfg_t gPinMuxGpioCfg[9][2] = {

    // irqnum1 -> GPIO0_42
    /* GPIO0_42 -> GPMC0_CSn1 (R20) */
    {
        {PIN_GPMC0_CSN1, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum2 -> GPIO0_43
    /* GPIO0_43 -> GPMC0_CSn2 (P19) */
    {
        {PIN_GPMC0_CSN2, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum3 -> GPIO0_44
    /* GPIO0_44 -> GPMC0_CSn3 (R21) */
    {
        {PIN_GPMC0_CSN3, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum4 -> GPIO0_7
    /* GPIO0_7 -> OSPI0_D4 (P21) */
    {
        {PIN_OSPI0_D4, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum5 -> GPIO0_8
    /* GPIO0_8 -> OSPI0_D5 (P20) */
    {
        {PIN_OSPI0_D5, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum6 -> GPIO0_9
    /* GPIO0_9 -> OSPI0_D6 (N18) */
    {
        {PIN_OSPI0_D6, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum7 -> GPIO0_10
    /* GPIO0_10 -> OSPI0_D7 (M17) */
    {
        {PIN_OSPI0_D7, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    // irqnum8 -> GPIO0_2
    /* GPIO0_2 -> OSPI0_DQS (N19) */
    {
        {PIN_OSPI0_DQS, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
        {PINMUX_END, PINMUX_END},
    },

    {{PINMUX_END, PINMUX_END}},
};

/**
 * GPIO中断配置表
 * 根据irq_num(1-8)索引，每个irq_num对应一个GPIO中断配置
 * 注意：irq_num从1开始，数组下标需要减1
 * 这里只定义中断号到GPIO引脚的固定映射，不绑定特定核
 */
static const gpio_irq_cfg_t gGpioIrqCfgTable[8] = {
    // irq_num 1: GPIO0_42 (bank2)
    {
        .irq_num      = 1,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 42,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 2: GPIO0_43 (bank2)
    {
        .irq_num      = 2,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 43,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 3: GPIO0_44 (bank2)
    {
        .irq_num      = 3,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 44,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 4: GPIO0_7 (bank0)
    {
        .irq_num      = 4,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 7,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 5: GPIO0_8 (bank0)
    {
        .irq_num      = 5,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 8,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 6: GPIO0_9 (bank0)
    {
        .irq_num      = 6,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 9,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 7: GPIO0_10 (bank0)
    {
        .irq_num      = 7,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 10,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0   // 由核号决定
    },
    // irq_num 8: GPIO0_2 (bank0)
    {
        .irq_num      = 8,
        .core_id      = 0xFF,  // 不绑定特定核，由应用配置决定
        .gpio_pin     = 2,
        .base_addr    = CSL_GPIO0_BASE,
        .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
        .dst_host_irq = 0,  // 由核号决定
        .tisci_dev_id = 0,  // 由核号决定
    },
};

// 当前核的GPIO中断配置(由spi_init_param_private.core_irq_num/init_param_private.core_irq_num决定)
static gpio_irq_cfg_t gCurrentGpioIrqCfg = {
    .irq_num      = 0,
    .core_id      = 0xFF,
    .gpio_pin     = 0,
    .base_addr    = CSL_GPIO0_BASE,
    .trig_type    = GPIO_TRIG_TYPE_RISE_EDGE,
    .dst_host_irq = 0,
    .tisci_dev_id = 0,
};

/* Gpio Interrupt Object */
HwiP_Object gGpioHwiObject;
uint32_t    gGpioBaseAddr     = CSL_GPIO0_BASE;
volatile uint32_t    g_gpio_isr_busy   = 0;    // 防重入标志
uint32_t    ISR_TimeValues[4] = {0};  // 中断执行时间测量
gpio_isr_errs_t gpio_isr_errs = {0};

extern spi_init_param_t spi_init_param_private;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static uint32_t    getCtrlCycleTime(void);
static void        FpgaIrq_GPIO_init();
static void        Sciclient_gpioIrqSet(void);
static void        gpioSwiInit(void);
static void        GPIO_IntrSetup();
static void        main_hwi_post_swi(void);
static void        swi_to_1ms_prog(uint32_t *swi_1ms_flag);
static inline void recordIsrTime(uint32_t start, uint32_t end);
static inline void recordMaxTimeWithWindow(uint32_t current_time,
                                            uint64_t *window_start_ticks,
                                            uint32_t *max_time);
static inline void checkSwiTimeoutFault(uint32_t max_swi_time);
static inline void checkIsrTimeoutFault(uint32_t max_isr_time);

// application layer
extern void handle_hard_int_prog(void *arg);
extern void handle_synctime_Hard_Int_prog(void);
extern void handle_soft_int_prog(void *arg);
extern void handle_1ms_int_prog(void *arg);
extern void app_register_intr(void);

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * @brief 根据核号获取当前核的GPIO中断配置
 * 首先从应用配置中获取该核配置的中断号，然后根据中断号获取对应的GPIO配置
 */
const gpio_irq_cfg_t *getGpioIrqCfgByCoreId(uint8_t core_id)
{
    uint8_t irqNum = 0;

    // 1. 根据核号从应用配置中获取中断号
    switch (core_id)
    {
    case CORE_ID_R0:
        irqNum = spi_init_param_private.core_irq_num.r0;
        break;
    case CORE_ID_R1:
        irqNum = spi_init_param_private.core_irq_num.r1;
        break;
    case CORE_ID_R2:
        irqNum = spi_init_param_private.core_irq_num.r2;
        break;
    case CORE_ID_R3:
        irqNum = spi_init_param_private.core_irq_num.r3;
        break;
    case CORE_ID_A53:
        irqNum = spi_init_param_private.core_irq_num.a53;
        break;
    default:
        irqNum = 0;
        break;
    }

    // 2. 如果获取到有效的中断号，返回对应的配置
    if (irqNum >= 1 && irqNum <= 8)
    {
        const gpio_irq_cfg_t *baseCfg = &gGpioIrqCfgTable[irqNum - 1];

        // 3. 根据核号设置对应的dst_host_irq和tisci_dev_id
        gCurrentGpioIrqCfg         = *baseCfg;
        gCurrentGpioIrqCfg.core_id = core_id;

        switch (core_id)
        {
        case CORE_ID_R0:
            gCurrentGpioIrqCfg.dst_host_irq = CSLR_R5FSS0_CORE0_INTR_MAIN_GPIOMUX_INTROUTER0_OUTP_12;  // 12
            gCurrentGpioIrqCfg.tisci_dev_id = TISCI_DEV_R5FSS0_CORE0;
            break;
        case CORE_ID_R1:
            gCurrentGpioIrqCfg.dst_host_irq = CSLR_R5FSS0_CORE1_INTR_MAIN_GPIOMUX_INTROUTER0_OUTP_13;  // 13
            gCurrentGpioIrqCfg.tisci_dev_id = TISCI_DEV_R5FSS0_CORE1;
            break;
        case CORE_ID_R2:
            gCurrentGpioIrqCfg.dst_host_irq = CSLR_R5FSS1_CORE0_INTR_MAIN_GPIOMUX_INTROUTER0_OUTP_14;  // 14
            gCurrentGpioIrqCfg.tisci_dev_id = TISCI_DEV_R5FSS1_CORE0;
            break;
        case CORE_ID_R3:
            gCurrentGpioIrqCfg.dst_host_irq = CSLR_R5FSS1_CORE1_INTR_MAIN_GPIOMUX_INTROUTER0_OUTP_15;  // 15
            gCurrentGpioIrqCfg.tisci_dev_id = TISCI_DEV_R5FSS1_CORE1;
            break;
        case CORE_ID_A53:
            // A53的配置可能不同，这里暂时设置为0
            gCurrentGpioIrqCfg.dst_host_irq = 0;
            gCurrentGpioIrqCfg.tisci_dev_id = 0;
            break;
        default:
            gCurrentGpioIrqCfg.dst_host_irq = 0;
            gCurrentGpioIrqCfg.tisci_dev_id = 0;
            break;
        }

        return &gCurrentGpioIrqCfg;
    }

    return NULL;
}

/**
 * @brief 根据irq_num获取GPIO中断配置
 */
const gpio_irq_cfg_t *getGpioIrqCfgByIrqNum(uint8_t irq_num)
{
    if (irq_num < 1 || irq_num > 8)
    {
        return NULL;
    }
    return &gGpioIrqCfgTable[irq_num - 1];
}

/**
 * @brief 100us GPIO ISR
 */
// 主中断
static void GpioFromFpgaIsrFxn(void *args)
{
    uint32_t pinNum = (uint32_t)args;
    /* Get and clear bank/pin interrupt status */
    uint32_t intrStatus = GPIO_getIntrStatus(gGpioBaseAddr, pinNum);

    /* Per pin interrupt handling */
    if (intrStatus)
    {
        if (g_gpio_isr_busy == 1)
        {
            // 防止重入
            gpio_isr_errs.hwi_reentry_errs++;
            GPIO_clearIntrStatus(gGpioBaseAddr, pinNum);
            return;
        }
        g_gpio_isr_busy = 1;

        uint32_t isrStartTime = getCtrlCycleTime();

        main_hwi_post_swi();  // 触发软件中断

#ifdef CORE_R5F0
        extern uint32_t g_rx_irigb_train_header_vld;
        irigb_train_header_check(&g_rx_irigb_train_header_vld); // 刷新快速大列车索引标志
        handle_synctime_Hard_Int_prog();  // 对时处理硬中断程序
        pcie_recv_rx_fastb_train(g_rx_irigb_train_header_vld); // 内网/外网+B码对时+慢速端口循环上传-快速大列车
        ipc_scan_all_core_enet_txque_to_pcie_txque(); // 扫描各核的以太网报文发送缓冲队列
        pull_enet_frm_to_pcie(); // 取发送队列中的以太网报文通过PCIe发走
        inet_fpga_to_rxfifo();  // 核0以太网接收共享队列中取以太网报文队列归类
#endif

#ifndef CORE_R5F0
        // 接口数据由各自解析函数更新；本周期未收到新车厢时，上层继续使用上一周期缓存。
        // 后期改为配置文件配置，做成通用接口，根据各核提供需要扫描的接收列车号，动态调用扫描对应的报文
        pcie_recv(&g_train_rx[0], 0);  // AD/CAN网-特快列车
        pcie_recv(&g_train_rx[1], 1);  // FT3接收
        pcie_recv(&g_train_rx[2], 2);  // GETH/SW接收
#endif

        handle_hard_int_prog(NULL);  // 调用应用中断处理主程序 --> 可视化+接口数据(R1~R3,需自行刷新对应接口的索引列车)

#ifdef CORE_R5F0
        // 除去归属A核的百兆以太网以外的其他端口的以太网报文均属于管理核R0进行管理
        train_tx_update_header(&g_train_tx[8]);  // 内网/外网百兆->8号索引列车
#endif
#ifdef CORE_R5F1
        // CAN网功能的PCIe交互固定放在R1核
        ipc_scan_can_txque_to_pcie();
        pull_can_frm_to_pcie(&g_train_tx[6]);  // CAN网数据进快速6号列车小车厢
        intr_set_sys_cmd(&g_train_tx[6]); 
        train_tx_update_header(&g_train_tx[6]);  // CAN网-快速6号索引列车
#endif
        uint32_t isrEndTime = TimerP_getCount(gClockCtrl.timerBaseAddr);
        recordIsrTime(isrStartTime, isrEndTime);
        // 主中断超时故障：中断执行时间超过中断周期的90%就初步认为故障
        checkIsrTimeoutFault(ISR_TimeValues[3]);
    }

    GPIO_clearIntrStatus(gGpioBaseAddr, pinNum);
    g_gpio_isr_busy = 0;
}

/**
 *
 * @brief SWI From GPIO-ISR:与硬中断成整数倍数关系
 */
static void gpioSwiFxn(void *arg)
{
    static uint64_t s_swiWindowStartTicks = 0;
    static uint32_t s_max_SwiTime = 0;
    uint32_t         swi_1ms_flag = 0;//是否触发1ms的程序

    uint32_t isrStartTime = TimerP_getCount(gClockCtrl.timerBaseAddr);
    swi_to_1ms_prog(&swi_1ms_flag); // 根据硬中断周期和软中断间隔实时补偿的1ms程序
    handle_soft_int_prog((void*)&swi_1ms_flag); // 跟软中断同频的程序
    uint32_t isrEndTime = TimerP_getCount(gClockCtrl.timerBaseAddr);

    if (isrStartTime < isrEndTime)
    {
        uint32_t current_time = GetUsecTime(isrEndTime - isrStartTime);
        recordMaxTimeWithWindow(current_time, &s_swiWindowStartTicks, &s_max_SwiTime);
    }
    checkSwiTimeoutFault(s_max_SwiTime);
}

static inline void recordMaxTimeWithWindow(uint32_t current_time,
                                            uint64_t *window_start_ticks,
                                            uint32_t *max_time)
{
    if (*window_start_ticks == 0 ||
        gClockCtrl.ticks - *window_start_ticks >= ISR_MAX_TIME_WINDOW_MSEC)
    {
        *max_time           = current_time;
        *window_start_ticks = gClockCtrl.ticks;
    }
    else if (current_time > *max_time)
    {
        *max_time = current_time;
    }
}

static inline void checkSwiTimeoutFault(uint32_t max_swi_time)
{
#ifdef CORE_R5F0
    uint32_t main_intr_time =  spi_init_param_private.core0_main_intr_time;
    uint32_t swi_time_interval = spi_init_param_private.core0_swi_time_interval;
#endif
#ifdef CORE_R5F1
    uint32_t main_intr_time =  spi_init_param_private.core1_main_intr_time;
    uint32_t swi_time_interval = spi_init_param_private.core1_swi_time_interval;
#endif
#ifdef CORE_R5F2
    uint32_t main_intr_time =  spi_init_param_private.core2_main_intr_time;
    uint32_t swi_time_interval = spi_init_param_private.core2_swi_time_interval;
#endif
#ifdef CORE_R5F3
    uint32_t main_intr_time =  spi_init_param_private.core3_main_intr_time;
    uint32_t swi_time_interval = spi_init_param_private.core3_swi_time_interval;
#endif

    if (max_swi_time*10 >= main_intr_time*swi_time_interval*9)
    {
        gpio_isr_errs.swi_timeout_errs++;
    }
}

static inline void checkIsrTimeoutFault(uint32_t max_isr_time)
{
#ifdef CORE_R5F0
    uint32_t main_intr_time =  spi_init_param_private.core0_main_intr_time;
#endif
#ifdef CORE_R5F1
    uint32_t main_intr_time =  spi_init_param_private.core1_main_intr_time;
#endif
#ifdef CORE_R5F2
    uint32_t main_intr_time =  spi_init_param_private.core2_main_intr_time;
#endif
#ifdef CORE_R5F3
    uint32_t main_intr_time =  spi_init_param_private.core3_main_intr_time;
#endif

    if (max_isr_time*10 >= main_intr_time*9)
    {
        gpio_isr_errs.hwi_timeout_errs++;
    }
}

static inline void recordIsrTime(uint32_t start, uint32_t end)
{
    static uint64_t s_isrWindowStartTicks = 0;
    if (start < end)
    {
        uint32_t current_time = GetUsecTime(end - start);
        ISR_TimeValues[2]     = current_time;
        recordMaxTimeWithWindow(current_time, &s_isrWindowStartTicks, &ISR_TimeValues[3]);
    }
}
#define OVERTIME_BUF_NUM 128U
volatile uint32_t overtime[OVERTIME_BUF_NUM] = {0};
volatile uint32_t overtimeidx    = 0;
volatile uint32_t overcnt        = 0;
static uint32_t getCtrlCycleTime(void)
{
    static uint32_t preCount = 0;
    uint32_t        dCount   = TimerP_getCount(gClockCtrl.timerBaseAddr);
    extern spi_init_param_t spi_init_param_private;
#ifdef CORE_R5F0
    uint32_t main_intr_time =  spi_init_param_private.core0_main_intr_time;
#endif
#ifdef CORE_R5F1
    uint32_t main_intr_time =  spi_init_param_private.core1_main_intr_time;
#endif
#ifdef CORE_R5F2
    uint32_t main_intr_time =  spi_init_param_private.core2_main_intr_time;
#endif
#ifdef CORE_R5F3
    uint32_t main_intr_time =  spi_init_param_private.core3_main_intr_time;
#endif
    if (dCount > preCount)
    {
        ISR_TimeValues[0] = GetUsecTime(dCount - preCount);
        if ((ISR_TimeValues[0] > main_intr_time + 5) || (ISR_TimeValues[0] < main_intr_time - 5))
        {
            gpio_isr_errs.hwi_cycle_errs++;
            overtime[overtimeidx] = ISR_TimeValues[0];
            overtimeidx           = (overtimeidx + 1) % OVERTIME_BUF_NUM;
            overcnt++;
        }
    }

    preCount = dCount;

    return dCount;
}

void HW_Interrupt_Init()
{
    GPIO_IntrSetup();
    gpioSwiInit();
    app_register_intr();  // 应用人员注册中断任务
}

static void GPIO_IntrSetup()
{
    int32_t     retVal = 0;
    uint32_t    pinNum;
    uint32_t    intrNum;
    HwiP_Params hwiPrms;

    // 获取当前核的GPIO中断配置
    uint8_t               coreId = getCoreNr();
    const gpio_irq_cfg_t *cfg    = getGpioIrqCfgByCoreId(coreId);

    if (cfg == NULL)
    {
        DebugP_log("[R%d][Error] GPIO Interrupt config not found for this core!!!\r\n", coreId);
        DebugP_assert(FALSE);
        return;
    }

    DebugP_log("[R%d] Using irq_num=%d, pin=%d\r\n", coreId, cfg->irq_num, cfg->gpio_pin);

    FpgaIrq_GPIO_init();

    Sciclient_gpioIrqSet();

    DebugP_log("[R%d] GPIO Interrupt Configured for Rising Edge \r\n", coreId);

    pinNum  = cfg->gpio_pin;
    intrNum = cfg->dst_host_irq;

    /* Address translate */
    gGpioBaseAddr = (uint32_t)AddrTranslateP_getLocalAddr(gGpioBaseAddr);
    GPIO_bankIntrEnable(gGpioBaseAddr, GPIO_GET_BANK_INDEX(pinNum));

    /* Register pin interrupt */
    HwiP_Params_init(&hwiPrms);
    hwiPrms.intNum   = intrNum;
    hwiPrms.callback = &GpioFromFpgaIsrFxn;
    hwiPrms.args     = (void *)pinNum;
    /* GPIO interrupt is a pulse type interrupt */
    hwiPrms.isPulse = TRUE;
    //    hwiPrms.isFIQ = TRUE;
    /* GPIO interrupt is a hight priority interrupt */
    hwiPrms.priority = GPIO_MAIN_HW_ISR_PRIORITY;
    retVal           = HwiP_construct(&gGpioHwiObject, &hwiPrms);
    DebugP_assert(retVal == SystemP_SUCCESS);
}

static void Sciclient_gpioIrqSet(void)
{
    int32_t                          retVal;
    struct tisci_msg_rm_irq_set_req  rmIrqReq;
    struct tisci_msg_rm_irq_set_resp rmIrqResp;

    rmIrqReq.valid_params = 0U;
    rmIrqReq.valid_params |= TISCI_MSG_VALUE_RM_DST_ID_VALID;
    rmIrqReq.valid_params |= TISCI_MSG_VALUE_RM_DST_HOST_IRQ_VALID;
    rmIrqReq.global_event          = 0U;
    rmIrqReq.src_id                = TISCI_DEV_GPIO0;
    rmIrqReq.src_index             = gCurrentGpioIrqCfg.gpio_pin;
    rmIrqReq.dst_id                = gCurrentGpioIrqCfg.tisci_dev_id;
    rmIrqReq.dst_host_irq          = gCurrentGpioIrqCfg.dst_host_irq;
    rmIrqReq.ia_id                 = 0U;
    rmIrqReq.vint                  = 0U;
    rmIrqReq.vint_status_bit_index = 0U;
    rmIrqReq.secondary_host        = TISCI_MSG_VALUE_RM_UNUSED_SECONDARY_HOST;

    retVal = Sciclient_rmIrqSet(&rmIrqReq, &rmIrqResp, SystemP_WAIT_FOREVER);
    if (0 != retVal)
    {
        DebugP_log("[R%d][Error] Sciclient event config failed!!!\r\n", getCoreNr());
        //        DebugP_assert(FALSE);
    }
    else
    {
        DebugP_log("[R%d] GPIO Interrupt Sciclient event config Successfully \r\n", getCoreNr());
    }
}

static void FpgaIrq_GPIO_init()
{
    uint32_t baseAddr;
    uint32_t pinNum;
    uint32_t irqNumIdx;

    // 获取当前核的irq_num并转换为数组下标(irq_num从1开始)
    irqNumIdx = gCurrentGpioIrqCfg.irq_num - 1;

    // 1. 配置引脚复用
    Pinmux_config(gPinMuxGpioCfg[irqNumIdx], PINMUX_DOMAIN_ID_MAIN);

    // 2. 获取GPIO基地址并转换
    baseAddr = (uint32_t)AddrTranslateP_getLocalAddr(gCurrentGpioIrqCfg.base_addr);
    pinNum   = gCurrentGpioIrqCfg.gpio_pin;

    // 3. 设置GPIO方向和触发方式
    GPIO_setDirMode(baseAddr, pinNum, GPIO_DIRECTION_INPUT);
    GPIO_setTrigType(baseAddr, pinNum, gCurrentGpioIrqCfg.trig_type);

    DebugP_log("[R%d] GPIO Init: irq_num=%d, pin=%d, trig_type=%d\r\n",
               getCoreNr(),
               gCurrentGpioIrqCfg.irq_num,
               pinNum,
               gCurrentGpioIrqCfg.trig_type);
}

static void gpioSwiInit(void)
{
    HwiP_Params hwiParams;
    HwiP_Object hwiObj;

    HwiP_Params_init(&hwiParams);
    hwiParams.intNum   = GPIOSWI_INTNUM;
    hwiParams.callback = gpioSwiFxn;
    hwiParams.priority = CONFIG_GPIO_SW_ISR_PRIORITY;
    HwiP_construct(&hwiObj, &hwiParams);

    DebugP_log("[R%d] GPIO Swi Init Completed!\r\n", getCoreNr());
}

static void main_hwi_post_swi(void)
{
    static uint32_t isr_counter = 0;
    extern spi_init_param_t spi_init_param_private;
#ifdef CORE_R5F0
    uint32_t swi_time_interval = spi_init_param_private.core0_swi_time_interval;
#endif
#ifdef CORE_R5F1
    uint32_t swi_time_interval = spi_init_param_private.core1_swi_time_interval;
#endif
#ifdef CORE_R5F2
    uint32_t swi_time_interval = spi_init_param_private.core2_swi_time_interval;
#endif
#ifdef CORE_R5F3
    uint32_t swi_time_interval = spi_init_param_private.core3_swi_time_interval;
#endif

    if (++isr_counter >= swi_time_interval)
    {
        isr_counter = 0;
        HwiP_post(GPIOSWI_INTNUM);
    }
}

static void swi_to_1ms_prog(uint32_t *swi_1ms_flag)
{
    extern spi_init_param_t spi_init_param_private;
    static uint32_t time_cnt_1ms = 0;
#ifdef CORE_R5F0
    uint32_t swi_time = spi_init_param_private.core0_swi_time_interval * spi_init_param_private.core0_main_intr_time;
#endif
#ifdef CORE_R5F1
    uint32_t swi_time = spi_init_param_private.core1_swi_time_interval * spi_init_param_private.core1_main_intr_time;
#endif
#ifdef CORE_R5F2
    uint32_t swi_time = spi_init_param_private.core2_swi_time_interval * spi_init_param_private.core2_main_intr_time;
#endif
#ifdef CORE_R5F3
    uint32_t swi_time = spi_init_param_private.core3_swi_time_interval * spi_init_param_private.core3_main_intr_time;
#endif

    time_cnt_1ms += swi_time; // FIXME 放大1000倍，精度到ns
    if (time_cnt_1ms >= 1000)
    {
        time_cnt_1ms -= 1000;
        handle_1ms_int_prog(NULL);
        *swi_1ms_flag = 1;
    }
}

// 将count值转换为微秒为单位的时间
uint32_t GetUsecTime(uint32_t count)
{
    return (uint32_t)((float)count * 0.04f);  // 25MHZ
}

inline uint8_t getCoreNr(void)
{
#ifdef CORE_R5F0
    return 0;
#endif
#ifdef CORE_R5F1
    return 1;
#endif
#ifdef CORE_R5F2
    return 2;
#endif
#ifdef CORE_R5F3
    return 3;
#endif
}