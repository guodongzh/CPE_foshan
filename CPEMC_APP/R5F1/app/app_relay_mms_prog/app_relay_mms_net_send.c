#include <stdio.h>
#include "../app_common_prog/must_all_include.h"

#ifdef RELAY_MMS_FUNC_RUN

RELAY_MMS_CFG_STRUCT     Relay_mms_cfg;      // MMS和控保发送点配置信息
RELAY_MMS_RUN_INF_STRUCT Relay_mms_run_inf;  // MMS和控保发送点运行信息

int8 input_Virtual_GooseSub_DI_cfg(void);
int8 input_Virtual_GoosePub_DO_cfg(void);

uint8 Relay_MMS_net_send_buff[MAX_RELAY_MMS_ETH_REPORT_LENGTH];  // 报文缓存区

void init_relay_mms_prog(void)
{
uint32 loop_road;

    memset(&Relay_mms_cfg, 0, sizeof(Relay_mms_cfg));
    memset(&Relay_mms_run_inf, 0, sizeof(Relay_mms_run_inf));
    //chengenmin 2026-02-28
    //解析ccd文件时已经做了检查
    //input_Virtual_GooseSub_DI_cfg();
    //input_Virtual_GoosePub_DO_cfg();
    Relay_mms_cfg.send_period[0] = 2;                                     // 2ms发送间隔
    Relay_mms_cfg.send_period[1] = 2;                                     // 2ms发送间隔
    Relay_mms_cfg.send_period[2] = SEND_RELAY_MMS_REPORT_HEART_TIME_1MS;  // 20秒发送间隔
    Relay_mms_cfg.send_period[3] = SEND_RELAY_MMS_REPORT_HEART_TIME_1MS;  // 20秒发送间隔

    //chengenmin 2025-12-25
    // 填虚拟遥信报文
    for (loop_road = 0; loop_road < MAX_GOOSE_SUB_NUMBER; loop_road++)
    {
        MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_road*8].val = SWITCH_ON;      //无效
        MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_road*8+2].val = SWITCH_ON;    //goose A网断链
        MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_road*8+3].val = SWITCH_ON;    //goose B网断链
    }
    //END chengenmin 2025-12-25
}

int8 input_Virtual_GooseSub_DI_cfg(void)
{
    char                                     s1[32];
    char                                     s2[32];
    char                                     s3[32];
    EACH_TYPE_RELAY_MMS_CFG_STRUCT          *p_each_type_relay_mms_cfg;
    EACH_RELAY_MMS_ROAD_INF_STRUCT          *p_each_Road_inf;
    CCD_SARRD_STRUCT                        *p_ccd_sAddr;
    EACH_VIRTUAL_DI_DO_ROAD_CFG_FLAG_STRUCT *p_Virtual_DI_boolean_Road_cfg;
    EACH_VIRTUAL_DI_DO_ROAD_CFG_FLAG_STRUCT *p_Virtual_DI_Dbpos_Road_cfg;
    uint32                                   loop_road;
    CCD_GOOSESUB_INF_STRUCT                 *p_GooseSub_inf;
    uint32                                   loop_GooseSub;
    uint32                                   loop_Do_number;
    CCD_GOOSESUB_DATA_INF_STRUCT            *p_GooseSub_data_inf;

    // 检查GooseSub
    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)
    {
        p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[loop_GooseSub];
        for (loop_road = 0; loop_road < p_GooseSub_inf->ChildCount; loop_road++)
        {
            for (loop_Do_number = 0; loop_Do_number < p_GooseSub_inf->Max_GooseSub_Max_Do_Number; loop_Do_number++)
            {
                p_GooseSub_data_inf = &p_GooseSub_inf->GooseSub_data_inf[loop_road][loop_Do_number];
                p_ccd_sAddr         = &p_GooseSub_data_inf->GooseSub_sAddr;
                if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
                {  // 虚拟单点遥信
                    if (p_ccd_sAddr->B_Slot_ID != 0)
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Bool Item=%d", loop_road + 1);
                        sprintf(s3, "B_Slot_ID!=1");
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    if (p_ccd_sAddr->C_Road_ID >= MAX_VIRTUAL_DI_NUM_IN_BORAD)
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Bool Item=%d", loop_road + 1);
                        sprintf(s3, "C_Road_ID>255");
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    if ((p_ccd_sAddr->E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)&&(p_ccd_sAddr->E_GoDataType !=TP_TIMESTAMP_E_DATA_TYPE))
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Bool Item=%d", loop_road + 1);
                        sprintf(s3, "E_GoDataType!=1");
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    p_Virtual_DI_boolean_Road_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Boolean_cfg[0].Virtual_DI_DO_Road[p_ccd_sAddr->C_Road_ID];
                    if (p_Virtual_DI_boolean_Road_cfg->ccd_cfg_flag == SWITCH_ON)
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Bool Item=%d", loop_road + 1);
                        sprintf(s3, "Road=%d Occupyed", p_ccd_sAddr->C_Road_ID + 1);
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    p_Virtual_DI_boolean_Road_cfg->ccd_cfg_flag = SWITCH_ON;
                }

                else if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
                {  // 虚拟双点遥信
                    if (p_ccd_sAddr->B_Slot_ID != 0)
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                        sprintf(s3, "B_Slot_ID!=1");
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    if (p_ccd_sAddr->C_Road_ID >= MAX_VIRTUAL_DI_NUM_IN_BORAD)
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                        sprintf(s3, "C_Road_ID>255");
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    if ((p_ccd_sAddr->E_GoDataType != TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)&&(p_ccd_sAddr->E_GoDataType !=TP_TIMESTAMP_E_DATA_TYPE))
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                        sprintf(s3, "E_GoDataType!=2");
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    p_Virtual_DI_Dbpos_Road_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Dbpos_cfg[0].Virtual_DI_DO_Road[p_ccd_sAddr->C_Road_ID];
                    if (p_Virtual_DI_Dbpos_Road_cfg->ccd_cfg_flag == SWITCH_ON)
                    {
                        sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                        sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                        sprintf(s3, "Road=%d Occupyed", p_ccd_sAddr->C_Road_ID);
                        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                        return FALSE;
                    }
                    p_Virtual_DI_Dbpos_Road_cfg->ccd_cfg_flag = SWITCH_ON;
                }
                else if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_AI_SLOT_A_TYPE)
               {
                    //do nothing
               }
                else
                {
                    sprintf(s1, "GooseSub_%d", loop_GooseSub + 1);
                    sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                    sprintf(s3, "A_Func=%d!=21,22", p_ccd_sAddr->A_Func_Slot_Type);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                    return FALSE;
                }
            }
        }
    }

    // 检查Relay_MMS_DI_Sub_inf
    p_each_type_relay_mms_cfg = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DI_Sub_inf;
    for (loop_road = 0; loop_road < p_each_type_relay_mms_cfg->cfg_number; loop_road++)
    {
        p_each_Road_inf = &p_each_type_relay_mms_cfg->Relay_mms_Road_inf[loop_road];
        if (p_each_Road_inf->Relay_mms_cfg != SWITCH_ON)
        {
            sprintf(s1, "Relay_DI_Sub_Cfg");
            sprintf(s2, "Bool Item=%d", loop_road + 1);
            sprintf(s3, "Not Cfg");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
        p_ccd_sAddr = &p_each_Road_inf->ccd_sAddr;
        if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
        {  // 虚拟单点遥信
            if (p_ccd_sAddr->B_Slot_ID != 0)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Bool Item=%d", loop_road + 1);
                sprintf(s3, "B_Slot_ID!=1");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->C_Road_ID >= MAX_VIRTUAL_DI_NUM_IN_BORAD)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Bool Item=%d", loop_road + 1);
                sprintf(s3, "C_Road_ID>255");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Bool Item=%d", loop_road + 1);
                sprintf(s3, "E_GoDataType!=1");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DI_boolean_Road_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Boolean_cfg[0].Virtual_DI_DO_Road[p_ccd_sAddr->C_Road_ID];
            if (p_Virtual_DI_boolean_Road_cfg->relay_mms_cfg_flag == SWITCH_ON)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Bool Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d Occupyed", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DI_boolean_Road_cfg->relay_mms_cfg_flag = SWITCH_ON;
            if (p_Virtual_DI_boolean_Road_cfg->ccd_cfg_flag != SWITCH_ON)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Bool Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d ccd no cfg", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
        }

        else if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
        {  // 虚拟双点遥信
            if (p_ccd_sAddr->B_Slot_ID != 0)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                sprintf(s3, "B_Slot_ID!=1");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->C_Road_ID >= MAX_VIRTUAL_DI_NUM_IN_BORAD)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                sprintf(s3, "C_Road_ID>255");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->E_GoDataType != TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                sprintf(s3, "E_GoDataType!=2");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DI_Dbpos_Road_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Dbpos_cfg[0].Virtual_DI_DO_Road[p_ccd_sAddr->C_Road_ID];
            if (p_Virtual_DI_Dbpos_Road_cfg->relay_mms_cfg_flag == SWITCH_ON)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d Occupyed", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DI_Dbpos_Road_cfg->relay_mms_cfg_flag = SWITCH_ON;
            if (p_Virtual_DI_Dbpos_Road_cfg->ccd_cfg_flag != SWITCH_ON)
            {
                sprintf(s1, "Relay_DI_Sub_Cfg");
                sprintf(s2, "Dbpos Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d ccd no cfg", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
        }
        else
        {
            sprintf(s1, "Relay_DI_Sub_Cfg");
            sprintf(s2, "Item=%d", loop_road + 1);
            sprintf(s3, "A_Func=%d!=21,22", p_ccd_sAddr->A_Func_Slot_Type);
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }

    return TRUE;
}

int8 input_Virtual_GoosePub_DO_cfg(void)
{
    char                                     s1[32];
    char                                     s2[32];
    char                                     s3[32];
    EACH_TYPE_RELAY_MMS_CFG_STRUCT          *p_each_type_relay_mms_cfg;
    EACH_RELAY_MMS_ROAD_INF_STRUCT          *p_each_Road_inf;
    CCD_SARRD_STRUCT                        *p_ccd_sAddr;
    EACH_VIRTUAL_DI_DO_ROAD_CFG_FLAG_STRUCT *p_Virtual_DO_Road_cfg;
    CCD_GOOSEPUB_INF_STRUCT                 *p_GoosePub_inf;
    uint32                                   loop_road;
    uint32                                   loop_GoosePub;
    CCD_GOOSEPUB_DATA_INF_STRUCT            *p_ccd_GoosePub_data_inf;

    // 检查Relay_MMS_DO_Pub_inf
    p_each_type_relay_mms_cfg = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DO_Pub_inf;
    for (loop_road = 0; loop_road < p_each_type_relay_mms_cfg->cfg_number; loop_road++)
    {
        p_each_Road_inf = &p_each_type_relay_mms_cfg->Relay_mms_Road_inf[loop_road];
        if (p_each_Road_inf->Relay_mms_cfg != SWITCH_ON)
        {
            sprintf(s1, "Relay_DO_Pub_Cfg");
            sprintf(s2, "Item=%d", loop_road + 1);
            sprintf(s3, "Not Cfg");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
        p_ccd_sAddr = &p_each_Road_inf->ccd_sAddr;
        if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DO_SLOT_RELAY_A_TYPE)
        {  // 虚拟开出插件
            if (p_ccd_sAddr->B_Slot_ID != 0)
            {
                sprintf(s1, "Relay_DO_Pub_Cfg");
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "B_Slot_ID!=1");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->C_Road_ID >= MAX_VIRTUAL_DO_NUM_IN_BORAD)
            {
                sprintf(s1, "Relay_DO_Pub_Cfg");
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "C_Road_ID>255");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
            {
                sprintf(s1, "Relay_DO_Pub_Cfg");
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "E_GoDataType!=1");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DO_Road_cfg = &Relay_mms_cfg.Virtual_GoosePub_DO_Slot_cfg[0].Virtual_DI_DO_Road[p_ccd_sAddr->C_Road_ID];
            if (p_Virtual_DO_Road_cfg->relay_mms_cfg_flag == SWITCH_ON)
            {
                sprintf(s1, "Relay_DO_Pub_Cfg");
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d Occupyed", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DO_Road_cfg->relay_mms_cfg_flag = SWITCH_ON;
        }
        else
        {
            sprintf(s1, "Relay_DO_Pub_Cfg");
            sprintf(s2, "Item=%d", loop_road + 1);
            sprintf(s3, "A_Func=%d!=33", p_ccd_sAddr->A_Func_Slot_Type);
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }

    // 检查GoosePub
    for (loop_GoosePub = 0; loop_GoosePub < all_ccd_GoosePub_inf.GoosePub_number; loop_GoosePub++)
    {
        p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[loop_GoosePub];
        for (loop_road = 0; loop_road < p_GoosePub_inf->ChildCount; loop_road++)
        {
            p_ccd_GoosePub_data_inf = &p_GoosePub_inf->GoosePub_data_inf[loop_road];
            p_ccd_sAddr             = &p_ccd_GoosePub_data_inf->GoosePub_sAddr;
            if (p_ccd_sAddr->A_Func_Slot_Type != VIRTUAL_DO_SLOT_RELAY_A_TYPE)
            {  // 虚拟单点开出
                sprintf(s1, "GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "A_Func=%d!=33", p_ccd_sAddr->A_Func_Slot_Type);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->B_Slot_ID != 0)
            {
                sprintf(s1, "GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "B_Slot_ID!=1");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->C_Road_ID >= MAX_VIRTUAL_DO_NUM_IN_BORAD)
            {
                sprintf(s1, "GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "C_Road_ID>255");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            if (p_ccd_sAddr->E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
            {
                sprintf(s1, "GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "E_GoDataType!=1");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }

            p_Virtual_DO_Road_cfg = &Relay_mms_cfg.Virtual_GoosePub_DO_Slot_cfg[0].Virtual_DI_DO_Road[p_ccd_sAddr->C_Road_ID];
            if (p_Virtual_DO_Road_cfg->ccd_cfg_flag == SWITCH_ON)
            {
                sprintf(s1, "GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d Occupyed", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_Virtual_DO_Road_cfg->ccd_cfg_flag = SWITCH_ON;
            if (p_Virtual_DO_Road_cfg->relay_mms_cfg_flag != SWITCH_ON)
            {  // 控保没有配置
                sprintf(s1, "GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "Item=%d", loop_road + 1);
                sprintf(s3, "Road=%d Relay no cfg", p_ccd_sAddr->C_Road_ID);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }

            p_Virtual_DO_Road_cfg->ccd_cfg_flag = SWITCH_ON;
        }
    }

    return TRUE;
}

// ##############################################################################################
//		发送给控保和MMS以太网报文程序区
// ###############################################################################################
// 发送给报文遥信信息
// state_change_flag--状态变化标志
// p_buff--报文缓存区
// p_report_len-返回报文长度
// 返回：FALSE--报文出错
int8 send_Relay_Sub_DI_prog_1ms_int(uint32 state_change_flag, uint8 *p_buff, uint32 *p_report_len)
{
    static uint16                       first_run_flag = SWITCH_ON;  // 第一次运行标志
    static uint16                       Sq_Num         = 0;
    static uint16                       St_Num         = 0;
    uint8                              *p_buff_uint8;
    uint32                              loop_road;
    CCD_SARRD_STRUCT                   *p_ccd_sAddr;  // 短地址
    EACH_TYPE_RELAY_MMS_CFG_STRUCT     *p_Relay_MMS_DI_Sub;
    uint8                               state_uint8;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;

    //chengenmin 2026-02-27
    uint8                              *p_buff_ChCount;        //实际通道数偏移量
    uint8                              cntDbPos         =0;    //双点数量

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;

    p_Relay_MMS_DI_Sub = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DI_Sub_inf;
    if (p_Relay_MMS_DI_Sub->cfg_flag != SWITCH_ON)
    {
        p_each_comm_state_monitor_inf->send_socket_err_number++;
        p_each_comm_state_monitor_inf->send_err_locate = 20;
        return FALSE;
    }

    p_buff_uint8 = p_buff;

    *p_buff_uint8 = 0x01;  // 区域个数
    p_buff_uint8++;

    *p_buff_uint8 = 0x00;  // 备用
    p_buff_uint8++;
    *p_buff_uint8 = 0x00;  // 备用
    p_buff_uint8++;
    *p_buff_uint8 = 0x00;  // 备用
    p_buff_uint8++;

    //遥信量区域
    *p_buff_uint8 = 0x91;  // 类型
    p_buff_uint8++;

    //chengenmin 2025-12-25
    *p_buff_uint8 = (all_ccd_GooseSub_inf.GooseSub_number*8) & 0xff;  // 虚拟通道个数低
    p_buff_uint8++;
    *p_buff_uint8 = ((all_ccd_GooseSub_inf.GooseSub_number*8) >> 8) & 0xff;  // 虚拟通道个数高
    p_buff_uint8++;

    p_buff_ChCount = p_buff_uint8;   //chengenmin 2026-02-27

    *p_buff_uint8 = p_Relay_MMS_DI_Sub->cfg_number & 0xff;  // 总通道个数低
    p_buff_uint8++;
    *p_buff_uint8 = (p_Relay_MMS_DI_Sub->cfg_number >> 8) & 0xff;  // 总通道个数高
    p_buff_uint8++;

    //chengenmin 2025-12-25
    // 填虚拟遥信报文
    for (loop_road = 0; loop_road < all_ccd_GooseSub_inf.GooseSub_number*8; loop_road++)
    {
        state_uint8 = MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_road].val;
        if (state_uint8 == SWITCH_ON)
        {
            state_uint8 = 2;
        }
        else
        {
            state_uint8 = 1;
        }
        *p_buff_uint8 = state_uint8;
        p_buff_uint8++;
    }
    //END chengenmin 2025-12-25

    // 填遥信报文
    for (loop_road = 0; loop_road < p_Relay_MMS_DI_Sub->cfg_number; loop_road++)
    {
        if (p_Relay_MMS_DI_Sub->Relay_mms_Road_inf[loop_road].Relay_mms_cfg != SWITCH_ON)
        {
            continue;
        }
        p_ccd_sAddr = &p_Relay_MMS_DI_Sub->Relay_mms_Road_inf[loop_road].ccd_sAddr;
        if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
        {
            state_uint8 = MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][MAX_GOOSE_SUB_NUMBER*8 + p_ccd_sAddr->C_Road_ID].val;
            if (state_uint8 == SWITCH_ON)
            {
                state_uint8 = 2;
            }
            else
            {
                state_uint8 = 1;
            }
            *p_buff_uint8 = state_uint8;
            p_buff_uint8++;
        }
        //chengenmin 2026-02-27
        //else if (p_ccd_sAddr->A_Func_Slot_Type != VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
        else if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
        {

            state_uint8 = MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][MAX_GOOSE_SUB_NUMBER*8 + p_ccd_sAddr->C_Road_ID].val;
            /*
             state_uint8 |= ST_RT_DI_QUILITY_DBPOS;  // 双位置
            *p_buff_uint8 = state_uint8;
            p_buff_uint8++;
             */
            if (state_uint8 == SWITCH_ON)
            {
                state_uint8 = 2;
            }
            else
            {
                state_uint8 = 1;
            }
            *p_buff_uint8 = state_uint8;
            p_buff_uint8++;

            state_uint8 = MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][MAX_GOOSE_SUB_NUMBER*8 + p_ccd_sAddr->C_Road_ID+1].val;
            if (state_uint8 == SWITCH_ON)
            {
                state_uint8 = 2;
            }
            else
            {
                state_uint8 = 1;
            }
            *p_buff_uint8 = state_uint8;
            p_buff_uint8++;

            cntDbPos++;    //chengenmin 2026-02-27
        }
        else
        {
            p_each_comm_state_monitor_inf->send_socket_err_number++;
            p_each_comm_state_monitor_inf->send_err_locate = 21;
            return FALSE;
        }
    }
    //chengenmin 2026-02-27
    //重写实际通道数
    p_buff_ChCount[0] = (p_Relay_MMS_DI_Sub->cfg_number + cntDbPos) & 0xff;  // 总通道个数低
    p_buff_ChCount[1] = ((p_Relay_MMS_DI_Sub->cfg_number + cntDbPos) >> 8) & 0xff;  // 总通道个数高


    *p_report_len                                   = p_buff_uint8 - p_buff;
    p_each_comm_state_monitor_inf->not_send_time_1s = 0;
    return TRUE;
}

// state_change_flag--状态变化标志
// p_buff--报文缓存区
// p_report_len-返回报文长度
// 返回：FALSE--报文出错
uint8 send_Relay_Sub_Analog_prog_1ms_int(uint8 *p_buff, uint32 *p_report_len)
{
    uint8                              *p_buff_uint8;
    uint32                              loop_road;
 //   CCD_SARRD_STRUCT                   *p_ccd_sAddr;  // 短地址
    EACH_TYPE_RELAY_MMS_CFG_STRUCT     *p_Relay_MMS_Analog_Data;
    MMS_LIB_FLOAT_STRUCT                *p_each_optical_power_inf;
    float32                             temp_float32;
    uint32                             *p_uint32;
    uint32                              temp_uint32;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;

    p_Relay_MMS_Analog_Data = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_Analog_Sub_inf;
    if (p_Relay_MMS_Analog_Data->cfg_flag != SWITCH_ON)
    {
        p_each_comm_state_monitor_inf->send_socket_err_number++;
        p_each_comm_state_monitor_inf->send_err_locate = 10;
        return FALSE;
    }

    p_buff_uint8 = p_buff;

    *p_buff_uint8 = 0x01;  // 区域个数
    p_buff_uint8++;

    *p_buff_uint8 = 0x00;  // 备用
    p_buff_uint8++;
    *p_buff_uint8 = 0x00;  // 备用
    p_buff_uint8++;
    *p_buff_uint8 = 0x00;  // 备用
    p_buff_uint8++;

    //遥测量区域
    *p_buff_uint8 = 0xA2;  // 类型
    p_buff_uint8++;

    *p_buff_uint8 = p_Relay_MMS_Analog_Data->cfg_number & 0xff;  // 总通道个数低
    p_buff_uint8++;
    *p_buff_uint8 = (p_Relay_MMS_Analog_Data->cfg_number >> 8) & 0xff;  // 总通道个数高
    p_buff_uint8++;

    // 填写模拟量
    for (loop_road = 0; loop_road < p_Relay_MMS_Analog_Data->cfg_number; loop_road++)
    {
        if (p_Relay_MMS_Analog_Data->Relay_mms_Road_inf[loop_road].Relay_mms_cfg != SWITCH_ON)
        {
            continue;
        }

        p_each_optical_power_inf = &MMS_RT_data_lib.Virtual_GooseSub_AI_Value[0][loop_road];

        temp_float32 = p_each_optical_power_inf->val;

        p_uint32    = (uint32 *)&temp_float32;
        temp_uint32 = *p_uint32;
        // 填写模拟量数值
        *p_buff_uint8 = temp_uint32 & 0xff;  // 低位
        p_buff_uint8++;
        *p_buff_uint8 = (temp_uint32 >> 8) & 0xff;
        p_buff_uint8++;
        *p_buff_uint8 = (temp_uint32 >> 16) & 0xff;
        p_buff_uint8++;
        *p_buff_uint8 = (temp_uint32 >> 24) & 0xff;  // 高位
        p_buff_uint8++;

        /*
        p_ccd_sAddr = &p_Relay_MMS_Analog_Data->Relay_mms_Road_inf[loop_road].ccd_sAddr;  // 取发送短地址

        if (p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_OPTICAL_POWER_INF_A_TYPE || p_ccd_sAddr->A_Func_Slot_Type == VIRTUAL_AI_SLOT_A_TYPE)
        {
            //p_each_optical_power_inf = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][p_ccd_sAddr->C_Road_ID];
            p_each_optical_power_inf = &MMS_RT_data_lib.Virtual_GooseSub_AI_Value[0][p_ccd_sAddr->C_Road_ID];
            if (p_ccd_sAddr->D_member_ID == SEND_OPTICAL_POWER_VAL_D_MEMBER || p_ccd_sAddr->D_member_ID == SEND_OPTICAL_POWER_VAL_D_MEMBER)
            {
                temp_float32 = p_each_optical_power_inf->val;
            }
            else
            {
                p_each_comm_state_monitor_inf->send_socket_err_number++;
                p_each_comm_state_monitor_inf->send_err_locate = 11;
                return FALSE;
            }
            p_uint32    = (uint32 *)&temp_float32;
            temp_uint32 = *p_uint32;
            // 填写模拟量数值
            *p_buff_uint8 = temp_uint32 & 0xff;  // 低位
            p_buff_uint8++;
            *p_buff_uint8 = (temp_uint32 >> 8) & 0xff;
            p_buff_uint8++;
            *p_buff_uint8 = (temp_uint32 >> 16) & 0xff;
            p_buff_uint8++;
            *p_buff_uint8 = (temp_uint32 >> 24) & 0xff;  // 高位
            p_buff_uint8++;
        }

        else if (p_ccd_sAddr->A_Func_Slot_Type == EQU_RUN_INF_A_TYPE)
        {  // 装置运行信息
            temp_float32 = Equ_Run_Inf_DB_Lib.Equ_run_inf[p_ccd_sAddr->C_Road_ID].value;
            p_uint32     = (uint32 *)&temp_float32;
            temp_uint32  = *p_uint32;
            // 填写模拟量数值
            *p_buff_uint8 = temp_uint32 & 0xff;  // 低位
            p_buff_uint8++;
            *p_buff_uint8 = (temp_uint32 >> 8) & 0xff;
            p_buff_uint8++;
            *p_buff_uint8 = (temp_uint32 >> 16) & 0xff;
            p_buff_uint8++;
            *p_buff_uint8 = (temp_uint32 >> 24) & 0xff;  // 高位
            p_buff_uint8++;
        }

        else
        {
            p_each_comm_state_monitor_inf->send_socket_err_number++;
            p_each_comm_state_monitor_inf->send_err_locate = 12;
            return FALSE;
        }
        */
    }
    *p_report_len                                   = p_buff_uint8 - p_buff;
    p_each_comm_state_monitor_inf->not_send_time_1s = 0;
    return TRUE;
}

// 向控保和mms发送以太网报文主程序
int8 send_2_relay_mms_net_main_1ms_int(void)
{
    static uint16                       first_run_flag = SWITCH_ON;  // 第一次运行标志
    static uint16                       Sq_Num         = 0;
    static uint16                       St_Num         = 0;
    static uint32                       Cnt_Num        = 0;

    uint32                              report_len = 0;
    uint8                              *p_msg;
    uint32                              loop_i;
    EACH_TYPE_RELAY_MMS_CFG_STRUCT     *p_Relay_mms_cfg;
    uint8                               report_code;
    uint32                              temp_uint32;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    ENET_SEND_PORT_DEF_STRUCT           enet_send_port_def;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;
    Relay_mms_run_inf.send_Relay_mms_DI_Sub_time_1ms++;
    Relay_mms_run_inf.send_Relay_mms_Analog_Sub_time_1ms++;

    for (loop_i = 0; loop_i < MAX_RELAY_MMS_CPU_NUMBER; loop_i++)
    {
        Relay_mms_run_inf.DO_StNum_idle_1ms[loop_i]++;
        if (Relay_mms_run_inf.DO_StNum_idle_1ms[loop_i] > 1000)
        {
            Relay_mms_run_inf.DO_StNum_idle_1ms[loop_i] = 1000;
        }
    }

    p_msg = &Relay_MMS_net_send_buff[16];  // Data数据指针
    if (Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag == SWITCH_ON)
    {
        if (send_Relay_Sub_DI_prog_1ms_int(SWITCH_ON, p_msg, &report_len) == FALSE)
        {
            return FALSE;
        }
        Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag = 0;
        Relay_mms_run_inf.send_Relay_mms_DI_Sub_time_1ms    = 0;
        Relay_mms_run_inf.send_DI_period_time_ID            = 0;
        p_Relay_mms_cfg                                     = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DI_Sub_inf;
        report_code                                         = SELF_2_RELAY_MMS_ALL_YAOXIN_STATE_CMD;
        p_each_comm_state_monitor_inf->send_state_change_number++;
    }
    else if (Relay_mms_run_inf.change_send_Relay_mms_Analog_Sub_flag == SWITCH_ON)
    {
        if (send_Relay_Sub_Analog_prog_1ms_int(p_msg, &report_len) == FALSE)
        {
            return FALSE;
        }
        Relay_mms_run_inf.change_send_Relay_mms_Analog_Sub_flag = 0;
        p_Relay_mms_cfg                                         = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_Analog_Sub_inf;
        report_code                                             = SELF_2_RELAY_MMS_ALL_ANALOG_CMD;
        p_each_comm_state_monitor_inf->send_state_change_number++;
    }
    else if (Relay_mms_run_inf.send_Relay_mms_DI_Sub_time_1ms >=
             Relay_mms_cfg.send_period[Relay_mms_run_inf.send_DI_period_time_ID & MAX_MMS_SEND_PERIOD])
    {
        if (send_Relay_Sub_DI_prog_1ms_int(0, p_msg, &report_len) == FALSE)
        {
            return FALSE;
        }
        Relay_mms_run_inf.send_Relay_mms_DI_Sub_time_1ms = 0;
        Relay_mms_run_inf.send_DI_period_time_ID++;
        if (Relay_mms_run_inf.send_DI_period_time_ID >= MAX_MMS_SEND_PERIOD)
        {
            Relay_mms_run_inf.send_DI_period_time_ID = MAX_MMS_SEND_PERIOD;
        }
        p_Relay_mms_cfg = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DI_Sub_inf;
        report_code     = SELF_2_RELAY_MMS_ALL_YAOXIN_STATE_CMD;
    }
    else if (Relay_mms_run_inf.send_Relay_mms_Analog_Sub_time_1ms >= SEND_RELAY_MMS_REPORT_HEART_TIME_1MS)
    {
        if (send_Relay_Sub_Analog_prog_1ms_int(p_msg, &report_len) == FALSE)
        {
            return FALSE;
        }
        Relay_mms_run_inf.send_Relay_mms_Analog_Sub_time_1ms = 0;
        p_Relay_mms_cfg                                      = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_Analog_Sub_inf;
        report_code                                          = SELF_2_RELAY_MMS_ALL_ANALOG_CMD;
    }
    else
    {  // 没有发送报文返回
        return FALSE;
    }
    // 填写报文头

    temp_uint32 = ((report_len + 3) / 4) * 4;  // 4字节对齐
    for (loop_i = 16 + report_len; loop_i < 16 + temp_uint32; loop_i++)
    {
        Relay_MMS_net_send_buff[loop_i] = 0;  // 没有填写的地方补0，保证4字节对齐
    }

    if (first_run_flag == SWITCH_ON)
   {
       Sq_Num++;
       St_Num++;
       first_run_flag = 0;
   }
   if (Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag == SWITCH_ON)
   {
       Sq_Num = 0;
       St_Num++;
   }

    //temp_uint32 = temp_uint32 + 6 + 4;  // 不包含长度本身
    // 填报文总长度
    Relay_MMS_net_send_buff[0] = 0x05;         // head
    Relay_MMS_net_send_buff[1] = 0x64;         // head
    Relay_MMS_net_send_buff[2] = (temp_uint32 + 16) & 0xFF;               //len
    Relay_MMS_net_send_buff[3] = ((temp_uint32 + 16) >>8) & 0xFF;         //len

    Relay_MMS_net_send_buff[4] = report_code;           // Frame Type
    Relay_MMS_net_send_buff[5] = 0x00;                  // delay time in us
    Relay_MMS_net_send_buff[6] = 0x00;                  // delay time in us

    Relay_MMS_net_send_buff[7] = St_Num & 0xff;         // StNum低
    Relay_MMS_net_send_buff[8] = (St_Num >> 8) & 0xff;  // StNum高
    Relay_MMS_net_send_buff[9] = Sq_Num & 0xff;         // SqNum低
    Relay_MMS_net_send_buff[10] = (Sq_Num >> 8) & 0xff;  // SqNum高

    Cnt_Num++;
    Relay_MMS_net_send_buff[11] = (Cnt_Num) & 0xff;
    Relay_MMS_net_send_buff[12] = (Cnt_Num >> 8) & 0xff;
    Relay_MMS_net_send_buff[13] = (Cnt_Num >> 16) & 0xff;
    Relay_MMS_net_send_buff[14] = (Cnt_Num >> 24) & 0xff;

    Relay_MMS_net_send_buff[15] = 0x00;


    // 计算校验和
    report_len                              = (temp_uint32 + 16) / 4;
    temp_uint32                             = sys_CalcCheckSum_32((uint32 *)&Relay_MMS_net_send_buff[0], report_len);
    report_len                              = report_len * 4;
    Relay_MMS_net_send_buff[report_len]     = temp_uint32 & 0xff;  // 校验和低
    Relay_MMS_net_send_buff[report_len + 1] = (temp_uint32 >> 8) & 0xff;
    Relay_MMS_net_send_buff[report_len + 2] = (temp_uint32 >> 16) & 0xff;
    Relay_MMS_net_send_buff[report_len + 3] = (temp_uint32 >> 24) & 0xff;

    report_len = report_len + 4;

    memset(&enet_send_port_def, 0, sizeof(enet_send_port_def));
    enet_send_port_def.enet_send_Port_type = INSIDE_HECTO_METH_TYPE;  // 发送以太网类型，内网0x41，外网0x02
    enet_send_port_def.nEthMask[0]         = 1;                 // 发送网口号，按Bit定义
    statistics_eth_send_number(&enet_send_port_def);
    sendto_raw_socket(0,                              // 发送优先级
                      ETH_SEND_RELAY_MMS_SOCKET_ID,    // Socket序号，填写到队列
                      &Relay_MMS_net_send_buff[0],    // 报文类型后面的内容
                      report_len,                     // 报文长度
                      0,                              // 发送标志
                      enet_send_port_def,             // 发送的端口
                      &p_Relay_mms_cfg->Mac_addr[0],  // 目的MAC地址
                      //htons_86(ETHTYPE_RELAY_MMS),    // 报文类型
                      ETHTYPE_RELAY_MMS,    // 报文类型                       chengenmin 2026-01-04
                      0);                             // VLAN

    p_each_comm_state_monitor_inf->send_socket_ok_number++;
    return TRUE;
}

#endif
