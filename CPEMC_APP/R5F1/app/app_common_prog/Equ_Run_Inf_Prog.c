#include "must_all_include.h"
#include "math.h"

const int8 OpticalPower_Alm_Name[4][20] = {
    "send op high lim",
    "send op low lim",
    "rec op high lim",
    "rec op low lim",
};


#if	((defined	KAIPU_TEST_MODE)&&(defined AD_SAMP_FUNC_RUN))
SV_5V_JUDGE_VALUE_STRUCT	sv_5v_judge_value;
CPU_AD_SAMP_VALUE_STRUCT		cpu_AD_samp_Value;
#endif

analog_data_convert_t anolog_data_convert;
EQU_RUN_INF_DB_LIB_STRUCT Equ_Run_Inf_DB_Lib;

int8 Read_Each_OpticPower(uint32 Port_ID);
void Read_Other_Equ_inf(void);
void pii_Optical_WarnInf_Main(uint8 Alm_ID, uint8 Port_ID, uint8 Alm_sub_ID, uint8 alm_state, float32 OpticalPower_val);

void judge_5v_state_ok(void);

void init_Equ_Run_Inf_DB_lib_prog(void)
{
#if ((defined GOOSESUB_FUNC_RUN)||(defined GOOSEPUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN) ||(defined ETH_MONITOR_SV_PUB_FUNC_RUN))
    uint32                        temp_eth_port;
    uint32                        bit_map;
    uint8                         loop_i;
    EACH_OPTICAL_POWER_INF_STUCT *p_each_optical_power_inf;
#endif

#ifdef	GOOSESUB_FUNC_RUN
    tGooseSubCfg                 *p_GooseSub_cfg;
#endif


    memset(&Equ_Run_Inf_DB_Lib, 0, sizeof(Equ_Run_Inf_DB_Lib));

#if	((defined	KAIPU_TEST_MODE)&&(defined AD_SAMP_FUNC_RUN))
	init_sv_5v_judge_value();
#endif

#ifdef	GOOSEPUB_FUNC_RUN

    temp_eth_port =
        Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32;  // 从Bit0-A开始，1个网口占据2个bit，不包含内网
    // 根据GoosePub和GooseSub的光口使用情况，填写光口的配置标志 cfg_flag
    // 检查GoosePub的光口
    bit_map = 1;
    for (loop_i = 0; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {
        if ((temp_eth_port & bit_map) == bit_map)
        {
            p_each_optical_power_inf           = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][loop_i];
            p_each_optical_power_inf->cfg_flag = SWITCH_ON;
        }
        bit_map = bit_map * 4;
    }

#endif



#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN
    temp_eth_port =
        Equ_all_Setting.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32;  // 从Bit0-A开始，1个网口占据2个bit，不包含内网
    // 检查SVPub的光口
    bit_map = 1;
    for (loop_i = 0; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {
        if ((temp_eth_port & bit_map) == bit_map)
        {
            p_each_optical_power_inf           = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][loop_i];
            p_each_optical_power_inf->cfg_flag = SWITCH_ON;
        }
        bit_map = bit_map * 4;
    }	
#endif

#ifdef	GETH_SV_PUB_FUNC_RUN

//千兆网口发布
    temp_eth_port =
    Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32;  // 从Bit0-A开始，1个网口占据2个bit，不包含内网
    // 根据GethPub和GooseSub的光口使用情况，填写光口的配置标志 cfg_flag
    // 检查GethPub的光口
    bit_map = 1;
    for (loop_i = 0; loop_i < MAX_ETH_NETPORT_NUMBER; loop_i++)
    {
        if ((temp_eth_port & bit_map) == bit_map)
        {
            p_each_optical_power_inf           = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][loop_i];
            p_each_optical_power_inf->cfg_flag = SWITCH_ON;
        }
        bit_map = bit_map * 4;
    }

#endif

#ifdef	GOOSESUB_FUNC_RUN
    // 检查GooseSub的光口
    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_i];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.GcbVport_A != 0)
        {
            p_each_optical_power_inf           = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1];
            p_each_optical_power_inf->cfg_flag = SWITCH_ON;
        }
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {  // 双网
            if (p_GooseSub_cfg->Goosesub_net.GcbVport_B != 0)
            {
                p_each_optical_power_inf           = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][p_GooseSub_cfg->Goosesub_net.GcbVport_B - 1];
                p_each_optical_power_inf->cfg_flag = SWITCH_ON;
            }
        }
    }
#endif

}

int8 Read_OpticalPower_main_10s(void)
{
    uint32                        loop_road;
    uint32                        Loop_port;
    uint32                        loop_Item;
    uint32                        optical_alarm_flag;
    EACH_OPTICAL_POWER_INF_STUCT *p_each_optical_power_inf;

#ifndef WINNT
    get_analog_data(&anolog_data_convert);  // 读取光功率
#endif

    for (loop_road = 0; loop_road < MAX_ETH_NETPORT_NUMBER; loop_road++)
    {                                     // 读光功率
		if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_road].SFP_run_cfg!=SWITCH_ON){			//该模块没有投运，不读光功率
			continue;
		}
        Read_Each_OpticPower(loop_road);  // 为TRUE时，光功率告警状态发生变化
    }

    Read_Other_Equ_inf();  // 获的机箱温度、各电源的电压值

    // 判断光功率总告警
    optical_alarm_flag = 0;
    for (Loop_port = 0; Loop_port < MAX_ETH_NETPORT_NUMBER; Loop_port++)
    {
		if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[Loop_port].SFP_run_cfg!=SWITCH_ON){		//该光模块没有投运
			continue;
		}
        p_each_optical_power_inf = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][Loop_port];
        for (loop_Item = 0; loop_Item < 4; loop_Item++)
        {
            if (p_each_optical_power_inf->Optical_power_alm[loop_Item].Optical_power_alm_flag == SWITCH_ON)
            {
                optical_alarm_flag = SWITCH_ON;
                break;
            }
        }
    }

    // 填光功率总告警
    if (optical_alarm_flag == SWITCH_ON)
    {
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_OPTICALPOWER_ALM);
        DevAlmState[EQU_OPTICAL_POWER_ALL_ALM] = SWITCH_ON;
    }
    else
    {
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_OPTICALPOWER_ALM);
        DevAlmState[EQU_OPTICAL_POWER_ALL_ALM] = 0;
    }

    return TRUE;
}

// 读取一个端口的光功率
// 返回 TRUE--光功率告警状态有变化
int8 Read_Each_OpticPower(uint32 Port_ID)
{
    int8                          Ret_Val = 0;
    EACH_OPTICAL_POWER_INF_STUCT *p_each_optical_power_inf;
    float32                       temp_float32;

    Ret_Val = FALSE;
    // 读发送光功率
    p_each_optical_power_inf = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][Port_ID];
	if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[Port_ID].SFP_run_cfg!=SWITCH_ON)
    {  // 该光口没有投入
        p_each_optical_power_inf->send_optical_power_val = 0.0f;
        p_each_optical_power_inf->rec_optical_power_val  = 0.0f;
        return Ret_Val;
    }
    // chengenmin 2025-09-19
    // 假定函数调用前已经对Port_ID做了合法性检查
    if (Port_ID < AN_SFP_PWR_NUM_MC)
    {
        temp_float32 = anolog_data_convert.mc_sfp_avg_pwr[2 * Port_ID];
    }
    else{
        temp_float32 = anolog_data_convert.csa_sfp_avg_pwr[2 * (Port_ID - AN_SFP_PWR_NUM_MC)];
    // END  chengenmin 2025-09-19
    }

	if(temp_float32<-100.0f)
	{
		temp_float32 =-100.0f;
	}

    if (fabs(p_each_optical_power_inf->send_optical_power_val - temp_float32) > DELTA_100M_OPTICAL_VAL)
    {
        p_each_optical_power_inf->Send_OpticPowerChg     = SWITCH_ON;
        p_each_optical_power_inf->send_optical_power_val = temp_float32;
    }
    // 读接收光功率
    // chengenmin 2025-09-19
    // 假定函数调用前已经对Port_ID做了合法性检查
    if (Port_ID < AN_SFP_PWR_NUM_MC)
    {
        temp_float32 = anolog_data_convert.mc_sfp_avg_pwr[2 * Port_ID + 1];
    }
    else
    {
        temp_float32 = anolog_data_convert.csa_sfp_avg_pwr[2 * (Port_ID - AN_SFP_PWR_NUM_MC) + 1];
    }

	if(temp_float32<-100.0f)
	{
		temp_float32 =-100.0f;
	}
    // END  chengenmin 2025-09-19

    // temp_float32=anolog_data_convert.csa_sfp_avg_pwr[2*Port_ID +1];
    if (fabs(p_each_optical_power_inf->rec_optical_power_val - temp_float32) > DELTA_100M_OPTICAL_VAL)
    {
        p_each_optical_power_inf->Rec_OpticPowerChg     = SWITCH_ON;
        p_each_optical_power_inf->rec_optical_power_val = temp_float32;
    }

    if (task_time.start_time < 60)
    {  // 启机60秒内不判光功率告警
        return Ret_Val;
    }
    if ((p_each_optical_power_inf->Rec_OpticPowerChg != SWITCH_ON) && (p_each_optical_power_inf->Send_OpticPowerChg != SWITCH_ON))
    {  // 光功率没有变化
        return Ret_Val;
    }
    if (equ_func_define.OpticPower_Alm_flag != SWITCH_ON)
    {
        memset(p_each_optical_power_inf->Optical_power_alm, 0, sizeof(p_each_optical_power_inf->Optical_power_alm));
        return Ret_Val;
    }
    // 判断接收越上限
    if (p_each_optical_power_inf->rec_optical_power_val > OPTICAL_100M_REC_ALM_HI)
    {
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number++;
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number = 0;

        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number >=
            OPTICPOWROVER)  // 2次之后确认 现此函数10秒调一次，20秒才会报
        {
            p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number = OPTICPOWROVER;

            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag == 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag        = SWITCH_ON;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_REC_HI, 1, p_each_optical_power_inf->rec_optical_power_val);
            }
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_REC_LO, 0, p_each_optical_power_inf->rec_optical_power_val);
            }
        }
    }
    // 接收光功率越下限
    else if ((p_each_optical_power_inf->rec_optical_power_val < OPTICAL_100M_REC_ALM_LO) &&
             (p_each_optical_power_inf->rec_optical_power_val > OPTICAL_100M_REC_ALM_LO_LIMIT))
    {
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number++;
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number = 0;

        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number >= OPTICPOWROVER)
        {
            p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number = OPTICPOWROVER;
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag == 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag        = SWITCH_ON;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_REC_LO, 1, p_each_optical_power_inf->rec_optical_power_val);
            }

            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_REC_HI, 0, p_each_optical_power_inf->rec_optical_power_val);
            }
        }
    }
    else
    {
        if (p_each_optical_power_inf->rec_optical_power_val < OPTICAL_100M_REC_ALM_HI_RET)
        {  // 小于高返回值
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number > 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number--;
            }
        }
        if (p_each_optical_power_inf->rec_optical_power_val > OPTICAL_100M_REC_ALM_LO_RET)
        {
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number > 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number--;
            }
        }

        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_number == 0)
        {
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_REC_HI, 0, p_each_optical_power_inf->rec_optical_power_val);
            }
        }
        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_number == 0)
        {
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_REC_LO, 0, p_each_optical_power_inf->rec_optical_power_val);
            }
        }
    }

    // 判断发送光功率越限
    if (p_each_optical_power_inf->send_optical_power_val > OPTICAL_100M_SEND_ALM_HI)
    {
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number++;
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number = 0;

        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number >= OPTICPOWROVER)
        {
            p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number = OPTICPOWROVER;

            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag == 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag        = SWITCH_ON;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_SEND_HI, 1, p_each_optical_power_inf->send_optical_power_val);
            }
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_SEND_LO, 0, p_each_optical_power_inf->send_optical_power_val);
            }
        }
    }
    else if ((p_each_optical_power_inf->send_optical_power_val < OPTICAL_100M_SEND_ALM_LO) &&
             (p_each_optical_power_inf->send_optical_power_val > OPTICAL_100M_REC_ALM_LO_LIMIT))
    {
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number++;
        p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number = 0;

        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number >= OPTICPOWROVER)
        {
            p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number = OPTICPOWROVER;
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_SEND_HI, 0, p_each_optical_power_inf->send_optical_power_val);
            }
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag == 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag        = SWITCH_ON;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_SEND_LO, 1, p_each_optical_power_inf->send_optical_power_val);
            }
        }
    }
    else
    {
        if (p_each_optical_power_inf->send_optical_power_val > OPTICAL_100M_SEND_ALM_LO_RET)
        {  // 大于低限返回
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number > 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number--;
            }
        }

        if (p_each_optical_power_inf->send_optical_power_val < OPTICAL_100M_SEND_ALM_HI_RET)
        {  // 小于高限返回
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number > 0)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number--;
            }
        }

        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_number == 0)
        {
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_SEND_HI, 0, p_each_optical_power_inf->send_optical_power_val);
            }
        }
        if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_number == 0)
        {
            if (p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag == SWITCH_ON)
            {
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag        = 0;
                p_each_optical_power_inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_change_flag = SWITCH_ON;
                pii_Optical_WarnInf_Main(
                    EQU_OPTICAL_POWER_ALL_ALM, Port_ID + 1, OPTICAL_ALM_SEND_LO, 0, p_each_optical_power_inf->send_optical_power_val);
            }
        }
    }
    return Ret_Val;
}

// 填写光功率告警程序入口
void pii_Optical_WarnInf_Main(uint8 Alm_ID, uint8 Port_ID, uint8 Alm_sub_ID, uint8 alm_state, float32 OpticalPower_val)
{
    INPUT_ALM_REPORT_INF_STRUCT Alm_Report_inf;
    int8                        param[50];

    uint8 ret_val;

    Alm_Report_inf.Alm_ID        = Alm_ID;     // 告警序号
    Alm_Report_inf.Alm_new_state = alm_state;  // 告警状态

    ret_val = sprintf(&param[0], "端口_%d,%s,", Port_ID, &OpticalPower_Alm_Name[Alm_sub_ID][0]);

    ret_val += sprintf(&param[ret_val], "Value=%5.4f", OpticalPower_val);
    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
}

// #####################################################################################
//		读其它运行信息
// #####################################################################################

#if	((defined	KAIPU_TEST_MODE)&&(defined AD_SAMP_FUNC_RUN))
void init_sv_5v_judge_value(void)
{
	memset((char *)&sv_5v_judge_value ,0, sizeof(sv_5v_judge_value));
	sv_5v_judge_value.sv_5v_setting_ok_flag=SWITCH_ON;
	sv_5v_judge_value.sv_5v_setting_float=SETTING_5V_LOW;				//5V闭锁定值
	sv_5v_judge_value.sv_5v_setting_float_start=sv_5v_judge_value.sv_5v_setting_float+SETTING_5V_START_DELTA;

	sv_5v_judge_value.sv_5v_low_low_number_a =0;
	sv_5v_judge_value.sv_5v_low_low_number_b =0;
	sv_5v_judge_value.sv_5v_low_number_a =0;
	sv_5v_judge_value.sv_5v_low_number_b =0;
	sv_5v_judge_value.sv_5v_low_return_number=0;
	sv_5v_judge_value.voltage_low_flag=0;

	cpu_AD_samp_Value.value_5va=5.0f;		
	cpu_AD_samp_Value.value_5vb=5.0f;

}

//计算AD采集的5V电压
void cal_voltage_value(void)
{
EACH_TIME_SAMP_AD_DATA_LIB_STRUCT	*p_each_time_samp_AD_data_lib_src;
float32	temp_float32;

	p_each_time_samp_AD_data_lib_src =&all_SV_samp_src_lib.all_AD_samp_src_lib.AD_sv_lib_data[all_SV_samp_src_lib.all_AD_samp_src_lib.WrPtr];

	temp_float32=p_each_time_samp_AD_data_lib_src->SV_data[2][7].val;
	temp_float32 = (temp_float32 * 5.0f) /32767.0f;
	cpu_AD_samp_Value.value_5va=temp_float32;

	temp_float32=p_each_time_samp_AD_data_lib_src->SV_data[5][7].val;
	temp_float32 = (temp_float32 * 5.0f) /32767.0f;
	cpu_AD_samp_Value.value_5vb=temp_float32;

}

//获得5V电源电压状态
//TRUE--小于定值
//FLASE--5V正常
uint8 get_5v_state(void)
{
uint8 retVal;

	cal_voltage_value();							//计算AD采集的5V电压
	judge_5v_state_ok();					//判断5V是否正确

	retVal =FALSE;
	if(sv_5v_judge_value.sv_5v_setting_ok_flag!=SWITCH_ON){
		return retVal;		
	}
	if(sv_5v_judge_value.sv_5v_setting_float<3.5f) {
		return retVal;
	}
	if(sv_5v_judge_value.sv_5v_setting_float>6.0f) {
		return retVal;	
	}

	if(sv_5v_judge_value.voltage_low_flag==SWITCH_ON){
		retVal=TRUE;
		return retVal;
	}

	return retVal;

}


//判断5V是否正确
void judge_5v_state_ok(void)
{
uint8	ok_flag;


	ok_flag =TRUE;
	if(sv_5v_judge_value.sv_5v_setting_ok_flag!=SWITCH_ON){
		ok_flag =0;		
	}
	if(sv_5v_judge_value.sv_5v_setting_float<3.5f) {
		ok_flag =0;
	}
	if(sv_5v_judge_value.sv_5v_setting_float>6.0f) {
		ok_flag =0;	
	}

	if(ok_flag == 0){
		sv_5v_judge_value.sv_5v_low_low_number_a =0;
		sv_5v_judge_value.sv_5v_low_low_number_b =0;
		sv_5v_judge_value.sv_5v_low_number_a =0;
		sv_5v_judge_value.sv_5v_low_number_b =0;
		sv_5v_judge_value.sv_5v_low_return_number=0;
		sv_5v_judge_value.voltage_low_flag=0;
		return;
	}
	
	if(sv_5v_judge_value.voltage_low_flag!=SWITCH_ON)			// 没有越低限
	{
		if((cpu_AD_samp_Value.value_5va>sv_5v_judge_value.sv_5v_setting_float) &&((cpu_AD_samp_Value.value_5va<sv_5v_judge_value.sv_5v_setting_float_start))){
			sv_5v_judge_value.sv_5v_low_number_a++;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.mu_test_inf_5V_L++;		//5V L
		}
		if((cpu_AD_samp_Value.value_5vb>sv_5v_judge_value.sv_5v_setting_float) &&((cpu_AD_samp_Value.value_5vb<sv_5v_judge_value.sv_5v_setting_float_start))){
			sv_5v_judge_value.sv_5v_low_number_b++;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.mu_test_inf_5V_L++;		//5V L
		}

		if(cpu_AD_samp_Value.value_5va<sv_5v_judge_value.sv_5v_setting_float) {
			sv_5v_judge_value.sv_5v_low_number_a +=2;
			sv_5v_judge_value.sv_5v_low_low_number_a ++;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.mu_test_inf_5V_LL++;		//5V LL
		}

		if(cpu_AD_samp_Value.value_5vb<sv_5v_judge_value.sv_5v_setting_float){
			sv_5v_judge_value.sv_5v_low_number_b +=2;
			sv_5v_judge_value.sv_5v_low_low_number_b ++;
			tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.mu_test_inf_5V_LL++;		//5V LL
		}
		if((sv_5v_judge_value.sv_5v_low_number_a>=6)&&(sv_5v_judge_value.sv_5v_low_number_b>=6)){
			if((sv_5v_judge_value.sv_5v_low_low_number_a>=2) &&(sv_5v_judge_value.sv_5v_low_low_number_b>=2)){			
				sv_5v_judge_value.voltage_low_flag=SWITCH_ON;
			}
		}
		
		if(cpu_AD_samp_Value.value_5va>sv_5v_judge_value.sv_5v_setting_float){
			sv_5v_judge_value.sv_5v_low_low_number_a =0;
			sv_5v_judge_value.sv_5v_low_low_number_b =0;
		}

		if(cpu_AD_samp_Value.value_5vb>sv_5v_judge_value.sv_5v_setting_float){
			sv_5v_judge_value.sv_5v_low_low_number_a =0;
			sv_5v_judge_value.sv_5v_low_low_number_b =0;
		}

		if(cpu_AD_samp_Value.value_5va>sv_5v_judge_value.sv_5v_setting_float_start){
			sv_5v_judge_value.sv_5v_low_number_a =0;
			sv_5v_judge_value.sv_5v_low_number_b =0;
		}
		if(cpu_AD_samp_Value.value_5vb>sv_5v_judge_value.sv_5v_setting_float_start){
			sv_5v_judge_value.sv_5v_low_number_a =0;
			sv_5v_judge_value.sv_5v_low_number_b =0;
		}
	}
	else{
		if((cpu_AD_samp_Value.value_5va>sv_5v_judge_value.sv_5v_setting_float_start) &&(cpu_AD_samp_Value.value_5vb>sv_5v_judge_value.sv_5v_setting_float_start)){
			sv_5v_judge_value.sv_5v_low_return_number++;
		}
		else{
			sv_5v_judge_value.sv_5v_low_return_number=0;
		}

		if(sv_5v_judge_value.sv_5v_low_return_number>20){		//连续20次正常 则恢复
			sv_5v_judge_value.sv_5v_low_number_a =0;
			sv_5v_judge_value.sv_5v_low_number_b =0;
			sv_5v_judge_value.sv_5v_low_low_number_a =0;
			sv_5v_judge_value.sv_5v_low_low_number_b =0;
			sv_5v_judge_value.voltage_low_flag=0;
		}
	}
}
#endif

// 获的机箱温度、各电源的电压值
void Read_Other_Equ_inf(void)
{
    uint32  loop_road;
    float32 temp_float;
    float32 delat_setting_float;

    for (loop_road = 0; loop_road <= EQU_RUN_INF_18V_VAULE; loop_road++)
    {
        // 获的各通道的Goose发送变化阈值
        switch (loop_road)
        {
        case EQU_RUN_INF_5V_VALUE:
            delat_setting_float = VALUE_5V_VAL_EXEC_VLV;  // 主控CPU的5V值
            break;
        case EQU_RUN_INF_33V_VALUE:
            delat_setting_float = VALUE_33V_VAL_EXEC_VLV;  // 主控CPU的3.3V值
            break;
        case EQU_RUN_INF_25V_VAULE:
            delat_setting_float = VALUE_25V_VAL_EXEC_VLV;  // 主控CPU的2.5V值
            break;
        case EQU_RUN_INF_18V_VAULE:
            delat_setting_float = VALUE_18V_VAL_EXEC_VLV;  // 主控CPU的1.8V值
            break;
        default:
            return;
        }
        temp_float = anolog_data_convert.voltage_data[loop_road];

        if (fabs(temp_float - Equ_Run_Inf_DB_Lib.Equ_run_inf[loop_road].value) > delat_setting_float)
        {
            Equ_Run_Inf_DB_Lib.Equ_run_inf[loop_road].value_change_flag = SWITCH_ON;
            Equ_Run_Inf_DB_Lib.Equ_run_inf[loop_road].value             = temp_float;  // 置装置运行信息数据库
        }
    }
#ifdef DI_SLOT_FUNC_RUN
    // 填写24V值
    // chengenmin 2025-09-28
    if (task_time.start_time < 60)
    {
        temp_float = 24.0;
    }
    else
    {
        temp_float = 0.0;
        for (loop_road = 0; loop_road < MAX_DICPU_NUM; loop_road++)
        {
            if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_road].cfg_flag != SWITCH_ON)
            {  // 该插件没有投运
                continue;
            }
            // 判断DI插件断链
            if (all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_road].each_port_comm_inf.CommErr_Break_All != 0)		//断链不取该插件的24V
            {
                continue;
            }

            // delat_setting_float 当成临时变量使用
            delat_setting_float = ST_DIO_RT_data_lib.DI_Slot_Group[loop_road].Voltage_24V;  // 取DI1的24V电压值
            delat_setting_float = delat_setting_float / 5.0f;                           // 电压值放大5倍
            if (fabs(delat_setting_float - 24.0) < fabs(temp_float - 24.0))
            {
                temp_float = delat_setting_float;
            }
        }

		if((temp_float> 15.0f)&&(temp_float<21.0f))			//在16V~21V时 发送21V
		{
			temp_float =21.3f;
		}

        if (fabs(temp_float - Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_24V_VAULE].value) > VALUE_24V_VAL_EXEC_VLV)
        {
            Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_24V_VAULE].value_change_flag = SWITCH_ON;
            Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_24V_VAULE].value             = temp_float;  // 置装置运行信息数据库
        }
    }
#endif

    // 填写主控板温度值
    temp_float = anolog_data_convert.temperature;
    if (fabs(temp_float - Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_SLOT_TEMPERATURE_VALUE].value) > VALUE_TEMP_VAL_EXEC_VLV)
    {
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_SLOT_TEMPERATURE_VALUE].value_change_flag = SWITCH_ON;
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_SLOT_TEMPERATURE_VALUE].value             = temp_float;  // 置装置运行信息数据库
    }

// CPU的核温1
    temp_float = anolog_data_convert.cpu_temp[0];
    if (fabs(temp_float - Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE1_VALUE].value) > VALUE_TEMP_VAL_EXEC_VLV)
    {
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE1_VALUE].value_change_flag = SWITCH_ON;
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE1_VALUE].value             = temp_float;  // 置装置运行信息数据库
    }
	// CPU的核温2
    temp_float = anolog_data_convert.cpu_temp[1];
    if (fabs(temp_float - Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE2_VALUE].value) > VALUE_TEMP_VAL_EXEC_VLV)
    {
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE2_VALUE].value_change_flag = SWITCH_ON;
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_CORE_TEMPERATURE2_VALUE].value             = temp_float;  // 置装置运行信息数据库
    }

#ifndef WINNT
    cache_inv_com(&all_fpga_monitor_inf, sizeof(fpga_monitor_inf_t), CacheP_TYPE_ALL);
#endif
	// FPGA的核温
	temp_float=all_fpga_monitor_inf.fpga_anolog_monitor.fpga_XADC_temperature;
	temp_float = temp_float/100.0f;
	Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_FPGA_TEMPERATURE_VALUE].value=temp_float;
/*
    if (fabs(temp_float - Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_FPGA_TEMPERATURE_VALUE].value) > VALUE_TEMP_VAL_EXEC_VLV)
    {
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_FPGA_TEMPERATURE_VALUE].value_change_flag = SWITCH_ON;
        Equ_Run_Inf_DB_Lib.Equ_run_inf[EQU_RUN_INF_FPGA_TEMPERATURE_VALUE].value             = temp_float;  // 置装置运行信息数据库
    }
*/
}
