#include "../app_common_prog/must_all_include.h"

#ifdef GOOSEPUB_FUNC_RUN

ALL_CCD_GOOSEPUB_INF_STRUCT all_ccd_GoosePub_inf;

int32 pii_goosePubData_ccd(uint32 ChildCount, uint16 GoosePub_ID_src, uint16 GoosePub_ID_dest);
void  GoosePub_data_config_main(void);

extern const char MAIN_CTRL_VerNo_KP[6];
extern const char MAIN_CTRL_VerAscii_KP[6];

void init_GoosePub_param_prog(void)
{
    memset(&all_ccd_GoosePub_inf, 0, sizeof(all_ccd_GoosePub_inf));
    memset(&pii_goosePub, 0, sizeof(pii_goosePub));
	memset(&pii_goosePub_change_param,0,sizeof(pii_goosePub_change_param));
    memset(&pii_goosePub_Data, 0, sizeof(pii_goosePub_Data));
#ifdef	DI_SLOT_FUNC_RUN
    memset(&GoosePub_DI_Slot_Cfg, 0, sizeof(GoosePub_DI_Slot_Cfg));
#endif

#ifdef	OP_SLOT_FUNC_RUN
    memset(&GoosePub_OP_Slot_Cfg, 0, sizeof(GoosePub_OP_Slot_Cfg));
    memset(&GoosePub_ST_Logic_Slot_Cfg, 0, sizeof(GoosePub_ST_Logic_Slot_Cfg));
    memset(&GoosePub_ST_Logic_Total_Slot_Cfg, 0, sizeof(GoosePub_ST_Logic_Total_Slot_Cfg));	
#endif

#ifdef	DO_SLOT_FUNC_RUN
    memset(&GoosePub_DO_Slot_Relay_Ret_Cfg, 0, sizeof(GoosePub_DO_Slot_Relay_Ret_Cfg));
#endif
#ifdef	AI_SLOT_FUNC_RUN
    memset(&GoosePub_AI_Slot_Cfg, 0, sizeof(GoosePub_AI_Slot_Cfg));
#endif
	memset(&GoosePub_Equ_Gen_Logic_State_Cfg,0,sizeof(GoosePub_Equ_Gen_Logic_State_Cfg));
    memset(&GoosePub_Equ_Gen_Alm_Cfg, 0, sizeof(GoosePub_Equ_Gen_Alm_Cfg));
    memset(&GoosePub_Equ_Run_Ana_inf_Cfg, 0, sizeof(GoosePub_Equ_Run_Ana_inf_Cfg));
    memset(&GoosePub_Equ_Ver_crc_cfg, 0, sizeof(GoosePub_Equ_Ver_crc_cfg));
    memset(&GoosePub_Optiacl_Power_Inf_cfg, 0, sizeof(GoosePub_Optiacl_Power_Inf_cfg));
    memset(&GoosePub_Rec_GooseSub_Alm_cfg, 0, sizeof(GoosePub_Rec_GooseSub_Alm_cfg));
#ifdef	RELAY_MMS_FUNC_RUN
    memset(&GoosePub_Relay_mms_Virtual_DO_Slot_Cfg, 0, sizeof(GoosePub_Relay_mms_Virtual_DO_Slot_Cfg));
#endif

#ifdef	FT3_SUB_FUNC_RUN
    memset(&GoosePub_Rec_FT3Sub_Alm_cfg, 0, sizeof(GoosePub_Rec_FT3Sub_Alm_cfg));
#endif
}

// ##############################################################################################
//		填写Goose发布子程序
// #############################################################################################
// first_run_flag--第一次运行标志 求GoosePub的长度
int8 pii_goosePubConfigure_ccd(uint8 first_run_flag)
{
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    tAsn1Datan              *asn1;
    tGoosePubCfg            *cfg;
    tGooseFrame             *data;
    tGooseFrameHead         *framehead;
    uint32                   ieclen;  // 报文中byte的个数
    uint8                   *iec92_pt8;
    STRUCT_32_TO_8          *value_32_to_8_pt;
    STRUCT_16_TO_8          *value_16_to_8_pt;
    uint32                    loop_i, loop_k, loop_j, m, len;
    int32                    iApdu;
    CCD_GOOSEPUB_INF_STRUCT *p_GoosePub_inf;
    uint8                    ret_val;
    uint8                    GOOSEPub_Inf_Err_Flag = SWITCH_OFF;
    int32                    GoosePub_ID;
    uint16                   tci0;

    if (0 >= all_ccd_GoosePub_inf.GoosePub_number)
    {
        sprintf(s1, "pii_goosePubConfigure");
        sprintf(s2, "GOOSEPub");
        sprintf(s3, "GOPubNumber =0");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    GoosePub_ID = 0;
    for (loop_i = 0; loop_i < all_ccd_GoosePub_inf.GoosePub_number; loop_i++)
    {
        p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[loop_i];

        cfg = &pii_goosePub[GoosePub_ID];

        cfg->data     = &pii_goosePub_Data[GoosePub_ID];
        data          = cfg->data;
        cfg->send_len = 0;
        cfg->cfgFlag  = 0;
        iApdu         = 0;
        // Goose_pub1_Addr=destMac,VID,MinTime,Maxtime
        for (loop_k = 0; loop_k < 6; loop_k++)
        {
            cfg->apdu.dest_mac[loop_k] = p_GoosePub_inf->Mac_addr[loop_k];
        }

        ret_val = judge_Mac_valid(&cfg->apdu.dest_mac[0], SWITCH_ON);  // 判断MAC是否在合理范围
        if (ret_val != 0)
        {
            sprintf(s1, "GOOSEPUB_%d", loop_i + 1);
            sprintf(s2, "Mac[%d]=%XH", ret_val - 1, cfg->apdu.dest_mac[ret_val - 1]);
            sprintf(s3, "error");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            GOOSEPub_Inf_Err_Flag = SWITCH_ON;
        }
        if (judge_APPID_valid(p_GoosePub_inf->appid, SWITCH_ON) == FALSE)
        {  // 判断APPID是否在合理范围
            sprintf(s1, "GOOSEPUB_%d", loop_i + 1);
            sprintf(s2, "Appid=%XH ", p_GoosePub_inf->appid);
            sprintf(s3, "Invalid");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            GOOSEPub_Inf_Err_Flag = SWITCH_ON;
        }

        cfg->apdu.src_mac[0] = (uint8)0;
        cfg->apdu.src_mac[1] = (uint8)0x0c;
        cfg->apdu.src_mac[2] = (uint8)0xcd;
        cfg->apdu.src_mac[3] = (uint8)1;
        cfg->apdu.src_mac[4] = (uint8)0;
        cfg->apdu.src_mac[5] = (uint8)1;

        cfg->apdu.tpid      = 0x8100;
        cfg->apdu.tci       = 0x8000 | (0xfff & p_GoosePub_inf->VlanID);
        cfg->apdu.EtherType = 0x88B8;

        framehead           = (tGooseFrameHead *)&data->apdu[0];
        cfg->head           = framehead;
        framehead->appid    = 0;
        framehead->length   = 0;
        framehead->reserved = 0;

        cfg->minTime = p_GoosePub_inf->MinTime;

        cfg->maxTime = p_GoosePub_inf->MaxTime;
        // fill retransmit timecurve, 2009-9-8 11:08 by jinyj  填写Goose发送间隔
        cfg->timecurve[0] = cfg->minTime;
        for (m = 1; m < MAX_CURVE_OFFSET; m++)
        {
            cfg->timecurve[m] = cfg->minTime << (m - 1);
        }
        for (m = 1; m < MAX_CURVE_OFFSET; m++)
        {
            if (equ_func_define.GoosePub_Only_FiveSpace_flag == SWITCH_ON)
            {
                if (cfg->timecurve[m] > (4 * cfg->minTime + 1))
                {
                    break;  // 大于4倍的最小值
                }
            }
            if (cfg->timecurve[m] >= cfg->maxTime)
            {
                break;  // search for the maxTime offset
            }
        }
        for (; m < MAX_CURVE_OFFSET; m++)
        {
            cfg->timecurve[m] = cfg->maxTime;  // replaced as maxTime for value too large
        }

        pii_goosePub_change_param[GoosePub_ID].firstRun = SWITCH_ON;

        // 优先级

        cfg->Priority = p_GoosePub_inf->Priority;
        if (7 < cfg->Priority)
        {
            tci0 = (uint16)(7 << 13);
        }
        else
        {
            tci0 = (uint16)(cfg->Priority << 13);
        }
        cfg->apdu.tci      = (uint16)(tci0 | (0x1fff & cfg->apdu.tci));
        cfg->apdu.tpid_tci = (cfg->apdu.tpid << 16) | cfg->apdu.tci;

        // 填写APPID
        value_16_to_8_pt          = (STRUCT_16_TO_8 *)&framehead->appid;  // APPID
        value_16_to_8_pt->value_h = (uint8)(p_GoosePub_inf->appid >> 8);
        value_16_to_8_pt->value_l = (uint8)p_GoosePub_inf->appid;

        // 组GoosePub的报文区
        ieclen           = 8;
        iec92_pt8        = (uint8 *)&framehead->pdat[0];
        value_32_to_8_pt = (STRUCT_32_TO_8 *)iec92_pt8;
        if (first_run_flag == SWITCH_ON)
        {
            value_32_to_8_pt->value_h1 = 0x61;
            value_32_to_8_pt->value_h2 = 0x82;
            value_32_to_8_pt->value_l1 = 0;
            value_32_to_8_pt->value_l2 = 0;
            ieclen += 4;
            iec92_pt8 += 4;
            iApdu += 4;
        }
        else
        {
            if (p_GoosePub_inf->GoosePub_len < 0x80)
            {
                value_32_to_8_pt->value_h1 = 0x61;
                value_32_to_8_pt->value_h2 = p_GoosePub_inf->GoosePub_len;
                ieclen += 2;
                iec92_pt8 += 2;
                iApdu += 2;
            }
            else if (p_GoosePub_inf->GoosePub_len < 0x100)
            {
                value_32_to_8_pt->value_h1 = 0x61;
                value_32_to_8_pt->value_h2 = 0x81;
                value_32_to_8_pt->value_l1 = p_GoosePub_inf->GoosePub_len;
                ieclen += 3;
                iec92_pt8 += 3;
                iApdu += 3;
            }
            else
            {
                value_32_to_8_pt->value_h1 = 0x61;
                value_32_to_8_pt->value_h2 = 0x82;
                value_32_to_8_pt->value_l1 = (uint8)(p_GoosePub_inf->GoosePub_len >> 8) & 0xff;
                value_32_to_8_pt->value_l2 = (uint8)p_GoosePub_inf->GoosePub_len & 0xff;
                ieclen += 4;
                iec92_pt8 += 4;
                iApdu += 4;
            }
        }

        // GocbRef
        value_32_to_8_pt           = (STRUCT_32_TO_8 *)iec92_pt8;
        value_32_to_8_pt->value_h1 = 0x80;
        len                        = strlen((char *)&p_GoosePub_inf->GocbRef[0]);
        if ((len > IEC_61850_VISIBLE_STRING_MAX_LENGTH) || (len == 0))
        {
            sprintf(s1, "GOOSEPub=%d", loop_i + 1);
            sprintf(s2, "GocbRef>129or=0");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            len                   = IEC_61850_VISIBLE_STRING_MAX_LENGTH;
            GOOSEPub_Inf_Err_Flag = SWITCH_ON;
        }
        if (128 <= len)
        {
            value_32_to_8_pt->value_h2 = 0x81;
            value_32_to_8_pt->value_l1 = (uint8)len;

            ieclen += 3;
            iec92_pt8 += 3;
            iApdu += 3;
        }
        else
        {
            value_32_to_8_pt->value_h2 = (uint8)len;
            ieclen += 2;
            iec92_pt8 += 2;
            iApdu += 2;
        }
        memcpy((char *)iec92_pt8, p_GoosePub_inf->GocbRef, len);
        ieclen += len;
        iec92_pt8 += len;
        iApdu += len;

        // 生存时间
        asn1      = (tAsn1Datan *)iec92_pt8;
        asn1->tag = 0x81;
        asn1->len = 5;
        asn1_writeIntn(p_GoosePub_inf->AliveTime, asn1, FALSE);

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;

        // DataSetRef
        value_32_to_8_pt           = (STRUCT_32_TO_8 *)iec92_pt8;
        value_32_to_8_pt->value_h1 = 0x82;
        len                        = strlen((char *)&p_GoosePub_inf->DataSetRef[0]);
        if ((len > IEC_61850_VISIBLE_STRING_MAX_LENGTH) || (len == 0))
        {
            sprintf(s1, "GOOSEPub=%d", loop_i + 1);
            sprintf(s2, "DataSet>129or=0");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            len                   = IEC_61850_VISIBLE_STRING_MAX_LENGTH;
            GOOSEPub_Inf_Err_Flag = SWITCH_ON;
        }
        if (128 <= len)
        {
            value_32_to_8_pt->value_h2 = 0x81;
            value_32_to_8_pt->value_l1 = (uint8)len;

            ieclen += 3;
            iec92_pt8 += 3;
            iApdu += 3;
        }
        else
        {
            value_32_to_8_pt->value_h2 = (uint8)len;
            ieclen += 2;
            iec92_pt8 += 2;
            iApdu += 2;
        }
        memcpy((char *)iec92_pt8, p_GoosePub_inf->DataSetRef, len);
        ieclen += len;
        iec92_pt8 += len;
        iApdu += len;

        // GOID
        asn1      = (tAsn1Datan *)iec92_pt8;
        asn1->tag = 0x83;
        len       = strlen((char *)&p_GoosePub_inf->Goid[0]);
        if ((len > IEC_61850_GOID_MAX_LENGTH) || (len == 0))
        {
            sprintf(s1, "GOOSESub%d", loop_i + 1);
            sprintf(s2, "GOID>65or=0");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            len                   = IEC_61850_GOID_MAX_LENGTH;
            GOOSEPub_Inf_Err_Flag = SWITCH_ON;
        }
        asn1->len = (uint8)len;

        memcpy(asn1->value.str, p_GoosePub_inf->Goid, len);

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;
        // Goose时间戳
        asn1      = (tAsn1Datan *)iec92_pt8;  // IncTime
        asn1->tag = 0x84;
        asn1->len = 8;

        for (loop_j = 0; loop_j < 8; loop_j++)
        {
            asn1->value.data[loop_j] = 0;
        }

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;

        cfg->apdu.pIncTime = asn1;

        // StNum、SqNum运行中长度会发生变化，配置时设len=4
        asn1      = (tAsn1Datan *)iec92_pt8;  // StNumber
        asn1->tag = 0x85;
        asn1->len = 5;
        memset(asn1->value.data, 0, asn1->len);

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;
        cfg->apdu.pStNum = asn1;

        asn1      = (tAsn1Datan *)iec92_pt8;  // SqNumber
        asn1->tag = 0x86;
        asn1->len = 5;
        memset(asn1->value.data, 0, asn1->len);

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;
        cfg->apdu.pSqNum = asn1;
        // 检修
        asn1                = (tAsn1Datan *)iec92_pt8;  // test
        asn1->tag           = 0x87;
        asn1->len           = 1;
        asn1->value.BoolVal = 0;

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;
        cfg->apdu.pTest = asn1;

        // 版本ConfRev
        asn1      = (tAsn1Datan *)iec92_pt8;
        asn1->tag = 0x88;
        asn1->len = 5;
        asn1_writeIntn(p_GoosePub_inf->ConfRev, asn1, FALSE);

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;
        // 报文有效性
        asn1                = (tAsn1Datan *)iec92_pt8;  // ndsCom
        asn1->tag           = 0x89;
        asn1->len           = 1;
        asn1->value.BoolVal = 0;

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;

        // 数据集个数
        asn1      = (tAsn1Datan *)iec92_pt8;  // ChildCount
        asn1->tag = 0x8a;
        asn1->len = 5;
        asn1_writeIntn(p_GoosePub_inf->ChildCount, asn1, FALSE);

        ieclen += 2 + asn1->len;
        iec92_pt8 += 2 + asn1->len;
        iApdu += 2 + asn1->len;

        // 数据单元配置解析
        len = pii_goosePubData_ccd(p_GoosePub_inf->ChildCount, loop_i, GoosePub_ID);  // 计算数据集长度
        // 填写数据集长度
        if ((0 < len) && ((1480 - 3) >= len + iApdu))
        {

            value_32_to_8_pt = (STRUCT_32_TO_8 *)iec92_pt8;

            value_32_to_8_pt->value_h1 = 0xab;

            if (256 <= len)
            {
                value_32_to_8_pt->value_h2 = 0x82;
                value_32_to_8_pt->value_l1 = (uint8)(len >> 8);
                value_32_to_8_pt->value_l2 = (uint8)len;

                ieclen += 4;
                iec92_pt8 += 4;
                iApdu += 4;
            }
            else if (128 <= len)
            {
                value_32_to_8_pt->value_h2 = 0x81;
                value_32_to_8_pt->value_l1 = (uint8)len;

                ieclen += 3;
                iec92_pt8 += 3;
                iApdu += 3;
            }
            else
            {
                value_32_to_8_pt->value_h2 = (uint8)len;

                ieclen += 2;
                iec92_pt8 += 2;
                iApdu += 2;
            }

            cfg->apdu.pdataset = (tAsn1Datan *)iec92_pt8;
            for (loop_k = 0; loop_k < p_GoosePub_inf->ChildCount; loop_k++)  // 填写各数据编码
            {
                CCD_SARRD_STRUCT *p_ccd_sAddr;
                tGooseDataPub    *pData;
                pData       = &cfg->apdu.PubData[loop_k];
                p_ccd_sAddr = &pData->GoosePub_sAddr;

                switch (p_ccd_sAddr->E_GoDataType)  // 形成数据的asn.1编码
                {
                case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 遥信逻辑状态、单点位置
                case TP_DO_OUTPUT_E_DATA_TYPE:         // 开出动作

                    // should add DI GOOSE Pub process zhangwei 2012-06-15
                    asn1                = (tAsn1Datan *)iec92_pt8;
                    asn1->tag           = GOOSE_TAG_BOOLEAN;  // BOOLEAN
                    asn1->len           = 1;
                    asn1->value.BoolVal = 0;
                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;

                    break;

                case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:
                    asn1 = (tAsn1Datan *)iec92_pt8;

                    if (p_ccd_sAddr->A_Func_Slot_Type == DI_SLOT_A_TYPE)
                    {
                        asn1->tag = GOOSE_TAG_DBPOS;  // bit-string
                        asn1->len = 2;

                        asn1->value.data[0] = 0x06;  // 默认不定态
                        asn1->value.data[1] = 0x00;  // 默认不定态
                        ieclen += 2 + asn1->len;
                        iec92_pt8 += 2 + asn1->len;
                        iApdu += 2 + asn1->len;
                        pData->p = asn1;
                    }
                    else
                    {
                        asn1->tag = 0x85;  // int32
                        asn1->len = 5;

                        asn1->value.data[0] = 0x00;  // Ed2.0
                        asn1->value.data[1] = 0x00;
                        asn1->value.data[2] = 0x00;
                        asn1->value.data[3] = 0x00;
                        asn1->value.data[4] = 0x00;
                        //  85 05 00  xx xx xx xx

                        ieclen += 2 + asn1->len;
                        iec92_pt8 += 2 + asn1->len;
                        iApdu += 2 + asn1->len;
                        pData->p = asn1;
                    }
                    break;

                case TP_INT8_TYPE_E_DATA_TYPE:  // 用于档位

                    asn1                = (tAsn1Datan *)iec92_pt8;
                    asn1->tag           = 0x85;  // tpint
                    asn1->len           = 2;
                    asn1->value.data[0] = 0;
                    asn1->value.data[1] = 0;

                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;

                    break;

                case TP_FLOAT32_TYPE_E_DATA_TYPE:
                    asn1      = (tAsn1Datan *)iec92_pt8;
                    asn1->tag = 0x87;  // FLOAT32
                    asn1->len = 5;

                    asn1->value.data[0] = 0x08;  // Ed2.0
                    asn1->value.data[1] = 0x00;
                    asn1->value.data[2] = 0x00;
                    asn1->value.data[3] = 0x00;
                    asn1->value.data[4] = 0x00;

                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;
                    break;

                case TP_TIMESTAMP_E_DATA_TYPE:
                    asn1      = (tAsn1Datan *)iec92_pt8;
                    asn1->tag = 0x91;  // t
                    asn1->len = 8;

                    asn1->value.data[0] = 0;
                    asn1->value.data[1] = 0;
                    asn1->value.data[2] = 0;
                    asn1->value.data[3] = 0;
                    asn1->value.data[4] = 0;
                    asn1->value.data[5] = 0;
                    asn1->value.data[6] = 0;
                    asn1->value.data[7] = 0;
                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;

                    break;

                case TP_INT32_TYPE_E_DATA_TYPE:  // 有符号32位数
                    asn1      = (tAsn1Datan *)iec92_pt8;
                    asn1->tag = 0x85;  // int32
                    asn1->len = 5;

                    asn1->value.data[0] = 0x00;  // Ed2.0
                    asn1->value.data[1] = 0x00;
                    asn1->value.data[2] = 0x00;
                    asn1->value.data[3] = 0x00;
                    asn1->value.data[4] = 0x00;
                    //  85 05 00  xx xx xx xx

                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;
                    break;

                case TP_UINT32_TYPE_E_DATA_TYPE:  // 无符号32位数
                    asn1      = (tAsn1Datan *)iec92_pt8;
                    asn1->tag = 0x86;  // int32
                    asn1->len = 5;

                    asn1->value.data[0] = 0x00;  // Ed2.0
                    asn1->value.data[1] = 0x00;
                    asn1->value.data[2] = 0x00;
                    asn1->value.data[3] = 0x00;
                    asn1->value.data[4] = 0x00;
                    //  85 05 00  xx xx xx xx

                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;
                    break;

                case TP_UINT8_TYPE_E_DATA_TYPE:  // 无符号8位数
                    asn1      = (tAsn1Datan *)iec92_pt8;
                    asn1->tag = 0x86;  // int32
                    asn1->len = 2;

                    asn1->value.data[0] = 0x00;  // Ed2.0
                    asn1->value.data[1] = 0x00;
                    //  85 05 00  xx xx xx xx

                    ieclen += 2 + asn1->len;
                    iec92_pt8 += 2 + asn1->len;
                    iApdu += 2 + asn1->len;
                    pData->p = asn1;
                    break;

                default:  // 如果出现未知类型，结束配置
                    sprintf(s2, "slot_TYpe=%d", p_ccd_sAddr->A_Func_Slot_Type);
                    sprintf(s3, "Data type=%d", p_ccd_sAddr->E_GoDataType);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                    pData->p = 0;
                    break;
                }
            }

            if (0 >= p_GoosePub_inf->ChildCount)
            {
                break;
            }
            cfg->apdu.ChildCount = p_GoosePub_inf->ChildCount;
            if (first_run_flag == SWITCH_ON)
            {
                p_GoosePub_inf->GoosePub_len = iApdu - 4;
            }
        }
        else
        {
            if (first_run_flag == SWITCH_ON)
            {
                p_GoosePub_inf->GoosePub_len = 0;
            }
            sprintf(s1, "GOOSEPub=%d", loop_i + 1);
            sprintf(s2, "APDULengthTooLong");
            sprintf(s3, "len=%d", len);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            GOOSEPub_Inf_Err_Flag = SWITCH_ON;
        }

        iec92_pt8        = (uint8 *)&framehead->pdat[0];
        value_32_to_8_pt = (STRUCT_32_TO_8 *)iec92_pt8;

        cfg->apduLength = iApdu;

        value_16_to_8_pt          = (STRUCT_16_TO_8 *)&cfg->head->length;
        value_16_to_8_pt->value_h = (uint8)(ieclen >> 8);
        value_16_to_8_pt->value_l = (uint8)ieclen;

        cfg->cfgFlag = SWITCH_ON;
        // 以太网长度
        data->eth_length = ieclen;  // 所组成的报文最后一个字节必须有效，
        GoosePub_ID++;
        if (GoosePub_ID >= PII_MAX_GOOSE_PUB_NUM)
        {
            sprintf(s1, "GOOSEPUB_CCD_1");
            sprintf(s2, "GoosePub_ID=%d", GoosePub_ID);
            sprintf(s3, ">=8 over");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
    }

    all_ccd_GoosePub_inf.all_GoosePub_number = GoosePub_ID;  // 实际发布个数
    if (GOOSEPub_Inf_Err_Flag == SWITCH_ON)
    {
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

// ##################################################################################################
// GOOSE 发送配置
// 初始化时，按配置数据生成pii_goosePub[].frame
// 配置结构pii_gooseApduCfg[]的内容指向具体数据
// 在确定运行中data的长度不变时，其单元数据可直接存储于pii_gooseCfg[].frame
// 返回GOOSE发送的帧类型数 <= PII_MAX_GOOSE_PUB_NUM
// GOOSE数据单元配置，返回数据长度
// 返回报文长度
int32 pii_goosePubData_ccd(uint32 ChildCount, uint16 GoosePub_ID_src, uint16 GoosePub_ID_dest)
{
    int8                          s1[32];
    int8                          s2[32];
    int8                          s3[32];
    uint32                        loop_i, len = 0;
    CCD_GOOSEPUB_DATA_INF_STRUCT *p_ccd_GoosePub_data_inf;
    CCD_GOOSEPUB_INF_STRUCT      *p_GoosePub_inf;
    tGooseDataPub                *pData;
    CCD_SARRD_STRUCT             *p_GoosePub_sAddr_src;
    CCD_SARRD_STRUCT             *p_GoosePub_sAddr_dest;

    p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[GoosePub_ID_src];

    if (ChildCount >= PII_MAX_GOOSE_PUBDATA)
    {
        ChildCount = PII_MAX_GOOSE_PUBDATA;
    }
    for (loop_i = 0; loop_i < ChildCount; loop_i++)
    {
        p_ccd_GoosePub_data_inf = &p_GoosePub_inf->GoosePub_data_inf[loop_i];

        p_GoosePub_sAddr_src = &p_ccd_GoosePub_data_inf->GoosePub_sAddr;

        if ((p_GoosePub_sAddr_src->C_Road_ID == 0xff) || (p_GoosePub_sAddr_src->B_Slot_ID == 0xff) ||
            (p_GoosePub_sAddr_src->A_Func_Slot_Type == 0xff))
        {
            // 不需要填写
            pData                                   = &pii_goosePub[GoosePub_ID_dest].apdu.PubData[loop_i];
            p_GoosePub_sAddr_dest                   = &pData->GoosePub_sAddr;
            p_GoosePub_sAddr_dest->E_GoDataType     = p_GoosePub_sAddr_src->E_GoDataType;
            pData->cfg_flag                         = 0;
            p_GoosePub_sAddr_dest->B_Slot_ID        = 0xff;
            p_GoosePub_sAddr_dest->C_Road_ID        = 0xff;
            p_GoosePub_sAddr_dest->A_Func_Slot_Type = 0xff;
        }
        else
        {
            pData                                   = &pii_goosePub[GoosePub_ID_dest].apdu.PubData[loop_i];
            p_GoosePub_sAddr_dest                   = &pData->GoosePub_sAddr;
            p_GoosePub_sAddr_dest->A_Func_Slot_Type = p_GoosePub_sAddr_src->A_Func_Slot_Type;
            p_GoosePub_sAddr_dest->B_Slot_ID        = p_GoosePub_sAddr_src->B_Slot_ID;
            p_GoosePub_sAddr_dest->C_Road_ID        = p_GoosePub_sAddr_src->C_Road_ID;
            p_GoosePub_sAddr_dest->D_member_ID      = p_GoosePub_sAddr_src->D_member_ID;
            p_GoosePub_sAddr_dest->E_GoDataType     = p_GoosePub_sAddr_src->E_GoDataType;
            p_GoosePub_sAddr_dest->F_Yaban_ID       = p_GoosePub_sAddr_src->F_Yaban_ID;
            pData->cfg_flag                         = SWITCH_ON;  // 置配置标志
        }
        switch (p_GoosePub_sAddr_dest->E_GoDataType)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 数值
        case TP_DO_OUTPUT_E_DATA_TYPE:         // 开出动作
            len += 3;
            break;
        case TP_INT8_TYPE_E_DATA_TYPE:
            len += 4;  // 2.0编码应该是4个字节
            break;
        case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:  // 双点遥信
            len += 4;
            break;
        case TP_FLOAT32_TYPE_E_DATA_TYPE:
            len += 7;
            break;

        case TP_TIMESTAMP_E_DATA_TYPE:
            len += 10;
            break;

        case TP_INT32_TYPE_E_DATA_TYPE:
            len += 7;
            break;
        case TP_UINT32_TYPE_E_DATA_TYPE:
            len += 7;
            break;
        case TP_UINT8_TYPE_E_DATA_TYPE:
            len += 4;
            break;
        default:  // 未知类型，按变长整型的最大值预备空间
            sprintf(&s1[0], "GoosePub_%d", GoosePub_ID_src + 1);
            sprintf(&s2[0], "GoPub=%d", loop_i);
            sprintf(&s3[0], "DType=%d", p_GoosePub_sAddr_dest->E_GoDataType);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            len += 6;
            break;
        }
    }

    return (len);
}

// 将CCD解析后的GoosePub信息,填入GoosePub报文中
void input_GoosePub_ini_from_ccd_main(void)
{

    if (pii_goosePubConfigure_ccd(SWITCH_ON) == TRUE)
    {                                  // 第一次求GoosePub长度
        pii_goosePubConfigure_ccd(0);  // 第二次填写GoosePub的报文
        GoosePub_data_config_main();
    }
}

#ifdef DI_SLOT_FUNC_RUN
// ###################################################################
//			GoosePub报文区发送数据集初始化程序区
// ####################################################################
// 填写DI_Slot的GoosePub信息GoosePub_DI_Slot_Cfg
int8 GoosePub_data_config_DI_Slot(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_DI_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];
    uint32                    Close_C_Road_ID;

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_DICPU_NUM)
    {
        sprintf(s1, "Map GoosePub_%d DI", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_DICPU_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_DI_NUM_IN_BOARD)
    {
        sprintf(s1, "Map GoosePub_%d DI", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_DI_NUM_IN_BOARD);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_DI_data_cfg = &GoosePub_DI_Slot_Cfg[BrdCpuNo][pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                 = p_GoosePub_DI_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d DI", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    if (pGooseDataPub->GoosePub_sAddr.E_GoDataType == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
    {                                                                                                              // 如为双位置
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID = DOUBLE_YX_OPEN_D_MEMBER;  // 双点分位
    }
    else
    {
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID = TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE;  // 逻辑点
    }
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID   = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].cfg_flag                        = SWITCH_ON;
    p_GoosePub_DI_data_cfg->GsPubMapNum++;
    p_GoosePub_DI_data_cfg->cfg_flag = SWITCH_ON;
    if (pGooseDataPub->GoosePub_sAddr.E_GoDataType == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
    {                                                                          // 如为双位置
        Close_C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1;  // 合位为下一点
        p_GoosePub_DI_data_cfg = &GoosePub_DI_Slot_Cfg[BrdCpuNo][Close_C_Road_ID];
        map_ID                 = p_GoosePub_DI_data_cfg->GsPubMapNum;
        if (map_ID >= MAX_GS_PUB_MAP_NUM)
        {
            sprintf(s1, "MapGoosePub_%d DbDI", GoosePub_ID + 1);
            sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
            sprintf(s3, "Road=%d,map=%d>=%d", Close_C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
            return FALSE;
        }

        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = DOUBLE_YX_CLOSE_D_MEMBER;  // 双点合位
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
        p_GoosePub_DI_data_cfg->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;
        p_GoosePub_DI_data_cfg->GsPubMapNum++;
        p_GoosePub_DI_data_cfg->cfg_flag = SWITCH_ON;
    }
    return TRUE;
}
#endif

#ifdef	OP_SLOT_FUNC_RUN
// 填写OP_Slot的GoosePub信息GoosePub_DI_Slot_Cfg
int8 GoosePub_data_config_OP_Slot(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_OP_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_OPCPU_NUM)
    {
        sprintf(s1, "Map GoosePub_%d OP", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_OPCPU_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_OP_NUM_IN_BOARD)
    {
        sprintf(s1, "Map GoosePub_%d OP", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_OP_NUM_IN_BOARD);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_OP_data_cfg = &GoosePub_OP_Slot_Cfg[BrdCpuNo][pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                 = p_GoosePub_OP_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d OP", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;

    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID = TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE;  // 逻辑点
    
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID   = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_OP_data_cfg->SingleGsPubData[map_ID].cfg_flag                        = SWITCH_ON;
    p_GoosePub_OP_data_cfg->GsPubMapNum++;
    p_GoosePub_OP_data_cfg->cfg_flag = SWITCH_ON;
  
    return TRUE;
}

// 填写逻辑的GoosePub信息GoosePub_result_Slot_Cfg
int8 GoosePub_data_config_Logic_Result(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Logic_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_ST_LOGIC_GROUP_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_ST_LOGIC_GROUP_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_ST_LOGIC_RESULT_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_ST_LOGIC_RESULT_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Logic_data_cfg = &GoosePub_ST_Logic_Slot_Cfg[BrdCpuNo][pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                 = p_GoosePub_Logic_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;

    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID = TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE;  // 逻辑点
    
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID   = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Logic_data_cfg->SingleGsPubData[map_ID].cfg_flag                        = SWITCH_ON;
    p_GoosePub_Logic_data_cfg->GsPubMapNum++;
    p_GoosePub_Logic_data_cfg->cfg_flag = SWITCH_ON;
  
    return TRUE;
}

// 填写组合逻辑的GoosePub信息GoosePub_All_result_Slot_Cfg
int8 GoosePub_data_config_Logic_All_Result(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Logic_Total_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo != 0)
    {
        sprintf(s1, "Map GoosePub_%d All Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d!=1", BrdCpuNo + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_ST_LOGIC_RESULT_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d All Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_ST_LOGIC_RESULT_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Logic_Total_data_cfg = &GoosePub_ST_Logic_Total_Slot_Cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                 = p_GoosePub_Logic_Total_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d All Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;

    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID = TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE;  // 逻辑点
    
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID   = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Logic_Total_data_cfg->SingleGsPubData[map_ID].cfg_flag                        = SWITCH_ON;
    p_GoosePub_Logic_Total_data_cfg->GsPubMapNum++;
    p_GoosePub_Logic_Total_data_cfg->cfg_flag = SWITCH_ON;
  
    return TRUE;
}


#endif



#ifdef DO_SLOT_FUNC_RUN
// 填写DO_Slot的GoosePub信息GoosePub_DO_Slot_Relay_Ret_Cfg
int8 GoosePub_data_config_DO_Slot(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_DO_data;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    uint32                    DO_inf_type_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_DOCPU_NUM)
    {
        sprintf(s1, "Map GoosePub_%d DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_DOCPU_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_DO_NUM_IN_BOARD)
    {
        sprintf(s1, "Map GoosePub_%d DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_DO_NUM_IN_BOARD);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    DO_inf_type_ID = 0;
    switch (pGooseDataPub->GoosePub_sAddr.D_member_ID)
    {
    case DO_OUTPUT_D_MEMBER:  // 主控CPU控制DO输出
        DO_inf_type_ID = MAIN_CTRL_DO_OUTPUT_STATE;
        break;
    case DO_RELAY_STATE_D_MEMBER:  // DO插件继电器接点状态遥信
        DO_inf_type_ID = DO_SLOT_RELAY_STATE;
        break;
    case DO_LOGIC_STATE_D_MEMBER:  // DO插件逻辑状态遥信
        DO_inf_type_ID = DO_SLOT_LOGIC_STATE;
        break;
    case DO_GOOSESUB_STATE_D_MEMBER:  // DO插件GooseSub状态遥信
        DO_inf_type_ID = MAIN_CTRL_DO_GOOSESUB_STATE;
        break;

    default:
        sprintf(s1, "Map GoosePub_%d DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3,
                "Road=%d,D_mem%d>%d",
                pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1,
                pGooseDataPub->GoosePub_sAddr.D_member_ID,
                MAX_DO_SLOT_RET_INF_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_DO_data = &GoosePub_DO_Slot_Relay_Ret_Cfg[BrdCpuNo][pGooseDataPub->GoosePub_sAddr.C_Road_ID][DO_inf_type_ID];
    map_ID             = p_GoosePub_DO_data->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_DO_data->SingleGsPubData[map_ID].PubGcbIndex                         = GoosePub_ID;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].DatasetIndex                        = dataset_ID;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].p                                   = pGooseDataPub->p;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = DO_inf_type_ID;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_DO_data->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;
    p_GoosePub_DO_data->GsPubMapNum++;
    p_GoosePub_DO_data->cfg_flag = SWITCH_ON;

    return TRUE;
}
#endif

#ifdef AI_SLOT_FUNC_RUN
// 填写AI_Slot的GoosePub信息GoosePub_AI_Slot_Cfg
int8 GoosePub_data_config_AI_Slot(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_AI_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_AICPU_NUM)
    {
        sprintf(s1, "Map GoosePub_%d AI", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_AICPU_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_AI_NUM_IN_BOARD)
    {
        sprintf(s1, "Map GoosePub_%d AI", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_AI_NUM_IN_BOARD);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_AI_data_cfg = &GoosePub_AI_Slot_Cfg[BrdCpuNo][pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                 = p_GoosePub_AI_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d AI", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
        ;
    }

    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_AI_data_cfg->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;

    p_GoosePub_AI_data_cfg->GsPubMapNum++;
    p_GoosePub_AI_data_cfg->cfg_flag = SWITCH_ON;
    return TRUE;
}
#endif

// 填写主控CPU一般逻辑的GoosePub信息GoosePub_Equ_Gen_Logic_state_Cfg
int8 GoosePub_data_config_Gen_Logic_state(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Gen_Logic_state_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= 1)
    {
        sprintf(s1, "Map GoosePub_%d Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>1", BrdCpuNo + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_EQU_LOGIC_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Logic", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_EQU_LOGIC_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Gen_Logic_state_cfg = &GoosePub_Equ_Gen_Logic_State_Cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID];

    map_ID = p_GoosePub_Gen_Logic_state_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d Alm", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d Map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Gen_Logic_state_cfg->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;

    p_GoosePub_Gen_Logic_state_cfg->GsPubMapNum++;
    p_GoosePub_Gen_Logic_state_cfg->cfg_flag = SWITCH_ON;

    return TRUE;
}

// 填写主控CPU一般告警的GoosePub信息GoosePub_Equ_Gen_Alm_Cfg
int8 GoosePub_data_config_Gen_Alm(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Gen_Alm_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_MAIN_CTRL_CPU_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Alm", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_MAIN_CTRL_CPU_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_ALARM_ITEM_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Alm", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_ALARM_ITEM_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Gen_Alm_data_cfg = &GoosePub_Equ_Gen_Alm_Cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID];

    map_ID = p_GoosePub_Gen_Alm_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d Alm", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d Map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Gen_Alm_data_cfg->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;

    p_GoosePub_Gen_Alm_data_cfg->GsPubMapNum++;
    p_GoosePub_Gen_Alm_data_cfg->cfg_flag = SWITCH_ON;

    return TRUE;
}

// 填写控保虚拟开出 DO_Slot的GoosePub信息
int8 GoosePub_data_config_Virtual_DO_Relay_Slot(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Relay_MMS_Virtual_DO_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_VIRTUAL_DOCPU_NUMBER)
    {
        sprintf(s1, "GoPub_%d Virt DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_VIRTUAL_DOCPU_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_VIRTUAL_DO_NUM_IN_BORAD)
    {
        sprintf(s1, "GoPub_%d Virt DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_VIRTUAL_DO_NUM_IN_BORAD);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg =
        &GoosePub_Relay_mms_Virtual_DO_Slot_Cfg[pGooseDataPub->GoosePub_sAddr.B_Slot_ID][pGooseDataPub->GoosePub_sAddr.C_Road_ID];

    map_ID = p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "GoPub_%d Virt DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d Map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type =
        pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID    = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID    = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID  = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID   = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->SingleGsPubData[map_ID].cfg_flag                        = SWITCH_ON;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->GsPubMapNum++;
    p_GoosePub_Relay_MMS_Virtual_DO_data_cfg->cfg_flag = SWITCH_ON;

    return TRUE;
}

// 填写装置运行信息的GoosePub信息GoosePub_Equ_Run_Ana_inf_Cfg
int8 GoosePub_data_config_Run_Inf(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Equ_Inf_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_MAIN_CTRL_CPU_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Equ", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_MAIN_CTRL_CPU_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_EQU_RUN_INF_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Equ", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_EQU_RUN_INF_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Equ_Inf_data_cfg = &GoosePub_Equ_Run_Ana_inf_Cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID];

    map_ID = p_GoosePub_Equ_Inf_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d Equ", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d Map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Equ_Inf_data_cfg->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;

    p_GoosePub_Equ_Inf_data_cfg->GsPubMapNum++;
    p_GoosePub_Equ_Inf_data_cfg->cfg_flag = SWITCH_ON;
    return TRUE;
}

// 填写主控CPU版本和CCD的CRC的GoosePub信息GoosePub_Equ_Ver_crc_cfg
int8 GoosePub_data_config_Equ_Ver_CRC(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Equ_Ver_CRC_data_cfg;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_MAIN_CTRL_CPU_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Ver", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_MAIN_CTRL_CPU_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_EQU_VER_CRC_NUMBER)
    {
        sprintf(s1, "Map GoosePub_%d Ver", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_EQU_VER_CRC_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    p_GoosePub_Equ_Ver_CRC_data_cfg = &GoosePub_Equ_Ver_crc_cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID];

    map_ID = p_GoosePub_Equ_Ver_CRC_data_cfg->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d Ver", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d Map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].PubGcbIndex  = GoosePub_ID;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].DatasetIndex = dataset_ID;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].p            = pGooseDataPub->p;

    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Equ_Ver_CRC_data_cfg->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;

    p_GoosePub_Equ_Ver_CRC_data_cfg->GsPubMapNum++;
    p_GoosePub_Equ_Ver_CRC_data_cfg->cfg_flag = SWITCH_ON;

    return TRUE;
}

// 填写光功率信息的GoosePub信息GoosePub_Optiacl_Power_Inf_cfg
int8 GoosePub_data_config_Optiacl_Power(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_Optiacl_Power;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    uint32                    DO_inf_type_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_MAIN_CTRL_CPU_NUMBER)
    {
        sprintf(s1, "MapGoosePub_%d Optical", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_MAIN_CTRL_CPU_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= MAX_ETH_NETPORT_NUMBER)
    {
        sprintf(s1, "MapGoosePub_%d Optical", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, MAX_DO_NUM_IN_BOARD);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    DO_inf_type_ID = 0;
    switch (pGooseDataPub->GoosePub_sAddr.D_member_ID)
    {
    case SEND_OPTICAL_POWER_VAL_D_MEMBER:  // 发送光功率浮点数
        DO_inf_type_ID = SEND_OPTICAL_POWER_VAL_ID;
        break;
    case REC_OPTICAL_POWER_VAL_D_MEMBER:  // 接收光功率浮点数
        DO_inf_type_ID = REC_OPTICAL_POWER_VAL_ID;
        break;
    case SEND_OPTICAL_POWER_HI_ALM_D_MEMBER:  // 发送光功率越上限
        DO_inf_type_ID = SEND_OPTICAL_POWER_HIGH_ALM;
        break;
    case SEND_OPTICAL_POWER_LO_ALM_D_MEMBER:  // 发送光功率越下限
        DO_inf_type_ID = SEND_OPTICAL_POWER_LOW_ALM;
        break;
    case REC_OPTICAL_POWER_HI_ALM_D_MEMBER:  // 接收光功率越上限
        DO_inf_type_ID = REC_OPTICAL_POWER_HIGH_ALM;
        break;
    case REC_OPTICAL_POWER_LO_ALM_D_MEMBER:  // 接收光功率越下限
        DO_inf_type_ID = REC_OPTICAL_POWER_LOW_ALM;
        break;

    default:
        sprintf(s1, "Map GoosePub_%d DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3,
                "Road=%d,D_mem%d>%d",
                pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1,
                pGooseDataPub->GoosePub_sAddr.D_member_ID,
                MAX_DO_SLOT_RET_INF_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_Optiacl_Power = &GoosePub_Optiacl_Power_Inf_cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID][DO_inf_type_ID];
    map_ID                   = p_GoosePub_Optiacl_Power->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d DO", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].PubGcbIndex                         = GoosePub_ID;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].DatasetIndex                        = dataset_ID;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].p                                   = pGooseDataPub->p;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = DO_inf_type_ID;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_Optiacl_Power->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;
    p_GoosePub_Optiacl_Power->GsPubMapNum++;
    p_GoosePub_Optiacl_Power->cfg_flag = SWITCH_ON;

    return TRUE;
}

// 填写GooseSub告警信息的GoosePub信息GoosePub_Rec_GooseSub_Alm_cfg
int8 GoosePub_data_config_GooseSub_Inf_Alm(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_GooseSub_Inf;
    uint32                    BrdCpuNo;
    uint32                    map_ID;
    uint32                    DO_inf_type_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];

    BrdCpuNo = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;  // 插件序号
    if (BrdCpuNo >= MAX_MAIN_CTRL_CPU_NUMBER)
    {
        sprintf(s1, "MapGoosePub_%d GoSub", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d", dataset_ID + 1);
        sprintf(s3, "Slot=%d>%d", BrdCpuNo + 1, MAX_MAIN_CTRL_CPU_NUMBER);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= PII_MAX_GOOSE_SUB_NUM)
    {
        sprintf(s1, "MapGoosePub_%d GoSub", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, PII_MAX_GOOSE_SUB_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    DO_inf_type_ID = 0;

    switch (pGooseDataPub->GoosePub_sAddr.D_member_ID)
    {
    case GOOSESUB_ALL_BREAK_D_MEMBER:  // GooseSub断链总标志
        DO_inf_type_ID = EACH_GOOSESUB_ALL_NET_BREAK_ALM;
        break;
    case GOOSESUB_REC_CFG_ERR_D_MEMBER:  // GooseSub接收配置异常
        DO_inf_type_ID = EACH_GOOSESUB_REC_CFG_ERR_ALM;
        break;
    case GOOSESUB_REC_DATA_ERR_D_MEMBER:  // GooseSub接收数据错标志
        DO_inf_type_ID = EACH_GOOSESUB_DATA_ERR_ALM;
        break;
    case GOOSESUB_ST_SQ_LONG_TIME_ERR_D_MEMBER:  // GooseSubSTSQ长期异常标志
        DO_inf_type_ID = EACH_GOOSESUB_STSQ_LONG_TIME_ERR_ALM;
        break;
    case GOOSESUB_NET_STORM_D_MEMBER:  // GooseSub网络风暴标志
        DO_inf_type_ID = EACH_GOOSESUB_NET_STORM_ALM;
        break;
    case GOOSESUB_ALL_ALARM_D_MEMBER:  // GooseSub模块告警总
        DO_inf_type_ID = EACH_GOOSESUB_ALL_ALM;
        break;
    case GOOSESUB_TEST_NOT_SAME_D_MEMBER:  // GooseSub检修不一致
        DO_inf_type_ID = EACH_GOOSESUB_TEST_NOT_SAME;
        break;
    default:
        sprintf(s1, "Map GoosePub_%d GoSub", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,D_mem%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, pGooseDataPub->GoosePub_sAddr.D_member_ID, GOOSESUB_ALM_COUNT);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_GooseSub_Inf = &GoosePub_Rec_GooseSub_Alm_cfg[pGooseDataPub->GoosePub_sAddr.C_Road_ID][DO_inf_type_ID];
    map_ID                  = p_GoosePub_GooseSub_Inf->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d GoSub", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,Slot=%d", dataset_ID + 1, BrdCpuNo + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].PubGcbIndex                         = GoosePub_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].DatasetIndex                        = dataset_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].p                                   = pGooseDataPub->p;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = DO_inf_type_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;
    p_GoosePub_GooseSub_Inf->GsPubMapNum++;
    p_GoosePub_GooseSub_Inf->cfg_flag = SWITCH_ON;

    return TRUE;
}

#ifdef	FT3_SUB_FUNC_RUN
// 填写GooseSub告警信息的GoosePub信息GoosePub_Rec_GooseSub_Alm_cfg
int8 GoosePub_data_config_FT3Sub_Inf_Alm(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID)
{
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_GooseSub_Inf;
    uint32                    map_ID;
    int8                      s1[32];
    int8                      s2[32];
    int8                      s3[32];


    if (pGooseDataPub->GoosePub_sAddr.B_Slot_ID >= MAX_FT3_PORT_NUMBER)
    {
        sprintf(s1, "MapGoosePub_%d FT3Sub", GoosePub_ID + 1);	
		sprintf(s2, "LineNO=%d", dataset_ID + 1);
		sprintf(s3, "FT3Sub_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.B_Slot_ID + 1, MAX_FT3_PORT_NUMBER);      
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }
    if (pGooseDataPub->GoosePub_sAddr.C_Road_ID >= FT3SUB_ALM_COUNT)
    {
        sprintf(s1, "MapGoosePub_%d FT3Sub", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,FT3_ID=%d", dataset_ID + 1, pGooseDataPub->GoosePub_sAddr.B_Slot_ID + 1);
        sprintf(s3, "Road_ID=%d>%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, FT3SUB_ALM_COUNT);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (const int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 0, 0, 0);
        return FALSE;
    }

	p_GoosePub_GooseSub_Inf = &GoosePub_Rec_FT3Sub_Alm_cfg[pGooseDataPub->GoosePub_sAddr.B_Slot_ID][pGooseDataPub->GoosePub_sAddr.C_Road_ID];
    map_ID                  = p_GoosePub_GooseSub_Inf->GsPubMapNum;
    if (map_ID >= MAX_GS_PUB_MAP_NUM)
    {
        sprintf(s1, "Map GoosePub_%d FT3Sub", GoosePub_ID + 1);
        sprintf(s2, "LineNO=%d,FT3_ID=%d", dataset_ID + 1, pGooseDataPub->GoosePub_sAddr.B_Slot_ID + 1);
        sprintf(s3, "Road=%d,map=%d>=%d", pGooseDataPub->GoosePub_sAddr.C_Road_ID + 1, map_ID, MAX_GS_PUB_MAP_NUM);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
        return FALSE;
    }

    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].PubGcbIndex                         = GoosePub_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].DatasetIndex                        = dataset_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].p                                   = pGooseDataPub->p;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.A_Func_Slot_Type = pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.B_Slot_ID        = pGooseDataPub->GoosePub_sAddr.B_Slot_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.C_Road_ID        = pGooseDataPub->GoosePub_sAddr.C_Road_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.D_member_ID      = pGooseDataPub->GoosePub_sAddr.D_member_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.E_GoDataType     = pGooseDataPub->GoosePub_sAddr.E_GoDataType;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].GoosePub_ccd_sAddr.F_Yaban_ID       = pGooseDataPub->GoosePub_sAddr.F_Yaban_ID;
    p_GoosePub_GooseSub_Inf->SingleGsPubData[map_ID].cfg_flag                            = SWITCH_ON;
    p_GoosePub_GooseSub_Inf->GsPubMapNum++;
    p_GoosePub_GooseSub_Inf->cfg_flag = SWITCH_ON;

    return TRUE;
}
#endif

void GoosePub_data_config_main(void)
{
    uint32         loop_GoosePub;
    uint32         loop_dataset;
    tGooseApduCfg *pGoosePubCfg;
    tGooseDataPub *pGooseDataPub;
    int8           s1[32];
    int8           s2[32];
    int8           s3[32];

    for (loop_GoosePub = 0; loop_GoosePub < all_ccd_GoosePub_inf.all_GoosePub_number; loop_GoosePub++)
    {
        if (SWITCH_ON != pii_goosePub[loop_GoosePub].cfgFlag)
        {  // 没有配置
            continue;
        }
        pGoosePubCfg = &pii_goosePub[loop_GoosePub].apdu;
        for (loop_dataset = 0; loop_dataset < pGoosePubCfg->ChildCount; loop_dataset++)
        {
            pGooseDataPub = &pGoosePubCfg->PubData[loop_dataset];
            switch (pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type)
            {
#ifdef DI_SLOT_FUNC_RUN
            case DI_SLOT_A_TYPE:  // DI插件
                GoosePub_data_config_DI_Slot(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
#endif

#ifdef OP_SLOT_FUNC_RUN
            case OP_SLOT_A_TYPE:  // 操作插件
                GoosePub_data_config_OP_Slot(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
			case	EQU_LOGIC_RESULT_A_TYPE:			//逻辑
				GoosePub_data_config_Logic_Result(pGooseDataPub, loop_GoosePub, loop_dataset);
				break;
			case	EQU_LOGIC_ALL_RESULT_A_TYPE:			//逻辑合成
				GoosePub_data_config_Logic_All_Result(pGooseDataPub, loop_GoosePub, loop_dataset);
				break;
#endif

#ifdef DO_SLOT_FUNC_RUN
            case DO_SLOT_A_TYPE:  // DO插件
                GoosePub_data_config_DO_Slot(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
#endif

#ifdef RELAY_MMS_FUNC_RUN
            case VIRTUAL_DO_SLOT_RELAY_A_TYPE:
                GoosePub_data_config_Virtual_DO_Relay_Slot(pGooseDataPub, loop_GoosePub, loop_dataset);  // 虚拟控保MMS开出
                break;
#endif
#ifdef AI_SLOT_FUNC_RUN
            case AI_SLOT_A_TYPE:  // 直流小信号
                GoosePub_data_config_AI_Slot(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
#endif
			case EQU_COMMON_LOGIC_INF_A_TYPE:			//通用逻辑信息
				 GoosePub_data_config_Gen_Logic_state(pGooseDataPub, loop_GoosePub, loop_dataset);
				break;

            case EQU_ALM_INF_A_TYPE:  // 装置一般告警信息
                GoosePub_data_config_Gen_Alm(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;

            case EQU_RUN_INF_A_TYPE:  // 装置运行信息
                GoosePub_data_config_Run_Inf(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
            case EQU_VER_CRC_A_TYPE:  // 装置版本和CRC
                GoosePub_data_config_Equ_Ver_CRC(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
            case OPTICAL_POWER_INF_A_TYPE:  // 光功率信息
                GoosePub_data_config_Optiacl_Power(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
            case GOOSESUB_ALM_INF_A_TYPE:  // GooseSub告警信息
                GoosePub_data_config_GooseSub_Inf_Alm(pGooseDataPub, loop_GoosePub, loop_dataset);
                break;
			case FT3SUB_ALM_INF_A_TYPE:  // FT3Sub告警信息
#ifdef	FT3_SUB_FUNC_RUN
                GoosePub_data_config_FT3Sub_Inf_Alm(pGooseDataPub, loop_GoosePub, loop_dataset);
#endif
                break;
			case	TIME_MANAGE_INF_A_TYPE:		//对时管理
#ifdef	KAIPU_TEST_MODE
				GoosePub_data_config_Time_Manage(pGooseDataPub, loop_GoosePub, loop_dataset);
#endif
				break;
            default:
                sprintf(s1, "default_GoosePub_%d", loop_GoosePub + 1);
                sprintf(s2, "LineNO=%d not found", loop_dataset + 1);
                sprintf(s3, "A_Func=%d NotFound", pGooseDataPub->GoosePub_sAddr.A_Func_Slot_Type);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, (int8 *)&s1[0], (int8 *)&s2[0], (int8 *)&s3[0], 1, 0, 0);
                break;
            }
        }
    }
}

// ######################################################################################
//		GoosePub初始化程序
// #######################################################################################
// DI插件GoosePub初始化
void GoosePub_Di_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
#ifdef DI_SLOT_FUNC_RUN
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;
    uint32 u32TempValue = 0;
    uint8  cpuNo, cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cpuNo = 0; cpuNo < MAX_DICPU_NUM; cpuNo++)
    {
        for (cfgNo = 0; cfgNo < MAX_DI_NUM_IN_BOARD; cfgNo++)
        {
            p_GoosePub_data = &GoosePub_DI_Slot_Cfg[cpuNo][cfgNo];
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
                        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
                        switch (TempDataType)
                        {
                        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 单位置
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                        case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:  // 双位置
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            u32TempValue = 0x00000600;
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

                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
#endif
}

#ifdef	OP_SLOT_FUNC_RUN

// 操作插件GoosePub初始化
void GoosePub_OP_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;
    uint8  cpuNo, cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cpuNo = 0; cpuNo < MAX_OPCPU_NUM; cpuNo++)
    {
        for (cfgNo = 0; cfgNo < MAX_OP_NUM_IN_BOARD; cfgNo++)
        {
            p_GoosePub_data = &GoosePub_OP_Slot_Cfg[cpuNo][cfgNo];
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
                        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
                        switch (TempDataType)
                        {
                        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 单位置
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                        default:
                            break;
                        }
                    }
                }
            }
        }
    }

}


// 装置合成逻辑GoosePub初始化
void GoosePub_ST_Logic_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8                     k;
    uint8                     TempMapNum;
    uint8                     TempDataType;  // add by zhangwei 12/6/11 15:40
	uint32					  cpuNo;
    uint32                    cfgNo;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

	for (cpuNo = 0; cpuNo < MAX_ST_LOGIC_GROUP_NUMBER; cpuNo++)
    {
		for (cfgNo = 0; cfgNo < MAX_ST_LOGIC_RESULT_NUMBER; cfgNo++)
		{
			p_GoosePub_data = &GoosePub_ST_Logic_Slot_Cfg[cpuNo][cfgNo];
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
					if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
					{
						TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型;
						switch (TempDataType)
						{
						case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
							if (UsedVal != 1)
							{
								break;
							}
							if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

						default:
							break;
						}
					}
				}
			}
		}
    }
}


// 装置合成逻辑GoosePub初始化
void GoosePub_ST_Logic_Total_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8                     k;
    uint8                     TempMapNum;
    uint8                     TempDataType;  // add by zhangwei 12/6/11 15:40
    uint8                     cfgNo;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cfgNo = 0; cfgNo < MAX_ST_LOGIC_RESULT_NUMBER; cfgNo++)
    {
        p_GoosePub_data = &GoosePub_ST_Logic_Total_Slot_Cfg[cfgNo];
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
                    TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型;
                    switch (TempDataType)
                    {
                    case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                    default:
                        break;
                    }
                }
            }
        }
    }
}
#endif


// DO插件继电器返校GoosePub初始化
void GoosePub_DO_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
#ifdef DO_SLOT_FUNC_RUN
    uint32                    k;
    uint8                     TempMapNum;
    uint8                     TempDataType;
    uint32                    cpuNo, cfgNo;
    uint32                    loop_Item;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cpuNo = 0; cpuNo < MAX_DOCPU_NUM; cpuNo++)
    {
        for (cfgNo = 0; cfgNo < MAX_DO_NUM_IN_BOARD; cfgNo++)
        {
            for (loop_Item = 0; loop_Item < MAX_DO_SLOT_RET_INF_NUMBER; loop_Item++)
            {
                p_GoosePub_data = &GoosePub_DO_Slot_Relay_Ret_Cfg[cpuNo][cfgNo][loop_Item];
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
                        if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                        {
                            TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
                            switch (TempDataType)
                            {
                            case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 单位置
                                if (UsedVal != 1)
                                {
                                    break;
                                }
                                if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                            case TP_TIMESTAMP_E_DATA_TYPE:  // 时间戳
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

                            default:
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
#endif
}

// 直流小信号插件
void GoosePub_Dt_Init(float32 f32Val, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
#ifdef AI_SLOT_FUNC_RUN
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;  // add by zhangwei 12/6/11 15:40
    uint32 u32TempValue = 0;
    uint8  cpuNo, cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cpuNo = 0; cpuNo < MAX_AICPU_NUM; cpuNo++)
    {
        for (cfgNo = 0; cfgNo < MAX_AI_NUM_IN_BOARD; cfgNo++)
        {
            p_GoosePub_data = &GoosePub_AI_Slot_Cfg[cpuNo][cfgNo];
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
                    if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                    {
                        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;
                        switch (TempDataType)
                        {
                        case TP_FLOAT32_TYPE_E_DATA_TYPE:  // 浮点数
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            // IEC61850为大端
                            if (asn1_writeFloatn(f32Val, pSingleGsPubData->p) == FALSE)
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
                            u32TempValue = (uint32)f32Val;
                            // asn1_writeInt(u32TempValue ,pSingleGsPubData->p);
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
                            u32TempValue = (uint32)f32Val;
                            // asn1_writeInt(u32TempValue ,pSingleGsPubData->p);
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
                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
#endif
}


// 装置普通逻辑点GoosePub初始化
void GoosePub_Equ_Logic_state_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;  // add by zhangwei 12/6/11 15:40
    uint8  cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cfgNo = 0; cfgNo < MAX_EQU_LOGIC_NUMBER; cfgNo++)
    {
        p_GoosePub_data = &GoosePub_Equ_Gen_Logic_State_Cfg[cfgNo];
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
                if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                {
                    TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型;
                    switch (TempDataType)
                    {
                    case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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


// 装置告警GoosePub初始化
void GoosePub_Equ_Alm_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;  // add by zhangwei 12/6/11 15:40
    uint32 u32TempValue = 0;
    uint8  cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cfgNo = 0; cfgNo < MAX_ALARM_ITEM_NUMBER; cfgNo++)
    {
        p_GoosePub_data = &GoosePub_Equ_Gen_Alm_Cfg[cfgNo];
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
                if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                {
                    TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型;
                    switch (TempDataType)
                    {
                    case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                    case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        u32TempValue = (u32TempValue << 22) | 0x06000000;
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

                    default:
                        break;
                    }
                }
            }
        }
    }
}

// 装置运行电压、温度模拟量信息
void GoosePub_Equ_Run_Ana_Inf_Init(float32 f32Val, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8  k;
    uint8  TempMapNum;
    uint8  TempDataType;  // add by zhangwei 12/6/11 15:40
    uint32 u32TempValue = 0;
    uint32 cfgNo;

    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (cfgNo = 0; cfgNo < MAX_EQU_RUN_INF_NUMBER; cfgNo++)
    {
        p_GoosePub_data = &GoosePub_Equ_Run_Ana_inf_Cfg[cfgNo];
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
                if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                {
                    TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;
                    switch (TempDataType)
                    {
                    case TP_FLOAT32_TYPE_E_DATA_TYPE:  // 浮点数
                        if (UsedVal != 1)
                        {
                            break;
                        }
                        // IEC61850为大端
                        if (asn1_writeFloatn(f32Val, pSingleGsPubData->p) == FALSE)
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
                        u32TempValue = (uint32)f32Val;
                        // asn1_writeInt(u32TempValue ,pSingleGsPubData->p);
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
                        u32TempValue = (uint32)f32Val;
                        // asn1_writeInt(u32TempValue ,pSingleGsPubData->p);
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
                    default:
                        break;
                    }
                }
            }
        }
    }
}


// 装置运行电压、温度模拟量信息
void GoosePub_Optical_Power_Inf_Init(uint8 stVal, float32 f32Val, uint8 UsedVal)
{
    uint32                    loop_port;
    uint32                    loop_Item;
    uint8                     k;
    uint8                     TempMapNum;
    uint8                     TempDataType;
    uint32                    u32TempValue = 0;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (loop_port = 0; loop_port < MAX_ETH_NETPORT_NUMBER; loop_port++)
    {
        for (loop_Item = 0; loop_Item < MAX_OPTICAL_POWER_ITEM; loop_Item++)
        {
            p_GoosePub_data = &GoosePub_Optiacl_Power_Inf_cfg[loop_port][loop_Item];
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
                    if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                    {
                        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;
                        switch (TempDataType)
                        {
                        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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
                        case TP_FLOAT32_TYPE_E_DATA_TYPE:  // 浮点数
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            // IEC61850为大端
                            if (asn1_writeFloatn(f32Val, pSingleGsPubData->p) == FALSE)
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
                            u32TempValue = (uint32)f32Val;
                            // asn1_writeInt(u32TempValue ,pSingleGsPubData->p);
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
                            u32TempValue = (uint32)f32Val;
                            // asn1_writeInt(u32TempValue ,pSingleGsPubData->p);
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
}

// 接收GooseSub告警状态GoosePub初始化
void GoosePub_Rec_GooseSub_Alm_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8                     k;
    uint8                     TempMapNum;
    uint8                     TempDataType;  // add by zhangwei 12/6/11 15:40
    uint8                     loop_Item;
    uint32                    loop_Goose;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (loop_Goose = 0; loop_Goose < PII_MAX_GOOSE_SUB_NUM; loop_Goose++)
    {
        for (loop_Item = 0; loop_Item < GOOSESUB_ALM_COUNT; loop_Item++)
        {
            p_GoosePub_data = &GoosePub_Rec_GooseSub_Alm_cfg[loop_Goose][loop_Item];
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
                    if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                    {
                        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型;
                        switch (TempDataType)
                        {
                        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
}

#ifdef	FT3_SUB_FUNC_RUN
// 接收FT3Sub告警状态GoosePub初始化
void GoosePub_Rec_FT3Sub_Alm_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal)
{
    uint8                     k;
    uint8                     TempMapNum;
    uint8                     TempDataType;  // add by zhangwei 12/6/11 15:40
    uint8                     loop_Item;
    uint32                    loop_FT3Sub;
    GOOSEPUB_DATA_CFG_STRUCT *p_GoosePub_data;
    TSINGLEGSPUBDATA_STRUCT  *pSingleGsPubData;

    for (loop_FT3Sub = 0; loop_FT3Sub < MAX_FT3_PORT_NUMBER; loop_FT3Sub++)
    {
        for (loop_Item = 0; loop_Item < FT3SUB_ALM_COUNT; loop_Item++)
        {
            p_GoosePub_data = &GoosePub_Rec_FT3Sub_Alm_cfg[loop_FT3Sub][loop_Item];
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
                    if (pSingleGsPubData)  // 2009-10-22 19:37:21 hx not vxworks
                    {
                        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型;
                        switch (TempDataType)
                        {
                        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
                            if (UsedVal != 1)
                            {
                                break;
                            }
                            if (asn1_writeBooln(stVal, pSingleGsPubData->p, TRUE) == FALSE)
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

                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
}
#endif

// 初始化程序时调用GoosePub
void GoosePub_Init_main(void)
{
    UTC_TIME UtcTime;

    UtcTime.utc_secs = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
    UtcTime.uSec_100 = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;

    GoosePub_Dt_Init(0.0f, &UtcTime, 1);  // 直流量的Goose发布
    GoosePub_Equ_Alm_Init(0, &UtcTime, 1);
	GoosePub_Equ_Logic_state_Init(0, &UtcTime, 1);  // 第一次填写告警信息
    GoosePub_Di_Init(0, &UtcTime, 1);
    GoosePub_DO_Init(0, &UtcTime, 1);
    GoosePub_Equ_Run_Ana_Inf_Init(0.0f, &UtcTime, 1);  // 装置运行电压、温度模拟量信息
    GoosePub_Equ_ver_CRC_Init(&UtcTime, 1);            // 装置信息的Goose发布

#ifdef	OP_SLOT_FUNC_RUN
    GoosePub_OP_Init(0, &UtcTime, 1);
    GoosePub_ST_Logic_Init(0, &UtcTime, 1);             // 逻辑
    GoosePub_ST_Logic_Total_Init(0, &UtcTime, 1);      // 合成逻辑
#endif


    GoosePub_Optical_Power_Inf_Init(0, 0.0, 1);      // 光功率
    GoosePub_Rec_GooseSub_Alm_Init(0, &UtcTime, 1);  // 接收GooseSub告警状态
#ifdef	FT3_SUB_FUNC_RUN
	GoosePub_Rec_FT3Sub_Alm_Init(0, &UtcTime, 1);
#endif

#ifdef	KAIPU_TEST_MODE
	GoosePub_Time_Manage_Init(0, &UtcTime, 1);
#endif
}

#endif
