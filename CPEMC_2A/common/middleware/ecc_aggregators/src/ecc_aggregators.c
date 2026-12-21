/******************************************************************************
*@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
*@file       ecc_aggregators.c
*@author     jinyangh
*@date       2026.01.08
*@brief      
*@par        History
*Date        Version   Author     Description
*2026.01.08  1.0       jinyangh    example
******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "ecc_aggregators.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
#if ECC_AGGR_CACHE_DEBUG
SDL_ECC_MemType     ecc_cache[ECC_CACHE_TYPE_NUM] = {
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR};
SDL_ECC_MemSubType  ecc_cache_subtype[ECC_CACHE_TYPE_NUM][ECC_CACHE_SUBTYPE_NUM] = {
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK2_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK3_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM2_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM3_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM4_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM5_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM6_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM7_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK2_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK3_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM2_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM3_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM4_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM5_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM6_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM7_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK2_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_IDATA_BANK3_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM2_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM3_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM4_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM5_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM6_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_CPU0_DDATA_RAM7_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK2_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_IDATA_BANK3_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM2_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM3_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM4_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM5_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM6_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_CPU1_DDATA_RAM7_RAM_ID};
SDL_MemConfig_t     cache_mem_addr[ECC_CACHE_TYPE_NUM][ECC_CACHE_SUBTYPE_NUM] = {0};
uint32_t            cache_ramId[ECC_CACHE_TYPE_NUM][ECC_CACHE_SUBTYPE_NUM]    = {0};
SDL_ecc_aggrRegs   *ecc_aggr_cache_regs[ECC_CACHE_TYPE_NUM]                   = {NULL};
uint32_t            ecc_val_cache_ctl[ECC_CACHE_TYPE_NUM]                     = {0};
#endif
#if ECC_AGGR_TCM_DEBUG
SDL_ECC_MemType     ecc_tcm[ECC_TCM_TYPE_NUM] = {
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR};
SDL_ECC_MemSubType  ecc_tcm_subtype[ECC_TCM_TYPE_NUM][ECC_TCM_SUBTYPE_NUM] = {
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_ATCM0_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_ATCM0_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B0TCM0_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B0TCM0_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B1TCM0_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B1TCM0_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_ATCM1_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_ATCM1_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B0TCM1_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B0TCM1_BANK1_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B1TCM1_BANK0_RAM_ID,
        SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B1TCM1_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_ATCM0_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_ATCM0_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B0TCM0_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B0TCM0_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B1TCM0_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B1TCM0_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_ATCM1_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_ATCM1_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B0TCM1_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B0TCM1_BANK1_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B1TCM1_BANK0_RAM_ID,
        SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B1TCM1_BANK1_RAM_ID,
};
SDL_MemConfig_t     tcm_mem_addr[ECC_TCM_TYPE_NUM][ECC_TCM_SUBTYPE_NUM]    = {0};
uint32_t            tcm_ramId[ECC_TCM_TYPE_NUM][ECC_TCM_SUBTYPE_NUM]       = {0};
SDL_ecc_aggrRegs   *ecc_aggr_tcm_regs[ECC_TCM_TYPE_NUM]                    = {NULL};
uint32_t            ecc_val_tcm_ctl[ECC_TCM_TYPE_NUM]                      = {0};
#endif
SDL_ECC_MemType     ecc_msram[ECC_MSRAM_TYPE_NUM] = {
        SDL_MSRAM_256K0_MSRAM32KX64E_ECC_AGGR,
        SDL_MSRAM_256K1_MSRAM32KX64E_ECC_AGGR_TXMEM,
        SDL_MSRAM_256K2_MSRAM32KX64E_ECC_AGGR,
        SDL_MSRAM_256K3_MSRAM32KX64E_ECC_AGGR,
        SDL_MSRAM_256K4_MSRAM32KX64E_ECC_AGGR,
        SDL_MSRAM_256K5_MSRAM32KX64E_ECC_AGGR,
        SDL_MSRAM_256K6_MSRAM32KX64E_ECC_AGGR,
        SDL_MSRAM_256K7_MSRAM32KX64E_ECC_AGGR};
SDL_ECC_MemSubType  ecc_msram_subtype[ECC_MSRAM_TYPE_NUM][ECC_MSRAM_SUBTYPE_NUM] = {
        {SDL_MSRAM_256K0_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K1_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K2_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K3_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K4_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K5_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K6_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
        {SDL_MSRAM_256K7_MSRAM32KX64E_ECC_AGGR_MSRAM32KX64E_MSRAM0_ECC0_RAM_ID},
};
SDL_MemConfig_t     msram_mem_addr[ECC_MSRAM_TYPE_NUM][ECC_MSRAM_SUBTYPE_NUM] = {0};
uint32_t            msram_ramId[ECC_MSRAM_TYPE_NUM][ECC_MSRAM_SUBTYPE_NUM]    = {0};
SDL_ecc_aggrRegs   *ecc_aggr_msram_regs[ECC_MSRAM_TYPE_NUM]                   = {NULL};
uint32_t            ecc_val_msram_ctl[ECC_MSRAM_TYPE_NUM]                     = {0};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
int32_t SDL_ECC_mapEccAggrReg(SDL_ECC_MemType eccMemType, SDL_ecc_aggrRegs **ppEccAggr);
int32_t SDL_ECC_getMemConfig(SDL_ECC_MemType eccMemType, SDL_ECC_MemSubType memSubType,
                             SDL_MemConfig_t *memConfig);
int32_t SDL_ECC_getAggrBaseAddr(SDL_ECC_MemType eccMemType, SDL_ecc_aggrRegs **pEccAggr);
int32_t SDL_ECC_getRamId(SDL_ECC_MemType eccMemType, SDL_ECC_MemSubType memSubType,
                         uint32_t *ramIdP, uint32_t *pRAMIdType);
void SDL_ecc_aggrReadSVBUSReg(SDL_ecc_aggrRegs *pEccAggrRegs,
                              uint32_t ramId, uint32_t regOffset, uint32_t *pRegVal );
void SDL_ecc_aggrWriteSVBUSReg(SDL_ecc_aggrRegs *pEccAggrRegs,
                               uint32_t ramId, uint32_t regOffset, uint32_t val );
uint32_t SDL_ECC_CPU_CACHE_TCM_CFLR_RD(void);   // accessible in Privileged mode only
void     SDL_ECC_CPU_CACHE_TCM_CFLR_CLR(void);  // accessible in Privileged mode only
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void* SDL_TEST_addrTranslate(uint64_t addr, uint32_t size)
{
    uint32_t transAddr = (uint32_t)(-1);

    transAddr = (uint32_t)AddrTranslateP_getLocalAddr(addr);

    return (void *)transAddr;
}

SDL_DPL_Interface dpl_interface =
{
    .addrTranslate = (pSDL_DPL_AddrTranslateFunction) SDL_TEST_addrTranslate
};

/**
 * @brief                 : ecc软件信息初始化
 * @return                : 成功-SDL_PASS
 * @attention             : 此函数旨在获取ecc聚合器相连端点的寄存器地址、控制寄存器值、内存等信息
 *                          MSRAM默认开启ecc和check功能
 *                          TCM也默认开启了ecc和check功能，TCM相关参考R5F手册
 *                          CPU Cache只开启了ecc，未开启check，需在上电后开启Cache的check功能
 *                          CPU Cache的check功能开启：SDL_ECC_CPU_CACHE_CHECK_ENABLE()
 */
SDL_ErrType_t ecc_soft_info_init(void)
{
    SDL_ErrType_t       ret                 = SDL_PASS;
    uint32_t            ramIdType           = 0;

    ret = SDL_DPL_init(&dpl_interface);

    if (ret == SDL_PASS)
    {
#if ECC_AGGR_CACHE_DEBUG
        for (uint8_t index = 0; index < ECC_CACHE_TYPE_NUM; index++)
        {
            // Find the register addresses for different ecc aggregators types
            ret = SDL_ECC_mapEccAggrReg(ecc_cache[index], &ecc_aggr_cache_regs[index]);
            if (ret == SDL_PASS)
            {
                for (uint8_t index_sub = 0; index_sub < ECC_CACHE_SUBTYPE_NUM; index_sub++)
                {
                    // Get memory information
                    ret = SDL_ECC_getMemConfig(ecc_cache[index], ecc_cache_subtype[index][index_sub], &cache_mem_addr[index][index_sub]);
                    if (ret == SDL_PASS)
                    {
                        // In R5F, the cache is connected to multiple endpoints through an ECC aggregator
                        ret = SDL_ECC_getRamId(ecc_cache[index], ecc_cache_subtype[index][index_sub],
                                               &cache_ramId[index][index_sub], &ramIdType);
                    }
                    if (ret != SDL_PASS)
                    {
                        break;
                    }
                }
            }
            if (ret != SDL_PASS)
            {
                break;
            }

            // Read out the values of these ECC control registers
            SDL_ecc_aggrReadSVBUSReg(ecc_aggr_cache_regs[index], cache_ramId[index][0], SDL_ECC_RAM_CTRL,&ecc_val_cache_ctl[index]);
        }
#endif
#if ECC_AGGR_TCM_DEBUG
        if (ret == SDL_PASS)
        {
            for (uint8_t index = 0; index < ECC_TCM_TYPE_NUM; index++)
            {
                // Find the register addresses for different ecc aggregators types
                ret = SDL_ECC_mapEccAggrReg(ecc_tcm[index], &ecc_aggr_tcm_regs[index]);
                if (ret == SDL_PASS)
                {
                    for (uint8_t index_sub = 0; index_sub < ECC_TCM_SUBTYPE_NUM; index_sub++)
                    {
                        // Get memory information
                        ret = SDL_ECC_getMemConfig(ecc_tcm[index], ecc_tcm_subtype[index][index_sub], &tcm_mem_addr[index][index_sub]);
                        if (ret == SDL_PASS)
                        {
                            // In R5F, the tcm is connected to multiple endpoints through an ECC aggregator
                            ret = SDL_ECC_getRamId(ecc_tcm[index], ecc_tcm_subtype[index][index_sub],
                                                   &tcm_ramId[index][index_sub], &ramIdType);
                        }
                        if (ret != SDL_PASS)
                        {
                            break;
                        }
                    }
                }
                if (ret != SDL_PASS)
                {
                    break;
                }

                // Read out the values of these ECC control registers
                SDL_ecc_aggrReadSVBUSReg(ecc_aggr_tcm_regs[index], tcm_ramId[index][0], SDL_ECC_RAM_CTRL,&ecc_val_tcm_ctl[index]);
            }
        }
#endif
        if (ret == SDL_PASS)
        {
            for (uint8_t index = 0; index < ECC_MSRAM_TYPE_NUM; index++)
            {
                // Find the register addresses for different ecc aggregators types
                ret = SDL_ECC_mapEccAggrReg(ecc_msram[index], &ecc_aggr_msram_regs[index]);
                if (ret == SDL_PASS)
                {
                    for (uint8_t index_sub = 0; index_sub < ECC_MSRAM_SUBTYPE_NUM; index_sub++)
                    {
                        // Get memory information
                        ret = SDL_ECC_getMemConfig(ecc_msram[index], ecc_msram_subtype[index][index_sub], &msram_mem_addr[index][index_sub]);
                        if (ret == SDL_PASS)
                        {
                            // In R5F, the msram is connected to multiple endpoints through an ECC aggregator
                            ret = SDL_ECC_getRamId(ecc_msram[index], ecc_msram_subtype[index][index_sub],
                                                   &msram_ramId[index][index_sub], &ramIdType);
                        }
                        if (ret != SDL_PASS)
                        {
                            break;
                        }
                    }
                }
                if (ret != SDL_PASS)
                {
                    break;
                }

                // Read out the values of these ECC control registers
                SDL_ecc_aggrReadSVBUSReg(ecc_aggr_msram_regs[index], msram_ramId[index][0], SDL_ECC_RAM_CTRL,&ecc_val_msram_ctl[index]);
            }
        }
    }

    // 读CPU内部寄存器，查看CPU Cache的check功能是否打开
    uint32_t val = 0;
    // __asm__ volatile 是 GCC/Clang 的内联汇编语法
    // "mrc p15, 0, %0, c1, c0, 1" 是我们要执行的汇编指令
    // "=r" (val) 表示将汇编结果输出到 C 变量 val 中
    __asm__ volatile ("mrc p15, 0, %0, c1, c0, 1" : "=r" (val));

    return ret;
}

#if ECC_AGGR_CACHE_DEBUG
/**
 * @brief                 : ecc测试-向CPU Cache中注入错误模式
 * @return                : 成功-SDL_PASS
 * @attention             : 用于测试ecc功能，cache测试未能成功，可能测不出
 */
SDL_ErrType_t ecc_inject_mode_cache_test(void)
{
    SDL_ErrType_t        ret                      = SDL_PASS;
    uint32_t             val                      = 0;
    uint32_t             cflr                     = 0;
    SDL_ECC_InjectErrorConfig_t injectErrorConfig;

    uint8_t              single_err_debug    = 1; // The test can be modified during the process
    uint8_t              test_index          = 0; // The test can be modified during the process
    uint8_t              test_index_sub      = 4; // The test can be modified during the process

    cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD(); // It should be 0

    if (single_err_debug)
    {
        memset(&injectErrorConfig, 0, sizeof(injectErrorConfig));

        injectErrorConfig.pErrMem     = (uint32_t *)(cache_mem_addr[test_index][test_index_sub].memStartAddr);
        injectErrorConfig.flipBitMask = 0x01;
        injectErrorConfig.chkGrp      = 0x1;

        ret = SDL_ECC_injectError(ecc_cache[test_index],
                                  ecc_cache_subtype[test_index][test_index_sub],
                                  SDL_INJECT_ECC_ERROR_FORCING_1BIT_ONCE,
                                  &injectErrorConfig);
        if (ret != SDL_PASS)
        {
            return ret;
        }

        while (1)
        {
            // By accessing the address and then triggering the error
            val = *(uint32_t *)(cache_mem_addr[test_index][test_index_sub].memStartAddr);

            cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD();

//            SDL_ECC_CPU_CACHE_TCM_CFLR_CLR(); // TCM外部错误或外部重试请求，不能清除CFLR寄存器
//            cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD();

            if (cflr != 0)
            {
                break;
            }
        }
    }
    else
    {
        memset(&injectErrorConfig, 0, sizeof(injectErrorConfig));

        injectErrorConfig.pErrMem     = (uint32_t *)(cache_mem_addr[test_index][test_index_sub].memStartAddr);
        injectErrorConfig.flipBitMask = 0x05;
        injectErrorConfig.chkGrp      = 0x1;

        ret = SDL_ECC_injectError(ecc_cache[test_index],
                                  ecc_cache_subtype[test_index][test_index_sub],
                                  SDL_INJECT_ECC_ERROR_FORCING_2BIT_ONCE,
                                  &injectErrorConfig);
        if (ret != SDL_PASS)
        {
            return ret;
        }

        while (1)
        {
            // By accessing the address and then triggering the error
            val = *(uint32_t *)(cache_mem_addr[test_index][test_index_sub].memStartAddr);

            cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD();

            if (cflr != 0)
            {
                break;
            }
        }
    }

    return ret;
}
#endif

#if ECC_AGGR_TCM_DEBUG
/**
 * @brief                 : ecc测试-向CPU TCM中注入错误模式
 * @return                : 成功-SDL_PASS
 * @attention             : 用于测试ecc功能，以R0为例，注入错误时，只有
 *                          SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_ATCM0_BANK0_RAM_ID、
 *                          SDL_R5FSS0_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B0TCM0_BANK0_RAM_ID、
 *                          SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_ATCM1_BANK0_RAM_ID、
 *                          SDL_R5FSS0_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B0TCM1_BANK0_RAM_ID、
 *                          SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_ATCM0_BANK0_RAM_ID、
 *                          SDL_R5FSS1_PULSAR_LITE_CPU0_ECC_AGGR_PULSAR_LITE_B0TCM0_BANK0_RAM_ID、
 *                          SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_ATCM1_BANK0_RAM_ID、
 *                          SDL_R5FSS1_PULSAR_LITE_CPU1_ECC_AGGR_PULSAR_LITE_B0TCM1_BANK0_RAM_ID有反应
 */
SDL_ErrType_t ecc_inject_mode_tcm_test(void)
{
    SDL_ErrType_t        ret                      = SDL_PASS;
    uint32_t             val                      = 0;
    uint32_t             cflr                     = 0;
    SDL_ECC_InjectErrorConfig_t injectErrorConfig;

    uint8_t              single_err_debug    = 1; // The test can be modified during the process
    uint8_t              test_index          = 0; // The test can be modified during the process
    uint8_t              test_index_sub      = 2; // The test can be modified during the process

    cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD(); // It should be 0

    if (single_err_debug)
    {
        memset(&injectErrorConfig, 0, sizeof(injectErrorConfig));

        uint32_t offset = 0;
        injectErrorConfig.pErrMem     = (uint32_t *)(tcm_mem_addr[test_index][test_index_sub].memStartAddr + offset);
        injectErrorConfig.flipBitMask = 0x01;
        injectErrorConfig.chkGrp      = 0x1;

        ret = SDL_ECC_injectError(ecc_tcm[test_index],
                                  ecc_tcm_subtype[test_index][test_index_sub],
                                  SDL_INJECT_ECC_ERROR_FORCING_1BIT_ONCE,
                                  &injectErrorConfig);
        if (ret != SDL_PASS)
        {
            return ret;
        }

        while (1)
        {
            // By accessing the address and then triggering the error
            val = *(uint32_t *)(tcm_mem_addr[test_index][test_index_sub].memStartAddr + offset);

            cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD();

//            SDL_ECC_CPU_CACHE_TCM_CFLR_CLR(); // TCM外部错误或外部重试请求，不能清除CFLR寄存器
//            cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD();

            if (cflr != 0)
            {
                break;
            }
        }
    }
    else
    {
        memset(&injectErrorConfig, 0, sizeof(injectErrorConfig));

        injectErrorConfig.pErrMem     = (uint32_t *)(tcm_mem_addr[test_index][test_index_sub].memStartAddr);
        injectErrorConfig.flipBitMask = 0x05;
        injectErrorConfig.chkGrp      = 0x1;

        ret = SDL_ECC_injectError(ecc_tcm[test_index],
                                  ecc_tcm_subtype[test_index][test_index_sub],
                                  SDL_INJECT_ECC_ERROR_FORCING_2BIT_ONCE,
                                  &injectErrorConfig);
        if (ret != SDL_PASS)
        {
            return ret;
        }

        while (1)
        {
            // By accessing the address and then triggering the error
            val = *(uint32_t *)(tcm_mem_addr[test_index][test_index_sub].memStartAddr);

            cflr = SDL_ECC_CPU_CACHE_TCM_CFLR_RD();

            if (cflr != 0)
            {
                break;
            }
        }
    }

    return ret;
}
#endif

/**
 * @brief                 : ecc测试-向MSRAM中注入错误模式
 * @return                : 成功-SDL_PASS
 * @attention             : 用于测试ecc功能，注入错误时，只能注入单bit错误或者双bit错误
 */
SDL_ErrType_t ecc_inject_mode_msram_test(void)
{
    SDL_ErrType_t        ret                      = SDL_PASS;
    uint32_t             status                   = 0;
    uint32_t             val                      = 0;
    uint32_t             sta1_reg                 = 0;
    SDL_ECC_InjectErrorConfig_t injectErrorConfig;
    SDL_Ecc_AggrEccRamErrorStatusInfo pEccErrorStatus;

    uint8_t              single_err_debug    = 1; // The test can be modified during the process
    uint8_t              test_index          = 4; // The test can be modified during the process
    uint8_t              test_index_sub      = 0; // The test can be modified during the process

    if (single_err_debug)
    {
        memset(&injectErrorConfig, 0, sizeof(injectErrorConfig));

        injectErrorConfig.pErrMem     = (uint32_t *)(msram_mem_addr[test_index][test_index_sub].memStartAddr);
        injectErrorConfig.flipBitMask = 0x01;
        injectErrorConfig.chkGrp      = 0x1;

        ret = SDL_ECC_injectError(ecc_msram[test_index],
                                  ecc_msram_subtype[test_index][test_index_sub],
                                  SDL_INJECT_ECC_ERROR_FORCING_1BIT_ONCE,
                                  &injectErrorConfig);
        if (ret != SDL_PASS)
        {
            return ret;
        }

        while (1)
        {
            // By accessing the address and then triggering the error
            val = *(uint32_t *)(msram_mem_addr[test_index][test_index_sub].memStartAddr);

            memset(&pEccErrorStatus, 0, sizeof(SDL_Ecc_AggrEccRamErrorStatusInfo));
            SDL_ecc_aggrGetEccRamErrorStatus(ecc_aggr_msram_regs[test_index], msram_ramId[test_index][test_index_sub], &pEccErrorStatus);

            status  = 0;
            for (uint8_t i = 0; i < 8; i++)
            {
                status |= *(uint32_t *)(&(ecc_aggr_msram_regs[test_index]->SEC_STATUS_REG0) + 4 * i);
            }
            if (status > 0) // single bit err
            {
                // clear
                SDL_ecc_aggrReadSVBUSReg(ecc_aggr_msram_regs[test_index], msram_ramId[test_index][test_index_sub],
                                         SDL_ECC_RAM_ERR_STAT1, &sta1_reg);
                sta1_reg |= (0x03 << 8);
                SDL_ecc_aggrWriteSVBUSReg(ecc_aggr_msram_regs[test_index], msram_ramId[test_index][test_index_sub],
                                          SDL_ECC_RAM_ERR_STAT1, sta1_reg);
                break;
            }
        }
    }
    else
    {
        memset(&injectErrorConfig, 0, sizeof(injectErrorConfig));

        injectErrorConfig.pErrMem     = (uint32_t *)(msram_mem_addr[test_index][test_index_sub].memStartAddr);
        injectErrorConfig.flipBitMask = 0x05;
        injectErrorConfig.chkGrp      = 0x1;

        ret = SDL_ECC_injectError(ecc_msram[test_index],
                                  ecc_msram_subtype[test_index][test_index_sub],
                                  SDL_INJECT_ECC_ERROR_FORCING_2BIT_ONCE,
                                  &injectErrorConfig);
        if (ret != SDL_PASS)
        {
            return ret;
        }

        while (1)
        {
            // By accessing the address and then triggering the error
            val = *(uint32_t *)(msram_mem_addr[test_index][test_index_sub].memStartAddr);

            memset(&pEccErrorStatus, 0, sizeof(SDL_Ecc_AggrEccRamErrorStatusInfo));
            SDL_ecc_aggrGetEccRamErrorStatus(ecc_aggr_msram_regs[test_index], msram_ramId[test_index][test_index_sub], &pEccErrorStatus);

            status  = 0;
            for (uint8_t i = 0; i < 8; i++)
            {
                status |= *(uint32_t *)(&(ecc_aggr_msram_regs[test_index]->DED_STATUS_REG0) + 4 * i);
            }
            if (status > 0) // double bit err
            {
                // clear
                SDL_ecc_aggrReadSVBUSReg(ecc_aggr_msram_regs[test_index], msram_ramId[test_index][test_index_sub],
                                         SDL_ECC_RAM_ERR_STAT1, &sta1_reg);
                sta1_reg |= (0x03 << 10);
                SDL_ecc_aggrWriteSVBUSReg(ecc_aggr_msram_regs[test_index], msram_ramId[test_index][test_index_sub],
                                          SDL_ECC_RAM_ERR_STAT1, sta1_reg);
                break;
            }
        }
    }

    (void)val;

    return ret;
}

/**
 * @brief                 : ddr地址转换函数
 * @param      memAddress : 要操作的地址
 * @return                : 转换后实际操作的地址
 * @attention             : ddr开启ecc功能后，ddr数据和ecc码是混放的，但对于用户，ddr的数据地址是连续的
 */
uintptr_t DDRGetTranslatedAddress (uintptr_t memAddress)
{
    uint32_t memIndex;
    uintptr_t translatedMemAddr;
    memIndex = (memAddress - 0x80000000u)/0x100;

    if ((memIndex & 0x1u) == 0)
    {
        translatedMemAddr = memAddress + ((memIndex)*0x20);
    }
    else
    {
        translatedMemAddr = memAddress + ((memIndex+1u)*0x20);
    }
    return  translatedMemAddr;
}

/**
 * @brief                 : ddr的ecc功能测试
 * @attention             : 用于测试ddr的ecc功能，采用关闭ecc，翻转单bit或双bit，再打开ecc触发错误的方式
 *                          在应用程序中测试的时候，最好让所有核都停下与DDR的交互，只允许跑测试程序，以防其他核对DDR的干扰
 *                          在sbl中测试是最干净的环境
 */
void ddr_ecc_test(void)
{
    // single bit error
    volatile uint32_t *gTest_Addr = NULL;
    volatile uint32_t testVal;
    volatile uint32_t testVal2;
    volatile uint32_t *translatedMemPtr;

    /* Clear any residual ECC errors */
    DDR_clearECCError (DDR_ECC_ERR_ALL);

    /* Inject error */
    gTest_Addr = (uint32_t *) (0x80000000u + 268435456 + 0x200);

    /* Write back any pending writes */
    CacheP_wbInv ((void *)gTest_Addr, 4, CacheP_TYPE_ALL);

    /* Read value from test location */
    testVal = gTest_Addr[0];

    /* Flip one bit to introduce error */
    testVal2 = testVal ^ 0x00010000u;

    /* Calculate translated address */
    translatedMemPtr = (volatile uint32_t *)(DDRGetTranslatedAddress ((uintptr_t)gTest_Addr));

    /* Generating a 1b ECC error */
    /* NOTE: The following section should NOT be useed in actual application */
    /* ================================================================================ */

//    /* Temporarily disable ECC */
//    DDR_enableInlineECC (0);
//    手动在debug窗口修改寄存器的值，关闭ecc enable功能

//    /* Now corrupt the value */
//    *(translatedMemPtr) = testVal2;
//    CacheP_wbInv ((void *)translatedMemPtr, 4, CacheP_TYPE_ALL);
//    手动在debug窗口修改translatedMemPtr地址的值，让其单bit翻转

//    /* Enable back ECC */
//    DDR_enableInlineECC (1);
//    手动在debug窗口修改寄存器的值，开启ecc enable功能

    /* ================================================================================ */

    /* Invalidate cache */
    CacheP_inv ((void *)gTest_Addr, 4, CacheP_TYPE_ALL);

    /* Read value to trigger error */
    testVal2 = gTest_Addr[0];



    // double bit error
    /* Clear any residual ECC errors */
    DDR_clearECCError (DDR_ECC_ERR_ALL);

    gTest_Addr = (uint32_t *) (0x80000000u + 268435456 + 0x100);

    CacheP_wbInv ((void *)gTest_Addr, 4, CacheP_TYPE_ALL);
    /* Read reference value */
    testVal       = gTest_Addr[0];
    /* flip 2 bits */
    testVal2       = testVal ^ 0x00101000u;
    /* Calculate translated address */
    translatedMemPtr = (volatile uint32_t *)(DDRGetTranslatedAddress ((uintptr_t)gTest_Addr));

    /* Generating a 2b ECC error */
    /* NOTE: The following section should NOT be useed in actual application */
    /* ================================================================================ */

//    /* Temporarily disable ECC */
//    DDR_enableInlineECC (0);
//    手动在debug窗口修改寄存器的值，关闭ecc enable功能

//    /* Now corrupt the value */
//    *(translatedMemPtr) = testVal2;
//    /* Make sure the values are written back */
//    CacheP_wbInv ((void *)translatedMemPtr, 4, CacheP_TYPE_ALL);
//    手动在debug窗口修改translatedMemPtr地址的值，让其双bit翻转

//    /* Enable back ECC */
//    DDR_enableInlineECC (1);
//    手动在debug窗口修改寄存器的值，开启ecc enable功能

    /* ================================================================================ */

    /* Invalidate cache */
    CacheP_inv ((void *)gTest_Addr, 4, CacheP_TYPE_ALL);

    /* Read value to trigger error */
    testVal2 = gTest_Addr[0];

    (void)translatedMemPtr;
    (void)testVal2;
}

/**
 * @brief                 : ecc错误检测
 * @attention             : 目前用轮询状态寄存器的方式，只检测DDR和MSRAM的ECC错误次数
 */
void ecc_error_detection(void)
{
    uint32_t       msram_single_status        = 0;
    uint32_t       msram_double_status        = 0;
    uint32_t       ddr_single_status          = 0;
    uint32_t       ddr_double_status          = 0;

    // MSRAM
    // Single-bit errors can be automatically corrected, while double-bit errors can only be detected but not corrected.
    for (uint8_t index_type = 0; index_type < ECC_MSRAM_TYPE_NUM; index_type++)
    {
        for (uint8_t i = 0; i < 8; i++)
        {
            msram_single_status |= *(uint32_t *)(&(ecc_aggr_msram_regs[index_type]->SEC_STATUS_REG0) + 4 * i);
        }
        if (msram_single_status > 0)
        {
            // single bit err
            // 如果要清除，清除功能看测试代码
        }

        for (uint8_t i = 0; i < 8; i++)
        {
            msram_double_status |= *(uint32_t *)(&(ecc_aggr_msram_regs[index_type]->DED_STATUS_REG0) + 4 * i);
        }
        if (msram_double_status > 0)
        {
            // double bit err
            // 如果要清除，清除功能看测试代码
        }
    }

    // DDR
    // single-bit error will return the correct value, but in DDR, it still shows the erroneous value.
    // Double-bit error triggers data_abort.
    CSL_emif_sscfgRegs *pEmifSsRegs   = (CSL_emif_sscfgRegs *)CSL_DDR16SS0_SS_CFG_BASE;
    uint32_t            ecc_1bit_err  = *(uint32_t *)(&(pEmifSsRegs->V2A_INT_RAW_REG)) & (0x08);
    uint32_t            ecc_2bit_err  = *(uint32_t *)(&(pEmifSsRegs->V2A_INT_RAW_REG)) & (0x10);
    uint32_t            ecc_m1bit_err = *(uint32_t *)(&(pEmifSsRegs->V2A_INT_RAW_REG)) & (0x20);
    if (ecc_1bit_err)
    {
        // single bit err
        DDR_clearECCError(DDR_ECC_1B_ERROR);

        // DDR的ECC功能不会自动纠正，只会记录地址，但是这个地址记录的是16字节对齐的数据block的地址。要结合地址寄存器和掩码寄存器一起算
        // 寄存器中记录的地址为0x01000020，掩码寄存器是0x04
        // 掩码寄存器每个bit代表8字节，0x04是100，就是0x10~0x17的范围。所以实际翻转的地址范围是0x10000210~0x10000217
        // 具体写的时候再看一下手册
    }

    if (ecc_m1bit_err)
    {
        // multi single bit err
        DDR_clearECCError(DDR_ECC_1B_ERROR);
    }

    if (ecc_2bit_err)
    {
        // double bit err

    }

    (void)ddr_double_status;
    (void)ddr_single_status;
}
