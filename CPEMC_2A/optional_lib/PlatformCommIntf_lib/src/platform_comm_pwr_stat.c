/**
 *************************************************************************
 * @file      platform_comm_pwr_stat.c
 * @author    wenjunf
 * @date      2024/4/23
 * @brief     pwr warning signal, for type test
 * @attention None
 *************************************************************************
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */
#include "platform_comm_pwr_stat.h"

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

/*********************************************************************************
 * 函数：platform_comm_get_pwrstat
 * 描述：获取电源板在位状态和5V掉电告警状态
 * 调用：无
 * 被调用：由可视化算法块调用
 * 输入：pwrNr: 电源板编号, 0: PWR0, 1: PWR1
 * 电源板卡1插在机箱的物理槽位1-2，对应的电源板卡编号为 1
 * 电源板卡0插在机箱的物理槽位16-17，对应的电源板卡编号为 0
 * 输出：pwrext: 电源板卡在位信号, 0:电源板卡在位，1:电源板卡不在位
 * 输出：pwrfala: 5V掉电告警状态, 0:掉电告警异常状态，1:正常得电状态
 * 返回：0: 失败; 1: 成功
 * 其他：
 **********************************************************************************/
uint8_t platform_comm_get_pwrstat(uint8_t pwrNr, uint8_t *pwrext, uint8_t *pwrfala)
{
    if (pwrNr >= 2)
    {
        return 0;
    }

    const uint32_t ext_base_addrs[2] = {
        (uint32_t)AddrTranslateP_getLocalAddr(M_PWR0_EXT_BASE_ADDR),
        (uint32_t)AddrTranslateP_getLocalAddr(M_PWR1_EXT_BASE_ADDR),
    };
    const uint32_t fala_base_addrs[2] = {
        (uint32_t)AddrTranslateP_getLocalAddr(M_PWR0_FALA_BASE_ADDR),
        (uint32_t)AddrTranslateP_getLocalAddr(M_PWR1_FALA_BASE_ADDR),
    };
    const uint8_t ext_pins[2] = {
        M_PWR0_EXT_PIN,
        M_PWR1_EXT_PIN,
    };
    const uint8_t fala_pins[2] = {
        M_PWR0_FALA_PIN,
        M_PWR1_FALA_PIN,
    };

    *pwrext  = GPIO_pinRead(ext_base_addrs[pwrNr], ext_pins[pwrNr]);
    *pwrfala = GPIO_pinRead(fala_base_addrs[pwrNr], fala_pins[pwrNr]);

    return 1;
}