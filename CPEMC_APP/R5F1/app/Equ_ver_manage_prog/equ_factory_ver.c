
#include "must_all_include.h"
#include "equ_factory_ver.h"
#ifndef WINNT
#include "app_version.h"
#endif

const char MAINCTRL_CORE1_PROG_VER_ASC[] = "D";			// 非标版本

// ########################################################################
//			对内版本程序区
// ########################################################################

// 填写对内主控的版本
// 返回：填完后的指针
uint8 *input_mctrl_slot_factory_ver_prog(uint8 *p_buff)
{
    uint8 *p_report_buff;

    p_report_buff = p_buff;
    // 本帧模块数：VSC、实际启动的R核版本、FPGA。
    *p_report_buff = (uint8)all_slot_ver_number.mctrl_slot_ver_number;
    p_report_buff++;
#ifndef	WINNT 
    cache_inv_com(&gSoftVerInfo_shm, sizeof(gSoftVerInfo_shm), CacheP_TYPE_ALL);
#endif

    // 填写R5F的VSC版本信息
    // 模块1名称
    sprintf((int8 *)p_report_buff, "MC_X3_R5_VSC");
    p_report_buff = p_report_buff + 12;
    // 模块1版本
    sprintf((int8 *)p_report_buff, "0x%8x", APP_VSC_VERSION);
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = APP_VSC_DAY;
    p_report_buff++;
    // 月
    *p_report_buff = APP_VSC_MONTH;
    p_report_buff++;
    // 年
    *p_report_buff = APP_VSC_YEAR;
    p_report_buff++;
    // 程序CRC
    *p_report_buff = 0xFF; // 不显示
    p_report_buff++;
    *p_report_buff = 0xFF; // 不显示
    p_report_buff++;
    // 配置CRC
    *p_report_buff = 0xFF;  // 不显示
    p_report_buff++;
    *p_report_buff = 0xFF;  // 不显示
    p_report_buff++;

    // 手写Core0的版本信息，仅上送ShareCfg.cfg中标记为启动的R核。
    if (Share_Cfg.Sbl_Cfg.R0_Boot == SWITCH_ON)
    {
        sprintf((int8 *)p_report_buff, "MC_X3_R0");
        p_report_buff = p_report_buff + 12;
        // 模块版本
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", gSoftVerInfo_shm.MC_R0_Ver[0], gSoftVerInfo_shm.MC_R0_Ver[1],gSoftVerInfo_shm.MC_R0_Ver_ASC);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = gSoftVerInfo_shm.MC_R0_buildtime[2];
        p_report_buff++;
        // 月
        *p_report_buff = gSoftVerInfo_shm.MC_R0_buildtime[1];
        p_report_buff++;
        // 年
        *p_report_buff = gSoftVerInfo_shm.MC_R0_buildtime[0];
        p_report_buff++;
        // 程序CRC
        *p_report_buff = gSoftVerInfo_shm.MC_ImageCRC[0] & 0xff; // TODO Core0程序CRC低
        p_report_buff++;
        *p_report_buff = (gSoftVerInfo_shm.MC_ImageCRC[0] >> 8) & 0xff; // TODO Core0程序CRC高
        p_report_buff++;
        // 配置CRC
        *p_report_buff = gSoftVerInfo_shm.MC_R0_CfgCRC & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = (gSoftVerInfo_shm.MC_R0_CfgCRC >> 8) & 0xff;  // 高位
        p_report_buff++;
    }

    // 手写Core1的版本信息
    if (Share_Cfg.Sbl_Cfg.R1_Boot == SWITCH_ON)
    {
        sprintf((int8 *)p_report_buff, "MC_X3_R1");
        p_report_buff = p_report_buff + 12;
        // 模块版本
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", MAINCTRL_CORE1_PROG_VER_H, MAINCTRL_CORE1_PROG_VER_L,MAINCTRL_CORE1_PROG_VER_ASC);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = MAINCTRL_CORE1_DATE;
        p_report_buff++;
        // 月
        *p_report_buff = MAINCTRL_CORE1_MONTH;
        p_report_buff++;
        // 年
        *p_report_buff = MAINCTRL_CORE1_YEAR;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = gSoftVerInfo_shm.MC_ImageCRC[1] & 0xff; // TODO Core1程序CRC低
        p_report_buff++;
        *p_report_buff = (gSoftVerInfo_shm.MC_ImageCRC[1] >> 8) & 0xff; // TODO Core1程序CRC高
        p_report_buff++;
        // 配置CRC
        *p_report_buff = Equ_G1_cfg_inf.file_Cfg_Crc & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = (Equ_G1_cfg_inf.file_Cfg_Crc >> 8) & 0xff;  // 高位
        p_report_buff++;
    }

#ifndef WINNT

    // 手写Core2的版本信息
    if (Share_Cfg.Sbl_Cfg.R2_Boot == SWITCH_ON)
    {
        sprintf((int8 *)p_report_buff, "MC_X3_R2");
        p_report_buff = p_report_buff + 12;
        // 模块版本
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", gSoftVerInfo_shm.MC_R2_Ver[0], gSoftVerInfo_shm.MC_R2_Ver[1],gSoftVerInfo_shm.MC_R2_Ver_ASC);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = gSoftVerInfo_shm.MC_R2_buildtime[2];
        p_report_buff++;
        // 月
        *p_report_buff = gSoftVerInfo_shm.MC_R2_buildtime[1];
        p_report_buff++;
        // 年
        *p_report_buff = gSoftVerInfo_shm.MC_R2_buildtime[0];
        p_report_buff++;
        // 程序CRC
        *p_report_buff = gSoftVerInfo_shm.MC_ImageCRC[2] & 0xff; // TODO Core2程序CRC低
        p_report_buff++;
        *p_report_buff = (gSoftVerInfo_shm.MC_ImageCRC[2] >> 8) & 0xff; // TODO Core2程序CRC高
        p_report_buff++;
        // 配置CRC
        *p_report_buff = 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = 0xff;  // 高位
        p_report_buff++;
    }

    // 手写Core3的版本信息
    if (Share_Cfg.Sbl_Cfg.R3_Boot == SWITCH_ON)
    {
        sprintf((int8 *)p_report_buff, "MC_X3_R3");
        p_report_buff = p_report_buff + 12;
        // 模块版本
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", gSoftVerInfo_shm.MC_R3_Ver[0], gSoftVerInfo_shm.MC_R3_Ver[1],gSoftVerInfo_shm.MC_R3_Ver_ASC);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = gSoftVerInfo_shm.MC_R3_buildtime[2];
        p_report_buff++;
        // 月
        *p_report_buff = gSoftVerInfo_shm.MC_R3_buildtime[1];
        p_report_buff++;
        // 年
        *p_report_buff = gSoftVerInfo_shm.MC_R3_buildtime[0];
        p_report_buff++;
        // 程序CRC
        *p_report_buff = gSoftVerInfo_shm.MC_ImageCRC[3] & 0xff; // TODO Core3程序CRC低
        p_report_buff++;
        *p_report_buff = (gSoftVerInfo_shm.MC_ImageCRC[3] >> 8) & 0xff; // TODO Core3程序CRC高
        p_report_buff++;
        // 配置CRC
        *p_report_buff = 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = 0xff;  // 高位
        p_report_buff++;
    }

    // FPGA的版本名称固定上送，且位于主控版本条目最后。
    sprintf((int8 *)p_report_buff, "MC_X3_FPGA");  // CE02 功能版本
    p_report_buff = p_report_buff + 12;
    // 模块6版本
    sprintf((int8 *)p_report_buff, "%4X_%02X_%02X", gSoftVerInfo_shm.FPGASoftVer, gSoftVerInfo_shm.FPGAFunVer, gSoftVerInfo_shm.pcie_ver);
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = 0xFF; // FIXME FPGA的日期拿不到，暂时不显示
    p_report_buff++;
    // 月
    *p_report_buff = 0xFF; // FIXME FPGA的月份拿不到，暂时不显示
    p_report_buff++;
    // 年
//    *p_report_buff = ((gSoftVerInfo_shm.FPGASoftVer >> 12) & 0x0f) * 10 + ((gSoftVerInfo_shm.FPGASoftVer >> 8) & 0x0f);
    *p_report_buff = 0xFF; // FIXME FPGA的年份保持统一，暂时不显示
    p_report_buff++;
    // 程序CRC
    *p_report_buff = gSoftVerInfo_shm.soft_code  & 0xff;		//低位
    p_report_buff++;
    *p_report_buff = (gSoftVerInfo_shm.soft_code >>8) & 0xff;	//高位
    p_report_buff++;
    // 配置CRC
    *p_report_buff = 0xff;  // 低位
    p_report_buff++;
    *p_report_buff = 0xff;  // 高位
    p_report_buff++;
#endif

    return p_report_buff;
}

#ifdef DI_SLOT_FUNC_RUN
// 填写DI的版本
// 返回：填完后的指针
uint8 *input_DI_slot_factory_ver_prog(uint8 *p_buff, uint32 ver_ID)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    uint32                        start_slot_ID;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;
    int8                          ver_AscII[2];
    uint32                        send_slot_number;
    uint8                         uSlotNum = 0;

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
        ver_AscII[0] = p_Equ_each_slot_ver_inf->Prog_Ver_Ascii;
        ver_AscII[1] = 0;
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", p_Equ_each_slot_ver_inf->Prog_Ver_High, p_Equ_each_slot_ver_inf->Prog_Ver_Low, &ver_AscII[0]);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_date;
        p_report_buff++;
        // 月
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_mon;
        p_report_buff++;
        // 年
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_year;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_sum & 0xff;
        p_report_buff++;
        *p_report_buff = (p_Equ_each_slot_ver_inf->Prog_sum >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff = 0xFF;		//p_Equ_each_slot_ver_inf->cfg_sum & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff = 0xFF;		//(p_Equ_each_slot_ver_inf->cfg_sum >> 8) & 0xff;  // 高位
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
uint8 *input_DO_slot_factory_ver_prog(uint8 *p_buff, uint32 ver_ID)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    uint32                        start_slot_ID;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;
    int8                          ver_AscII[2];
    uint32                        send_slot_number;
    uint8                         uSlotNum = 0;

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
        ver_AscII[0] = p_Equ_each_slot_ver_inf->Prog_Ver_Ascii;
        ver_AscII[1] = 0;
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", p_Equ_each_slot_ver_inf->Prog_Ver_High, p_Equ_each_slot_ver_inf->Prog_Ver_Low, &ver_AscII[0]);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_date;
        p_report_buff++;
        // 月
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_mon;
        p_report_buff++;
        // 年
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_year;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_sum & 0xff;
        p_report_buff++;
        *p_report_buff = (p_Equ_each_slot_ver_inf->Prog_sum >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff =0xFF;		 //p_Equ_each_slot_ver_inf->cfg_sum & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff =0xFF;		// (p_Equ_each_slot_ver_inf->cfg_sum >> 8) & 0xff;  // 高位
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
uint8 *input_AI_slot_factory_ver_prog(uint8 *p_buff)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;
    int8                          ver_AscII[2];
    uint32                        send_slot_number;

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
        ver_AscII[0] = p_Equ_each_slot_ver_inf->Prog_Ver_Ascii;
        ver_AscII[1] = 0;
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", p_Equ_each_slot_ver_inf->Prog_Ver_High, p_Equ_each_slot_ver_inf->Prog_Ver_Low, &ver_AscII[0]);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_date;
        p_report_buff++;
        // 月
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_mon;
        p_report_buff++;
        // 年
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_year;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_sum & 0xff;
        p_report_buff++;
        *p_report_buff = (p_Equ_each_slot_ver_inf->Prog_sum >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff =0xFF;		 //p_Equ_each_slot_ver_inf->cfg_sum & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff =0xFF;		// (p_Equ_each_slot_ver_inf->cfg_sum >> 8) & 0xff;  // 高位
        p_report_buff++;

        send_slot_number++;
        if (send_slot_number >=all_slot_ver_number.AI_slot_ver_number)
        {  // 发送完毕
            break;
        }
    }

    return p_report_buff;
}
#endif


#ifdef OP_SLOT_FUNC_RUN
uint8 *input_OP_slot_factory_ver_prog(uint8 *p_buff)
{
    uint8                        *p_report_buff;
    uint32                        loop_slot;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;
    int8                          ver_AscII[2];
    uint32                        send_slot_number;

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
			if (send_slot_number >= all_slot_ver_number.DI_slot_ver_number)
			{  // 发送完毕
				break;
			}
			continue;
		}
        // 模块1版本
        ver_AscII[0] = p_Equ_each_slot_ver_inf->Prog_Ver_Ascii;
        ver_AscII[1] = 0;
        sprintf((int8 *)p_report_buff, "V%d.%02d%s", p_Equ_each_slot_ver_inf->Prog_Ver_High, p_Equ_each_slot_ver_inf->Prog_Ver_Low, &ver_AscII[0]);
        p_report_buff = p_report_buff + 12;
        // 日
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_date;
        p_report_buff++;
        // 月
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_mon;
        p_report_buff++;
        // 年
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_year;
        p_report_buff++;
        // 程序CRC
        *p_report_buff = p_Equ_each_slot_ver_inf->Prog_sum & 0xff;
        p_report_buff++;
        *p_report_buff = (p_Equ_each_slot_ver_inf->Prog_sum >> 8) & 0xff;
        p_report_buff++;
        // 配置CRC
        *p_report_buff =0xFF;		 //p_Equ_each_slot_ver_inf->cfg_sum & 0xff;  // 低位
        p_report_buff++;
        *p_report_buff =0xFF;		// (p_Equ_each_slot_ver_inf->cfg_sum >> 8) & 0xff;  // 高位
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


#ifdef MMI_SLOT_FUNC_RUN
uint8 *input_MMI_slot_factory_ver_prog(uint8 *p_buff)
{
    uint8                        *p_report_buff;
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;
    int8                          ver_AscII[2];

    p_report_buff = p_buff;
    // 本帧模块数
    *p_report_buff = 1;
    p_report_buff++;

    p_Equ_each_slot_ver_inf = &Equ_all_slot_ver_inf.MMI_Ver_inf;

    // 填写本Core的版本信息
    // 模块1名称
    sprintf((int8 *)p_report_buff, "MMI");
    p_report_buff = p_report_buff + 12;
	if(p_Equ_each_slot_ver_inf->rec_flag!=SWITCH_ON)				//该插件没有收到版本信息，则显示Vx.xx
	{
		p_report_buff=dis_DIO_not_rec_default_ver(p_report_buff);		
		return p_report_buff;
	}
    // 模块1版本
    ver_AscII[0] = p_Equ_each_slot_ver_inf->Prog_Ver_Ascii;
    ver_AscII[1] = 0;
    sprintf((int8 *)p_report_buff, "V%d.%02d", p_Equ_each_slot_ver_inf->Prog_Ver_High, p_Equ_each_slot_ver_inf->Prog_Ver_Low);
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = p_Equ_each_slot_ver_inf->Prog_date;
     p_report_buff++;
     // 月
     *p_report_buff = p_Equ_each_slot_ver_inf->Prog_mon;
     p_report_buff++;
     // 年
     *p_report_buff = p_Equ_each_slot_ver_inf->Prog_year;
     p_report_buff++;
     // 程序CRC
     *p_report_buff = p_Equ_each_slot_ver_inf->Prog_sum & 0xff;
     p_report_buff++;
     *p_report_buff = (p_Equ_each_slot_ver_inf->Prog_sum >> 8) & 0xff;
     p_report_buff++;
    // 配置CRC
    *p_report_buff =0xFF;		 //p_Equ_each_slot_ver_inf->cfg_sum & 0xff;  // 低位
    p_report_buff++;
    *p_report_buff =0xFF;		// (p_Equ_each_slot_ver_inf->cfg_sum >> 8) & 0xff;  // 高位
    p_report_buff++;

    return p_report_buff;
}
#endif



//对内版本
int8 input_st_2_tools_prog_factory_ver_report_12_X_X_main(uint8 *p_buff, uint32 *p_report_len)
{
    uint8 *p_report_buff;
    uint16 temp_uint16;

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {  // 第0帧
        get_slot_ver_number(0);
#ifdef MMI_SLOT_FUNC_RUN
		all_slot_ver_number.send_slot_type = MMI_SLOT_TYPE;		// 发送MMI
#else
        all_slot_ver_number.send_slot_type = MCTRL_SLOT_TYPE;  // 发送主控
#endif
    }

    p_report_buff = p_buff;

    *p_report_buff = monitor_tools_eth_check_send_report.send_report_seq;  // 帧序号;
    if (monitor_tools_eth_check_send_report.send_report_seq >= (all_slot_ver_number.socket_number - 1))
    {
        *p_report_buff |= 0x80;  // 为末尾帧
    }

    p_report_buff++;

    *p_report_buff = 0x01;  // 厂内版本
    p_report_buff++;

    *p_report_buff = all_slot_ver_number.total_ver_number;  // 总的模块数CPU+FPGA+驱动版本
    p_report_buff++;
    // 填写软件统一码值
    temp_uint16    = PROCESS_LEVEL_UNIFY_VER;
    *p_report_buff = temp_uint16 & 0xff;
    p_report_buff++;
    *p_report_buff = (temp_uint16 >> 8) & 0xff;
    p_report_buff++;


    if (all_slot_ver_number.send_slot_type == MMI_SLOT_TYPE)
    {
#ifdef MMI_SLOT_FUNC_RUN
        p_report_buff                      = input_MMI_slot_factory_ver_prog(p_report_buff);
		all_slot_ver_number.send_slot_type = MCTRL_SLOT_TYPE;  // 发送主控
#endif
    }

    else if (all_slot_ver_number.send_slot_type == MCTRL_SLOT_TYPE)
    {
        p_report_buff = input_mctrl_slot_factory_ver_prog(p_report_buff);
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
        p_report_buff = input_DI_slot_factory_ver_prog(p_report_buff, 0);
        if (all_slot_ver_number.DI_slot_ver_number >= 4)
        {  // 4个插件以上
            all_slot_ver_number.send_slot_type = DI_SLOT_TYPE + 1;
        }
        else if (all_slot_ver_number.DO_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = DO_SLOT_TYPE;  // 下一次发送DI插件
        }
        else if (all_slot_ver_number.AI_slot_ver_number != 0)
        {
            all_slot_ver_number.send_slot_type = AI_SLOT_TYPE;  // 下一次发送DI插件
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
        p_report_buff = input_DI_slot_factory_ver_prog(p_report_buff, 1);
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
        p_report_buff = input_DO_slot_factory_ver_prog(p_report_buff, 0);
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
        p_report_buff = input_DO_slot_factory_ver_prog(p_report_buff, 1);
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
        p_report_buff                      = input_AI_slot_factory_ver_prog(p_report_buff);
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
        p_report_buff                      = input_OP_slot_factory_ver_prog(p_report_buff);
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
