/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       app_main.h
 *@author     jinyangh
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.06.06  1.0       jinyangh   Provide application layer templates.
 ******************************************************************************/
#ifndef _HARD_DRV_PROG_H__
#define _HARD_DRV_PROG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define SYSTEM_CORE_CLOCK 800000000  // 系统时钟 800MHz

void run_led_toggle(void);
void Set_Fpga_F_CFG_PROG_B_Low_Reset(void);
void Clear_Fpga_F_CFG_PROG_B_High_Reset(void);
void delay_ms(uint32_t xms);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _APP_MAIN_H */