/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       main.c
 *@author     wenjunf
 *@date       2024.07.08
 *@brief      可扩展测控主机-AM6442-应用核R3-STATCOM应用
 *@par        History
 *Date        Version   Author     Description
 *2025.08.25  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "main.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void nortos_main(void);
static void loop_forever(void);
//application layer
extern void app_init(void);
extern void app_main(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
static void loop_forever(void)
{
    volatile uint32_t loop = 1;
    while (loop)
        ;
}

static void nortos_main(void)
{
    app_init();  // 调用应用层初始化处理程序
    pcie_addr_init();
    HW_Interrupt_Init();
    app_main();  // 调用应用层循环处理程序
}

int main(void)
{
    int32_t status = SystemP_SUCCESS;

    /* init SOC specific modules */
    System_init();
    /* R3 does not have an independent uart available for use,
     * and currently shares the R0 uart */
    // UART_Init();
    Drivers_open();
    status = Board_driversOpen();
    DebugP_assert(status == SystemP_SUCCESS);

    nortos_main();
}