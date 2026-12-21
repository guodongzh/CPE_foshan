/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       gpio_intr.h
 *@author     wenjunf
 *@date       2025.03.17
 *@brief      FPGA->CPU同步GPIO主硬件中断底层接口
 *@par        History
 *Date        Version   Author     Description
 *2025.03.17  1.0       wenjunf    FPGA->CPU同步GPIO主硬件中断底层接口
 ******************************************************************************/
#ifndef _GPIO_INTR_H
#define _GPIO_INTR_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "platform.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

#define ARM_FPGA_IRQ5_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ5_PIN       (8)
#define ARM_FPGA_IRQ5_DIR       (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ5_TRIG_TYPE (GPIO_TRIG_TYPE_RISE_EDGE)

#define ARM_FPGA_IRQ6_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ6_PIN       (9)
#define ARM_FPGA_IRQ6_DIR       (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ6_TRIG_TYPE (GPIO_TRIG_TYPE_RISE_EDGE)

#define ARM_FPGA_IRQ7_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ7_PIN       (10)
#define ARM_FPGA_IRQ7_DIR       (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ7_TRIG_TYPE (GPIO_TRIG_TYPE_RISE_EDGE)

#define ARM_FPGA_IRQ4_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ4_PIN       (7)
#define ARM_FPGA_IRQ4_DIR       (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ4_TRIG_TYPE (GPIO_TRIG_TYPE_RISE_EDGE)

#define ARM_FPGA_IRQ8_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ8_PIN (2)
#define ARM_FPGA_IRQ8_DIR (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ8_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)

#define ARM_FPGA_IRQ3_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ3_PIN (44)
#define ARM_FPGA_IRQ3_DIR (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ3_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)

#define ARM_FPGA_IRQ2_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ2_PIN (43)
#define ARM_FPGA_IRQ2_DIR (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ2_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)

#define ARM_FPGA_IRQ1_BASE_ADDR (CSL_GPIO0_BASE)
#define ARM_FPGA_IRQ1_PIN (42)
#define ARM_FPGA_IRQ1_DIR (GPIO_DIRECTION_INPUT)
#define ARM_FPGA_IRQ1_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)

#define FAST_FUNC                   __attribute__((section(".FAST_FUNC")))
#define FAST_DATA                   __attribute__((section(".FAST_DATA")))
#define SOFT_INTR_INTERVAL          10    // 软中断触发间隔
#define CONFIG_GPIO_SW_ISR_PRIORITY (2u)  // 软中断优先级配置
#define GPIO_MAIN_HW_ISR_PRIORITY   (1u)  // 主硬件中断优先级配置

// 核号定义
#define CORE_ID_R0                  (0)
#define CORE_ID_R1                  (1)
#define CORE_ID_R2                  (2)
#define CORE_ID_R3                  (3)
#define CORE_ID_A53                 (4)

// 软中断号定义(各核固定)
#ifdef CORE_R5F0
#define GPIOSWI_INTNUM         (20u)  // 软中断号
#endif
#ifdef CORE_R5F1
#define GPIOSWI_INTNUM         (21u)  // 软中断号
#endif
#ifdef CORE_R5F2
#define GPIOSWI_INTNUM         (22u)  // 软中断号
#endif
#ifdef CORE_R5F3
#define GPIOSWI_INTNUM         (23u)  // 软中断号
#endif

#define ISR_MAX_TIME_WINDOW_MSEC (10000U)    // 最大执行时间统计窗口(默认10秒，单位毫秒)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/**
 * GPIO中断配置结构体
 * 每个irq_num(1-8)对应一个GPIO中断引脚配置
 */
typedef struct _gpio_irq_cfg
{
    uint8_t  irq_num;           // 中断编号(1-8)
    uint8_t  core_id;           // 所属核号: 0=R0, 1=R1, 2=R2, 3=R3, 4=A53
    uint32_t gpio_pin;          // GPIO引脚号
    uint32_t base_addr;         // GPIO基地址
    uint32_t trig_type;         // 触发方式
    uint16_t dst_host_irq;      // 目标主机中断号(CSLR宏定义)
    uint16_t tisci_dev_id;      // TISCI设备ID
} gpio_irq_cfg_t;

typedef struct
{
    uint32_t hwi_cycle_errs;
    uint32_t hwi_timeout_errs;
    uint32_t hwi_reentry_errs;
    uint32_t swi_timeout_errs;
} gpio_isr_errs_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
void     HW_Interrupt_Init();
uint32_t GetUsecTime(uint32_t count);
uint8_t  getCoreNr(void);

/**
 * @brief 根据核号获取当前核的GPIO中断配置
 * @param core_id 核号(0=R0, 1=R1, 2=R2, 3=R3)
 * @return 返回对应核的GPIO中断配置指针，未找到返回NULL
 */
const gpio_irq_cfg_t* getGpioIrqCfgByCoreId(uint8_t core_id);

/**
 * @brief 根据irq_num获取GPIO中断配置
 * @param irq_num 中断编号(1-8)
 * @return 返回对应irq_num的GPIO中断配置指针，未找到返回NULL
 */
const gpio_irq_cfg_t* getGpioIrqCfgByIrqNum(uint8_t irq_num);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _GPIO_INTR_H */