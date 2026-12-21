/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       uart_init.h
 *@author     wenjunf
 *@date       2024.07.08
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2023.11.07  1.0       LiuRui    Initialize serial port
 *2024.07.08  2.0       wenjunf   rename uart.h to uart_init.h
 ******************************************************************************/
#ifndef _UART_INIT_H
#define _UART_INIT_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include <stdint.h>
#include <drivers/uart/v0/uart.h>
#include <drivers/soc.h>
#include <drivers/pinmux.h>
#include <drivers/uart/v0/dma/uart_dma.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/**
 * @brief Choose which UART to use
 */
//#define USE_UART0
#ifdef CORE_R5F0
#define USE_UART1
#endif
#ifdef CORE_R5F1
#define USE_UART2
#endif
#ifdef CORE_R5F2
#define USE_UART3
#endif
#ifdef CORE_R5F3
#define USE_UART1
#endif
//#define USE_UART5

#ifdef USE_UART0
#define TISCI_DEV_UART TISCI_DEV_UART0
#elif defined(USE_UART1)
#define TISCI_DEV_UART TISCI_DEV_UART1
#elif defined(USE_UART2)
#define TISCI_DEV_UART TISCI_DEV_UART2
#elif defined(USE_UART3)
#define TISCI_DEV_UART TISCI_DEV_UART3
#elif defined(USE_UART4)
#define TISCI_DEV_UART TISCI_DEV_UART4
#elif defined(USE_UART5)
#define TISCI_DEV_UART TISCI_DEV_UART5
#endif

#ifdef USE_UART0
#define TISCI_DEV_UART_FCLK_CLK TISCI_DEV_UART0_FCLK_CLK
#elif defined(USE_UART1)
#define TISCI_DEV_UART_FCLK_CLK TISCI_DEV_UART1_FCLK_CLK
#elif defined(USE_UART2)
#define TISCI_DEV_UART_FCLK_CLK TISCI_DEV_UART2_FCLK_CLK
#elif defined(USE_UART3)
#define TISCI_DEV_UART_FCLK_CLK TISCI_DEV_UART3_FCLK_CLK
#elif defined(USE_UART4)
#define TISCI_DEV_UART_FCLK_CLK TISCI_DEV_UART4_FCLK_CLK
#elif defined(USE_UART5)
#define TISCI_DEV_UART_FCLK_CLK TISCI_DEV_UART5_FCLK_CLK
#endif
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern UART_Handle gUartHandle[1];

void UART_Init();
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _UART_INIT_H */