#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "must_all_include.h"

/*
int16 rx_printf(const char *format, ...)
{
char buffer[MAX_UART_BUFF_LEN];
int16	iRet=0;
va_list arglist;
uint32	loop_i;

        va_start(arglist, format);
        iRet=vsprintf(&buffer[0],format,arglist);
        va_end(arglist);

        if(iRet>=MAX_UART_BUFF_LEN){
                return iRet;
        }
        for(loop_i=0;loop_i<iRet;loop_i++){
                monitor_uart_buff.send_buff[monitor_uart_buff.send_wr]=buffer[loop_i];
                monitor_uart_buff.send_wr++;
                if(monitor_uart_buff.send_wr>=MAX_UART_BUFF_LEN){
                        monitor_uart_buff.send_wr=0;
                }
        }
        return iRet;
}
*/



// #######################################################################################
//		检查短地址的正确性程序区
//  ######################################################################################
// 功能检查类型A的正确性
// 返回：TRUE--正确，FALSE--出错
int8 check_A_type_ok(uint8 A_type_val)
{

    if (A_type_val == MMI_SLOT_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == MAIN_CTRL_CPU_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == DI_SLOT_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == OP_SLOT_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == DO_SLOT_A_TYPE)
    {
        return TRUE;
    }

    if (A_type_val == VIRTUAL_DO_SLOT_RELAY_A_TYPE)
    {
        return TRUE;
    }

    if (A_type_val == AI_SLOT_A_TYPE)
    {
        return TRUE;
    }
#if	((defined GETH_SV_PUB_FUNC_RUN) || (defined FT3_SUB_FUNC_RUN) || (defined AD_SAMP_FUNC_RUN))	
	if(A_type_val==AD_SAMP_A_TYPE){
		return TRUE;
	}
	if(A_type_val==FT3_SUB_SAMP_A_TYPE){
		return TRUE;
	}
	if(A_type_val==FT3_PUB_SAMP_A_TYPE){
		return TRUE;
	}

	if((A_type_val>=AC_U_GAP_SAMP_A_TYPE)&&(A_type_val<=DC_I_SINGLE_SAMP_A_TYPE)){		//按间隔分
		return TRUE;
	}

	if(A_type_val==T_DELAY_SAMP_A_TYPE){
		return TRUE;
	}
#endif

    if (A_type_val == EQU_LOGIC_RESULT_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == EQU_LOGIC_ALL_RESULT_A_TYPE)		//合成
    {
        return TRUE;
    }

    if (A_type_val == EQU_COMMON_LOGIC_INF_A_TYPE)
    {
        return TRUE;
    }

    if (A_type_val == EQU_ALM_INF_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == GOOSESUB_ALM_INF_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == SVSUB_ALM_INF_A_TYPE)
    {
        return TRUE;
    }
	if (A_type_val == FT3SUB_ALM_INF_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == EQU_RUN_INF_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == EQU_VER_CRC_A_TYPE)
    {
        return TRUE;
    }
    if (A_type_val == OPTICAL_POWER_INF_A_TYPE)
    {
        return TRUE;
    }
	
	if (A_type_val == TIME_MANAGE_INF_A_TYPE)
    {
        return TRUE;
    }

	if (A_type_val == 0xff)
	{
		return TRUE;
	}
    return FALSE;
}

// 检查插件序号的正确性
// 返回：TRUE--正确，FALSE--出错
int8 check_B_Slot_ID_ok(uint8 A_type_val, uint32 B_Slot_ID_val)
{

    if (B_Slot_ID_val < 1)
    {
        return FALSE;
    }
    if (A_type_val == DI_SLOT_A_TYPE)
    {  // 开入插件
        if (B_Slot_ID_val > MAX_DICPU_NUM)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
    {  // 虚拟开入插件单点
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }
    if (A_type_val == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
    {  // 虚拟开入插件双点
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == OP_SLOT_A_TYPE)		//操作插件
    { 
        if (B_Slot_ID_val > MAX_OPCPU_NUM)
        {
            return FALSE;
        }
        return TRUE;
    }




	if (A_type_val == DO_SLOT_A_TYPE)
    {  // 开出插件
        if (B_Slot_ID_val > MAX_DOCPU_NUM)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == VIRTUAL_DO_SLOT_COMMON_A_TYPE)
    {  // 虚拟公用开出
        if (B_Slot_ID_val !=VAL_D_MEMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == VIRTUAL_DO_SLOT_RELAY_A_TYPE)
    {
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == AI_SLOT_A_TYPE)
    {  // 直流插件
        if (B_Slot_ID_val > MAX_AICPU_NUM)
        {
            return FALSE;
        }
        return TRUE;
    }
#if	((defined GETH_SV_PUB_FUNC_RUN) || (defined FT3_SUB_FUNC_RUN) || (defined AD_SAMP_FUNC_RUN))
	if(A_type_val==AD_SAMP_A_TYPE){		//来源于AD采集
		if(B_Slot_ID_val >AD7606_CHIP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}

	if(A_type_val==FT3_SUB_SAMP_A_TYPE){		//来源于FT3输入采集	
		if(B_Slot_ID_val >MAX_FT3_PORT_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==FT3_PUB_SAMP_A_TYPE){		//来源于FT3输出采集	
		if(B_Slot_ID_val >MAX_FT3_PORT_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==T_DELAY_SAMP_A_TYPE){		//来源于延时通道
		if(B_Slot_ID_val !=1){
			return FALSE;
		}
		return TRUE;
	}

	if(A_type_val==AC_U_GAP_SAMP_A_TYPE){		//来源于AC电压间隔
		if(B_Slot_ID_val >MAX_AC_U_GAP_GROUP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==AC_I_GAP_SAMP_A_TYPE){		//来源于AC电流间隔
		if(B_Slot_ID_val >MAX_AC_I_GAP_GROUP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==AC_U_SINGLE_SAMP_A_TYPE){		//来源于AC电压单独量
		if(B_Slot_ID_val >MAX_AC_U_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==AC_I_SINGLE_SAMP_A_TYPE){		//来源于AC电流单独量
		if(B_Slot_ID_val >MAX_AC_I_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==DC_U_SINGLE_SAMP_A_TYPE){		//来源于DC电压单独量
		if(B_Slot_ID_val >MAX_DC_U_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==DC_I_SINGLE_SAMP_A_TYPE){		//来源于DC电流单独量
		if(B_Slot_ID_val >MAX_DC_I_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
#endif

    if (A_type_val == EQU_LOGIC_RESULT_A_TYPE)
    {  // 95 各组操作插件逻辑点
        if (B_Slot_ID_val > MAX_ST_LOGIC_GROUP_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == EQU_LOGIC_ALL_RESULT_A_TYPE)
    {  // 96 合成逻辑点
        if (B_Slot_ID_val !=1)
        {
            return FALSE;
        }
        return TRUE;
    }


	if (A_type_val == EQU_COMMON_LOGIC_INF_A_TYPE)
    {	//97 装置普通逻辑点 
		if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }
    if (A_type_val == EQU_ALM_INF_A_TYPE)
    {  // 100装置告警信息,现只支持1块主控接GooseSub
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }



    if (A_type_val == GOOSESUB_ALM_INF_A_TYPE)
    {  // 101 GooseSub告警信息,现只支持1块主控接GooseSub
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }
#ifdef	FT3_SUB_FUNC_RUN
	if (A_type_val == FT3SUB_ALM_INF_A_TYPE)
    {  // 103 FT3Sub告警信息
        if (B_Slot_ID_val >PII_MAX_FT3_SUB_NUM )
        {
            return FALSE;
        }
        return TRUE;
    }
#endif

    if (A_type_val == EQU_RUN_INF_A_TYPE)
    {  // 110 装置运行信息,现只支持1块主控接GooseSub
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == EQU_VER_CRC_A_TYPE)
    {  // 111 装置版本和CRC
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == OPTICAL_POWER_INF_A_TYPE)
    {  // 装置光功率,现只支持1块主控接GooseSub
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }
    if (A_type_val == TIME_MANAGE_INF_A_TYPE)
    {  // 对时管理
        if (B_Slot_ID_val != 1)
        {
            return FALSE;
        }
        return TRUE;
    }

	if(B_Slot_ID_val==0xff)
	{
		return TRUE;
	}
    return FALSE;
}

// 检查GoosePub发布数据集中DI/OP/AI点的插件槽位，是否已在G1.cfg的[Slot_Cfg]中配置了对应类型的板卡
// 仅对DI/OP/AI三种板卡类型检查，其它类型(告警、逻辑点等)不涉及板卡槽位，直接返回TRUE
// 入参B_Slot_ID_val为短地址B段原始值(1基)：DI为物理槽号(1..MAX_DICPU_NUM)，OP/AI为CAN序号(1..MAX_OPCPU_NUM / 1..MAX_AICPU_NUM)
// G1.cfg解析时DI_G1_cfg_inf按物理槽0基索引，AI_G1_cfg_inf/OP_G1_cfg_inf按CAN序号0基索引，故下标统一取B_Slot_ID_val-1
// 返回：TRUE--槽位已配置对应板卡，FALSE--未配置(ccd模型文件配置错误)
int8 check_GoosePub_slot_cfg_ok(uint8 A_type_val, uint32 B_Slot_ID_val)
{
    if (A_type_val == DI_SLOT_A_TYPE)
    {  // DI板
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[B_Slot_ID_val - 1].cfg_flag != SWITCH_ON)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == OP_SLOT_A_TYPE)
    {  // OP板
        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[B_Slot_ID_val - 1].cfg_flag != SWITCH_ON)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == AI_SLOT_A_TYPE)
    {  // AI板
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[B_Slot_ID_val - 1].cfg_flag != SWITCH_ON)
        {
            return FALSE;
        }
        return TRUE;
    }

    // 其它类型不涉及板卡槽位使能检查
    return TRUE;
}

// 检查GooseSub订阅数据集中DO点的插件槽位，是否已在G1.cfg的[Slot_Cfg]中配置了DO类型板卡
// 仅对DO板卡类型检查，其它类型(虚拟开出、逻辑点等)不涉及板卡槽位，直接返回TRUE
// 入参B_Slot_ID_val为短地址B段原始值(1基)：DO为物理槽号(1..MAX_DOCPU_NUM)
// G1.cfg解析时DO_G1_cfg_inf按物理槽0基索引，故下标取B_Slot_ID_val-1
// 返回：TRUE--槽位已配置对应板卡，FALSE--未配置(ccd模型文件配置错误)
int8 check_GooseSub_slot_cfg_ok(uint8 A_type_val, uint32 B_Slot_ID_val)
{
    if (A_type_val == DO_SLOT_A_TYPE)
    {  // DO板
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[B_Slot_ID_val - 1].cfg_flag != SWITCH_ON)
        {
            return FALSE;
        }
        return TRUE;
    }

    // 其它类型不涉及板卡槽位使能检查
    return TRUE;
}

// 检查通道序号的正确性
// 返回：TRUE--正确，FALSE--出错
int8 check_C_Road_ID_ok(uint8 A_type_val, uint32 C_Road_ID_val)
{

    if (C_Road_ID_val < 1)
    {
        return FALSE;
    }
    if (A_type_val == DI_SLOT_A_TYPE)
    {  // 开入插件
        if (C_Road_ID_val > MAX_DI_NUM_IN_BOARD)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
    {  // 虚拟开入插件单点
        if (C_Road_ID_val > 255)
        {
            return FALSE;
        }
        return TRUE;
    }
    if (A_type_val == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
    {  // 虚拟开入插件双点
        if (C_Road_ID_val > 255)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == OP_SLOT_A_TYPE)
    {  // 操作插件
        if (C_Road_ID_val > MAX_OP_NUM_IN_BOARD)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == DO_SLOT_A_TYPE)
    {  // 开出插件
        if (C_Road_ID_val > MAX_DO_NUM_IN_BOARD)
        {
            return FALSE;
        }
        return TRUE;
    }

	if (A_type_val == VIRTUAL_DO_SLOT_COMMON_A_TYPE)
    {  // 虚拟公用开出插件
        if (C_Road_ID_val > MAX_VIRTUAL_DO_NUM_IN_BORAD)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == VIRTUAL_DO_SLOT_RELAY_A_TYPE)
    {
        if (C_Road_ID_val > MAX_VIRTUAL_DO_NUM_IN_BORAD)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == AI_SLOT_A_TYPE)
    {  // 直流插件
        if (C_Road_ID_val > MAX_AI_NUM_IN_BOARD)
        {
            return FALSE;
        }
        return TRUE;
    }
#if	((defined GETH_SV_PUB_FUNC_RUN) || (defined FT3_SUB_FUNC_RUN) || (defined AD_SAMP_FUNC_RUN))	
	if(A_type_val==AD_SAMP_A_TYPE){		//来源于AD采集
		if(C_Road_ID_val >AD7606_ROAD_NUMBER_EACHCHIP){
			return FALSE;
		}
		return TRUE;
	}

	if(A_type_val==FT3_SUB_SAMP_A_TYPE){		//来源于FT3输入采集	
		if(C_Road_ID_val >MAX_FT3_SUB_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==FT3_PUB_SAMP_A_TYPE){		//来源于FT3输出采集	
		if(C_Road_ID_val >MAX_FT3_PUB_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==T_DELAY_SAMP_A_TYPE){		//来源于延时通道
		if(C_Road_ID_val >1){
			return FALSE;
		}
		return TRUE;
	}

	if(A_type_val==AC_U_GAP_SAMP_A_TYPE){		//来源于AC电压间隔
		if(C_Road_ID_val >MAX_AC_U_GAP_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==AC_I_GAP_SAMP_A_TYPE){		//来源于AC电流间隔
		if(C_Road_ID_val >MAX_AC_I_GAP_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==AC_U_SINGLE_SAMP_A_TYPE){		//来源于AC电压单独量
		if(C_Road_ID_val >MAX_AC_U_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==AC_I_SINGLE_SAMP_A_TYPE){		//来源于AC电流单独量
		if(C_Road_ID_val >MAX_AC_I_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==DC_U_SINGLE_SAMP_A_TYPE){		//来源于DC电压单独量
		if(C_Road_ID_val >MAX_DC_U_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
	if(A_type_val==DC_I_SINGLE_SAMP_A_TYPE){		//来源于DC电流单独量
		if(C_Road_ID_val >MAX_DC_I_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		return TRUE;
	}
#endif

    if (A_type_val == EQU_LOGIC_RESULT_A_TYPE)
    {  // 95 装置每组逻辑点
        if (C_Road_ID_val > MAX_ST_LOGIC_RESULT_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }
    if (A_type_val == EQU_LOGIC_ALL_RESULT_A_TYPE)
    {  // 96 装置合成逻辑点
        if (C_Road_ID_val > MAX_ST_LOGIC_RESULT_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

	if (A_type_val == EQU_COMMON_LOGIC_INF_A_TYPE)
	{	 // 100 装置普通逻辑点
        if (C_Road_ID_val > MAX_EQU_LOGIC_NUMBER)
        {
            return FALSE;
        }
        return TRUE;

	}

    if (A_type_val == EQU_ALM_INF_A_TYPE)
    {  // 100 装置告警信息
        if (C_Road_ID_val > MAX_ALARM_ITEM_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == GOOSESUB_ALM_INF_A_TYPE)
    {  // 101	GooseSub告警信息,现只支持1块主控接GooseSub
        if (C_Road_ID_val > PII_MAX_GOOSE_SUB_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }
#ifdef	FT3_SUB_FUNC_RUN
    if (A_type_val == FT3SUB_ALM_INF_A_TYPE)
    {  // 103	FT3Sub告警信息,
        if (C_Road_ID_val > FT3SUB_ALM_COUNT)
        {
            return FALSE;
        }
        return TRUE;
    }
#endif
    if (A_type_val == EQU_RUN_INF_A_TYPE)
    {  // 110 装置运行信息,现只支持1块主控
        if (C_Road_ID_val > MAX_EQU_RUN_INF_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == EQU_VER_CRC_A_TYPE)
    {  // 110 装置运行信息,现只支持1块主控
        if (C_Road_ID_val > MAX_EQU_VER_CRC_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

    if (A_type_val == OPTICAL_POWER_INF_A_TYPE)
    {  // 112 装置光功率,现只支持1块主控
        if (C_Road_ID_val > MAX_ETH_NETPORT_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

	if (A_type_val == TIME_MANAGE_INF_A_TYPE)
    {  // 115 对时管理
        if (C_Road_ID_val > MAX_TIME_MANAGE_NUMBER)
        {
            return FALSE;
        }
        return TRUE;
    }

	if(C_Road_ID_val==0xff)
	{
		return TRUE;
	}

    return FALSE;
}

// 检查D成员类型的正确性
// 返回：TRUE--正确，FALSE--出错
int8 check_D_member_ok(uint8 A_type_val, uint32 D_member_val)
{
    if (A_type_val == DI_SLOT_A_TYPE)
    {  // 开入插件
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        if (D_member_val == DOUBLE_YX_OPEN_D_MEMBER)
        {  // 用分位的端子定义双位置
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
    {  // 虚拟开入插件单点
        if (D_member_val == VAL_D_MEMBER)
        {
            return TRUE;
        }
        return FALSE;
    }
    if (A_type_val == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
    {  // 虚拟开入插件双点
        if (D_member_val == DOUBLE_YX_ALL_D_MEMBER)
        {
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == OP_SLOT_A_TYPE)
    {  // 跳合闸操作插件
        if (D_member_val == VAL_D_MEMBER)
        {
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == DO_SLOT_A_TYPE)
    {  // 开出插件
        if (D_member_val == DO_OUTPUT_D_MEMBER)
        {  // 控制DO输出
            return TRUE;
        }
        if (D_member_val == DO_RELAY_STATE_D_MEMBER)
        {  // DO继电器接点状态遥信
            return TRUE;
        }
        if (D_member_val == DO_LOGIC_STATE_D_MEMBER)
        {  // DO逻辑状态遥信
            return TRUE;
        }
        if (D_member_val == DO_GOOSESUB_STATE_D_MEMBER)
        {  // DO插件GooseSub状态遥信
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == VIRTUAL_DO_SLOT_RELAY_A_TYPE)
    {
        if (D_member_val == VIRTUAL_DO_GOOSEPUB_D_MEMBER)
        {
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == AI_SLOT_A_TYPE)
    {  // 直流插件
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

	if((A_type_val>=AD_SAMP_A_TYPE)&&(A_type_val<=DC_I_SINGLE_SAMP_A_TYPE))		//SVPub
	{
		if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
		if (D_member_val == VAL_REVERSE_D_MEMBER)
        {  // 数值反码
            return TRUE;
        }
		return FALSE;
	}


    if (A_type_val == EQU_LOGIC_RESULT_A_TYPE)
    {  // 95 装置逻辑点
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

	if (A_type_val == EQU_LOGIC_ALL_RESULT_A_TYPE)
    {  // 96 装置合成逻辑点
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

	if (A_type_val == EQU_COMMON_LOGIC_INF_A_TYPE)
	{	 // 97 装置普通逻辑点
        if (D_member_val == VAL_D_MEMBER)
        {
            return TRUE;
        }
        return FALSE;

	}

    if (A_type_val == EQU_ALM_INF_A_TYPE)
    {  // 100 装置告警信息
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == GOOSESUB_ALM_INF_A_TYPE)
    {  // GooseSub告警信息,现只支持1块主控接GooseSub
        if ((D_member_val >= GOOSESUB_A_NET_BREAK_D_MEMBER) && (D_member_val <= GOOSESUB_ALL_ALARM_D_MEMBER))
        {  // GooseSub告警
            return TRUE;
        }
        return FALSE;
    }
    if (A_type_val == FT3SUB_ALM_INF_A_TYPE)
    {  // FT3Sub告警信息,
        if (D_member_val == 1) 
        {  // GooseSub告警
            return TRUE;
        }
        return FALSE;
    }
	

    if (A_type_val == EQU_RUN_INF_A_TYPE)
    {  // 110 装置运行信息,现只支持1块主控
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == EQU_VER_CRC_A_TYPE)
    {  // 111 装置版本和CRC
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == OPTICAL_POWER_INF_A_TYPE)
    {  // 装置光功率,现只支持1块主控
        if ((D_member_val >= SEND_OPTICAL_POWER_VAL_D_MEMBER) && (D_member_val <= REC_OPTICAL_POWER_LO_ALM_D_MEMBER))
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == TIME_MANAGE_INF_A_TYPE)
    {  // 对时管理
        if (D_member_val == VAL_D_MEMBER)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

	if(D_member_val==0xff)
	{
		return TRUE;
	}
    return FALSE;
}

// 检查E数据类型的正确性
// 返回：TRUE--正确，FALSE--出错
int8 check_E_data_type_ok(uint8 A_type_val, uint32 E_data_type_val)
{
    if (A_type_val == DI_SLOT_A_TYPE)
    {  // 开入插件
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 遥信逻辑状态、单点位置
            return TRUE;
        }
        if (E_data_type_val == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
        {  // 遥信双点数据类型
            return TRUE;
        }
        if (E_data_type_val == TP_TIMESTAMP_E_DATA_TYPE)
        {  // 时间t
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
    {  // 虚拟开入插件单点
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {
            return TRUE;
        }
        return FALSE;
    }
    if (A_type_val == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
    {  // 虚拟开入插件双点
        if (E_data_type_val == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
        {
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == OP_SLOT_A_TYPE)
    {  // 跳合闸操作插件
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == DO_SLOT_A_TYPE)
    {  // 开出插件
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 遥信逻辑状态、单点位置
            return TRUE;
        }
        if (E_data_type_val == TP_DO_OUTPUT_E_DATA_TYPE)
        {  // 开出动作
            return TRUE;
        }
        if (E_data_type_val == TP_TIMESTAMP_E_DATA_TYPE)
        {  // 时间t
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == VIRTUAL_DO_SLOT_RELAY_A_TYPE)
    {
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 遥信逻辑状态、单点位置
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == AI_SLOT_A_TYPE)
    {  // 直流插件
        if (E_data_type_val == TP_FLOAT32_TYPE_E_DATA_TYPE)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

	if((A_type_val>=AD_SAMP_A_TYPE)&&(A_type_val<=DC_I_SINGLE_SAMP_A_TYPE))		//SVPub
	{
		if (E_data_type_val == TP_INT16_TYPE_E_DATA_TYPE)					//int16的数据类型
        {	
            return TRUE;
        }
		if (E_data_type_val == TP_INT32_TYPE_E_DATA_TYPE)					// int32的数据类型
        {  
            return TRUE;
        }
		if (E_data_type_val == TP_FLOAT32_TYPE_E_DATA_TYPE)					// 32位浮点数据类型
        {  
            return TRUE;
        }
		return FALSE;
	}


    if (A_type_val == EQU_LOGIC_RESULT_A_TYPE)
    {  // 95 装置逻辑点
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 数值
            return TRUE;
        }
        if (E_data_type_val == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
        {  // 遥信双点数据类型
            return TRUE;
        }
        if (E_data_type_val == TP_TIMESTAMP_E_DATA_TYPE)
        {  // 时间t
            return TRUE;
        }
        return FALSE;
    }

	if (A_type_val == EQU_LOGIC_ALL_RESULT_A_TYPE)
    {  // 96 装置合成逻辑点
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 数值
            return TRUE;
        }
        if (E_data_type_val == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
        {  // 遥信双点数据类型
            return TRUE;
        }
        if (E_data_type_val == TP_TIMESTAMP_E_DATA_TYPE)
        {  // 时间t
            return TRUE;
        }
        return FALSE;
    }

	if (A_type_val == EQU_COMMON_LOGIC_INF_A_TYPE)
    {  // 装置普通逻辑点信息
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == EQU_ALM_INF_A_TYPE)
    {  // 装置告警信息
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == GOOSESUB_ALM_INF_A_TYPE)
    {  // GooseSub告警信息,现只支持1块主控接GooseSub
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // GooseSub数据异常
            return TRUE;
        }
        return FALSE;
    }

   if (A_type_val == FT3SUB_ALM_INF_A_TYPE)
    {  // FT3Sub告警信息,
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // GooseSub数据异常
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == EQU_RUN_INF_A_TYPE)
    {  // 装置运行信息,现只支持1块主控
        if (E_data_type_val == TP_FLOAT32_TYPE_E_DATA_TYPE)
        {  // 浮点
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == EQU_VER_CRC_A_TYPE)
    {  // 111 装置版本和CRC
        if (E_data_type_val == TP_UINT32_TYPE_E_DATA_TYPE)
        {  // 无符号整数
            return TRUE;
        }
        if (E_data_type_val == TP_INT32_TYPE_E_DATA_TYPE)
        {  // 有符号整数
            return TRUE;
        }
        return FALSE;
    }

    if (A_type_val == OPTICAL_POWER_INF_A_TYPE)
    {  // 装置光功率,现只支持1块主控
        if (E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
        {  // 遥信逻辑状态、单点位置
            return TRUE;
        }
        if (E_data_type_val == TP_FLOAT32_TYPE_E_DATA_TYPE)
        {  // 浮点
            return TRUE;
        }
        return FALSE;
    }

	if (A_type_val == TIME_MANAGE_INF_A_TYPE)
    {  // 对时管理
         if ((E_data_type_val == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)||(E_data_type_val == TP_TIMESTAMP_E_DATA_TYPE))
        {  // 数值
            return TRUE;
        }
        return FALSE;
    }

	if(E_data_type_val==0xff)
	{
		return TRUE;
	}
    return FALSE;
}

int8 check_bType_TP_E_Data_type_ok(uint8 bType, uint32 TP_E_Data_type)
{
    if (bType == TP_E_Data_type)
    {  //"BOOLEAN"
        return TRUE;
    }
    if (bType == 1)
    {  // 如为"BOOLEAN"
        if (TP_E_Data_type == TP_DO_OUTPUT_E_DATA_TYPE)
        {
            return TRUE;
        }
    }

    return FALSE;
}

#ifdef MMI_SLOT_FUNC_RUN
// 检查面板灯的颜色
// 返回：TRUE--正确，FALSE--出错
int8 check_Led_Color_ok(uint32 Led_color_val)
{
    if (Led_color_val == LED_COLOR_NORMAL_RED)
    {  // 红灯常亮
        return TRUE;
    }
    if (Led_color_val == LED_COLOR_NORMAL_GREEN)
    {  // 绿灯常亮
        return TRUE;
    }
    if (Led_color_val == LED_COLOR_NORMAL_YELLOW)
    {  // 黄灯常亮
        return TRUE;
    }
    if (Led_color_val == LED_COLOR_TWINKLE_RED)
    {  // 红灯闪动
        return TRUE;
    }
    if (Led_color_val == LED_COLOR_TWINKLE_GREEN)
    {  // 绿灯闪动
        return TRUE;
    }
    if (Led_color_val == LED_COLOR_TWINKLE_YELLOW)
    {  // 黄灯闪动
        return TRUE;
    }

    return FALSE;
}
#endif

// 判断新收到的CNT是否满足要求
// report_cnt_new--新的CNT，report_cnt_old-旧的CNT
// 返回：TRUE--CNT递增 ，FALSE--不递增
int8 judge_can_cnt_add_uint16(uint16 report_cnt_new, uint16 report_cnt_old)
{
    if (report_cnt_new == 0)
    {  // 序号为0，则无条件接收
        return TRUE;
    }
    if (report_cnt_old == 0)
    {
        return TRUE;
    }
    if (report_cnt_new == report_cnt_old)
    {  // 重复报文
        return FALSE;
    }

    if ((report_cnt_new >= 0x8000) && (report_cnt_old >= 0x8000))
    {  // 没有翻转
        if (report_cnt_new > report_cnt_old)
        {
            return TRUE;
        }
        return FALSE;
    }
    if ((report_cnt_new <= 0x8000) && (report_cnt_old <= 0x8000))
    {
        if (report_cnt_new > report_cnt_old)
        {
            return TRUE;
        }
        return FALSE;
    }

    if ((report_cnt_new < 0x10) && (report_cnt_old > 0xFFF0))
    {  // CNT翻转
        return TRUE;
    }
    if ((report_cnt_new > 0x10) && (report_cnt_new < 0xFFF0))
    {
        if ((report_cnt_old > 0x10) && (report_cnt_old < 0xFFF0))
        {
            if (report_cnt_new > report_cnt_old)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}