/******************************************************************************
*@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
*@file       ecc_aggregators.h
*@author     jinyangh
*@date       2026.01.08
*@brief      
*@par        History
*Date        Version   Author     Description
*2026.01.08  1.0       jinyangh    example
******************************************************************************/
#ifndef _ECC_AGGREGATORS_H
#define _ECC_AGGREGATORS_H

#ifdef __cplusplus
extern "C"
{
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "platform.h"
#include <sdl/dpl/sdl_dpl.h>
#include <sdl/sdl_ecc.h>
#include <sdl/ecc/sdl_ecc_priv.h>
#include <sdl/include/am64x_am243x/sdlr_soc_ecc_aggr.h>

#include <ddr/v0/ddr.h>
#include <ddr/v0/cslr_emif.h>
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define ECC_AGGR_CACHE_DEBUG           0    /* Please do not modify. Keep the test code as it is. */
#define ECC_AGGR_TCM_DEBUG             0    /* Please do not modify. Keep the test code as it is. */

#define ECC_CACHE_TYPE_NUM             4    // R5FSS0 CPU0, R5FSS0 CPU1, R5FSS1 CPU0, R5FSS1 CPU1
#define ECC_TCM_TYPE_NUM               4    // R5FSS0 CPU0, R5FSS0 CPU1, R5FSS1 CPU0, R5FSS1 CPU1
#define ECC_MSRAM_TYPE_NUM             8    // SRAM 0-7, each bank is 256k.
#define ECC_CACHE_SUBTYPE_NUM          12   // The number of I cache and D cache in each R5F core
#define ECC_TCM_SUBTYPE_NUM            6    // The number of TCMs in each R5F core
#define ECC_MSRAM_SUBTYPE_NUM          1    // The number of memery in each MSRAM bank
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
SDL_ErrType_t ecc_soft_info_init(void);
void          ecc_error_detection(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _ECC_AGGREGATORS_H */