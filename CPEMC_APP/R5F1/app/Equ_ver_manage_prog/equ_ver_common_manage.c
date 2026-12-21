
#include "must_all_include.h"

ALL_SLOT_VER_NUMBER_STRUCT all_slot_ver_number;

int8 input_st_2_tools_prog_user_ver_report_12_X_X_main(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_prog_factory_ver_report_12_X_X_main(uint8 *p_buff, uint32 *p_report_len);



// ##############################################################
//	工具调取版本
// #############################################################
//DIO没有收到，没有版本信息，显示 Vx.xx
uint8* dis_DIO_not_rec_default_ver(uint8 *p_ver_buff)
{
uint8 *p_report_buff;

	p_report_buff = p_ver_buff;

// 模块1版本
    sprintf((int8 *)p_report_buff, "Vx.xx");
    p_report_buff = p_report_buff + 12;
    // 日
    *p_report_buff = 0xff;
    p_report_buff++;
    // 月
    *p_report_buff = 0xff;
    p_report_buff++;
    // 年
    *p_report_buff = 0xff;
    p_report_buff++;
    // 程序CRC
    *p_report_buff = 0xff;
    p_report_buff++;
    *p_report_buff = 0xff;
    p_report_buff++;
    // 配置CRC
    *p_report_buff = 0xff;		
    p_report_buff++;
    *p_report_buff = 0xff;		
    p_report_buff++;
	
	return p_report_buff;
}

// 获得每钟插件的版本个数
//user_ver_flag=SWITCH_ON--为对外版本，否则为对内版本
void get_slot_ver_number(uint32 user_ver_flag)
{
    uint32 loop_slot;
    uint32 ver_number=0;

    memset((char *)&all_slot_ver_number, 0, sizeof(all_slot_ver_number));
	if(user_ver_flag==SWITCH_ON){						//对外版本
		all_slot_ver_number.mctrl_slot_ver_number = 3;  // 主控3个版本
	}
	else{
		/* 对内主控版本固定包含VSC和FPGA，其余条目由ShareCfg.cfg中的R核启动标志决定。 */
		all_slot_ver_number.mctrl_slot_ver_number = 2;
		if (Share_Cfg.Sbl_Cfg.R0_Boot == SWITCH_ON)
		{
			all_slot_ver_number.mctrl_slot_ver_number++;
		}
		if (Share_Cfg.Sbl_Cfg.R1_Boot == SWITCH_ON)
		{
			all_slot_ver_number.mctrl_slot_ver_number++;
		}
		if (Share_Cfg.Sbl_Cfg.R2_Boot == SWITCH_ON)
		{
			all_slot_ver_number.mctrl_slot_ver_number++;
		}
		if (Share_Cfg.Sbl_Cfg.R3_Boot == SWITCH_ON)
		{
			all_slot_ver_number.mctrl_slot_ver_number++;
		}
	}

    all_slot_ver_number.socket_number = 1;
    // 判断DI插件
    ver_number = 0;
#ifdef	DI_SLOT_FUNC_RUN
    for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        ver_number++;
    }
    all_slot_ver_number.DI_slot_ver_number = ver_number;
    if (ver_number > 4)
    {
        all_slot_ver_number.socket_number += 2;
    }
    else
    {
        all_slot_ver_number.socket_number += 1;
    }
#endif

#ifdef DO_SLOT_FUNC_RUN
    // 判断DO插件
    ver_number = 0;
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        ver_number++;
    }
    all_slot_ver_number.DO_slot_ver_number = ver_number;
    if (ver_number > 4)
    {
        all_slot_ver_number.socket_number += 2;
    }
    else
    {
        all_slot_ver_number.socket_number += 1;
    }
#endif

#ifdef AI_SLOT_FUNC_RUN
    // 判断AI插件
    ver_number = 0;
    for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        ver_number++;
    }
    all_slot_ver_number.AI_slot_ver_number = ver_number;
    if (ver_number > 4)
    {
        all_slot_ver_number.socket_number += 2;
    }
    else
    {
        all_slot_ver_number.socket_number += 1;
    }
#endif

#ifdef OP_SLOT_FUNC_RUN
    // 判断OP插件
    ver_number = 0;
    for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        ver_number++;
    }
    all_slot_ver_number.OP_slot_ver_number = ver_number;
    if (ver_number > 4)
    {
        all_slot_ver_number.socket_number += 2;
    }
    else
    {
        all_slot_ver_number.socket_number += 1;
    }
#endif

    all_slot_ver_number.total_ver_number = all_slot_ver_number.mctrl_slot_ver_number + all_slot_ver_number.DI_slot_ver_number +
                                           all_slot_ver_number.DO_slot_ver_number + all_slot_ver_number.AI_slot_ver_number
										   + all_slot_ver_number.OP_slot_ver_number ;
#ifdef MMI_SLOT_FUNC_RUN
	if(user_ver_flag!=SWITCH_ON)		//对内版本
	{
		all_slot_ver_number.total_ver_number = all_slot_ver_number.total_ver_number  + 1;
		all_slot_ver_number.socket_number += 1;
	}
#endif
}

// 显示程序版本，每帧发送4个模块
int8 input_st_2_tools_prog_ver_report_12_X_X(uint8 *p_buff, uint32 *p_report_len)
{

	if(monitor_tools_eth_check_send_report.param[1]==0x01){		//厂内版本
		return input_st_2_tools_prog_factory_ver_report_12_X_X_main(p_buff,p_report_len);
	}
	else{														//用户版本
		return input_st_2_tools_prog_user_ver_report_12_X_X_main(p_buff,p_report_len);
	}

}
