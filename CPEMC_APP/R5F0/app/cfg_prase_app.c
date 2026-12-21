/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       cfg_prase_app.c
 *@author     wenjunf
 *@date       2026.01.22
 *@brief      Core0 配置读取主函数，负责读取 irigb_ip.cfg 配置文件并解析文件内容
 *@par        History
 *Date        Version   Author     Description
 *2026.01.22  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "cfg_prase_app.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// 配置文件错误状态共享内存监视
cfg_prase_Monitor_Inf_Struct cfg_prase_Monitor_Inf = {0};

// IRIGB and IP config
IRIGB_IP_CFG_STRUCT IRIGB_IP_Cfg = {0};

/* Core0 解析 irigb_ip.cfg 时使用的 ini 工作缓冲区，只在管理核应用侧保留。 */
static uint8_t g_irigb_ip_text_work_buf[32U * 1024U];
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * IRIGB IP配置读取主函数。
 * Core0 只使用 irigb_ip.cfg，不再为了单个文件额外封装 common 解析入口；
 * 这里按历史顺序直接完成文件读取、ini 初始化、checksum 校验和字段解析。
 * @return 0=成功, 负数=失败
 */
int32_t irigb_ip_cfg_read_main(void)
{
    CFG_FILE_RAW_DATA_S raw_data = {0};
    CFG_TEXT_CTX_S      text_ctx = {0};
    int32_t             ret;

    memset(&cfg_prase_Monitor_Inf, 0, sizeof(cfg_prase_Monitor_Inf));
    memset(&IRIGB_IP_Cfg, 0, sizeof(IRIGB_IP_Cfg));

    /* common 仅负责 FAT 文件读取和文件和校验，Core0 应用侧负责字段语义解析。 */
    ret = cfg_file_read_by_type(CFG_FILE_TYPE_IRIGB_IP, &raw_data);
    if (ret != CFG_FILE_READ_OK)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 1U;
        DebugP_log("[Error] cfg_file_read_by_type <irigb_ip.cfg> err=%d\r\n", ret);
        return ret;
    }

    IRIGB_IP_Cfg.cfg_file_checksum = raw_data.file_sum;
    text_ctx.work_buf = &g_irigb_ip_text_work_buf[0];
    text_ctx.work_buf_size = (uint32_t)sizeof(g_irigb_ip_text_work_buf);
    if (cfg_text_init(raw_data.file_buf, raw_data.file_len, &text_ctx) != 0)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 2U;
        DebugP_log("[Error] irigb_ip.cfg ini init failed\r\n");
        return -2;
    }

    if (read_irigb_ip_cfg_verinfo_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 3U;
        DebugP_log("[Error] irigb_ip.cfg version info parse failed\r\n");
        return -6;
    }
    IRIGB_IP_Cfg.verinfo.valid_flag = TRUE;

    if (read_irigb_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 4U;
        DebugP_log("[Error] irigb_ip.cfg time param parse failed\r\n");
        return -7;
    }
    IRIGB_IP_Cfg.irigb_cfg.valid_flag = TRUE;

    if (read_device_addr_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 5U;
        DebugP_log("[Error] irigb_ip.cfg device addr parse failed\r\n");
        return -8;
    }
    IRIGB_IP_Cfg.device_addr_cfg.valid_flag = TRUE;

    if (read_port_ip_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 6U;
        DebugP_log("[Error] irigb_ip.cfg port ip parse failed\r\n");
        return -9;
    }
    IRIGB_IP_Cfg.all_port_ip_cfg.valid_flag = TRUE;

    DebugP_log("[IRIGB_IP_CFG] <irigb_ip.cfg> Plat_Type : %s, Dev_Type : %s, Cfg_Ver : %s\r\n",
               IRIGB_IP_Cfg.verinfo.Plat_Type,
               IRIGB_IP_Cfg.verinfo.Dev_Type,
               IRIGB_IP_Cfg.verinfo.Cfg_Ver);

    return 0;
}

/**
 * 读取IRIGB IP配置文件的版本信息
 * @return TRUE=成功, FALSE=失败
 */
int8_t read_irigb_ip_cfg_verinfo_cfg(void)
{
    char    s1[32];
    char    s2[32];
    char   *str;
    char   *p;
    int8_t  space = ' ';
    int32_t i, len;

    sprintf(s1, "IO_Slot_Cfg");

    // 读平台类型
    sprintf(s2, "Plat_Type");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            if (STR_MAX_LEN < len)
            {
                printf("len=%d>%d", len, STR_MAX_LEN);
                len = STR_MAX_LEN - 1;
            }
            for (i = 0; i < len; i++)
            {
                IRIGB_IP_Cfg.verinfo.Plat_Type[i] = p[i];
            }
            IRIGB_IP_Cfg.verinfo.Plat_Type[i] = 0;
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读装置类型
    sprintf(s2, "Dev_Type");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            if (STR_MAX_LEN < len)
            {
                printf("len=%d>%d", len, STR_MAX_LEN);
                len = STR_MAX_LEN - 1;
            }
            for (i = 0; i < len; i++)
            {
                IRIGB_IP_Cfg.verinfo.Dev_Type[i] = p[i];
            }
            IRIGB_IP_Cfg.verinfo.Dev_Type[i] = 0;
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读Cfg_Ver
    sprintf(s2, "Cfg_Ver");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            if (STR_MAX_LEN < len)
            {
                printf("len=%d>%d", len, STR_MAX_LEN);
                len = STR_MAX_LEN - 1;
            }
            for (i = 0; i < len; i++)
            {
                IRIGB_IP_Cfg.verinfo.Cfg_Ver[i] = p[i];
            }
            IRIGB_IP_Cfg.verinfo.Cfg_Ver[i] = 0;
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    return TRUE;
}

/**
 * 读取IRIGB对时配置信息
 * @return TRUE=成功, FALSE=失败
 */
int8_t read_irigb_cfg(void)
{
    char    s1[32];
    char    s2[32];
    char   *str;
    char   *p;
    int8_t  space = ' ';
    int32_t i, len;

    sprintf((char *)&s1[0], "Time_Param_Cfg");

    // 读对时方式
    sprintf((char *)&s2[0], "Time_Mode");
    str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            IRIGB_IP_Cfg.irigb_cfg.Time_Mode = ini_str2hex(p);
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读时区
    sprintf(s2, "Time_Zone");
    str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            IRIGB_IP_Cfg.irigb_cfg.Time_Zone = ini_str2hex(p);
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读B码校验方式
    sprintf(s2, "B_Code_Check");
    str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            IRIGB_IP_Cfg.irigb_cfg.B_Code_Check = ini_str2hex(p);
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读B码抖动us
    sprintf(s2, "B_Code_Shake_us");
    str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            IRIGB_IP_Cfg.irigb_cfg.B_Code_Shake_us = ini_str2hex(p);
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读取B码极性取反标志
    sprintf(&s2[0], "B_Code_Polarity");
    str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            IRIGB_IP_Cfg.irigb_cfg.B_Code_Polarity = ini_str2hex(p);
        }
        else
        {
            printf("Not Found");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    // 读取SNTP对时服务端的IP地址
    sprintf(s2, "Sntp_Serve_IP");
    str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
    if (str != 0)
    {
        strncpy((char *)IRIGB_IP_Cfg.irigb_cfg.Sntp_Serve_IP, str, INET_ADDRSTRLEN - 1);
        IRIGB_IP_Cfg.irigb_cfg.Sntp_Serve_IP[INET_ADDRSTRLEN - 1] = 0;
    }
    else
    {
        printf("Not Found");
        return FALSE;
    }

    return TRUE;
}

/**
 * IP地址字符串转换为4个元素的数组
 * @param ip_str IP地址字符串，如"192.168.17.10"
 * @param ip_array 输出的IP地址数组，4个元素
 * @return TRUE=成功, FALSE=失败
 */
int8_t ip_string_to_array(const uint8_t *ip_str, uint8_t *ip_array)
{
    if (ip_str == NULL || ip_array == NULL)
    {
        return FALSE;
    }

    int a, b, c, d;
    int count = sscanf((char *)ip_str, "%d.%d.%d.%d", &a, &b, &c, &d);
    
    if (count != 4)
    {
        return FALSE;
    }

    // 检查每个数字是否在有效范围内
    if (a < 0 || a > 255 || b < 0 || b > 255 || c < 0 || c > 255 || d < 0 || d > 255)
    {
        return FALSE;
    }

    ip_array[0] = (uint8_t)a;
    ip_array[1] = (uint8_t)b;
    ip_array[2] = (uint8_t)c;
    ip_array[3] = (uint8_t)d;

    return TRUE;
}

/**
 * 读取设备地址配置
 * @return TRUE=成功, FALSE=失败
 */
int8_t read_device_addr_cfg(void)
{
    char   *str;
    char   *p;
    int32_t i, len;

    str = (char *)ini_GetVarStr("Device_Addr_Cfg", "Dev_Addr", &i);
    if (str == 0)
    {
        printf("Not Found Device_Addr_Cfg section\n");
        return FALSE;
    }

    p = (char *)ini_splitStr(str, ' ', 0, &len);
    if (p == NULL)
    {
        printf("Not Found Dev_Addr field\n");
        return FALSE;
    }

    IRIGB_IP_Cfg.device_addr_cfg.dev_addr = ini_str2hex(p);
    if (IRIGB_IP_Cfg.device_addr_cfg.dev_addr == 0 || IRIGB_IP_Cfg.device_addr_cfg.dev_addr > 255)
    {
        printf("Invalid Dev_Addr %d\n", IRIGB_IP_Cfg.device_addr_cfg.dev_addr);
        return FALSE;
    }

    IRIGB_IP_Cfg.device_addr_cfg.valid_flag = TRUE;
    DebugP_log("[DeviceAddr] Dev_Addr: %d\r\n", IRIGB_IP_Cfg.device_addr_cfg.dev_addr);
    return TRUE;
}

/**
 * 解析端口IP配置
 * 根据Set_IP_number字段确定需要修改的外网口IP地址数量
 * @return TRUE=成功, FALSE=失败
 */
int8_t read_port_ip_cfg(void)
{
    char    s1[32];
    char    s2[32];
    char   *str;
    char   *p;
    int8_t  space = ',';
    int32_t i, len;

    sprintf(s1, "Port_IP_Cfg");

    // 读取需要设置的IP个数
    sprintf(s2, "Set_IP_number");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            IRIGB_IP_Cfg.all_port_ip_cfg.set_ip_number = ini_str2hex(p);

            if (IRIGB_IP_Cfg.all_port_ip_cfg.set_ip_number > 64)
            {
                printf("Set_IP_number %d exceeds maximum 64\n", IRIGB_IP_Cfg.all_port_ip_cfg.set_ip_number);
                return FALSE;
            }
        }
        else
        {
            printf("Not Found Set_IP_number field\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Port_IP_Cfg section\n");
        return FALSE;
    }

    // 读取每个需要设置的IP配置
    for (int ip_index = 1; ip_index <= IRIGB_IP_Cfg.all_port_ip_cfg.set_ip_number; ip_index++)
    {
        sprintf(&s2[0], "Set_Eth_IP_%d", ip_index);
        str = (char *)ini_GetVarStr(&s1[0], &s2[0], &i);
        if (str != 0)
        {
            // 解析Core号
            p = (char *)ini_splitStr(str, space, 0, &len);
            if (p)
            {
                uint8_t core_num = ini_str2hex(p);
                if (core_num < 1 || core_num > 4)
                {
                    printf("Invalid Core number %d in Set_Eth_IP_%d (must be 1-4)\n", core_num, ip_index);
                    return FALSE;
                }
                IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].core_num = core_num;
            }
            else
            {
                printf("Not Found Core number in Set_Eth_IP_%d\n", ip_index);
                return FALSE;
            }

            // 解析Eth序号
            p = (char *)ini_splitStr(str, space, 1, &len);
            if (p)
            {
                uint8_t eth_num = ini_str2hex(p);
                if (eth_num < 1 || eth_num > 16)
                {
                    printf("Invalid Eth number %d in Set_Eth_IP_%d (must be 1-16)\n", eth_num, ip_index);
                    return FALSE;
                }
                IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].eth_num = eth_num;
            }
            else
            {
                printf("Not Found Eth number in Set_Eth_IP_%d\n", ip_index);
                return FALSE;
            }

            // 解析IP地址
            p = (char *)ini_splitStr(str, space, 2, &len);
            if (p)
            {
                strncpy((char *)IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].ip_addr, p, INET_ADDRSTRLEN - 1);
                IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].ip_addr[INET_ADDRSTRLEN - 1] = 0;
            }
            else
            {
                printf("Not Found IP address in Set_Eth_IP_%d\n", ip_index);
                return FALSE;
            }

            // 打印解析结果用于调试
            DebugP_log("[PortIP] IP %d: Core=%d, Eth=%d, IP=%s\r\n",
                       ip_index,
                       IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].core_num,
                       IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].eth_num,
                       IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[ip_index - 1].ip_addr);
        }
        else
        {
            printf("Not Found Set_Eth_IP_%d\n", ip_index);
            return FALSE;
        }
    }

    return TRUE;
}

/**
 * 获取配置解析错误次数。
 * common 层只需要把错误次数写入看门狗调试信息，不直接读取 Core0 应用结构体。
 */
uint32_t cfg_prase_app_get_err_number(void)
{
    return cfg_prase_Monitor_Inf.cfg_err_number;
}

/**
 * 获取 irigb_ip.cfg 中的装置地址。
 * @param dev_addr 输出装置地址
 * @return TRUE=配置有效, FALSE=配置无效
 */
uint8_t cfg_prase_app_get_device_addr(uint8_t *dev_addr)
{
    if (dev_addr == NULL)
    {
        return FALSE;
    }

    if ((IRIGB_IP_Cfg.device_addr_cfg.valid_flag == TRUE) &&
        (IRIGB_IP_Cfg.device_addr_cfg.dev_addr > 0U) &&
        (IRIGB_IP_Cfg.device_addr_cfg.dev_addr <= 255U))
    {
        *dev_addr = (uint8_t)IRIGB_IP_Cfg.device_addr_cfg.dev_addr;
        return TRUE;
    }

    return FALSE;
}

uint8_t get_config_dev_addr(void)
{
    uint8_t dev_addr = 10U;

    /*
     * 只有 Core0 负责解析 irigb_ip.cfg，其他核不直接依赖 Core0 应用侧配置结构。
     * Core1 需要地址时使用 Core0 写入共享内存后的结果。
     */
    if (cfg_prase_app_get_device_addr(&dev_addr) == FALSE)
    {
        cfg_prase_Monitor_Inf.cfg_err_location = 7U;
        cfg_prase_Monitor_Inf.cfg_err_number++;
        DebugP_log("[DeviceAddr] Invalid device address in irigb_ip.cfg\n");
    }

    return dev_addr;
}

/**
 * 获取 irigb_ip.cfg 中端口 IP 配置条目数。
 */
uint32_t cfg_prase_app_get_port_ip_number(void)
{
    if (IRIGB_IP_Cfg.all_port_ip_cfg.valid_flag != TRUE)
    {
        return 0U;
    }

    return IRIGB_IP_Cfg.all_port_ip_cfg.set_ip_number;
}

/**
 * 按序号读取单条端口 IP 配置。
 * 该接口把 Core0 应用侧结构体拆成基础字段，供 common 层设置共享内存地址表。
 */
uint8_t cfg_prase_app_get_port_ip_cfg(uint32_t index, uint8_t *core_num, uint8_t *eth_num, uint8_t ip_addr[CFG_IRIGB_INET_ADDR_LEN])
{
    PORT_IP_CFG_STRUCT *port_ip_cfg;

    if ((core_num == NULL) || (eth_num == NULL) || (ip_addr == NULL))
    {
        return FALSE;
    }

    if ((IRIGB_IP_Cfg.all_port_ip_cfg.valid_flag != TRUE) ||
        (index >= IRIGB_IP_Cfg.all_port_ip_cfg.set_ip_number) ||
        (index >= 64U))
    {
        return FALSE;
    }

    port_ip_cfg = &IRIGB_IP_Cfg.all_port_ip_cfg.port_ip_cfg[index];
    *core_num = port_ip_cfg->core_num;
    *eth_num = port_ip_cfg->eth_num;
    memcpy(ip_addr, port_ip_cfg->ip_addr, CFG_IRIGB_INET_ADDR_LEN);

    return TRUE;
}


