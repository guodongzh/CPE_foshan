#include "../app_common_prog/must_all_include.h"

#ifdef GOOSESUB_FUNC_RUN

ALL_CCD_GOOSESUB_INF_STRUCT all_ccd_GooseSub_inf;

void init_GooseSub_param_prog(void)
{
    uint32 loop_i;
    memset((char *)&pii_gooseSub, 0, sizeof(pii_gooseSub));
    memset((char *)&GooseSub_testunsame, 0, sizeof(GooseSub_testunsame));
    memset((char *)&all_rt_GooseSub_data_lib, 0, sizeof(all_rt_GooseSub_data_lib));
    memset((char *)&all_rt_GooseSub_data_lib_param_bak, 0, sizeof(all_rt_GooseSub_data_lib_param_bak));
    memset((char *)&goosesub_double_net, 0, sizeof(goosesub_double_net));
    memset((char *)&gooseSub_stsq, 0, sizeof(gooseSub_stsq));
    memset((char *)&all_ccd_GooseSub_inf, 0, sizeof(all_ccd_GooseSub_inf));
    memset((char *)&GooseSub_Storm, 0, sizeof(GooseSub_Storm));
    memset((char *)&GooseSub_All_Alm_inf, 0, sizeof(GooseSub_All_Alm_inf));
	goosesub_double_net.net_a=1;			//双网A网口序号
	goosesub_double_net.net_b=2;			//双网B网口序号
    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
       GooseSub_All_Alm_inf[loop_i].GooseSub_St_Sq_Alm_inf.alm_no_err_time[0]=1000; //Modify by jin-chx 避免上电告警
       GooseSub_All_Alm_inf[loop_i].GooseSub_St_Sq_Alm_inf.alm_no_err_time[1]=1000; //Modify by jin-chx 避免上电告警
       GooseSub_All_Alm_inf[loop_i].GooseSub_St_Alm_inf.alm_no_err_time[0]=1000; //Modify by jin-chx 避免上电告警
       GooseSub_All_Alm_inf[loop_i].GooseSub_St_Alm_inf.alm_no_err_time[1]=1000; //Modify by jin-chx 避免上电告警
    }
    memset((char *)&GooseSub_record_inf, 0, sizeof(GooseSub_record_inf));
    memset((char *)&GooseSub_DataSet_His_Value, 0, sizeof(GooseSub_DataSet_His_Value));
}

// ######################################################################################
//			GooseSub 接收配置
// #####################################################################################

// 返回GOOSE接收的帧类型数 <= PII_MAX_GOOSE_SUB_NUM
// Go_net_mode表示组网口个数
int8 pii_gooseSubConfigure_ccd(void)
{
    int8                          s1[32];
    int8                          s2[32];
    int8                          s3[32];
    tGooseSubCfg                 *cfg;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    tGooseDataSub                *pData;
    uint32                        loop_k, len;
    uint32                        loop_GooseSub;
    uint32                        loop_Do_number;
    CCD_GOOSESUB_INF_STRUCT      *p_GooseSub_inf;
    CCD_GOOSESUB_DATA_INF_STRUCT *p_GooseSub_data_inf;
    CCD_SARRD_STRUCT             *p_GooseSub_sAddr;
    CCD_SARRD_STRUCT             *p_GooseSub_sAddr_src;
    CCD_SARRD_STRUCT             *p_GooseSub_sAddr_dest;
    uint16                        DataSet_ID;
    uint8                         net_number;
    uint8                         VPort[2];
    GOOSESUB_NET_STRUCT          *p_GooseSub_net;
    uint8                         ret_val;
    int8                          prog_ret_val;
    uint8                         sel_flag;
    uint8                         error_flag;
	uint32						  GooseSub_Double_Net_flag;
	ETH_SFP_NET_INF_STRUCT			  *p_Eth_SFP_Net_inf;

    prog_ret_val = TRUE;
	
	p_Eth_SFP_Net_inf=&Equ_G1_cfg_inf.Eth_SFP_Net_Inf[0];
	GooseSub_Double_Net_flag=GOOSESUB_SINGLE_NET;
	if ((p_Eth_SFP_Net_inf[0].CommPortCfg == GOOSESUB_DOUBLE_NET) && (p_Eth_SFP_Net_inf[1].CommPortCfg == GOOSESUB_DOUBLE_NET))
	{                                                               // GooseSub组网为双网
		GooseSub_Double_Net_flag = GOOSESUB_DOUBLE_NET;  // 置双网标志
	}
	if ((p_Eth_SFP_Net_inf[0].CommPortCfg == GOOSESUB_2SOURCE_NET) && (p_Eth_SFP_Net_inf[1].CommPortCfg == GOOSESUB_2SOURCE_NET))
	{                                                                // GooseSub组网为异源双网
		GooseSub_Double_Net_flag = GOOSESUB_2SOURCE_NET;  // 置异源双网
	}

    if (0 >= all_ccd_GooseSub_inf.GooseSub_number)
    {
        return TRUE;
    }
    if (all_ccd_GooseSub_inf.GooseSub_number > PII_MAX_GOOSE_SUB_NUM)
    {
        all_ccd_GooseSub_inf.GooseSub_number = PII_MAX_GOOSE_SUB_NUM;
        sprintf(s1, "gooseSubConfigure");
        sprintf(s2, "GoSub Num=%d", all_ccd_GooseSub_inf.GooseSub_number);
        sprintf(s3, ">39 Over");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }

    // 读Goose定阅块
    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)
    {
        p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[loop_GooseSub];

        cfg = &pii_gooseSub[loop_GooseSub];

        cfg->GooseSub_ID = loop_GooseSub;  // GooseSub实际CCD的序号，不包括重复帧
        p_GooseSub_stsq  = &gooseSub_stsq[loop_GooseSub];
        p_GooseSub_net   = &cfg->Goosesub_net;
        // GocbRef
        len = strlen((char *)&p_GooseSub_inf->GocbRef[0]);
        if ((len > IEC_61850_VISIBLE_STRING_MAX_LENGTH) || (len == 0))
        {
            sprintf(s1, "GOOSESub%d", loop_GooseSub + 1);
            sprintf(s2, "GocbRef>129or=0");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
        cfg->gocbRef[0] = (uint8)len;
        memcpy(&cfg->gocbRef[1], &p_GooseSub_inf->GocbRef[0], len);
        // DatSet
        len = strlen((char *)&p_GooseSub_inf->DataSetRef[0]);
        if ((len > IEC_61850_VISIBLE_STRING_MAX_LENGTH) || (len == 0))
        {
            sprintf(s1, "GOOSESub%d", loop_GooseSub + 1);
            sprintf(s2, "DataSet>129or=0");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
        cfg->DatSet[0] = (uint8)len;
        memcpy(&cfg->DatSet[1], &p_GooseSub_inf->DataSetRef[0], len);
        // GoID
        len = strlen((char *)&p_GooseSub_inf->GoID[0]);
        if ((len > IEC_61850_GOID_MAX_LENGTH) || (len == 0))
        {
            sprintf(s1, "GOOSESub%d", loop_GooseSub + 1);
            sprintf(s2, "GoID>65or=0");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
        cfg->GoID[0] = (uint8)len;
        memcpy(&cfg->GoID[1], &p_GooseSub_inf->GoID[0], len);
        // APPID
        cfg->appid = p_GooseSub_inf->appid;
        if (judge_APPID_valid(cfg->appid, SWITCH_ON) == FALSE)
        {  // 判断APPID是否在合理范围
            sprintf(s1, "GOOSESUB_%d", loop_GooseSub + 1);
            sprintf(s2, "Appid=%XH ", cfg->appid);
            sprintf(s3, "Invalid");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            prog_ret_val = FALSE;
        }
        // 数据集总个数
        cfg->GcbChildCount = p_GooseSub_inf->GooseSub_data_Number;
        cfg->maxDelay      = p_GooseSub_inf->MaxTime;
        if (cfg->maxDelay > 0x0fffffff)
        {
            cfg->maxDelay               = 0x0fffffff;
            p_GooseSub_stsq->TTLtime[0] = 2 * cfg->maxDelay;
            p_GooseSub_stsq->TTLtime[1] = 2 * cfg->maxDelay;
        }
        else
        {
            p_GooseSub_stsq->TTLtime[0] = cfg->maxDelay * 2;
            p_GooseSub_stsq->TTLtime[1] = cfg->maxDelay * 2;
        }
        cfg->Priority = p_GooseSub_inf->Priority;  // 优先级
        cfg->confVer  = p_GooseSub_inf->ConfRev;
        // 接收数据区
        pData = &cfg->SubData[0];

        // 检查Vport口使用正确,先比较网口数是否正确
        net_number = p_GooseSub_inf->GooseSub_data_inf[0][0].GooseSub_net.net_number;
        for (loop_k = 0; loop_k < p_GooseSub_inf->ChildCount; loop_k++)
        {
            for (loop_Do_number = 0; loop_Do_number < p_GooseSub_inf->Max_GooseSub_Max_Do_Number; loop_Do_number++)
            {
                p_GooseSub_data_inf = &p_GooseSub_inf->GooseSub_data_inf[loop_k][loop_Do_number];
                if (p_GooseSub_data_inf->GooseSub_cfg_flag != SWITCH_ON)
                {
                    continue;
                }
                if (p_GooseSub_data_inf->GooseSub_net.net_number != net_number)
                {  // 数据集以太网端口个数不同
                    sprintf(s1, "GOOSESUB_%d", loop_GooseSub + 1);
                    sprintf(s2, "DataSet FCDA%d intAddr ", loop_k + 1);
                    sprintf(s3, "net_number=%d err1", net_number);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                    return FALSE;
                }
            }
        }
        // 检查订阅的以太网口
        VPort[0] = p_GooseSub_inf->GooseSub_data_inf[0][0].GooseSub_net.GcbVport_A;
        VPort[1] = p_GooseSub_inf->GooseSub_data_inf[0][0].GooseSub_net.GcbVport_B;
        for (loop_k = 0; loop_k < p_GooseSub_inf->ChildCount; loop_k++)
        {
            error_flag = 0;
            for (loop_Do_number = 0; loop_Do_number < p_GooseSub_inf->Max_GooseSub_Max_Do_Number; loop_Do_number++)
            {
                p_GooseSub_data_inf = &p_GooseSub_inf->GooseSub_data_inf[loop_k][loop_Do_number];
                if (p_GooseSub_data_inf->GooseSub_cfg_flag != SWITCH_ON)
                {
                    continue;
                }

                if (net_number == 2)
                {
                    if (p_GooseSub_data_inf->GooseSub_net.GcbVport_A > MAX_ETH_NETPORT_NUMBER)
                    {  // 端口号大于以太网端口数
                        error_flag = SWITCH_ON;
                    }
                    if (p_GooseSub_data_inf->GooseSub_net.GcbVport_B > MAX_ETH_NETPORT_NUMBER)
                    {  // 端口号大于以太网端口数
                        error_flag = SWITCH_ON;
                    }

                    if (p_GooseSub_data_inf->GooseSub_net.GcbVport_A != VPort[0])
                    {  // 数据集以太网端口号不同
                        error_flag = SWITCH_ON;
                    }
                    if (p_GooseSub_data_inf->GooseSub_net.GcbVport_B != VPort[1])
                    {  // 数据集以太网端口号不同
                        error_flag = SWITCH_ON;
                    }
                }
                else
                {
                    if (p_GooseSub_data_inf->GooseSub_net.GcbVport_A > MAX_ETH_NETPORT_NUMBER)
                    {  // 端口号大于以太网端口数
                        error_flag = SWITCH_ON;
                    }
                    if (p_GooseSub_data_inf->GooseSub_net.GcbVport_A != VPort[0])
                    {  // 数据集以太网端口号不同
                        error_flag = SWITCH_ON;
                    }
                }

                if (error_flag != 0)
                {  // 数据集以太网端口号不同
                    sprintf(s1, "GOOSESUB_%d", loop_GooseSub + 1);
                    sprintf(s2, "DataSet FCDA%d intAddr ", loop_k + 1);
                    sprintf(s3, "net_number=%d,err2", net_number);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                    prog_ret_val = FALSE;
                    continue;
                }
            }
        }
        DataSet_ID = 0;
        for (loop_k = 0; loop_k < p_GooseSub_inf->ChildCount; loop_k++)			//CCD中订阅额定个数
        {
            for (loop_Do_number = 0; loop_Do_number < p_GooseSub_inf->Max_GooseSub_Max_Do_Number; loop_Do_number++)
            {
                p_GooseSub_data_inf = &p_GooseSub_inf->GooseSub_data_inf[loop_k][loop_Do_number];				//CCD的订阅信息
                if (p_GooseSub_data_inf->GooseSub_cfg_flag != SWITCH_ON)
                {
                    continue;
                }
                p_GooseSub_sAddr = &p_GooseSub_data_inf->GooseSub_sAddr;
                sel_flag         = 0;
                if (DO_SLOT_A_TYPE == p_GooseSub_sAddr->A_Func_Slot_Type)
                {  // 是开出
                    sel_flag = SWITCH_ON;
                }

                if (VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE != p_GooseSub_sAddr->A_Func_Slot_Type)
                {  // 虚拟单点遥信
                    sel_flag = SWITCH_ON;
                }
                if (VIRTUAL_DI_SLOT_DBPOS_A_TYPE != p_GooseSub_sAddr->A_Func_Slot_Type)
                {  // 虚拟双点遥信
                    sel_flag = SWITCH_ON;
                }

                if (sel_flag == 0)
                {
                    continue;
                }

                sel_flag = 0;
                if (TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE == p_GooseSub_sAddr->E_GoDataType)
                {                          // 逻辑点
                    sel_flag = SWITCH_ON;  
                }
                if (TP_DO_OUTPUT_E_DATA_TYPE == p_GooseSub_sAddr->E_GoDataType)
                {                          // 开出动作
                    sel_flag = SWITCH_ON;  
                }
                if (TP_TIMESTAMP_E_DATA_TYPE == p_GooseSub_sAddr->E_GoDataType)
                {  // 时间戳
                    sel_flag = SWITCH_ON;
                }
                if (TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE == p_GooseSub_sAddr->E_GoDataType)
                {  // 双位置
                    sel_flag = SWITCH_ON;
                }
                if (sel_flag != SWITCH_ON)
                {
                    continue;
                }

                pData                 = &cfg->SubData[DataSet_ID];
                p_GooseSub_sAddr_dest = &pData->GooseSub_sAddr;
                p_GooseSub_sAddr_src  = &p_GooseSub_data_inf->GooseSub_sAddr;

                pData->seat_id = p_GooseSub_data_inf->GooseSub_DataSeq;  // 虚短子序号

                p_GooseSub_sAddr_dest->A_Func_Slot_Type = p_GooseSub_sAddr_src->A_Func_Slot_Type;
                p_GooseSub_sAddr_dest->B_Slot_ID        = p_GooseSub_sAddr_src->B_Slot_ID;
                p_GooseSub_sAddr_dest->C_Road_ID        = p_GooseSub_sAddr_src->C_Road_ID;
                p_GooseSub_sAddr_dest->D_member_ID      = p_GooseSub_sAddr_src->D_member_ID;
                p_GooseSub_sAddr_dest->E_GoDataType     = p_GooseSub_sAddr_src->E_GoDataType;
                p_GooseSub_sAddr_dest->F_Yaban_ID       = p_GooseSub_sAddr_src->F_Yaban_ID;
                p_GooseSub_sAddr_dest->G_Bak            = p_GooseSub_sAddr_src->G_Bak;
                pData->GooseSub_cfg_flag                = SWITCH_ON;  // 该数据集已配置
                DataSet_ID++;
            }
        }

        if ((VPort[0] == 1) && (VPort[1] == 2))
        {
			if ((GooseSub_Double_Net_flag == GOOSESUB_2SOURCE_NET) && (net_number == 2))
            {  // 异源双网模式
                p_GooseSub_net->Goose_Double_mode = GOOSESUB_2SOURCE_NET;
                p_GooseSub_net->GcbVport_A        = 1;
                p_GooseSub_net->GcbVport_B        = 2;
            }
            else if (net_number == 2)				
            {  // 双网模式
                p_GooseSub_net->Goose_Double_mode = GOOSESUB_DOUBLE_NET;
                p_GooseSub_net->GcbVport_A        = 1;
                p_GooseSub_net->GcbVport_B        = 2;
            }
            else
            {
                p_GooseSub_net->Goose_Double_mode = GOOSESUB_SINGLE_NET;  // 单网模式
                p_GooseSub_net->GcbVport_A        = VPort[0];
                p_GooseSub_net->GcbVport_B        = 0xff;
            }
        }
        else if (VPort[0] == 1)
        {
            p_GooseSub_net->Goose_Double_mode = GOOSESUB_SINGLE_NET;  // 单网模式
            p_GooseSub_net->GcbVport_A        = VPort[0];
            p_GooseSub_net->GcbVport_B        = 0xff;
        }
        else
        {
            p_GooseSub_net->Goose_Double_mode = 0;
            p_GooseSub_net->GcbVport_A        = VPort[0];
            p_GooseSub_net->GcbVport_B        = 0xff;
        }

        cfg->ChildCount = DataSet_ID;  // GooseSub订阅的数据集个数

        for (loop_k = 0; loop_k < 6; loop_k++)
        {
            cfg->DstMac[loop_k] = (uint8)p_GooseSub_inf->Mac_addr[loop_k];
        }
        ret_val = judge_Mac_valid(&cfg->DstMac[0], SWITCH_ON);  // 判断MAC是否在合理范围
        if (ret_val != 0)
        {
            sprintf(s1, "GOOSESUB_%d", loop_GooseSub + 1);
            sprintf(s2, "Mac[%d]=%XH", ret_val - 1, cfg->DstMac[ret_val - 1]);
            sprintf(s3, "error");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            prog_ret_val = FALSE;
        }

        cfg->cfgFlag = SWITCH_ON;
    }

    return prog_ret_val;
}

void GooseSub_to_app_config(void)
{
    tGooseSubCfg *pGooseDataSub;
    int8          s1[32];
    int8          s2[32];
    int8          s3[32];
    uint16        j;
    uint16        k;
#ifdef	DO_SLOT_FUNC_RUN
    int32         do_B_Slot_ID;
    int32         do_C_Road_ID;
    int32         do_D_member_ID;
#endif

    for (j = 0; j < all_ccd_GooseSub_inf.GooseSub_number; j++)
    {
        pGooseDataSub = &pii_gooseSub[j];
        if (SWITCH_ON != pGooseDataSub->cfgFlag)
        {
            continue;
        }
        for (k = 0; k < pGooseDataSub->ChildCount; k++)
        {
            // Goose订阅开出
            switch (pGooseDataSub->SubData[k].GooseSub_sAddr.A_Func_Slot_Type)
            {
#ifdef	KAIPU_TEST_MODE
			case TIME_MANAGE_INF_A_TYPE:    // 虚拟遥信双点
                if ((pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID != 0) ||
                    (pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID >= MAX_TIME_MANAGE_NUMBER))
                {
                    sprintf(s1, "GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(s2,
                            "Slot=%d,road=%d ",
                            pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID+1,
                            pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID+1);
                    sprintf(s3, "Time Manage Over");
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                }
                break;
#endif

#ifdef	DO_SLOT_FUNC_RUN
            case DO_SLOT_A_TYPE:  // 开出插件
            {
                do_B_Slot_ID   = pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID;    // slot序号
                do_C_Road_ID   = pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID;    // road序号
                do_D_member_ID = pGooseDataSub->SubData[k].GooseSub_sAddr.D_member_ID;  // 成员

                if ((do_B_Slot_ID >= MAX_DOCPU_NUM) || (do_C_Road_ID >= MAX_DO_NUM_IN_BOARD))
                {
                    sprintf(&s1[0], "GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(&s2[0], "Slot=%d,road=%d", do_B_Slot_ID + 1, do_C_Road_ID + 1);
                    sprintf(&s3[0], "Over");
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                    continue;
                }
                if (do_D_member_ID == DO_OUTPUT_D_MEMBER)  // 控制DO输出
                {
                    all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].D_member_ID               = do_D_member_ID;
                    all_rt_GooseSub_data_lib_param_bak.GooseSub_Do_dataBuffer_bak[do_B_Slot_ID][do_C_Road_ID].D_member_ID = do_D_member_ID;
                    all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].D_member_ID = do_D_member_ID;
                }
                else
                {
                    sprintf(&s1[0], "GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(&s2[0], "B_Slot=%d,C_Road=%d", do_B_Slot_ID + 1, do_C_Road_ID + 1);
                    sprintf(&s3[0], "D_member=%d,err", do_D_member_ID);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);

                    continue;
                }
                if (all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].mapValueNum < MAX_MERGE_NUM)
                {
                    pGooseDataSub->SubData[k].merge_no = all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].mapValueNum;
                    all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].mapValueNum++;
                    all_rt_GooseSub_data_lib_param_bak.GooseSub_Do_dataBuffer_bak[do_B_Slot_ID][do_C_Road_ID].mapValueNum++;
                    all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].mapValueNum++;

                }
                else
                {
                    sprintf(&s1[0], "GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(&s2[0], "Slot=%d,road=%d", do_B_Slot_ID + 1, do_C_Road_ID + 1);
                    sprintf(&s3[0],
                            "map_No=%d",                           
                            all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[do_B_Slot_ID][do_C_Road_ID].mapValueNum);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                    continue;
                }
            }
            break;
#endif
			case	VIRTUAL_DO_SLOT_COMMON_A_TYPE:			//虚拟开出点
			{
				do_B_Slot_ID   = pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID;    // slot序号
                do_C_Road_ID   = pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID;    // road序号
                do_D_member_ID = pGooseDataSub->SubData[k].GooseSub_sAddr.D_member_ID;  // 成员

				if ((do_B_Slot_ID != 0) ||
                    (do_C_Road_ID >= MAX_VIRTUAL_DO_NUM_IN_BORAD))
                {
                    sprintf(s1, "Virtual DO GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(s2,
                            "Slot=%d,road=%d ",
                            pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID+1,
                            pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID+1);
                    sprintf(s3, "Virtual DO Over");
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                }
                if (do_D_member_ID == VAL_D_MEMBER)  // 控制DO输出
                {
                    all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[do_C_Road_ID].D_member_ID               = do_D_member_ID;
                    all_rt_GooseSub_data_lib_param_bak.GooseSub_Comm_Virtual_Do_dataBuffer_bak[do_C_Road_ID].D_member_ID = do_D_member_ID;
                }
                else
                {
                    sprintf(&s1[0], "GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(&s2[0], "B_Slot=%d,C_Road=%d", do_B_Slot_ID + 1, do_C_Road_ID + 1);
                    sprintf(&s3[0], "D_member=%d,err", do_D_member_ID);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);

                    continue;
                }
                if (all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[do_C_Road_ID].mapValueNum < MAX_MERGE_NUM)
                {
                    pGooseDataSub->SubData[k].merge_no = all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[do_C_Road_ID].mapValueNum;
                    all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[do_C_Road_ID].mapValueNum++;
                    all_rt_GooseSub_data_lib_param_bak.GooseSub_Comm_Virtual_Do_dataBuffer_bak[do_C_Road_ID].mapValueNum++;

                }
                else
                {
                    sprintf(&s1[0], "GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(&s2[0], "Slot=%d,road=%d", do_B_Slot_ID + 1, do_C_Road_ID + 1);
                    sprintf(&s3[0],
                            "map_No=%d",
                            all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[do_C_Road_ID].mapValueNum);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                    continue;
                }
			}
                break;
            case VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE:  // 虚拟遥信单点
            case VIRTUAL_DI_SLOT_DBPOS_A_TYPE:    // 虚拟遥信双点
                if ((pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID >= MAX_VIRTUAL_DICPU_NUMBER) ||
                    (pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID >= MAX_VIRTUAL_DI_NUM_IN_BORAD))
                {
                    sprintf(s1, "DI GooseSub_%d_%d", j + 1,k + 1);
                    sprintf(s2,
                            "Slot=%d,road=%d ",
                            pGooseDataSub->SubData[k].GooseSub_sAddr.B_Slot_ID+1,
                            pGooseDataSub->SubData[k].GooseSub_sAddr.C_Road_ID+1);
                    sprintf(s3, "Virtual DI Over");
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                }
                break;

            default:
                sprintf(s1, "GooseSub_%d_%d", j + 1,k + 1);
                sprintf(s2, "A_Func_Slot_Type=%d ", pGooseDataSub->SubData[k].GooseSub_sAddr.A_Func_Slot_Type);
                sprintf(s3, "not found");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                break;
            }
        }
    }
}

// 将CCD解析后的GooseSub信息，填入GooseSub结构体中
void input_GooseSub_ini_from_ccd_main(void)
{
    uint16 loop_i;

    // 初始化G1.ini各变量
    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_i].GooseSub_First_rec_Flag = SWITCH_ON;  // 置GooseSub订阅第一次接收标志
    }

    GooseSub_testunsame.Equ_TestEnaChgDef = 0;  // 装置检修状态改变

    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        pii_gooseSub[loop_i].Goosesub_net.GcbVport_A = 0xff;  // 清网口标志
        pii_gooseSub[loop_i].Goosesub_net.GcbVport_B = 0xff;
    }

    pii_gooseSubConfigure_ccd();
    GooseSub_to_app_config();
#if ((defined GOOSESUB_FUNC_RUN) && (defined DO_SLOT_FUNC_RUN))
    init_GooseSub_qd_prog();  // GooseSub启动模块初始化
#endif
}

#endif


// 判断MAC地址有效性
// 输入：p_mac --需判断的MAC地址，goose_mac_flag-Goose的mac标志
// 返回：0--正确 ，其它--出错
uint8 judge_Mac_valid(uint8 *p_Mac, uint8 goose_Mac_flag)
{
    if (equ_func_define.appid_Mac_invalid_judge_flag == SWITCH_ON)
    {  // 不判APPID和MAC的有效性
        return 0;
    }

    if (p_Mac[0] != 0x01)
    {
        return 1;
    }
    if (p_Mac[1] != 0x0c)
    {
        return 2;
    }
    if (p_Mac[2] != 0xcd)
    {
        return 3;
    }
    if (goose_Mac_flag == SWITCH_ON)
    {  // 为Goose的MAC
        if (p_Mac[3] != 01)
        {
            return 4;
        }
    }
    else
    {  // 为SV的Mac
        if (p_Mac[3] != 04)
        {
            return 4;
        }
    }
    if (p_Mac[4] > 0x01)
    {
        return 5;
    }

    return 0;
}

// 判断APPID的有效性
// 输入：appid --需判断appid，goose_Appid_flag-Goose的标志
// 返回：TRUE--正确 ,FALSE--出错
int8 judge_APPID_valid(uint16 appid, uint8 goose_Appid_flag)
{
    if (equ_func_define.appid_Mac_invalid_judge_flag == SWITCH_ON)
    {  // 不判APPID和MAC的有效性
        return TRUE;
    }

    if (goose_Appid_flag == SWITCH_ON)
    {  // 为Goose的MAC
        if (appid >= 0x4000)
        {
            return FALSE;
        }
    }
    else
    {  // 为SV的Mac
        if (appid < 0x4000)
        {
            return FALSE;
        }
        if (appid > 0x7fff)
        {
            return FALSE;
        }
    }

    return TRUE;
}