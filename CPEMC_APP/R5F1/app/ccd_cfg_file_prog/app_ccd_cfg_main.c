
#include <stdio.h>
#include "../app_common_prog/must_all_include.h"
#include "cfg_text_parse.h"

/*
 * 上报 common 统一读文件阶段的错误。
 * 这里只做一层很薄的桥接，把 common 的错误码转换为 Core1 既有告警接口参数，
 * 避免把告警接口反向放进 common。
 */
static void core1_cfg_report_read_error(CFG_FILE_TYPE_E file_type, int32 read_status)
{
    int8        s1[32] = {0};
    int8        s2[32] = {0};
    int8        s3[32] = {0};
    const char *file_name = "cfg_file";
    const char *err_text = "file read fail";
    uint8       error_flag = FILE_CFG_ERROR_FLAG;

    if (file_type == CFG_FILE_TYPE_CONFIGURED_CCD)
    {
        file_name = "configured.ccd";
        error_flag = FILE_CCD_ERROR_FLAG;
    }
    else if (file_type == CFG_FILE_TYPE_G1)
    {
        file_name = "G1.cfg";
    }

    switch (read_status)
    {
    case CFG_FILE_READ_ERR_PARAM:
        err_text = "param err";
        break;
    case CFG_FILE_READ_ERR_OPEN:
        err_text = "file open err";
        break;
    case CFG_FILE_READ_ERR_INFO:
        err_text = "file info err";
        break;
    case CFG_FILE_READ_ERR_LENGTH:
        err_text = "file len err";
        break;
    case CFG_FILE_READ_ERR_BUFFER:
        err_text = "file size large";
        break;
    case CFG_FILE_READ_ERR_SUM_INVALID:
        err_text = "file sum invalid";
        break;
    case CFG_FILE_READ_ERR_READ:
        err_text = "file read err";
        break;
    case CFG_FILE_READ_ERR_CLOSE:
        err_text = "file close err";
        break;
    case CFG_FILE_READ_ERR_CHECKSUM:
        err_text = "file sum not eq";
        break;
    default:
        break;
    }

    snprintf((char *)&s1[0], sizeof(s1), "%s", file_name);
    snprintf((char *)&s2[0], sizeof(s2), "%s", "common read err");
    snprintf((char *)&s3[0], sizeof(s3), "%s", err_text);
    input_cfg_ini_err_ccd_sub(error_flag, &s1[0], &s2[0], &s3[0], 1, 0, 0);
}

/*
 * Core1 配置主入口。
 * 统一按“先读 G1.cfg，再读 configured.ccd，再做一致性校验和后续初始化”
 * 的顺序执行。common 只负责统一读文件，G1/CCD 的具体字段解析和旧结构映射
 * 留在 Core1 应用侧，避免 common 依赖具体装置功能宏和业务全局变量。
 */
void iapp_read_ccd_cfg_main(void)
{
    CFG_FILE_RAW_DATA_S g1_raw_data = {0};
#ifndef AURORA_RTDS_FUNC_RUN
    CFG_FILE_RAW_DATA_S ccd_raw_data = {0};
    uint8               ccd_parse_ok = SWITCH_OFF;
    uint8               g1_parse_ok = SWITCH_OFF;
#endif
    int32               ret_val;
    uint32              Equ_alarm_bit;

    memset((char *)&Equ_G1_cfg_inf, 0, sizeof(Equ_G1_cfg_inf));
    init_ccd_param();
    
    /* common 只统一读取文件，G1.cfg 的字段解析仍由 Core1 应用侧旧函数完成。 */
    ret_val = cfg_file_read_by_type(CFG_FILE_TYPE_G1, &g1_raw_data);
    if (ret_val == CFG_FILE_READ_OK)
    {
        memset((char *)&Equ_G1_cfg_inf, 0, sizeof(Equ_G1_cfg_inf));
        Equ_G1_cfg_inf.file_Cfg_Crc = g1_raw_data.file_sum;
        Equ_G1_cfg_inf.file_cfg_Len = g1_raw_data.file_len;
        read_G1_cfg_sub_main(g1_raw_data.file_buf);
#ifndef AURORA_RTDS_FUNC_RUN
        g1_parse_ok = SWITCH_ON;
#endif
    }
    else
    {
        core1_cfg_report_read_error(CFG_FILE_TYPE_G1, ret_val);
    }
#ifndef AURORA_RTDS_FUNC_RUN
    /* configured.ccd 的 CRC 计算和 XML 字段映射都保留在 Core1 应用侧。 */
    ret_val = cfg_file_read_by_type(CFG_FILE_TYPE_CONFIGURED_CCD, &ccd_raw_data);
    if (ret_val == CFG_FILE_READ_OK)
    {
        All_ccd_Equ_inf.ccd_crc_inf.ccd_file_crc = ccd_raw_data.file_sum;
        All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len = ccd_raw_data.file_len;
        All_ccd_Equ_inf.ccd_crc_inf.new_ccd_file_crc = ccd_raw_data.file_sum;
        All_ccd_Equ_inf.ccd_crc_inf.new_ccd_file_len = ccd_raw_data.file_len;
        All_ccd_Equ_inf.ccd_crc_inf.cal_ccd_crc = 0xFFFFFFFFU;
        cal_ccd_crc_main(&All_ccd_Equ_inf.ccd_crc_inf.cal_ccd_crc, ccd_raw_data.file_buf);

        All_ccd_Equ_inf.ccd_crc_inf.ccd_file_crc = ccd_raw_data.file_sum;
        All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len = ccd_raw_data.file_len;
        All_ccd_Equ_inf.ccd_crc_inf.new_ccd_file_crc = ccd_raw_data.file_sum;
        All_ccd_Equ_inf.ccd_crc_inf.new_ccd_file_len = ccd_raw_data.file_len;
        read_ccd_file_main_prog(ccd_raw_data.file_buf);
        ccd_parse_ok = SWITCH_ON;
    }
    else
    {
        core1_cfg_report_read_error(CFG_FILE_TYPE_CONFIGURED_CCD, ret_val);
    }

    if ((g1_parse_ok == SWITCH_ON) && (ccd_parse_ok == SWITCH_ON))
    {
        cmp_ccd_equ_type_inf_ok();  // 比较CCD与CFG的版本、装置类型、厂家是否相等
    }
#endif
    Equ_alarm_bit = (1 << EQU_ALARM_ST_FILE_CCD_ERROR) | (1 << EQU_ALARM_ST_FILE_CFG_ERROR);
    Equ_alarm_bit |= (1 << EQU_ALARM_ST_SETTING_ERR_ALM);

    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & Equ_alarm_bit) != 0)
    {
        return;
    }
    // 比较CCD的CRC与CCD计算的CRC是否正确
    tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_CAL_CCD_CRC] = All_ccd_Equ_inf.ccd_crc_inf.cal_ccd_crc;
    if (equ_func_define.not_judge_ccd_crc_same_func != SWITCH_ON)
    {  // 不判CCD的CRC不一致功能投入
        if (All_ccd_Equ_inf.ccd_crc_inf.cal_ccd_crc != All_ccd_Equ_inf.ccd_crc_inf.ccd_crc)
        {
            tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_CCD_NOT_SAME_ERROR);
            return;
        }
    }
#ifdef GOOSESUB_FUNC_RUN
    input_GooseSub_ini_from_ccd_main();
#endif

#ifdef	GOOSEPUB_FUNC_RUN
    input_GoosePub_ini_from_ccd_main();
    GoosePub_Init_main();  // Goose发布初始化
#endif
}