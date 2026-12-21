
#include "must_all_include.h"
#include "equ_user_ver.h"

const char KAIPU_MAINCTRL_CORE0_VER_CODE[9] = "MC_X3_R0";  // 主控程序描述符
const char KAIPU_MAINCTRL_CORE1_VER_CODE[9] = "MC_X3_R1";  // 主控程序描述符

#ifdef GOOSEPUB_FUNC_RUN
//均为对外版本
// 装置版本信息及CCD的CRC
void GoosePub_Equ_ver_CRC_Init(UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8                     k;
    uint8                     TempMapNum;
    uint8                     TempDataType;
    uint32                    u32TempValue = 0;
    uint8                     cfgNo;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;
    uint32                    year, mon, date;

    for (cfgNo = 0; cfgNo < MAX_EQU_VER_CRC_NUMBER; cfgNo++)
    {
        p_GoosePub_data = &GoosePub_Equ_Ver_crc_cfg[cfgNo];
        if (p_GoosePub_data->GsPubMapNum == 0)
        {
            continue;
        }
        TempMapNum = p_GoosePub_data->GsPubMapNum;
        if ((TempMapNum > 0) && (TempMapNum <= MAX_GS_PUB_MAP_NUM))
        {
            for (k = 0; k < TempMapNum; k++)
            {
                pSingleGsPubData = &(p_GoosePub_data->SingleGsPubData[k]);
                if (pSingleGsPubData)
                {
                    if (cfgNo == GOOSEPUB_BRDINF_SOFTWARE_VER)  // 软件版本
                    {
                        u32TempValue = KAIPU_MAIN_CTRL_CORE1_PROG_VER_H * 1000 + KAIPU_MAIN_CTRL_CORE1_PROG_VER_L * 10;  // 主CPU装置版本号
                    }
                    if (cfgNo == GOOSEPUB_BRDINF_CCD_CRC)
                    {
                        u32TempValue = All_ccd_Equ_inf.ccd_crc_inf.ccd_crc;  // CCD文件CRC
                    }

                    if (cfgNo == GOOSEPUB_BRDINF_SOFTWARE_CRC)
                    {
                        u32TempValue = KAIPU_MAIN_CTRL_CORE1_PROG_CRC;  // 主CPU程序 CRC
                    }
                    if (cfgNo == GOOSEPUB_BRDINF_SOFTWARE_DATE)
                    {  // 软件生成日期
                        year         = 2000 + KAIPU_MAIN_CTRL_CORE1_YEAR;
                        mon          = KAIPU_MAIN_CTRL_CORE1_MONTH;
                        date         = KAIPU_MAIN_CTRL_CORE1_DATE;
                        u32TempValue = year * 10000 + mon * 100 + date;  // 主CPU 日期
                    }
                    if (cfgNo == GOOSEPUB_BRDINF_CCD_DATE)
                    {  // CCD生成时间
                        u32TempValue = 20 * 100000000 + (All_ccd_Equ_inf.ccd_crc_inf.creat_time.Year * 1000000) +
                                       (All_ccd_Equ_inf.ccd_crc_inf.creat_time.Month * 10000) + (All_ccd_Equ_inf.ccd_crc_inf.creat_time.Date * 100) +
                                       All_ccd_Equ_inf.ccd_crc_inf.creat_time.Hour;  // CCD文件生产时间
                    }
                    TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;
                    switch (TempDataType)
                    {
                    case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_writeIntn(u32TempValue, pSingleGsPubData->p, TRUE) == FALSE)
                        {
                            if (pSingleGsPubData->PubGcbIndex < PII_MAX_GOOSE_PUB_NUM)
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_number[pSingleGsPubData->PubGcbIndex]++;
                            }
                            else
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_index_err_number++;
                            }
                        }
                        break;
                    case TP_TIMESTAMP_E_DATA_TYPE:
                        if (asn1_writeUtcTimen(RtUtcTime, pSingleGsPubData->p, TRUE) == FALSE)
                        {
                            if (pSingleGsPubData->PubGcbIndex < PII_MAX_GOOSE_PUB_NUM)
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_number[pSingleGsPubData->PubGcbIndex]++;
                            }
                            else
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_index_err_number++;
                            }
                        }
                        break;

                    case TP_INT32_TYPE_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_write_signed_Intn(u32TempValue, pSingleGsPubData->p) == FALSE)
                        {
                            if (pSingleGsPubData->PubGcbIndex < PII_MAX_GOOSE_PUB_NUM)
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_number[pSingleGsPubData->PubGcbIndex]++;
                            }
                            else
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_index_err_number++;
                            }
                        }
                        break;
                    case TP_UINT32_TYPE_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_write_unsigned_Intn(u32TempValue, pSingleGsPubData->p) == FALSE)
                        {
                            if (pSingleGsPubData->PubGcbIndex < PII_MAX_GOOSE_PUB_NUM)
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_number[pSingleGsPubData->PubGcbIndex]++;
                            }
                            else
                            {
                                tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_index_err_number++;
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

#endif

// ########################################################################
//	        ！！！！！！
//	        开普测试代码，任何软件开发人员，不允许修改@wenjunf
//			对外版本程序区
// ########################################################################

// 填写用户主控的版本
// 返回：填完后的指针
uint8 *input_mctrl_slot_user_ver_prog(uint8 *p_buff)
{
    uint8 *p_report_buff;

    p_report_buff = p_buff;
    // 本帧模块数
    *p_report_buff = 3;
    p_report_buff++;

    // 注意：对内版本：程序版本、程序CRC、程序时间不允许修改，使用手写值，配置CRC使用实际配置CRC
    // 填写Core0的版本信息
    // 模块1名称
    memcpy((int8 *)p_report_buff, &KAIPU_MAINCTRL_CORE0_VER_CODE[0], 12);
    p_report_buff = p_report_buff + 12;
    // 模块1版本
    sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_MAIN_CTRL_CORE0_PROG_VER_H, KAIPU_MAIN_CTRL_CORE0_PROG_VER_L);
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = KAIPU_MAIN_CTRL_CORE0_DATE;
    p_report_buff++;
    // 月
    *p_report_buff = KAIPU_MAIN_CTRL_CORE0_MONTH;
    p_report_buff++;
    // 年
    *p_report_buff = KAIPU_MAIN_CTRL_CORE0_YEAR;
    p_report_buff++;
    // 程序CRC
    *p_report_buff = KAIPU_MAIN_CTRL_CORE0_PROG_CRC & 0xFF; // Core0程序CRC低
    p_report_buff++;
    *p_report_buff = (KAIPU_MAIN_CTRL_CORE0_PROG_CRC>>8) & 0xFF; // Core0程序CRC高
    p_report_buff++;
    // 配置CRC
    *p_report_buff = gSoftVerInfo_shm.MC_R0_CfgCRC & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = (gSoftVerInfo_shm.MC_R0_CfgCRC >> 8) & 0xff;  // 高位
    p_report_buff++;

    // 填写Core1的版本信息
    // 模块2名称
    memcpy((int8 *)p_report_buff, &KAIPU_MAINCTRL_CORE1_VER_CODE[0], 12);
    p_report_buff = p_report_buff + 12;
    // 模块1版本
    sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_MAIN_CTRL_CORE1_PROG_VER_H, KAIPU_MAIN_CTRL_CORE1_PROG_VER_L);
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = KAIPU_MAIN_CTRL_CORE1_DATE;
    p_report_buff++;
    // 月
    *p_report_buff = KAIPU_MAIN_CTRL_CORE1_MONTH;
    p_report_buff++;
    // 年
    *p_report_buff = KAIPU_MAIN_CTRL_CORE1_YEAR;
    p_report_buff++;
    // 程序CRC
    *p_report_buff = KAIPU_MAIN_CTRL_CORE1_PROG_CRC & 0xFF;
    p_report_buff++;
    *p_report_buff = (KAIPU_MAIN_CTRL_CORE1_PROG_CRC>>8) & 0xFF;
    p_report_buff++;
    // 配置CRC
    *p_report_buff = Equ_G1_cfg_inf.file_Cfg_Crc & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = (Equ_G1_cfg_inf.file_Cfg_Crc >> 8) & 0xff;  // 高位
    p_report_buff++;

   // FPGA的版本名称
    sprintf((int8 *)p_report_buff, "MC_X3_FPGA");  // CE02 功能版本
    p_report_buff = p_report_buff + 12;
    // 模块3版本
    sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_FPGA_PROG_VER_H, KAIPU_FPGA_PROG_VER_L);  // 软件版本
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = KAIPU_FPGA_DATE;
    p_report_buff++;
    // 月
    *p_report_buff = KAIPU_FPGA_MONTH;
    p_report_buff++;
    // 年
    *p_report_buff = KAIPU_FPGA_YEAR;
    p_report_buff++;
    // 程序CRC
    *p_report_buff = KAIPU_FPGA_PROG_CRC & 0xFF;  // 低位
    p_report_buff++;
    *p_report_buff = (KAIPU_FPGA_PROG_CRC>>8) & 0xFF;  // 高位;
    p_report_buff++;
    // 配置CRC
    *p_report_buff = 0xFF;
    p_report_buff++;
    *p_report_buff = 0xFF;
    p_report_buff++;

    return p_report_buff;
}

#ifdef DI_SLOT_FUNC_RUN
// 填写DI的版本
// 返回：填完后的指针
uint8 *input_DI_slot_user_ver_prog(uint8 *p_buff, uint32 ver_ID)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    uint32                        start_slot_ID;
    uint32                        send_slot_number;
    uint8                         uSlotNum = 0;
	EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;

    p_report_buff = p_buff;
    start_slot_ID = 0;
    // 本帧模块数
    if (ver_ID == 0)
    {
        if (all_slot_ver_number.DI_slot_ver_number < 4)
        {
            *p_report_buff = all_slot_ver_number.DI_slot_ver_number;
        }
        else
        {
            *p_report_buff = 3;
        }
        start_slot_ID    = 0;  // 从第0个插件开始
        send_slot_number = 0;
    }
    else
    {
        *p_report_buff   = all_slot_ver_number.DI_slot_ver_number - 3;
        send_slot_number = 0;
        for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag == SWITCH_ON)
            {

                if (send_slot_number >= 3)
                {
                    start_slot_ID = loop_slot;  // 找到第二次发送的起始帧
                    break;
                }
                send_slot_number++;
            }
        }
    }
    p_report_buff++;

    for (loop_slot = start_slot_ID; loop_slot < MAX_DICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 没有投运
            continue;
        }
		 p_Equ_each_slot_ver_inf = &Equ_all_slot_ver_inf.DI_Slot_ver_inf[loop_slot];
        // 填写本Core的版本信息
        // 模块1名称
        sprintf((int8 *)p_report_buff, "DI_X%d", loop_slot + 5);
        p_report_buff = p_report_buff + 12;
		if(p_Equ_each_slot_ver_inf->rec_flag!=SWITCH_ON)				//该插件没有收到版本信息，则显示Vx.xx
		{
			p_report_buff=dis_DIO_not_rec_default_ver(p_report_buff);
			send_slot_number++;
			if (send_slot_number >= all_slot_ver_number.DI_slot_ver_number)
			{  // 发送完毕
				break;
			}

			uSlotNum++;
			if (uSlotNum >= 3)
			{  // 发送完毕
				break;
			}
			continue;
		}

        // 模块1版本
        sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_MAIN_CTRL_CORE1_PROG_VER_H, KAIPU_DI_PROG_VER_L);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = KAIPU_DI_DATE;
        p_report_buff++;
        // 月
        *p_report_buff = KAIPU_DI_MONTH;
        p_report_buff++;
        // 年
        *p_report_buff = KAIPU_DI_YEAR;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = KAIPU_DI_PROG_CRC & 0xff;
        p_report_buff++;
        *p_report_buff = (KAIPU_DI_PROG_CRC >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
		 *p_report_buff = 0xFF;
		p_report_buff++;
		*p_report_buff = 0xFF;
		p_report_buff++;

        send_slot_number++;
        if (send_slot_number >= all_slot_ver_number.DI_slot_ver_number)
        {  // 发送完毕
            break;
        }

        uSlotNum++;
        if (uSlotNum >= 3)
        {  // 发送完毕
            break;
        }
    }
    return p_report_buff;
}
#endif

#ifdef DO_SLOT_FUNC_RUN
uint8 *input_DO_slot_user_ver_prog(uint8 *p_buff, uint32 ver_ID)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    uint32                        start_slot_ID;
    uint32                        send_slot_number;
    uint8                         uSlotNum = 0;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;

    start_slot_ID = 0;  // 从第0个插件开始
    p_report_buff = p_buff;
    // 本帧模块数
    if (ver_ID == 0)
    {
        if (all_slot_ver_number.DO_slot_ver_number < 4)
        {
            *p_report_buff = all_slot_ver_number.DO_slot_ver_number;
        }
        else
        {
            *p_report_buff = 3;
        }
        start_slot_ID    = 0;  // 从第0个插件开始
        send_slot_number = 0;
    }
    else
    {
        *p_report_buff   = all_slot_ver_number.DO_slot_ver_number - 3;
        send_slot_number = 0;
        for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
        {
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag == SWITCH_ON)
            {
                if (send_slot_number >= 3)
                {
                    start_slot_ID = loop_slot;  // 找到第二次发送的起始帧
                    break;
                }
                send_slot_number++;
            }
        }
    }
    p_report_buff++;

    for (loop_slot = start_slot_ID; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 没有投运
            continue;
        }

		p_Equ_each_slot_ver_inf = &Equ_all_slot_ver_inf.DO_Slot_ver_inf[loop_slot];
        // 填写本Core的版本信息
        // 模块1名称
        sprintf((int8 *)p_report_buff, "DO_X%d", loop_slot + 5);
        p_report_buff = p_report_buff + 12;
		if(p_Equ_each_slot_ver_inf->rec_flag!=SWITCH_ON)				//该插件没有收到版本信息，则显示Vx.xx
		{
			p_report_buff=dis_DIO_not_rec_default_ver(p_report_buff);
			send_slot_number++;
			if (send_slot_number >= all_slot_ver_number.DO_slot_ver_number)
			{  // 发送完毕
				break;
			}

			uSlotNum++;
			if (uSlotNum >= 3)
			{  // 发送完毕
				break;
			}
			continue;
		}

        // 模块1版本
        sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_DO_PROG_VER_H, KAIPU_DO_PROG_VER_L);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = KAIPU_DO_DATE;
        p_report_buff++;
        // 月
        *p_report_buff = KAIPU_DO_MONTH;
        p_report_buff++;
        // 年
        *p_report_buff = KAIPU_DO_YEAR;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = KAIPU_DO_PROG_CRC & 0xff;
        p_report_buff++;
        *p_report_buff = (KAIPU_DO_PROG_CRC >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff = 0xFF ;  // 低位
        p_report_buff++;
        *p_report_buff = 0xFF;  // 高位
        p_report_buff++;

        send_slot_number++;
        if (send_slot_number >= all_slot_ver_number.DO_slot_ver_number)
        {  // 发送完毕
            break;
        }

        uSlotNum++;
        if (uSlotNum >= 3)
        {  // 发送完毕
            break;
        }
    }
    return p_report_buff;
}
#endif

#ifdef AI_SLOT_FUNC_RUN
uint8 *input_AI_slot_user_ver_prog(uint8 *p_buff)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    uint32                        send_slot_number;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;

    p_report_buff = p_buff;
    // 本帧模块数

    *p_report_buff = all_slot_ver_number.AI_slot_ver_number;
    p_report_buff++;

    send_slot_number = 0;

    for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 没有投运
            continue;
        }
		p_Equ_each_slot_ver_inf = &Equ_all_slot_ver_inf.AI_Slot_ver_inf[loop_slot];
        // 填写本Core的版本信息
        // 模块1名称
        sprintf((int8 *)p_report_buff, "AI_X%d", loop_slot + 10);
        p_report_buff = p_report_buff + 12;

		if(p_Equ_each_slot_ver_inf->rec_flag!=SWITCH_ON)				//该插件没有收到版本信息，则显示Vx.xx
		{
			p_report_buff=dis_DIO_not_rec_default_ver(p_report_buff);
			send_slot_number++;
			if (send_slot_number >= all_slot_ver_number.AI_slot_ver_number)
			{  // 发送完毕
				break;
			}

			continue;
		}

        // 模块1版本
        sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_AI_PROG_VER_H, KAIPU_AI_PROG_VER_L);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = KAIPU_AI_DATE;
        p_report_buff++;
        // 月
        *p_report_buff = KAIPU_AI_MONTH;
        p_report_buff++;
        // 年
        *p_report_buff = KAIPU_AI_YEAR;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = KAIPU_AI_PROG_CRC & 0xff;
        p_report_buff++;
        *p_report_buff = (KAIPU_AI_PROG_CRC >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff = 0xFF;  // 低位
        p_report_buff++;
        *p_report_buff = 0xFF;  // 高位
        p_report_buff++;

        send_slot_number++;
        if (send_slot_number >= all_slot_ver_number.AI_slot_ver_number)
        {  // 发送完毕
            break;
        }
    }

    return p_report_buff;
}
#endif



#ifdef OP_SLOT_FUNC_RUN
uint8 *input_OP_slot_user_ver_prog(uint8 *p_buff)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    uint32                        send_slot_number;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;

    p_report_buff = p_buff;
    // 本帧模块数

    *p_report_buff = all_slot_ver_number.OP_slot_ver_number;
    p_report_buff++;

    send_slot_number = 0;

    for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 没有投运
            continue;
        }
		p_Equ_each_slot_ver_inf = &Equ_all_slot_ver_inf.OP_Slot_ver_inf[loop_slot];
        // 填写本Core的版本信息
        // 模块1名称
        sprintf((int8 *)p_report_buff, "OP_X%d", loop_slot + 13);
        p_report_buff = p_report_buff + 12;
		if(p_Equ_each_slot_ver_inf->rec_flag!=SWITCH_ON)				//该插件没有收到版本信息，则显示Vx.xx
		{
			p_report_buff=dis_DIO_not_rec_default_ver(p_report_buff);
			send_slot_number++;
			if (send_slot_number >= all_slot_ver_number.OP_slot_ver_number)
			{  // 发送完毕
				break;
			}

			continue;
		}
        // 模块1版本
        sprintf((int8 *)p_report_buff, "V%d.%02d", KAIPU_AI_PROG_VER_H, KAIPU_OP_PROG_VER_L);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = KAIPU_OP_DATE;
        p_report_buff++;
        // 月
        *p_report_buff = KAIPU_OP_MONTH;
        p_report_buff++;
        // 年
        *p_report_buff = KAIPU_OP_YEAR;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = KAIPU_OP_PROG_CRC & 0xff;
        p_report_buff++;
        *p_report_buff = (KAIPU_OP_PROG_CRC >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff = 0xFF;  // 低位
        p_report_buff++;
        *p_report_buff = 0xFF;  // 高位
        p_report_buff++;

        send_slot_number++;
        if (send_slot_number >= all_slot_ver_number.OP_slot_ver_number)
        {  // 发送完毕
            break;
        }
    }

    return p_report_buff;
}
#endif

//对外用户版本
int8 input_st_2_tools_prog_user_ver_report_12_X_X_main(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_buff;
    uint16 temp_uint16;

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧
        get_slot_ver_number(SWITCH_ON);
        all_slot_ver_number.send_slot_type = MCTRL_SLOT_TYPE;  // 发送主控
    }

    p_report_buff = p_buff;

    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号;
    if (monitor_tools_eth_check_send_report.send_report_seq >= (all_slot_ver_number.socket_number - 1))
    {
        *p_report_buff |= 0x80;  // 为末尾帧
    }

    p_report_buff++;

    *p_report_buff = 0x02;  // 对外版本
    p_report_buff++;

    *p_report_buff = all_slot_ver_number.total_ver_number;  // 总的模块数CPU+FPGA+驱动版本
    p_report_buff++;
    // 填写软件统一码值
    temp_uint16    = 0x1001;			//PROCESS_LEVEL_UNIFY_VER;
    *p_report_buff = temp_uint16 & 0xff;
    p_report_buff++;
    *p_report_buff = (temp_uint16 >> 8) & 0xff;
    p_report_buff++;
    if (all_slot_ver_number.send_slot_type == MCTRL_SLOT_TYPE)
    {
        p_report_buff = input_mctrl_slot_user_ver_prog(p_report_buff);
        if (all_slot_ver_number.DI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = DI_SLOT_TYPE;  // 下一次发送DI插件
        }
        else if (all_slot_ver_number.DO_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = DO_SLOT_TYPE;  // 下一次发送DO插件
        }
        else if (all_slot_ver_number.AI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = AI_SLOT_TYPE;  // 下一次发送AI插件
        }
		else if (all_slot_ver_number.OP_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = OP_SLOT_TYPE;  // 下一次发送OP插件
        }
        else
        {
            all_slot_ver_number.send_slot_type = 0;
        }
    }
#ifdef DI_SLOT_FUNC_RUN
    // chengenmin 2025-10-13
    else if (all_slot_ver_number.send_slot_type == DI_SLOT_TYPE)
    {
        p_report_buff = input_DI_slot_user_ver_prog(p_report_buff, 0);
        if (all_slot_ver_number.DI_slot_ver_number >= 4)
        {  // 4个插件以上
            all_slot_ver_number.send_slot_type = DI_SLOT_TYPE + 1;
        }
        else if (all_slot_ver_number.DO_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = DO_SLOT_TYPE;  // 下一次发送DO插件
        }
        else if (all_slot_ver_number.AI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = AI_SLOT_TYPE;  // 下一次发送AI插件
        }
		else if (all_slot_ver_number.OP_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = OP_SLOT_TYPE;  // 下一次发送OP插件
        }
        else
        {
            all_slot_ver_number.send_slot_type = 0;
        }
    }
    else if (all_slot_ver_number.send_slot_type == DI_SLOT_TYPE + 1)
    {
        p_report_buff = input_DI_slot_user_ver_prog(p_report_buff, 1);
        if (all_slot_ver_number.DO_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = DO_SLOT_TYPE;  // 下一次发送DO插件
        }
        else if (all_slot_ver_number.AI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = AI_SLOT_TYPE;  // 下一次发送AI插件
        }
		else if (all_slot_ver_number.OP_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = OP_SLOT_TYPE;  // 下一次发送OP插件
        }
        else
        {
            all_slot_ver_number.send_slot_type = 0;
        }
    }
#endif

#ifdef DO_SLOT_FUNC_RUN
    else if (all_slot_ver_number.send_slot_type == DO_SLOT_TYPE)
    {
        p_report_buff = input_DO_slot_user_ver_prog(p_report_buff, 0);
        if (all_slot_ver_number.DO_slot_ver_number >= 4)
        {  // 4个插件以上
            all_slot_ver_number.send_slot_type = DO_SLOT_TYPE + 1;
        }
        else if (all_slot_ver_number.AI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = AI_SLOT_TYPE;  // 下一次发送AI插件
        }
		else if (all_slot_ver_number.OP_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = OP_SLOT_TYPE;  // 下一次发送OP插件
        }
        else
        {
            all_slot_ver_number.send_slot_type = 0;
        }
    }
    else if (all_slot_ver_number.send_slot_type == DO_SLOT_TYPE + 1)
    {
        p_report_buff = input_DO_slot_user_ver_prog(p_report_buff, 1);
        if (all_slot_ver_number.AI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = AI_SLOT_TYPE;  // 下一次发送AI插件
        }
		else if (all_slot_ver_number.OP_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = OP_SLOT_TYPE;  // 下一次发送OP插件
        }
        else
        {
            all_slot_ver_number.send_slot_type = 0;
        }
    }
#endif

#ifdef AI_SLOT_FUNC_RUN
    else if (all_slot_ver_number.send_slot_type == AI_SLOT_TYPE)
    {
        p_report_buff                      = input_AI_slot_user_ver_prog(p_report_buff);
		if (all_slot_ver_number.OP_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = OP_SLOT_TYPE;  // 下一次发送OP插件
        }
		else{
			all_slot_ver_number.send_slot_type = 0;
		 }
    }
#endif

#ifdef OP_SLOT_FUNC_RUN
    else if (all_slot_ver_number.send_slot_type == OP_SLOT_TYPE)
    {
        p_report_buff                      = input_OP_slot_user_ver_prog(p_report_buff);
		all_slot_ver_number.send_slot_type = 0;		 
    }
#endif


    monitor_tools_eth_check_send_report.send_report_seq++;
    if (monitor_tools_eth_check_send_report.send_report_seq >= all_slot_ver_number.socket_number)
    {
        clear_eth_life_time();
    }

    *p_report_len = p_report_buff - p_buff;

    return TRUE;
}
  
