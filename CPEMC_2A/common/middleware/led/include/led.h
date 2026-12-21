/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       led.h
 *@author     jinyangh
 *@date       2025.08.12
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.08.12  1.0       jinyangh    example
 ******************************************************************************/
#ifdef CORE_R5F1
#ifndef _LED_H
#define _LED_H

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
#define M_GPIO_LED0_PIN         (12)
#define M_GPIO_LED1_PIN         (0)
#define M_GPIO_LED2_PIN         (19)
#define M_GPIO_LED3_PIN         (4)
#define M_GPIO_LED4_PIN         (11)
#define GPIO_LED_NUM            (5)

#define MC_PCA9555_LED_ADDR     (0x26) //底板F_SFP_LED
#define CSA_PCA9555_LED_ADDR    (0x20) //子板F_SFP_LED

#define PCA9555_CMD_BYTE_REG0   (0x00U)
#define PCA9555_CMD_BYTE_REG1   (0x01U)
#define PCA9555_CMD_BYTE_REG2   (0x02U)
#define PCA9555_CMD_BYTE_REG3   (0x03U)
#define PCA9555_CMD_BYTE_REG4   (0x04U)
#define PCA9555_CMD_BYTE_REG5   (0x05U)
#define PCA9555_CMD_BYTE_REG6   (0x06U)
#define PCA9555_CMD_BYTE_REG7   (0x07U)

#define LED_BLOCK_TIMEOUT_MAX   (5000U)

#define LED_SHIFT_MC            (0U)
#define LED_MASK_MC             (0x01U)
#define LED_SHIFT_CSA           (1U)
#define LED_MASK_CSA            (0x02U)

#define PCA9555_LED_SHIFT       (0U)
#define PCA9555_LED_MASK        (0x01U)
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef enum led_state_t {
    led_on  = 0,
    led_off = 1
} led_state;

typedef enum board_id_t {
    mc  = 0,
    csa = 1
} board_id;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
int32_t led_init(void);
int32_t led_set(uint8_t led_id, led_state led_status);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _LED_H */
#endif