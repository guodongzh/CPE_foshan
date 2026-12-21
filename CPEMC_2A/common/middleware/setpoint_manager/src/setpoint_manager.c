/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       setpoint_manager.c
 *@author     jinyangh
 *@date       2026.02.03
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.02.03  1.0       jinyangh    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "setpoint_manager.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
setpoint_ram    setpoint_ram_map __attribute__((section(".e2_setting_mem")));
setpoint_ram    setpoint_ram_map_bak;
setpoint_info   setpoint_bak_info __attribute__((section(".setting_bak_info_mem")));

setpoint_err_region_map setpoint_err_region_ram __attribute__((section(".setting_err_data_mem")));

static uint32_t ram_operation_cnt_priv = 0; // R核私有的操作次数计数

static uint32_t crc32_table[256];
static uint8_t  crc32_table_inited = 0;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
int32_t setpoint_write(uint32_t region_id);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * @brief : 32bit CRC校验，查表法
 */
void CRC32_InitTable(void)
{
    uint32_t crc;
    uint32_t poly = 0xEDB88320;   // 反射多项式
    uint32_t i, j;

    for (i = 0; i < 256; i++)
    {
        crc = i;
        for (j = 0; j < 8; j++)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ poly;
            else
                crc >>= 1;
        }
        crc32_table[i] = crc;
    }

    crc32_table_inited = 1;
}

/**
 * @brief : 32bit CRC校验，查表法
 */
uint32_t CRC32_Calc(const uint8_t *data, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFF;

    if (!crc32_table_inited)
    {
        CRC32_InitTable();
    }

    while (len--)
    {
        crc = (crc >> 8) ^ crc32_table[(crc ^ *data++) & 0xFF];
    }

    return crc ^ 0xFFFFFFFF;
}

/**
 * @brief        : 定值管理功能初始化，读出E2中的数据，并进行校验。
 * @return       : 0：成功，-1~-9：I2C操作失败
 * @attention    : 如果E2读失败、E2中无定值数据、head校验失败、运行区校验失败，则装置异常；备用区失败，则装置故障。
 */
int32_t setpoint_init(void)
{
    int32_t    status         =  SystemP_SUCCESS;
    int32_t    i              =  0;
    int32_t    len            =  sizeof(setpoint_ram_map) - 8;
    int32_t    step           =  0;
    uint8_t    err_init_flag  =  0;
    uint8_t    data_null_flag = 0;

    memset(&setpoint_ram_map,        0x00 ,sizeof(setpoint_ram_map));
    memset(&setpoint_bak_info,       0x00, sizeof(setpoint_bak_info));
    memset(&setpoint_err_region_ram, 0x00, sizeof(setpoint_err_region_ram));

    // 1.Read e2 data to ram
    while (1)
    {
        // 分步读的原因：I2C的驱动改为了非阻塞模式，并且有超时限制。如果一次性操作大量数据，会导致I2C超时。
        // 并且R0读模拟数对I2C的操作非常频繁，如果此处操作数据量太大，会使R0阻塞在硬件锁处时间过长。
        step   = len > 4 ? 4 : len;
        status = MultiCoreEeprom_AT24C_read(0 + i , ((uint8_t *)&setpoint_ram_map) + 8 + i, step);
        if (status != SystemP_SUCCESS)
        {
            // try again
            for (uint8_t again = 0; again < 5; again++)
            {
                status = MultiCoreEeprom_AT24C_read(0 + i , ((uint8_t *)&setpoint_ram_map) + 8 + i, step);
                if (status == SystemP_SUCCESS)
                {
                    break;
                }
            }

            if (status != SystemP_SUCCESS)
            {
                setpoint_bak_info.init_flag = INFO_INIT_FLAG_E2_RD_ERR;
                goto setting_init_end;
            }
        }

        len = len - step;
        i   = i   + step;

        if (len <= 0)
        {
            break;
        }
    }

    // 2.Check if it is setting data
    if (setpoint_ram_map.head.setting_head_flag != SETTING_HEAD_FLAG_OK)
    {
        data_null_flag = 1;
    }

    for (uint32_t region_id = 0; region_id < SETPOINT_MAX_REGION_NUM; region_id++)
    {
        if (setpoint_ram_map.region[region_id].setting_region_flag != SETTING_REGION_FLAG_OK)
        {
            data_null_flag = 1;
        }
    }

    if (data_null_flag == 1)
    {
        setpoint_bak_info.init_flag = INFO_INIT_FLAG_NULL;
        goto setting_init_end;
    }

    // 3.Check head and data region crc
    if (CRC32_Calc((uint8_t *)&(setpoint_ram_map.head.running_region_id),
                   sizeof(setpoint_ram_map.head) - 8)
                   != setpoint_ram_map.head.setpoint_head_crc)
    {
        setpoint_bak_info.init_flag = INFO_INIT_FLAG_HEAD_ERR;
        goto setting_init_end;
    }
    else
    {
        setpoint_bak_info.running_region_id = setpoint_ram_map.head.running_region_id;
    }

    for (uint32_t region_id = 0; region_id < SETPOINT_MAX_REGION_NUM; region_id++)
    {
        if ((CRC32_Calc((uint8_t *)&(setpoint_ram_map.region[region_id].data_asg),
                        sizeof(setpoint_ram_map.region[region_id]) - 8)
                        != setpoint_ram_map.region[region_id].region_crc))
        {
            if (region_id == setpoint_ram_map.head.running_region_id)
            {
                err_init_flag |= INFO_INIT_FLAG_RUN_ERR;
            }
            else
            {
                err_init_flag |= INFO_INIT_FLAG_BAK_ERR;
            }
            setpoint_bak_info.region_crc_ok[region_id] = 0;
        }
        else
        {
            setpoint_bak_info.region_crc_ok[region_id] = 1;
        }
    }

    if (err_init_flag)
    {
        setpoint_bak_info.init_flag = err_init_flag;
    }
    else
    {
        setpoint_bak_info.init_flag = INFO_INIT_FLAG_OK;
    }

setting_init_end:
    setpoint_bak_info.region_num = SETPOINT_MAX_REGION_NUM;
    setpoint_bak_info.operation_cnt++;
    memcpy(&setpoint_ram_map_bak, &setpoint_ram_map, sizeof (setpoint_ram_map));
    cache_wb_com(&setpoint_ram_map,        sizeof (setpoint_ram_map),        CacheP_TYPE_ALLD);
    cache_wb_com(&setpoint_bak_info,       sizeof (setpoint_bak_info),       CacheP_TYPE_ALLD);
    cache_wb_com(&setpoint_err_region_ram, sizeof (setpoint_err_region_ram), CacheP_TYPE_ALLD);

    if ((setpoint_bak_info.init_flag == INFO_INIT_FLAG_E2_RD_ERR) ||
        (setpoint_bak_info.init_flag == INFO_INIT_FLAG_NULL)      ||
        (setpoint_bak_info.init_flag == INFO_INIT_FLAG_HEAD_ERR)  ||
        ((setpoint_bak_info.init_flag & (~0x0D)) == INFO_INIT_FLAG_RUN_ERR))
    {
        ////装置异常
    }
    else if ((setpoint_bak_info.init_flag & (~0x0B)) == INFO_INIT_FLAG_BAK_ERR)
    {
        ////装置故障
    }
    return status;
}

/**
 * @brief        : 定值管理功能扫描
 * @return       : 0：成功，-1~-9：I2C操作失败
 * @attention    :
 */
int32_t setpoint_scan(void)
{
    int32_t                   status         =  SystemP_SUCCESS;
    uint8_t                   region_id      = 0;
    setpoint_ram             *ram            = &setpoint_ram_map;
    setpoint_ram             *ram_bak        = &setpoint_ram_map_bak;
    setpoint_info            *bak_info       = &setpoint_bak_info;
    setpoint_err_region_map  *err_data       = &setpoint_err_region_ram;

    cache_inv_com(ram,  sizeof (*ram),  CacheP_TYPE_ALLD);
    if (ram_operation_cnt_priv + 1 != ram->operation_cnt)
    {
        return status;
    }

    ram_operation_cnt_priv = ram->operation_cnt;
    region_id              = ram->region_id;

    // There is an operation on A-core
    if ((region_id >= 0) && (region_id < SETPOINT_MAX_REGION_NUM) && (region_id != ram->head.running_region_id))
    {
        // Data region
        if ((CRC32_Calc((uint8_t *)&(ram->region[region_id].data_asg),
                        sizeof(ram->region[region_id]) - 8)
                        != ram->region[region_id].region_crc))
        {
            bak_info->operation_err_info = OPERATION_ERR_INFO_CRC;
            bak_info->operation_err_cnt++;
            goto setting_scan_end;
        }
        else
        {
            status = setpoint_write(region_id);
            if (status != SystemP_SUCCESS)
            {
                // Read err region data
                memcpy(&err_data->data_asg[0], &ram_bak->region[region_id].data_asg[0], SETPOINT_TYPE_NUM_ASG + 1);
                err_data->err_region_id = region_id;
                err_data->operation_cnt++;
                err_data->region_crc    = ram_bak->region[region_id].region_crc;
                bak_info->operation_err_info = OPERATION_ERR_INFO_E2_WR;
                bak_info->operation_err_cnt++;
                goto setting_scan_end;
            }
            else
            {
                bak_info->region_crc_ok[region_id] = 1;
                bak_info->operation_err_info = OPERATION_ERR_INFO_NONE;
            }
        }
    }
    else if (0xFF == region_id)
    {
        // Head region
        if (CRC32_Calc((uint8_t *)&(ram->head.running_region_id),
                       sizeof(ram->head) - 8)
                       != ram->head.setpoint_head_crc)
        {
            bak_info->operation_err_info = OPERATION_ERR_INFO_CRC;
            bak_info->operation_err_cnt++;
            goto setting_scan_end;
        }
        else
        {
            if (bak_info->region_crc_ok[ram->head.running_region_id])
            {
                status = setpoint_write(region_id);
                if (status != SystemP_SUCCESS)
                {
                    bak_info->operation_err_info = OPERATION_ERR_INFO_E2_WR;
                    bak_info->operation_err_cnt++;
                    goto setting_scan_end;
                }
                else
                {
                    bak_info->running_region_id  = ram->head.running_region_id;
                    bak_info->operation_err_info = OPERATION_ERR_INFO_NONE;
                }
            }
            else
            {
                bak_info->operation_err_info = OPERATION_ERR_INFO_PARAM;
                bak_info->operation_err_cnt++;
                goto setting_scan_end;
            }
        }
    }
    else
    {
        bak_info->operation_err_info = OPERATION_ERR_INFO_PARAM;
        bak_info->operation_err_cnt++;
        goto setting_scan_end;
    }

setting_scan_end:
    bak_info->operation_cnt++;
    cache_wb_com(bak_info, sizeof (*bak_info), CacheP_TYPE_ALLD);
    cache_wb_com(err_data, sizeof (*err_data), CacheP_TYPE_ALLD);
    return status;
}

/**
 * @brief            : 定值管理功能写E2
 * @param  region_id : 要写的定值区域ID
 * @return           : 0：成功，-1~-9：I2C操作失败
 */
int32_t setpoint_write(uint32_t region_id)
{
    int32_t       status = SystemP_SUCCESS;
    uint32_t     *data;
    uint32_t     *data_bak;
    uint32_t      offset_base;
    uint32_t      len;

    if (0xFF != region_id)
    {
        data        = &setpoint_ram_map.region[region_id].data_asg[0];
        data_bak    = &setpoint_ram_map_bak.region[region_id].data_asg[0];
        offset_base = sizeof(setpoint_head) + region_id * sizeof(setpoint_region) + 4;
        len         = SETPOINT_TYPE_NUM_ASG + 1;
    }
    else
    {
        data        = &setpoint_ram_map.head.running_region_id;
        data_bak    = &setpoint_ram_map_bak.head.running_region_id;
        offset_base = 4;
        len         = sizeof(setpoint_head) / 4 - 1;
    }

    for (uint32_t i = 0; i < len; i++)
    {
        // Write data and crc
        if (data[i] != data_bak[i])
        {
            status = MultiCoreEeprom_AT24C_write(offset_base + i * 4, (uint8_t *)(data + i), 4);
            if (status != SystemP_SUCCESS)
            {
                // try again
                for (uint8_t again = 0; again < 5; again++)
                {
                    status = MultiCoreEeprom_AT24C_write(offset_base + i * 4, (uint8_t *)(data + i), 4);
                    if (status == SystemP_SUCCESS)
                    {
                        break;
                    }
                }

                if (status != SystemP_SUCCESS)
                {
                    return status;
                }
            }

            data_bak[i] = data[i];
        }
    }

    return status;
}






















void setpoint_test()
{
    static uint8_t funok = 0;
    uint8_t first_e2_write = 0;
    if (first_e2_write)
    {
        setpoint_ram test_e2_map;
        memset(&test_e2_map, 0, sizeof(test_e2_map));

        test_e2_map.operation_cnt = 0xff - 1;
        test_e2_map.region_id     = 0xff;

        test_e2_map.head.setting_head_flag = SETTING_HEAD_FLAG_OK;
        test_e2_map.head.running_region_id = 0;
        test_e2_map.head.setpoint_head_crc = CRC32_Calc((uint8_t *)&(test_e2_map.head.running_region_id), sizeof(test_e2_map.head) - 8);

        for (uint32_t region_id = 0; region_id < SETPOINT_MAX_REGION_NUM; region_id++)
        {
            test_e2_map.region[region_id].setting_region_flag = SETTING_REGION_FLAG_OK;
            test_e2_map.region[region_id].data_asg[0] = 0;
            test_e2_map.region[region_id].data_asg[1] = 1;
            test_e2_map.region[region_id].data_asg[2] = 2;
            test_e2_map.region[region_id].data_asg[3] = 3;
            test_e2_map.region[region_id].region_crc  = CRC32_Calc((uint8_t *)&(test_e2_map.region[region_id].data_asg), sizeof(test_e2_map.region[region_id]) - 8);
        }

        int32_t    status         =  SystemP_SUCCESS;
        int32_t    i              =  0;
        int32_t    len            =  sizeof(test_e2_map);
        int32_t    step           =  0;
        while (1)
        {
            step   = len > 4 ? 4 : len;
            status = MultiCoreEeprom_AT24C_write(0 + i , ((uint8_t *)&test_e2_map) + 8 + i, step);
            if (status != SystemP_SUCCESS)
            {
                // try again
                for (uint8_t again = 0; again < 5; again++)
                {
                    status = MultiCoreEeprom_AT24C_write(0 + i , ((uint8_t *)&test_e2_map) + 8 + i, step);
                    if (status == SystemP_SUCCESS)
                    {
                        break;
                    }
                }

                if (status != SystemP_SUCCESS)
                {

                }
            }

            len = len - step;
            i   = i   + step;

            if (len <= 0)
            {
                break;
            }
        }
    }

    if (funok)
    {
        setpoint_init();

        setpoint_scan();
    }
}