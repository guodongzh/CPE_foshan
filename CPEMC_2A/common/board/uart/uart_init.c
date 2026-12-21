/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       uart_init.c
 *@author     wenjunf
 *@date       2024.07.08
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2023.11.07  1.0       LiuRui     Initialize serial port
 *2024.07.08  2.0       wenjunf    rename uart.c to uart_init.c
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "uart_init.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/* UARTx atrributes */
static UART_Attrs gUartAttrs[1] = {
    {
#ifdef USE_UART0
        .baseAddr = CSL_UART0_BASE,
#elif defined(USE_UART1)
        .baseAddr = CSL_UART1_BASE,
#elif defined(USE_UART2)
        .baseAddr = CSL_UART2_BASE,
#elif defined(USE_UART3)
        .baseAddr = CSL_UART3_BASE,
#elif defined(USE_UART4)
        .baseAddr = CSL_UART4_BASE,
#elif defined(USE_UART5)
        .baseAddr = CSL_UART5_BASE,
#endif
        .inputClkFreq = 48000000U,
    },
};

/* UART objects - initialized by the driver */
static UART_Object gUartObjects[1];

/* UART driver configuration */
UART_Config gUartConfig[1] = {
    {
        &gUartAttrs[0],
        &gUartObjects[0],
    },
};

uint32_t gUartConfigNum = 1;

UART_DmaConfig gUartDmaConfig[0] = {};
uint32_t       gUartDmaConfigNum = 0;

static Pinmux_PerCfg_t gPinMuxUartCfg[] = {
/* USART0 pin config */
#ifdef USE_UART0
    /* USART0 pin config */
    /* UART0_RXD -> UART0_RXD (D15) */
    {PIN_UART0_RXD, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* UART0_TXD -> UART0_TXD (C16) */
    {PIN_UART0_TXD, (PIN_MODE(0) | PIN_PULL_DISABLE)},
#elif defined(USE_UART1)
    /* USART1 pin config */
    /* UART1_RXD -> UART1_RXD (E15) */
    {PIN_UART1_RXD, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* UART1_TXD -> UART1_TXD (E14) */
    {PIN_UART1_TXD, (PIN_MODE(0) | PIN_PULL_DISABLE)},
#elif defined(USE_UART2)
    /* USART2 pin config */
    /* UART2_RXD -> UART0_CTSn (B16) */
    {PIN_UART0_CTSN, (PIN_MODE(3) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* UART2_TXD -> UART0_RTSn (A16) */
    {PIN_UART0_RTSN, (PIN_MODE(3) | PIN_PULL_DISABLE)},
#elif defined(USE_UART3)
    /* USART3 pin config */
    /* UART3_RXD -> UART1_CTSn (D16) */
    {PIN_UART1_CTSN, (PIN_MODE(4) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* UART3_TXD -> UART1_RTSn (E16) */
    {PIN_UART1_RTSN, (PIN_MODE(4) | PIN_PULL_DISABLE)},
#elif defined(USE_UART4)
    /* USART4 pin config */
    /* UART4_RXD -> MMC1_CLK (L20) */
    {PIN_MMC1_CLK, (PIN_MODE(4) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* UART4_TXD -> MMC1_CMD (J19) */
    {PIN_MMC1_CMD, (PIN_MODE(4) | PIN_PULL_DISABLE)},
#elif defined(USE_UART5)
    /* USART3 pin config */
    /* UART3_RXD -> UART1_CTSn (D16) */
    {PIN_MMC1_SDCD, (PIN_MODE(4) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* UART3_TXD -> UART1_RTSn (E16) */
    {PIN_MMC1_SDWP, (PIN_MODE(4) | PIN_PULL_DISABLE)},
#endif
    {PINMUX_END, PINMUX_END}};

/* UART0 Driver handles */
UART_Handle gUartHandle[1] = {0};

/* UART Driver Parameters */
UART_Params gUartParams[1] = {
    {
        .baudRate         = 115200,
        .dataLength       = UART_LEN_8,
        .stopBits         = UART_STOPBITS_1,
        .parityType       = UART_PARITY_NONE,
        .readMode         = UART_TRANSFER_MODE_BLOCKING,
        .readReturnMode   = UART_READ_RETURN_MODE_FULL,
        .writeMode        = UART_TRANSFER_MODE_BLOCKING,
        .readCallbackFxn  = NULL,
        .writeCallbackFxn = NULL,
        .hwFlowControl    = FALSE,
        .hwFlowControlThr = UART_RXTRIGLVL_16,
        .transferMode     = UART_CONFIG_MODE_POLLED,
        .skipIntrReg      = FALSE,
        .uartDmaIndex     = -1,
#ifdef USE_UART0
        .intrNum = 210U,
#elif defined(USE_UART1)
        .intrNum = 211U,
#elif defined(USE_UART2)
        .intrNum = 212U,
#elif defined(USE_UART3)
        .intrNum = 213U,
#elif defined(USE_UART4)
        .intrNum = 214U,
#elif defined(USE_UART5)
        .intrNum = 215U,
#endif
        .intrPriority = 15U,
        .operMode     = UART_OPER_MODE_16X,
        .rxTrigLvl    = UART_RXTRIGLVL_8,
        .txTrigLvl    = UART_TXTRIGLVL_32,
        .rxEvtNum     = 0U,
        .txEvtNum     = 0U,
    },
};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void UART_Init()
{
    int32_t status;

    status = SOC_moduleClockEnable(TISCI_DEV_UART, 1);
    DebugP_assertNoLog(status == SystemP_SUCCESS);

    status = SOC_moduleSetClockFrequency(TISCI_DEV_UART, TISCI_DEV_UART_FCLK_CLK, 48000000);
    DebugP_assertNoLog(status == SystemP_SUCCESS);

    Pinmux_config(gPinMuxUartCfg, PINMUX_DOMAIN_ID_MAIN);

    /* initializes the UART module */
    UART_init();

    gUartHandle[0] = NULL; /* Init to NULL so that we can exit gracefully */

    /* Open instances */
    gUartHandle[0] = UART_open(0, gUartParams);
    if (NULL == gUartHandle[0])
    {
        status = SystemP_FAILURE;
    }

    if (SystemP_FAILURE == status)
    {
        /* Close all instances that are open */
        if (gUartHandle[0] != NULL)
        {
            UART_close(gUartHandle[0]);
            gUartHandle[0] = NULL;
        }
    }
}