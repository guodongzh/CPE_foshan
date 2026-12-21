/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pii_config_share_cfg.c
 *@author     jinyangh
 *@date       2026.07.01
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.07.01  1.0       jinyangh    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "../app_common_prog/must_all_include.h"
#include "pii_config_share_cfg.h"
#include <stdio.h>
#ifndef WINNT
#include "gpio_intr.h"
#endif
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
// 配置文件错误状态共享内存监视
cfg_prase_Monitor_Inf_Struct cfg_prase_Monitor_Inf = {0};

// 共享配置文件
SHARE_CFG_STRUCT              Share_Cfg                                   = {0};
SHARE_SAMP_RUNTIME_CFG_STRUCT g_share_samp_runtime_cfg                    = {0};
char                          share_cfg_error_detail[128]                 = {0};
uint8_t                       share_cfg_file_valid                        = 0;
char                          share_comm_equ_extern_func_error_field[32]  = {0};
char                          share_comm_equ_extern_func_error_detail[96] = {0};

static uint8_t g_share_text_buf[SHARE_TEXT_SIZE]           = {0};
static uint8_t g_share_text_work_buf[SHARE_TEXT_WORK_SIZE] = {0};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/**
 * 共享配置文件读取主函数
 * @return 0=成功, 负数=失败
 */
#ifndef WINNT
int32_t share_cfg_read_main(void)
{
    uint8_t        region        = 0;
    char           region_str[]  = "main";
    uint8_t       *read_buf      = g_share_text_buf;
    uint32_t       buffer_size   = sizeof(g_share_text_buf);
    FILE_INFO      cfg_file_info = {0};
    CFG_TEXT_CTX_S text_ctx      = {0};

    memset((uint8_t *)&Share_Cfg, 0, sizeof(Share_Cfg));
    sharecfg_equ_func_define.Scan_ACore_Inet_UnicastPkt = SWITCH_OFF;
    sharecfg_equ_func_define.Scada_RPMessage_Func_Run = SWITCH_OFF;
    sharecfg_equ_func_define.Pscode_Func_Run = SWITCH_OFF;
    sprintf(share_comm_equ_extern_func_error_field, "Comm_Equ_Extern_Func_Def");
    snprintf(share_comm_equ_extern_func_error_detail, sizeof(share_comm_equ_extern_func_error_detail), "Comm_Equ_Extern_Func_Def not parsed");
    share_cfg_file_valid      = SWITCH_OFF;
    share_cfg_error_detail[0] = '\0';
    text_ctx.work_buf         = &g_share_text_work_buf[0];
    text_ctx.work_buf_size    = (uint32_t)sizeof(g_share_text_work_buf);

    if (!read_comm_file_info(&cfg_file_info, region))
    {
        region = 1;
        if (!read_comm_file_info(&cfg_file_info, region))
        {
            cfg_prase_Monitor_Inf.cfg_err_number++;
            cfg_prase_Monitor_Inf.cfg_err_location = 21;
            DebugP_log("[Error] read_comm_file_info err!! region=%d\r\n", region);
            return -2;
        }
    }

    // cfg_file_info.File_Src_Sum为0xAA或0xBB时，代表这个配置文件是从SD卡或SBL时烧写的，不是从上位机重新下载的
    if (((cfg_file_info.File_Src_Sum != cfg_file_info.File_Sum) && (cfg_file_info.File_Src_Sum != 0xAA) && (cfg_file_info.File_Src_Sum != 0xBB)) ||
        (0xA5 != cfg_file_info.Use_Flag) || (cfg_file_info.Size <= 0))
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 22;
        DebugP_log("[Error] shared cfg file info invalid!! File_Src_Sum=%d, File_Sum=%d, Use_Flag=0x%X, Size=%d\r\n",
                   cfg_file_info.File_Src_Sum,
                   cfg_file_info.File_Sum,
                   cfg_file_info.Use_Flag,
                   cfg_file_info.Size);
        return -3;
    }

    if (buffer_size < cfg_file_info.Size)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 20;
        DebugP_log("[Error] the buffer size is insufficient. err!!\r\n");
        return -4;
    }

    memset(read_buf, 0, buffer_size);
    if (read_comm_file(read_buf, 0, cfg_file_info.Size, region) <= 0)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 23;
        DebugP_log("[Error] read_comm_file err!! region=%d\r\n", region);
        return -5;
    }

    if (check_sum_32bit(read_buf, cfg_file_info.Size) != cfg_file_info.File_Sum)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 24;
        DebugP_log("[Error] shared_cfg checksum err!\r\n");
        return -6;
    }

    if (region == 1)
    {
        memcpy(region_str, "bak", 4);
    }
    DebugP_log("[Success] %s shared configuration file has been read\r\n", region_str);

    int32_t ret = cfg_text_init(read_buf, cfg_file_info.Size, &text_ctx);
    if (ret != 0)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 25;
        DebugP_log("[Error] ini_Initialize <shared_cfg> err! ret_code=%d\r\n", ret);
        return -7;
    }

    // 读取 Sbl_Cfg 段配置
    if (read_share_sbl_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 26;
        DebugP_log("[Error] read_share_sbl_cfg Failed to process config file content\r\n");
        return -8;
    }

    // 读取 R1_App_Cfg 段配置
    if (read_share_r1_app_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 27;
        DebugP_log("[Error] read_share_r1_app_cfg Failed to process config file content\r\n");
        return -9;
    }

    // 读取R0通用扩展功能表；失败时仅关闭本段功能，不影响其他ShareCfg参数。
    if (read_share_comm_equ_extern_func_def() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 28;
        DebugP_log("[Error] read_share_comm_equ_extern_func_def Failed to process config file content\r\n");
    }

    /* 读取A核RPMessage握手等待参数；异常时由函数内部回落到默认值。 */
    if (read_share_scada_rpmsg_cfg() != TRUE)
    {
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 30;
        DebugP_log("[Warning] read_share_scada_rpmsg_cfg failed, use default timeout\r\n");
    }

    share_cfg_file_valid = SWITCH_ON;

    return 0;
}

/**
 * @brief 解析ShareCfg.cfg的R0通用扩展功能表。
 * @note  解析流程与G1.cfg的Equ_Extern_Func_Def保持一致：名称匹配后按结构体偏移写功能开关。
 */
int8_t read_share_comm_equ_extern_func_def(void)
{
    char   s1[32], s2[32], s3[96], *str, *p;
    int32  i, len, loop_code;
    uint32 func_num, loop_i, lib_id;
    uint8  string_code[MAX_EXTERN_FUNC_NAME_NUMBER + 1], value;
    uint8 *dst;
#define SHARE_FUNC_ERR(location)                                                                                                                     \
    do                                                                                                                                               \
    {                                                                                                                                                \
        sharecfg_equ_func_define.Scan_ACore_Inet_UnicastPkt = SWITCH_OFF;                                                                            \
        sharecfg_equ_func_define.Scada_RPMessage_Func_Run = SWITCH_OFF;                                                                              \
        sharecfg_equ_func_define.Pscode_Func_Run = SWITCH_OFF;                                                                                        \
        sprintf(share_comm_equ_extern_func_error_field, "%s", s2);                                                                                   \
        sprintf(share_comm_equ_extern_func_error_detail, "%s", s3);                                                                                  \
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, (int8 *)s1, (int8 *)s2, (int8 *)s3, location, 0, 0);                                          \
        return FALSE;                                                                                                                                \
    } while (0)

    /* 配置缺失或解析失败时默认关闭R5F0内网扫描功能。 */
    sharecfg_equ_func_define.Scan_ACore_Inet_UnicastPkt = SWITCH_OFF;
    sharecfg_equ_func_define.Scada_RPMessage_Func_Run = SWITCH_OFF;
    sharecfg_equ_func_define.Pscode_Func_Run = SWITCH_OFF;
    share_comm_equ_extern_func_error_field[0]           = 0;
    share_comm_equ_extern_func_error_detail[0]          = 0;
    sprintf(s1, "Comm_Equ_Extern_Func_Def");
    sprintf(s2, "DEF_Func_Num");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str == NULL)
    {
        sprintf(s3, "Not Found");
        SHARE_FUNC_ERR(1);
    }
    p = (char *)ini_splitStr(str, ',', 0, &len);
    if (p == NULL)
    {
        sprintf(s3, "Not Found");
        SHARE_FUNC_ERR(1);
    }
    func_num = ini_str2hex(p);
    if (func_num > MAX_EXTERN_FUNC_ITEM)
    {
        sprintf(s3, "num err");
        SHARE_FUNC_ERR(1);
    }
    for (loop_i = 0; loop_i < func_num; loop_i++)
    {
        sprintf(s2, "Equ_Func_%d", loop_i + 1);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str == NULL)
        {
            sprintf(s3, "Not Found");
            SHARE_FUNC_ERR(0);
        }
        p = (char *)ini_splitStr(str, ',', 0, &len);
        if ((p == NULL) || (len >= MAX_EXTERN_FUNC_NAME_NUMBER))
        {
            sprintf(s3, "name len err");
            SHARE_FUNC_ERR(1);
        }
        for (loop_code = 0; loop_code < len; loop_code++)
            string_code[loop_code] = p[loop_code];
        string_code[len] = 0;
        lib_id           = cmp_sharecfg_equ_func_lib_string(string_code);
        if ((lib_id == 0xffffU) || (lib_id == 0xaaaaU) || (lib_id >= sizeof(EQU_FUNC_DEFINE_SHARE_STRUCT)))
        {
            sprintf(s3, "name not found");
            SHARE_FUNC_ERR(1);
        }
        p = (char *)ini_splitStr(str, ',', 1, &len);
        if (p == NULL)
        {
            sprintf(s3, "value Not Found");
            SHARE_FUNC_ERR(2);
        }
        value = ini_str2hex(p);
        if (value == 0)
        {
            value = SWITCH_OFF;
        }
        else if (value == 1)
        {
            value = SWITCH_ON;
        }
        else
        {
            sprintf(s3, "value err");
            SHARE_FUNC_ERR(2);
        }
        /* cmp_sharecfg_equ_func_lib_string返回结构体中功能开关的字节偏移。 */
        dst         = (uint8 *)&sharecfg_equ_func_define;
        dst[lib_id] = value;
    }
#undef SHARE_FUNC_ERR
    return TRUE;
}

// 根据字符串获得库号
// 输入p_int8--字符串
// 输出库号序，0xaaaa--没有找到 0xffff--没有找到,从0开始
uint16 cmp_sharecfg_equ_func_lib_string(uint8 *p_int8)
{
    uint16 ret_val;
    uint16 loop_road;

    ret_val = 0xffff;
    if (*p_int8 == 0)
    {
        return ret_val;
    }
    for (loop_road = 0; loop_road < sizeof(sharecfg_equ_func_define); loop_road++)
    {
        if (strcmp((char *)p_int8, (const char *)&ShareCfg_MUST_EQU_FUNC_NAME[loop_road][0]) == 0)
        {  // 字符串相等
            ret_val = loop_road;
            break;
        }
    }
    if (loop_road >= sizeof(sharecfg_equ_func_define))
    {
        ret_val = 0xaaaa;
        return ret_val;
    }
    return ret_val;
}

/**
 * @brief 读取ShareCfg.cfg中的SCADA RPMessage握手等待时间。
 * @return TRUE表示配置合法，FALSE表示缺失或超出10~40秒范围。
 */
int8_t read_share_scada_rpmsg_cfg(void)
{
    const uint32_t default_timeout_sec = 15U;
    char *str;
    char *p;
    int32_t i;
    int32_t len;

    Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec = default_timeout_sec;
    Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_valid = SWITCH_OFF;
    str = (char *)ini_GetVarStr("Scada_RPMessage_Cfg", "Wait_Timeout_Sec", &i);
    if ((str == NULL) || ((p = (char *)ini_splitStr(str, ' ', 0, &len)) == NULL))
    {
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail),
                 "Wait_Timeout_Sec miss,use %us", default_timeout_sec);
        return FALSE;
    }

    Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec = ini_str2hex(p);
    if ((Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec < 10U) ||
        (Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec > 40U))
    {
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail),
                 "Wait_Timeout_Sec=%u invalid, expect 10~40s",
                 Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec);
        Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec = default_timeout_sec;
        return FALSE;
    }

    Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_valid = SWITCH_ON;
    return TRUE;
}

/**
 * 读取共享配置文件中的 Sbl_Cfg 段
 * @return TRUE=成功, FALSE=失败
 */
int8_t read_share_sbl_cfg(void)
{
    char    s1[32];
    char    s2[32];
    char    s3[32];
    char   *str;
    char   *p;
    int8_t  space = ' ';
    int32_t i, len;
    int8_t  ret_val;
    char    boot_core[6][32] = {"R0_Boot", "R1_Boot", "R2_Boot", "R3_Boot", "A53_Boot", "M4_Boot"};

    sprintf(s1, "Sbl_Cfg");

    // 读 平台类型
    sprintf(s2, "Plat_Type");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            memcpy(Share_Cfg.Sbl_Cfg.Plat_Type, p, len < 64 ? len : 63);
        }
        else
        {
            printf("Not Found Plat_Type\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Plat_Type\r\n");
        return FALSE;
    }

    // 读 设备类型
    sprintf(s2, "Dev_Type");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            memcpy(Share_Cfg.Sbl_Cfg.Dev_Type, p, len < 64 ? len : 63);
        }
        else
        {
            printf("Not Found Dev_Type\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Dev_Type\r\n");
        return FALSE;
    }

    // 读 硬件版本
    sprintf(s2, "Hw_Ver");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            memcpy(Share_Cfg.Sbl_Cfg.Hw_Ver, p, len < 64 ? len : 63);
        }
        else
        {
            printf("Not Found Hw_Ver\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Hw_Ver\r\n");
        return FALSE;
    }

    // 读 配置文件版本
    sprintf(s2, "Cfg_Ver");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            memcpy(Share_Cfg.Sbl_Cfg.Cfg_Ver, p, len < 64 ? len : 63);
        }
        else
        {
            printf("Not Found Cfg_Ver\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Cfg_Ver\r\n");
        return FALSE;
    }

    // 读 启动核心个数
    sprintf(s2, "Cpu_Boot_Num");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            Share_Cfg.Sbl_Cfg.Cpu_Boot_Num = ini_str2hex(p);
        }
        else
        {
            printf("Not Found Cpu_Boot_Num\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Cpu_Boot_Num\r\n");
        return FALSE;
    }

    // 读 核心是否启动
    for (uint8_t index = 0; index < 6; index++)
    {
        sprintf(s2, "%s", boot_core[index]);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            p = (char *)ini_splitStr(str, space, 0, &len);
            if (p)
            {
                ret_val = ini_str2hex(p);
                if (ret_val == 0)
                {
                    *(&Share_Cfg.Sbl_Cfg.R0_Boot + index) = SWITCH_OFF;
                }
                else if (ret_val == 1)
                {
                    *(&Share_Cfg.Sbl_Cfg.R0_Boot + index) = SWITCH_ON;
                }
                else
                {
                    sprintf(s3, "val=%d!=0,1 err", ret_val);
                    input_cfg_ini_err_ccd_sub(OTHER_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 2, 0, 0);
                    return FALSE;
                }

            }
            else
            {
                printf("Not Found %s\r\n", boot_core[index]);
                return FALSE;
            }
        }
        else
        {
            printf("Not Found %s\r\n", boot_core[index]);
            return FALSE;
        }
    }

    // 读 Start_Mode
    sprintf(s2, "Start_Mode");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            Share_Cfg.Sbl_Cfg.Start_Mode = ini_str2hex(p);
        }
        else
        {
            printf("Not Found Start_Mode\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Start_Mode\r\n");
        return FALSE;
    }

    return TRUE;
}

/**
 * 读取共享配置文件中的 R1_App_Cfg 段
 * @return TRUE=成功, FALSE=失败
 */
int8_t read_share_r1_app_cfg(void)
{
    char    s1[32];
    char    s2[32];
    char   *str;
    char   *p;
    int8_t  space = ' ';
    int32_t i, len;
    char    r_samp_ratio[4][32]      = {"R0_Samp_Ratio_Ratio", "R1_Samp_Ratio_Ratio", "R2_Samp_Ratio_Ratio", "R3_Samp_Ratio_Ratio"};
    char    swi_time_interval[4][32] = {"R0_Swi_Time_Interval", "R1_Swi_Time_Interval", "R2_Swi_Time_Interval", "R3_Swi_Time_Interval"};
    char    train_key[14][32]        = {"Tx_ExpTrain_IntID",
                                        "Tx_Fast1Train_IntID",
                                        "Tx_Fast2Train_IntID",
                                        "Tx_Fast3Train_IntID",
                                        "Tx_Fast4Train_IntID",
                                        "Tx_Fast5Train_IntID",
                                        "Tx_Fast6Train_IntID",
                                        "Tx_Fast7Train_IntID",
                                        "Tx_Fast8Train_IntID",
                                        "Tx_SlowTrain_IntID",
                                        "Rx_ExpTrain_IntID",
                                        "Rx_FSTrain_IntID",
                                        "Rx_FBTrain_IntID",
                                        "Rx_SlowTrain_IntID"};

    sprintf(s1, "R1_App_Cfg");

    // 新增采样参数为必填项。缺失时由上层切换安全默认值，但仍保留配置错误状态。
    sprintf(s2, "System_Freq_Hz");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if ((str == 0) || ((p = (char *)ini_splitStr(str, space, 0, &len)) == 0))
    {
        printf("Not Found System_Freq_Hz\r\n");
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 28;
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "System_Freq_Hz missing");
        return FALSE;
    }
    Share_Cfg.R1_App_Cfg.System_Freq_Hz = ini_str2hex(p);

    sprintf(s2, "Eth_SV_Samp_Div_Ratio");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if ((str == 0) || ((p = (char *)ini_splitStr(str, space, 0, &len)) == 0))
    {
        printf("Not Found Eth_SV_Samp_Div_Ratio\r\n");
        cfg_prase_Monitor_Inf.cfg_err_number++;
        cfg_prase_Monitor_Inf.cfg_err_location = 29;
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "Eth_SV_Samp_Div_Ratio missing");
        return FALSE;
    }
    Share_Cfg.R1_App_Cfg.Eth_SV_Samp_Div_Ratio = ini_str2hex(p);

    // 读 AD采样率
    sprintf(s2, "AD_Samp_Ratio");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            Share_Cfg.R1_App_Cfg.AD_Samp_Ratio = ini_str2hex(p);
        }
        else
        {
            printf("Not Found AD_Samp_Ratio\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found AD_Samp_Ratio\r\n");
        return FALSE;
    }

    // 读 R0 ~ R3中断频率倍数
    for (uint8_t index = 0; index < 4; index++)
    {
        sprintf(s2, "%s", r_samp_ratio[index]);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            p = (char *)ini_splitStr(str, space, 0, &len);
            if (p)
            {
                *(&Share_Cfg.R1_App_Cfg.R0_Samp_Ratio_Ratio + index) = ini_str2hex(p);
            }
            else
            {
                printf("Not Found %s\r\n", r_samp_ratio[index]);
                return FALSE;
            }
        }
        else
        {
            printf("Not Found %s\r\n", r_samp_ratio[index]);
            return FALSE;
        }
    }

    // 读 R0 ~ R3软中断时间间隔
    for (uint8_t index = 0; index < 4; index++)
    {
        sprintf(s2, "%s", swi_time_interval[index]);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            p = (char *)ini_splitStr(str, space, 0, &len);
            if (p)
            {
                *(&Share_Cfg.R1_App_Cfg.R0_Swi_Time_Interval + index) = ini_str2hex(p);
            }
            else
            {
                printf("Not Found %s\r\n", swi_time_interval[index]);
                return FALSE;
            }
        }
        else
        {
            printf("Not Found %s\r\n", swi_time_interval[index]);
            return FALSE;
        }
    }

    // 读 列车绑定的核心
    for (uint8_t index = 0; index < 14; index++)
    {
        sprintf(s2, "%s", train_key[index]);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            p = (char *)ini_splitStr(str, ',', 0, &len);
            if (p)
            {
                *(&Share_Cfg.R1_App_Cfg.Tx_ExpTrain_IntID + index) = ini_str2hex(p);
            }
            else
            {
                printf("Not Found %s\r\n", train_key[index]);
                return FALSE;
            }
        }
        else
        {
            printf("Not Found %s\r\n", train_key[index]);
            return FALSE;
        }
    }

    // 读 Train_Move_Time
    sprintf(s2, "Train_Move_Time");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            Share_Cfg.R1_App_Cfg.Train_Move_Time = ini_str2hex(p);
        }
        else
        {
            printf("Not Found Train_Move_Time\r\n");
            return FALSE;
        }
    }
    else
    {
        printf("Not Found Train_Move_Time\r\n");
        return FALSE;
    }

    return TRUE;
}

void read_share_r1_app_cfg_default(void)
{
    char Plat_Type[64] = "CPEMC";
    char Dev_Type[64]  = "NULL";
    char Hw_Ver[64]    = "V2A";
    char Cfg_Ver[64]   = "V0000";

    memcpy(Share_Cfg.Sbl_Cfg.Plat_Type, Plat_Type, strlen(Plat_Type));
    memcpy(Share_Cfg.Sbl_Cfg.Dev_Type, Dev_Type, strlen(Dev_Type));
    memcpy(Share_Cfg.Sbl_Cfg.Hw_Ver, Hw_Ver, strlen(Hw_Ver));
    memcpy(Share_Cfg.Sbl_Cfg.Cfg_Ver, Cfg_Ver, strlen(Cfg_Ver));
    Share_Cfg.Sbl_Cfg.Cpu_Boot_Num = 2;
    Share_Cfg.Sbl_Cfg.R0_Boot      = SWITCH_ON;
    Share_Cfg.Sbl_Cfg.R1_Boot      = SWITCH_ON;
    Share_Cfg.Sbl_Cfg.R2_Boot      = SWITCH_OFF;
    Share_Cfg.Sbl_Cfg.R3_Boot      = SWITCH_OFF;
    Share_Cfg.Sbl_Cfg.A53_Boot     = SWITCH_OFF;
    Share_Cfg.Sbl_Cfg.M4_Boot      = SWITCH_OFF;
    Share_Cfg.Sbl_Cfg.Start_Mode   = 0;

    Share_Cfg.R1_App_Cfg.AD_Samp_Ratio         = 100000;  // 100KHz
    Share_Cfg.R1_App_Cfg.R0_Samp_Ratio_Ratio   = 20;      // 200us
    Share_Cfg.R1_App_Cfg.R1_Samp_Ratio_Ratio   = 20;      // 200us
    Share_Cfg.R1_App_Cfg.R2_Samp_Ratio_Ratio   = 20;      // 200us
    Share_Cfg.R1_App_Cfg.R3_Samp_Ratio_Ratio   = 20;      // 200us
    Share_Cfg.R1_App_Cfg.R0_Swi_Time_Interval  = 1;
    Share_Cfg.R1_App_Cfg.R1_Swi_Time_Interval  = 1;
    Share_Cfg.R1_App_Cfg.R2_Swi_Time_Interval  = 1;
    Share_Cfg.R1_App_Cfg.R3_Swi_Time_Interval  = 1;
    Share_Cfg.R1_App_Cfg.Tx_ExpTrain_IntID     = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast1Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast2Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast3Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast4Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast5Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast6Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast7Train_IntID   = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Tx_Fast8Train_IntID   = CORE_ID_R0;
    Share_Cfg.R1_App_Cfg.Tx_SlowTrain_IntID    = CORE_ID_A53;
    Share_Cfg.R1_App_Cfg.Rx_ExpTrain_IntID     = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Rx_FSTrain_IntID      = CORE_ID_R1;
    Share_Cfg.R1_App_Cfg.Rx_FBTrain_IntID      = CORE_ID_R0;
    Share_Cfg.R1_App_Cfg.Rx_SlowTrain_IntID    = CORE_ID_A53;
    Share_Cfg.R1_App_Cfg.Train_Move_Time       = 0;  // 发送列车的数据搬移时间
    Share_Cfg.R1_App_Cfg.System_Freq_Hz        = 50;
    Share_Cfg.R1_App_Cfg.Eth_SV_Samp_Div_Ratio = 1;
    Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_sec = 15U;
    Share_Cfg.Scada_RPMessage_Cfg.rpmsg_wait_timeout_valid = SWITCH_ON;
}

/*
 * 根据共享配置计算采样运行参数。非法配置使用安全默认节拍，
 * 但valid保持为0，由中断层禁止SV和PSCODE算法出口。
 */
void share_cfg_runtime_init(void)
{
    const uint32_t default_ad_rate  = 100000U;
    const uint32_t default_r1_div   = 20U;
    const uint32_t default_freq     = 50U;
    const uint32_t default_feth_div = 1U;
    uint32_t       ad_rate          = Share_Cfg.R1_App_Cfg.AD_Samp_Ratio;
    uint32_t       r1_div           = Share_Cfg.R1_App_Cfg.R1_Samp_Ratio_Ratio;
    uint32_t       system_freq      = Share_Cfg.R1_App_Cfg.System_Freq_Hz;
    uint32_t       feth_div         = Share_Cfg.R1_App_Cfg.Eth_SV_Samp_Div_Ratio;
    uint32_t       r1_freq          = 0U;
    uint32_t       feth_points      = 0U;
    uint32_t       feth_sv_freq     = 0U;
    uint8_t        valid            = share_cfg_file_valid;

    if ((ad_rate == 0U) || (r1_div == 0U) || (system_freq == 0U) || (feth_div == 0U))
    {
        valid = SWITCH_OFF;
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "sampling parameter is zero");
    }
    else if ((system_freq != 50U) && (system_freq != 60U))
    {
        valid = SWITCH_OFF;
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "System_Freq_Hz=%u, expect 50 or 60", system_freq);
    }
    else if ((ad_rate % r1_div) != 0U)
    {
        valid = SWITCH_OFF;
        snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "AD_Samp_Ratio=%u not divisible by R1_Samp_Ratio_Ratio=%u", ad_rate, r1_div);
    }
    else
    {
        r1_freq = ad_rate / r1_div;
        if (((system_freq == 50U) && (ad_rate != 100000U)) || ((system_freq == 60U) && (ad_rate != 96000U)) ||
            ((r1_freq != 4000U) && (r1_freq != 5000U) && (r1_freq != 10000U) && (r1_freq != 12000U)) || ((r1_freq % system_freq) != 0U))
        {
            valid = SWITCH_OFF;
            snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "unsupported AD/R1/system frequency combination");
        }
        else
        {
            feth_points      = r1_freq / system_freq;
            feth_sv_freq     = r1_freq / feth_div;
            if ((feth_sv_freq == 0U) || ((r1_freq % feth_div) != 0U))
            {
                valid = SWITCH_OFF;
                snprintf(share_cfg_error_detail, sizeof(share_cfg_error_detail), "Feth SV freq =%u or R1/Feth_div relation invalid", feth_sv_freq);
            }
        }
    }

    if (valid != SWITCH_ON)
    {
        ad_rate     = default_ad_rate;
        r1_div      = default_r1_div;
        system_freq = default_freq;
        feth_div    = default_feth_div;
        r1_freq     = ad_rate / r1_div;
        feth_points = r1_freq / system_freq;
    }

    g_share_samp_runtime_cfg.valid                 = valid;
    g_share_samp_runtime_cfg.ad_samp_ratio         = ad_rate;
    g_share_samp_runtime_cfg.r1_samp_ratio_ratio   = r1_div;
    g_share_samp_runtime_cfg.system_freq_hz        = system_freq;
    g_share_samp_runtime_cfg.r1_intr_freq_hz       = r1_freq;
    g_share_samp_runtime_cfg.hard_int_period_us    = 1000000U / r1_freq;
    g_share_samp_runtime_cfg.feth_points_per_cycle = feth_points;
    g_share_samp_runtime_cfg.feth_div_ratio        = feth_div;
    g_share_samp_runtime_cfg.fpga_points_per_cycle = ad_rate / system_freq;
}
#endif