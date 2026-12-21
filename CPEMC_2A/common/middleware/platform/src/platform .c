/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform .c
 *@author     jinyangh
 *@date       2025.10.30
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.10.30  1.0       jinyangh    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "platform.h"
#include "file_system.h"
#include "pcie_fpga.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
/*************************************** pcie ****************************************/
train_tx_t  *enet_tx_cfg = &g_train_tx[8];

/*************************************** flash ***************************************/
uint8_t flash_handle0 = FLASH_0;
uint8_t flash_handle1 = FLASH_1;
uint8_t flash_handle2 = FLASH_2;

/*************************************** file system *********************************/
char fatfile_keyword[FILE_KEY_NUM][FILE_NAME_LEN] = {"sbl","R5F0","R5F1","R5F2","R5F3","linux","FPGA"};
char fatfile_type[FILE_KEY_NUM][FILE_NAME_LEN]    = {".hs_fs.tiimage",".appimage.hs_fs",".appimage.hs_fs",
                                                     ".appimage.hs_fs",".appimage.hs_fs",".appimage.hs_fs",".bin"};

/*************************************** report manage *******************************/
uint8_t report_manage_flash_handle           = FLASH_1;

/*************************************** setting manage ******************************/
uint8_t setting_manage_flash_handle          = FLASH_1;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/*************************************** cache ***************************************/
void cache_inv_com(const void *blockPtr, uint32_t byteCnt, uint32_t type)
{
    CacheP_inv((void *)blockPtr, byteCnt, type);
}
void cache_wb_com(const void *addr, uint32_t size, uint32_t type)
{
    CacheP_wb((void *)addr, size, type);
}

/*************************************** flash ***************************************/
int32_t Flash_read_com(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len)
{
    return MultiCoreFlash_read(handle, offset, buf, len);
}
int32_t Flash_write_com(uint8_t handle, uint32_t offset, uint8_t *buf, uint32_t len)
{
    return MultiCoreFlash_write(handle, offset, buf, len);
}
int32_t Flash_eraseSector_com(uint8_t handle, uint32_t sectorNum)
{
    return MultiCoreFlash_eraseSector(handle, sectorNum);
}
int32_t Flash_offsetToSectorPage_com(uint8_t handle, uint32_t offset, uint32_t *sector, uint32_t *page)
{
    return MultiCoreFlash_offsetToSectorPage(offset, sector, page);
}

/*************************************** gpio ****************************************/
void GPIO_pinWriteLow_com(uint32_t baseAddr, uint32_t pinNum)
{
    GPIO_pinWriteLow(baseAddr, pinNum);
}
void GPIO_pinWriteHigh_com(uint32_t baseAddr, uint32_t pinNum)
{
    GPIO_pinWriteHigh(baseAddr, pinNum);
}