#include <stdio.h>
#include <string.h>
#include "../app_common_prog/must_all_include.h"

ALL_CCD_EQU_INF_STRUCT All_ccd_Equ_inf;
ALL_SEG_INF_STRUCT     all_seg_inf;
uint32                 global_tmp_Val[10];
uint8                  start_name[XML_MAX_NAME_LEN];
uint8                  sub_flag;  // Goose或Sv的订阅标志 SWITCH_ON

uint32 ccd_crc_wr_number;

void get_line_inf(void *data, const char **attr);
void deal_GooseSub_intAddr_seg_5(void);
void deal_SVPub_seg_physconn_5(uint8 *buff);
void get_SVPub_address_6(uint8 *buff);
void input_ccd_title(void);
void XMLCALL ixml_element_begin_SVPub(void *data, const char *el, const char **attr);


void init_ccd_param(void)
{
    memset(&All_ccd_Equ_inf, 0, sizeof(All_ccd_Equ_inf));
    memset((int8 *)&all_seg_inf, 0, sizeof(all_seg_inf));
    memset((int8 *)&All_ccd_Equ_inf, 0, sizeof(All_ccd_Equ_inf));
#ifdef GOOSEPUB_FUNC_RUN
    memset((int8 *)&all_ccd_GoosePub_inf, 0, sizeof(all_ccd_GoosePub_inf));
#endif
#ifdef GOOSESUB_FUNC_RUN
    memset((int8 *)&all_ccd_GooseSub_inf, 0, sizeof(all_ccd_GooseSub_inf));
#endif
#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
	memset((int8 *)&all_ccd_SVPub_inf,0,sizeof(all_ccd_SVPub_inf));
#endif
//    ccd_crc_wr_number = 0;
//    input_ccd_title();
}

// #######################################################################################
//			计算CCD的CRC程序
// #########################################################################################
void input_ccd_title(void)
{
    ccd_crc_wr_number += sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "%s", CCD_TITLE);
}

// el--标签 attr--属性
//<feed version="2.0" ctxt-id="9212" template-id="default" feed-type="ftti">
// el="feed",attr[0]="version",attr[1]="2.0"
// 处理<>
static void XMLCALL ccd_crc_start(void *data, const char *el, const char **attr)
{
    TY_SAX_LINE               *pSaxLine;
    TY_SAX_MARK               *pSaxMark;
    uint16                     loop_i;
    uint16                     loop_k;
    uint8                      delet_flag=0;
    uint8                      sel_flag=0;
    const GOOSEPUB_DATA_TYPE_STRUCT *p_content_name = NULL, *p_content_name_bak = NULL;
    const GOOSEPUB_DATA_TYPE_STRUCT *p_seg_name = NULL;
    uint16                     delete_content_number;
    uint8                      find_delet_content_flag;

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)pSaxLine->depth]);

    strncpy((char *)pSaxMark->szName, el, XML_MAX_NAME_LEN);
    pSaxMark->szName[XML_MAX_NAME_LEN - 1] = '\0';  // 最后字符串置0
    memcpy((char *)&start_name[0], (char *)pSaxMark->szName, XML_MAX_NAME_LEN);

    memset(&(pSaxMark->szSign[0]), 0, sizeof(pSaxMark->szSign));

    get_line_inf(data, attr);
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], "CRC") == 0)
    {  // 为crc
        pSaxLine->depth++;
        return;
    }

    if (strcmp((char *)pSaxMark->szName, "GOOSESUB") == 0)
    {  // GooseSub
        sub_flag = SWITCH_ON;
    }
    if (strcmp((char *)pSaxMark->szName, "SVSUB") == 0)
    {  // GooseSub
        sub_flag = SWITCH_ON;
    }

    ccd_crc_wr_number += sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "<%s", all_seg_inf.ccd_line_inf.ccd_seg_name);
    // 查找是否有删除的字段
    delete_content_number = 0;
    for (loop_k = 0; loop_k < CCD_CRC_DELET_SEG_NAME_NUMBER; loop_k++)
    {

        delet_flag = 0;
        p_seg_name = &ccd_crc_del_seg_name[loop_k];
        sel_flag   = p_seg_name->data_ID;  // SWITCH_ON--选取字段，其它删除
        if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&p_seg_name->data_type_name[0]) == 0)
        {
            switch (loop_k)
            {
            case 0:  // IED字段
                p_content_name_bak    = &ccd_crc_del_IED_name[0];
                delet_flag            = SWITCH_ON;
                delete_content_number = CCD_CRC_DEL_IED_NUMBER;
                break;
            case 1:  // FCDA字段
                if (sub_flag != SWITCH_ON)
                {  // 不是Goose、SV订阅 查找下一个
                    continue;
                }
                p_content_name_bak    = &ccd_crc_del_FCDA_name[0];  // 只选择bType
                delet_flag            = SWITCH_ON;
                delete_content_number = CCD_CRC_DEL_FCDA_NUMBER;
                break;
            case 2:  // intAddr字段
                p_content_name_bak    = &ccd_crc_del_intAddr_name[0];
                delet_flag            = SWITCH_ON;
                delete_content_number = CCD_CRC_DEL_intAddr_NUMBER;
                break;
            default:
                break;
            }
            break;
        }
    }

    for (loop_i = 0; loop_i < all_seg_inf.ccd_line_inf.inf_number; loop_i++)
    {
        if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i].szName[0], "desc") == 0)
        {
            continue;
        }

        if (delet_flag == SWITCH_ON)
        {  // 有删除字段
            find_delet_content_flag = 0;
            p_content_name          = p_content_name_bak;
            for (loop_k = 0; loop_k < delete_content_number; loop_k++)
            {  // 查找删除字段
                if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i].szName[0], (char *)&p_content_name->data_type_name[0]) == 0)
                {
                    find_delet_content_flag = SWITCH_ON;
                    break;  // 需要删除
                }
                p_content_name++;  // 下一个指针
            }
            if (sel_flag == SWITCH_ON)
            {  // 该字符选择
                if (find_delet_content_flag != SWITCH_ON)
                {  // 找到需要选择的字段
                    continue;
                }
            }
            else
            {  // 该字符删除
                if (find_delet_content_flag == SWITCH_ON)
                {  // 找到需要删除的字段
                    continue;
                }
            }
        }
        ccd_crc_wr_number +=
            sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "%s=", &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i].szName[0]);
        ccd_crc_wr_number +=
            sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "\"%s\"", &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i].iec_61850_code[0]);
    }
    ccd_crc_wr_number += sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], ">");
    pSaxLine->depth++;
}

//</feed>，
// el="feed"
// 处理 </>
static void XMLCALL ccd_crc_end(void *data, const char *el)
{
    TY_SAX_LINE *pSaxLine;
    TY_SAX_MARK *pSaxMark;

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)pSaxLine->depth]);

    strncpy((char *)pSaxMark->szName, el, XML_MAX_NAME_LEN);
    pSaxMark->szName[XML_MAX_NAME_LEN - 1] = '\0';  // 最后字符串置0

    if (strcmp((char *)pSaxMark->szName, "CRC") == 0)
    {  // 为crc 不填写
        pSaxLine->depth--;
        return;
    }
    if (strcmp((char *)&start_name[0], (char *)pSaxMark->szName) == 0)
    {
        ccd_crc_wr_number = ccd_crc_wr_number - 1;
        ccd_crc_wr_number += sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "/>");  // 同一字段
    }
    else
    {
        ccd_crc_wr_number += sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "</%s>", pSaxMark->szName);
    }

    if (strcmp((char *)pSaxMark->szName, "GOOSESUB") == 0)
    {  // GooseSub结束 清标志
        sub_flag = 0;
    }
    if (strcmp((char *)pSaxMark->szName, "SVSUB") == 0)
    {  // SvSub结束 清标志
        sub_flag = 0;
    }
    memset(&(pSaxLine->marks[(uint8)pSaxLine->depth]), 0, sizeof(TY_SAX_MARK));
    pSaxLine->depth--;
}

// 处理一个<>和</>之间的字段的子函数
void XMLCALL ccd_crc_pushback_main(void *data, const char *s, int len)
{
    TY_SAX_LINE *pSaxLine;
    TY_SAX_MARK *pSaxMark;
    uint8        szText[256];

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)(pSaxLine->depth - 1)]);
    strncpy((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&pSaxMark->szName[0], XML_MAX_NAME_LEN);
    memset(szText, 0, sizeof(szText));
    memcpy(szText, s, len);
    szText[len] = '\0';
    ccd_crc_wr_number += sprintf((char *)&sdam0_FileRd_Buf[ccd_crc_wr_number], "%s", szText);
    start_name[0] = 0;
}

// 这个函数是设置处理一个<>和</>之间的字段的回调
static void XMLCALL ccd_crc_data(void *data, const char *s, int len)
{
    while (len)
    {
        if ((*s != ' ') && (*s != '\t') && (*s != '\n') && (*s != '\r'))
            break;
        s++;
        len--;
    }

    if (len > 0)
    {
        ccd_crc_pushback_main(data, s, len);
    }
}

/*
 * 兼容保留：
 * 当前 Core1 主路径已改为通过 common 统一读取 configured.ccd。
 * 旧入口继续保留，避免影响历史调试路径，但不再承担主链路职责。
 */
// 读CCD文件，返回数据区指针
uint8 *read_ccd_file(void)
{
    uint8 *p_file_content = NULL;
    uint32 filelen, FileCrc;
    int32  ret_val;
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];

    // 读取CCD配置文件
    p_file_content = read_mu_st_file_prog(FAT_CCD1_ID, &ret_val, &filelen, &FileCrc);  // configure.ccd

    if ((p_file_content == NULL) || (ret_val != SWITCH_ON))
    {
        tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_READ_CCD_CFG_ERROR_NUMBER] += 1;  // configure.ccd出错
        //		p_file_content =read_mu_st_file_prog(FAT_CCD2_ID, &ret_val,&filelen,&FileCrc);			//读configure.ccd
        if ((p_file_content == NULL) || (ret_val != 0))
        {
            tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_READ_CCD_CFG_ERROR_NUMBER] += 10;  // configure.ccd出错
            sprintf(s1, "read ccd file prog");
            sprintf(s2, "configured.ccd not found");
            sprintf(s3, "ret_code=%d", ret_val);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return NULL;
        }
    }

    All_ccd_Equ_inf.ccd_crc_inf.ccd_file_crc = FileCrc;
    All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len = filelen;

    All_ccd_Equ_inf.ccd_crc_inf.new_ccd_file_crc = FileCrc;
    All_ccd_Equ_inf.ccd_crc_inf.new_ccd_file_len = filelen;

    return p_file_content;
}

// 计算ccd的CRC
void cal_ccd_crc_main(uint32 *crc, uint8 *p_ccd)
{
    int8        s1[32];
    int8        s2[32];
    int8        s3[32];
    TY_SAX_LINE saxLine;
    XML_Parser  p;
    uint32      send_Len = 0;
    uint32      remain_Len;
    uint16      len;
    int         loop_i;

    int8 isError = SWITCH_OFF;

    p = XML_ParserCreate(NULL);  // 创建XML句柄
    if (!p)
    {
        sprintf(s1, "cal_ccd_crc_main prog");
        sprintf(s2, "XML FILE");
        sprintf(s3, "handle creat err ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }

    ccd_crc_wr_number = 0;
    input_ccd_title();
    memset(&saxLine, 0, sizeof(saxLine));
    XML_SetUserData(p, &saxLine);                          //
    XML_SetElementHandler(p, ccd_crc_start, ccd_crc_end);  // 指定遇到开始或结束标签时执行的回调函数
    XML_SetCharacterDataHandler(p, ccd_crc_data);          // 当解析器遇到字符时需要执行的函数

    //  第二个参数是用户指定的Buffer指针， 第三个是这块Buffer中实际内容的字节数，最后参数代表是否这块Buffer已经结束。
    // 比如要解析的XML文件太大，但内存比较吃紧，Buffer比较小，则可以循环读取文件，然后丢给Parser，
    // 在文件读取结束前，isFinal参数为FALSE，反之为TRUE。

    // chengenmin 2025-10-17
    for (;;)
    {
        remain_Len = All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len - send_Len;
        if (remain_Len > 4 * 1024)
        {
            //chengenmin 2026-06-10
            //处理字符串分割的问题
            for (loop_i = 0; loop_i<4 * 1024; loop_i++)
            {
                if (p_ccd[send_Len + 4 * 1024 - 1 - loop_i] == 0x0A)
                    break;
            }
            if (XML_Parse(p, (const char *)(p_ccd + send_Len), 4 * 1024 - loop_i, 0) == XML_STATUS_ERROR)
            {  // 用来解析XML文件
                isError = SWITCH_ON;
                break;
            }
            send_Len += 4 * 1024 - loop_i;
        }
        else
        {
            if (XML_Parse(p, (const char *)(p_ccd + send_Len), remain_Len, 1) == XML_STATUS_ERROR)
            {  // 用来解析XML文件
                isError = SWITCH_ON;
                break;
            }
            send_Len += remain_Len;
            break;  // finish
        }
    }

    if (isError == SWITCH_ON)
    {
        sprintf(s1, "cal_ccd_crc_main prog");
        sprintf(s2, "XML_Parse err1");
        len = strlen(XML_ErrorString(XML_GetErrorCode(p)));
        if (len >= 23)
        {
            len = 23;
        }
        memcpy(s3, XML_ErrorString(XML_GetErrorCode(p)), len);
        // sprintf(s3,"CCD file err2");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }
/*
    if(XML_Parse(p, (const char*)p_ccd, All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len, 1)==XML_STATUS_ERROR){			//用来解析XML文件
            sprintf(s1,"cal_ccd_crc_main prog");
            sprintf(s2,"XML_Parse err1");
            len=strlen(XML_ErrorString(XML_GetErrorCode(p)));
            if(len>=23){
                    len=23;
            }
            memcpy(s3,XML_ErrorString(XML_GetErrorCode(p)),len);
            //sprintf(s3,"CCD file err2");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,&s1[0],&s2[0],&s3[0],1,0,0);

    }
 */   

    XML_ParserFree(p);  // 释放xml_parser_create()函数分配的内存和句柄

    *crc                                    = crcbyTable(*crc, (uint8 *)&sdam0_FileRd_Buf[0], ccd_crc_wr_number);
   
	All_ccd_Equ_inf.ccd_crc_inf.cal_ccd_len = ccd_crc_wr_number;
}

// ##########################################################################################
//							解析CCD文件区
// ##########################################################################################

void get_line_inf(void *data, const char **attr)
{
    TY_SAX_LINE            *pSaxLine;
    TY_SAX_MARK            *pSaxMark;
    CCD_CONTENT_INF_STRUCT *p_ccd_content_inf;
    uint16                  loop_i;

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)pSaxLine->depth]);
    strncpy((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&pSaxMark->szName[0], XML_MAX_NAME_LEN);
    all_seg_inf.ccd_line_inf.inf_number = 0;
    for (loop_i = 0; attr[2 * loop_i]; loop_i++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i];
        strncpy((char *)p_ccd_content_inf->szName, attr[2 * loop_i], XML_MAX_NAME_LEN);
        p_ccd_content_inf->szName[XML_MAX_NAME_LEN - 1] = '\0';
        strncpy((char *)p_ccd_content_inf->iec_61850_code, attr[2 * loop_i + 1], MAX_CCD_STRING_LENGTH);
        p_ccd_content_inf->iec_61850_code[MAX_CCD_STRING_LENGTH - 1] = '\0';
        all_seg_inf.ccd_line_inf.inf_number++;
        if (all_seg_inf.ccd_line_inf.inf_number >= MAX_CCD_LINE_INF_NUMBER)
        {
            break;  // 已填到末尾
        }
    }
}

// ######################################################################################
//			数据处理区
// ######################################################################################
// 获得装置类型
void get_ccd_equ_type(void *data, const char **attr)
{
    CCD_CONTENT_INF_STRUCT *p_ccd_content_inf;
    int8                    s1[32];
    int8                    s2[32];
    int8                    s3[32];

    memset(&All_ccd_Equ_inf.Equ_ccd_ver, 0, sizeof(All_ccd_Equ_inf.Equ_ccd_ver));
    memset(&All_ccd_Equ_inf.Equ_ccd_Factory, 0, sizeof(All_ccd_Equ_inf.Equ_ccd_Factory));
    memset(&All_ccd_Equ_inf.Ied_LdName, 0, sizeof(All_ccd_Equ_inf.Ied_LdName));
    memset(&All_ccd_Equ_inf.Equ_ccd_type, 0, sizeof(All_ccd_Equ_inf.Equ_ccd_type));
    get_line_inf(data, attr);
    // 版本号
    p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[0];
    if (strcmp((char *)p_ccd_content_inf->szName, "configVersion") != 0)
    {
        sprintf(s1, "IED");
        sprintf(s2, "configVersion ");
        sprintf(s3, "not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&All_ccd_Equ_inf.Equ_ccd_ver[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);

    // 厂家
    p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[2];
    if (strcmp((char *)p_ccd_content_inf->szName, "manufacturer") != 0)
    {
        sprintf(s1, "IED");
        sprintf(s2, "manufacturer ");
        sprintf(s3, "not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&All_ccd_Equ_inf.Equ_ccd_Factory[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);

    // LdName
    p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[3];
    if (strcmp((char *)p_ccd_content_inf->szName, "name") != 0)
    {
        sprintf(s1, "IED");
        sprintf(s2, "name ");
        sprintf(s3, "not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&All_ccd_Equ_inf.Ied_LdName[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);

    // 装置类型
    p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[4];
    if (strcmp((char *)p_ccd_content_inf->szName, "type") != 0)
    {
        sprintf(s1, "IED");
        sprintf(s2, "type ");
        sprintf(s3, "not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&All_ccd_Equ_inf.Equ_ccd_type[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);
}

#ifdef	GOOSEPUB_FUNC_RUN
// GoosePub 部分解析主程序
void XMLCALL ixml_element_begin_GoosePub(void *data, const char *el, const char **attr)
{
    int                loop_i;
    const TY_SAX_LINE *pSaxLine;
    const TY_SAX_MARK *pSaxMark;

    pSaxLine = (const TY_SAX_LINE *)data;
    pSaxMark = (const TY_SAX_MARK *)&(pSaxLine->marks[(uint8)pSaxLine->depth]);

    // 标记路标防止迷路
    switch (all_seg_inf.ccd_depth.current_depth_ID)  // 搜索深度
    {
    case 1:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            for (loop_i = 0; loop_i < GOOSEPUB_SEG_NUMBER; loop_i++)
            {
                if (strcmp((const char *)pSaxMark->szName, (char *)GoosePub_Seg_2[loop_i].seg_name) == 0)
                {
                    all_seg_inf.seg_location.current_seg_ID2 = GoosePub_Seg_2[loop_i].seg_ID;
                    get_line_inf(data, attr);
                    get_GoosePub_gocbref_2();
                    break;
                }
            }
        }
        break;
    case 2:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
                for (loop_i = 0; loop_i < GOCBREF_SEG_NUMBER; loop_i++)
                {
                    if (strcmp((const char *)pSaxMark->szName, (char *)GocbRef_seg_3[loop_i].seg_name) == 0)
                    {
                        all_seg_inf.seg_location.current_seg_ID3 = GocbRef_seg_3[loop_i].seg_ID;
                        get_line_inf(data, attr);
                        deal_GoosePub_seg_GocbRef_3();
                        break;
                    }
                }
            }
        }
        break;
    case 3:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_CONNECTEDAP_ID_3)
                {
                    for (loop_i = 0; loop_i < GOOSEPUB_CONNECTAP_SEG_NUMBER; loop_i++)
                    {
                        if (strcmp((const char *)pSaxMark->szName, (char *)GoosePub_connectap_4[loop_i].seg_name) == 0)
                        {
                            all_seg_inf.seg_location.current_seg_ID4 = GoosePub_connectap_4[loop_i].seg_ID;
                        }
                    }
                }

                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_DATASET_ID_3)
                {
                    for (loop_i = 0; loop_i < GOOSEPUB_DATASET_NUMBER; loop_i++)
                    {
                        if (strcmp((const char *)pSaxMark->szName, (char *)GoosePub_dataset_4[loop_i].seg_name) == 0)
                        {
                            all_seg_inf.seg_location.current_seg_ID4 = GoosePub_dataset_4[loop_i].seg_ID;
                            get_line_inf(data, attr);
                            deal_GoosePub_DataSet_seg_fcda_4();
                        }
                    }
                }
            }
        }

        break;
    case 4:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_GSE_ID_4)
                    {  // GoosePub=>GOCBref=>ConnectedAP=>GSE
                        for (loop_i = 0; loop_i < GOOSEPUB_GSE_SEG_NUMBER; loop_i++)
                        {
                            if (strcmp((const char *)pSaxMark->szName, (char *)GoosePub_Gse_5[loop_i].seg_name) == 0)
                            {
                                all_seg_inf.seg_location.current_seg_ID5 = GoosePub_Gse_5[loop_i].seg_ID;
                            }
                        }
                    }
                    else if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_PHYSCONN_ID_4)
                    {  // GoosePub=>GOCBref=>ConnectedAP=>PhysConn
                        for (loop_i = 0; loop_i < GOOSEPUB_PHYSCONN_SEG_NUMBER; loop_i++)
                        {
                            if (strcmp((const char *)pSaxMark->szName, (char *)GoosePub_Physconn_5[loop_i].seg_name) == 0)
                            {
                                all_seg_inf.seg_location.current_seg_ID5 = GoosePub_Physconn_5[loop_i].seg_ID;
                                get_line_inf(data, attr);
                            }
                        }
                    }
                }

                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_DATASET_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_FCDA_ID_4)
                    {
                        if (strcmp((const char *)pSaxMark->szName, "DAI") == 0)
                        {
                            get_line_inf(data, attr);
                            deal_GoosePub_DataSet_seg_DAI_5();
                        }
                    }
                }
            }
        }

        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
            }
        }

        break;
    case 5:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_GSE_ID_4)
                    {
                        if (all_seg_inf.seg_location.current_seg_ID5 == GOOSEPUB_ADDRESS_ID_5)
                        {
                            for (loop_i = 0; loop_i < GOOSEPUB_ADDRESS_SEG_NUMBER; loop_i++)
                            {
                                if (strcmp((const char *)pSaxMark->szName, (char *)GoosePub_Gse_Address_6[loop_i].seg_name) == 0)
                                {
                                    get_line_inf(data, attr);
                                    all_seg_inf.seg_location.current_seg_ID6 = GoosePub_Gse_Address_6[loop_i].seg_ID;
                                }
                            }
                        }
                    }
                }
            }
        }

        break;

    default:

        break;
    }

    pSaxLine = (const TY_SAX_LINE *)el;  // 废语句，为了消除告警
}
#endif

#ifdef GOOSESUB_FUNC_RUN
// GooseSub 部分解析主程序
void XMLCALL ixml_element_begin_GooseSub(void *data, const char *el, const char **attr)
{
    int                loop_i;
    const TY_SAX_LINE *pSaxLine;
    const TY_SAX_MARK *pSaxMark;

    pSaxLine = (const TY_SAX_LINE *)data;
    pSaxMark = (const TY_SAX_MARK *)&(pSaxLine->marks[(uint8)pSaxLine->depth]);

    // 标记路标防止迷路
    switch (all_seg_inf.ccd_depth.current_depth_ID)  // 搜索深度
    {
    case 1:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            for (loop_i = 0; loop_i < GOOSESUB_SEG_NUMBER; loop_i++)
            {
                if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_Seg_2[loop_i].seg_name) == 0)
                {
                    all_seg_inf.seg_location.current_seg_ID2 = GooseSub_Seg_2[loop_i].seg_ID;
                    get_line_inf(data, attr);
                    get_GooseSub_gocbref_2();
                    break;
                }
            }
        }
        break;
    case 2:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOOSESUB_GOCBREFf_SEG_ID_2)
            {
                for (loop_i = 0; loop_i < GOOSESUB_GOCBREF_SEG_NUMBER; loop_i++)
                {
                    if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_GocbRef_seg_3[loop_i].seg_name) == 0)
                    {
                        all_seg_inf.seg_location.current_seg_ID3 = GooseSub_GocbRef_seg_3[loop_i].seg_ID;
                        get_line_inf(data, attr);
                        deal_GooseSub_seg_GocbRef_3();
                        break;
                    }
                }
            }
        }
        break;
    case 3:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOOSESUB_GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_CONNECTEDAP_ID_3)
                {
                    for (loop_i = 0; loop_i < GOOSESUB_CONNECTAP_SEG_NUMBER; loop_i++)
                    {
                        if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_connectap_4[loop_i].seg_name) == 0)
                        {
                            all_seg_inf.seg_location.current_seg_ID4 = GooseSub_connectap_4[loop_i].seg_ID;
                        }
                    }
                }

                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_DATASET_ID_3)
                {
                    for (loop_i = 0; loop_i < GOOSESUB_DATASET_NUMBER; loop_i++)
                    {
                        if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_dataset_4[loop_i].seg_name) == 0)
                        {
                            all_seg_inf.seg_location.current_seg_ID4 = GooseSub_dataset_4[loop_i].seg_ID;
                            get_line_inf(data, attr);
                            deal_GooseSub_DataSet_seg_fcda_4();
                        }
                    }
                }
            }
        }

        break;
    case 4:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOOSESUB_GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSESUB_GSE_ID_4)
                    {  // GoosePub=>GOCBref=>ConnectedAP=>GSE
                        for (loop_i = 0; loop_i < GOOSESUB_GSE_SEG_NUMBER; loop_i++)
                        {
                            if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_Gse_5[loop_i].seg_name) == 0)
                            {
                                all_seg_inf.seg_location.current_seg_ID5 = GooseSub_Gse_5[loop_i].seg_ID;
                            }
                        }
                    }
                }

                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_DATASET_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSESUB_FCDA_ID_4)
                    {
                        if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_intAddr_4[0].seg_name) == 0)
                        {
                            all_seg_inf.seg_location.current_seg_ID5 = GooseSub_intAddr_4[0].seg_ID;
                            get_line_inf(data, attr);
                            deal_GooseSub_intAddr_seg_5();
                        }
                    }
                }
            }
        }

        break;
    case 5:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOOSESUB_GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSESUB_GSE_ID_4)
                    {
                        if (all_seg_inf.seg_location.current_seg_ID5 == GOOSESUB_ADDRESS_ID_5)
                        {
                            for (loop_i = 0; loop_i < GOOSESUB_ADDRESS_SEG_NUMBER; loop_i++)
                            {
                                if (strcmp((const char *)pSaxMark->szName, (char *)GooseSub_Gse_Address_6[loop_i].seg_name) == 0)
                                {
                                    get_line_inf(data, attr);
                                    all_seg_inf.seg_location.current_seg_ID6 = GooseSub_Gse_Address_6[loop_i].seg_ID;
                                }
                            }
                        }
                    }
                }
                else if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_DATASET_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSESUB_FCDA_ID_4)
                    {
                        if (all_seg_inf.seg_location.current_seg_ID5 == GooseSub_intAddr_4[0].seg_ID)
                        {
                            if (strcmp((const char *)pSaxMark->szName, "DAI") == 0)
                            {
                                get_line_inf(data, attr);
                                deal_GooseSub_DataSet_seg_DAI_6();
                            }
                        }
                    }
                }
            }
        }

        break;

    default:

        break;
    }
    pSaxLine = (const TY_SAX_LINE *)el;  // 废语句，为了消除告警
}
#endif

void XMLCALL ixml_element_begin_main(void *data, const char *el, const char **attr)
{
    int                loop_i;
    const TY_SAX_LINE *pSaxLine;
    const TY_SAX_MARK *pSaxMark;

    pSaxLine = (const TY_SAX_LINE *)data;
    pSaxMark = (const TY_SAX_MARK *)&(pSaxLine->marks[(uint8)pSaxLine->depth]);

    // 标记路标防止迷路
    switch (all_seg_inf.ccd_depth.current_depth_ID)  // 搜索深度
    {
    case 0:
        if (strcmp((const char *)pSaxMark->szName, (char *)IED_Seg_0.seg_name) == 0)
        {
            get_ccd_equ_type(data, attr);  // 获得CCD的装置类型
            break;
        }
        for (loop_i = 0; loop_i < TOTAL_SEG_NUMBER; loop_i++)
        {
            if (strcmp((const char *)pSaxMark->szName, (char *)Total_Seg_1[loop_i].seg_name) == 0)
            {
                all_seg_inf.seg_location.current_seg_ID1 = Total_Seg_1[loop_i].seg_ID;
                all_seg_inf.ccd_depth.find_seg_ok_flag   = SWITCH_ON;  // 已找到第一个字段
                if (all_seg_inf.seg_location.current_seg_ID1 == CCD_CRC_SEG_ID_1)
                {  // 为CCD字段
                    get_ccd_crc_1(data, attr);
                }
                break;
            }
        }
        break;
    default:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
#ifdef GOOSEPUB_FUNC_RUN
            ixml_element_begin_GoosePub(data, el, attr);
#endif

        }

        else if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
#ifdef GOOSESUB_FUNC_RUN
            ixml_element_begin_GooseSub(data, el, attr);
#endif
        }
		else if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
			ixml_element_begin_SVPub(data, el, attr);
#endif
		}
        break;
    }
    all_seg_inf.ccd_line_inf.inf_number = 0;

    pSaxLine = (const TY_SAX_LINE *)el;  // 废语句，为了消除告警
}
#ifdef GOOSEPUB_FUNC_RUN
// 处理一个<>和</>之间的字段的子函数
void XMLCALL ixml_text_pushback_GoosePub(void *data, const char *s, int len)
{
    int          loop_i;
    TY_SAX_LINE *pSaxLine;
    TY_SAX_MARK *pSaxMark;
    uint8        szText[256];
    int8         s1[32];
    int8         s2[32];
    int8         s3[32];

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)(pSaxLine->depth - 1)]);
    strncpy((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&pSaxMark->szName[0], XML_MAX_NAME_LEN);

    memcpy(szText, s, len);
    szText[len] = '\0';

    // 标记路标防止迷路
    switch (all_seg_inf.ccd_depth.current_depth_ID)  // 搜索深度
    {
    case 5:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_GSE_ID_4)
                    {
                        for (loop_i = 0; loop_i < GOOSEPUB_GSE_SEG_NUMBER; loop_i++)
                        {
                            if (strcmp((char *)pSaxMark->szName, (char *)GoosePub_Gse_5[loop_i].seg_name) == 0)
                            {
                                deal_GoosePub_seg_gse_Time_5(&szText[0]);
                            }
                        }
                    }
                    else if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_PHYSCONN_ID_4)
                    {
                        if (strcmp((char *)pSaxMark->szName, (char *)GoosePub_Physconn_5[0].seg_name) == 0)
                        {
                            deal_GoosePub_seg_physconn_5(&szText[0]);
                        }
                        else
                        {
                            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                            sprintf(s2, "PhysConn ");
                            sprintf(s3, "Port Not Exist");
                            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], (int8 *)&s3[0], 0, 0, 0);
                        }
                    }
                }
            }
        }

        break;
    case 6:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSEPUB_GSE_ID_4)
                    {
                        if (all_seg_inf.seg_location.current_seg_ID5 == GOOSEPUB_ADDRESS_ID_5)
                        {
                            if (all_seg_inf.seg_location.current_seg_ID6 == GOOSEPUB_ADDRESS_P_ID_6)
                            {
                                get_GoosePub_address_6(&szText[0]);  // GoosePub=>GOCBref=>ConnectedAP=>GSE=>Address
                            }
                        }
                    }
                }
            }
        }
        break;
    default:
        break;
    }
}
#endif

#ifdef GOOSESUB_FUNC_RUN
void XMLCALL ixml_text_pushback_GooseSub(void *data, const char *s, int len)
{
    int          loop_i;
    TY_SAX_LINE *pSaxLine;
    TY_SAX_MARK *pSaxMark;
    uint8        szText[256];

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)(pSaxLine->depth - 1)]);
    strncpy((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&pSaxMark->szName[0], XML_MAX_NAME_LEN);

    memcpy(szText, s, len);
    szText[len] = '\0';

    // 标记路标防止迷路
    switch (all_seg_inf.ccd_depth.current_depth_ID)  // 搜索深度
    {
    case 5:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOOSESUB_GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSESUB_GSE_ID_4)
                    {
                        for (loop_i = 0; loop_i < GOOSESUB_GSE_SEG_NUMBER; loop_i++)
                        {
                            if (strcmp((char *)pSaxMark->szName, (char *)GooseSub_Gse_5[loop_i].seg_name) == 0)
                            {
                                deal_GooseSub_seg_gse_Time_5(&szText[0]);
                            }
                        }
                    }
                }
            }
        }

        break;
    case 6:
        if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
        {
            if (all_seg_inf.seg_location.current_seg_ID2 == GOOSESUB_GOCBREFf_SEG_ID_2)
            {
                if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_CONNECTEDAP_ID_3)
                {
                    if (all_seg_inf.seg_location.current_seg_ID4 == GOOSESUB_GSE_ID_4)
                    {
                        if (all_seg_inf.seg_location.current_seg_ID5 == GOOSESUB_ADDRESS_ID_5)
                        {
                            if (all_seg_inf.seg_location.current_seg_ID6 == GOOSESUB_ADDRESS_P_ID_6)
                            {
                                get_GooseSub_address_6(&szText[0]);  // GoosePub=>GOCBref=>ConnectedAP=>GSE=>Address
                            }
                        }
                    }
                }
            }
        }
        break;
    default:
        break;
    }
}
#endif

#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
void XMLCALL ixml_text_pushback_SVPub(void* data, const char* s, int len)
{
TY_SAX_LINE* pSaxLine;
TY_SAX_MARK* pSaxMark;
uint8 szText[256];
char s1[32];
char s2[32];
char s3[32];

	
	pSaxLine = (TY_SAX_LINE* )data;
	pSaxMark = &(pSaxLine->marks[pSaxLine->depth-1]);
	strncpy((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&pSaxMark->szName[0], XML_MAX_NAME_LEN);
	
	memcpy(szText, s, len);
	szText[len]='\0';

	//标记路标防止迷路
	switch (all_seg_inf.ccd_depth.current_depth_ID)				//搜索深度
	{
		case 5:
			if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
				if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){
					if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_CONNECTEDAP_ID_3){
						if(all_seg_inf.seg_location.current_seg_ID4==SVPUB_PHYSCONN_ID_4){		
							if (strcmp((char *)pSaxMark->szName, (char *)SVPub_Physconn_5[0].seg_name) == 0){

								deal_SVPub_seg_physconn_5(&szText[0]);	
							}
							else{
								sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
								sprintf(s2,"PhysConn ");
								sprintf(s3,"Port Not Exist");
								input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
							}
						}
					}				
				}
			}
	
		break;
		case 6:
			if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
				if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){
					if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_CONNECTEDAP_ID_3){
						if(all_seg_inf.seg_location.current_seg_ID4==SVPUB_SMV_ID_4){
							if(all_seg_inf.seg_location.current_seg_ID5==SVPUB_ADDRESS_ID_5){								
								get_SVPub_address_6(&szText[0]);			// GoosePub=>GOCBref=>ConnectedAP=>GSE=>Address								
							}
						}
					}
				}
			}
		break;
		default:
		break;
	}
}
#endif


// 处理一个<>和</>之间的字段的子函数
void XMLCALL ixml_text_pushback_main(void *data, const char *s, int len)
{
    TY_SAX_LINE *pSaxLine;
    TY_SAX_MARK *pSaxMark;

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = &(pSaxLine->marks[(uint8)(pSaxLine->depth - 1)]);
    strncpy((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], (char *)&pSaxMark->szName[0], XML_MAX_NAME_LEN);

    if (all_seg_inf.seg_location.current_seg_ID1 == GOOSEPUB_SEG_ID_1)
    {
#ifdef GOOSEPUB_FUNC_RUN
        ixml_text_pushback_GoosePub(data, s, len);
#endif
    }
    else if (all_seg_inf.seg_location.current_seg_ID1 == GOOSESUB_SEG_ID_1)
    {
#ifdef GOOSESUB_FUNC_RUN
        ixml_text_pushback_GooseSub(data, s, len);
#endif
    }
#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
	else if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
		ixml_text_pushback_SVPub(data,s,len);
	}
#endif
}

// el--标签 attr--属性
//<feed version="2.0" ctxt-id="9212" template-id="default" feed-type="ftti">
// el="feed",attr[0]="version",attr[1]="2.0"
// 处理<>
static void XMLCALL ixml_ele_start(void *data, const char *el, const char **attr)
{
    TY_SAX_LINE *pSaxLine;
    TY_SAX_MARK *pSaxMark;

    pSaxLine = (TY_SAX_LINE *)data;
    pSaxMark = (TY_SAX_MARK *)&(pSaxLine->marks[(uint8)pSaxLine->depth]);

    strncpy((char *)pSaxMark->szName, el, XML_MAX_NAME_LEN);
    pSaxMark->szName[XML_MAX_NAME_LEN - 1] = '\0';  // 最后字符串置0
    memset(&(pSaxMark->szSign[0]), 0, sizeof(pSaxMark->szSign));

    ixml_element_begin_main(data, el, attr);
    pSaxLine->depth++;
    if (all_seg_inf.ccd_depth.find_seg_ok_flag == SWITCH_ON)
    {  // 已找到第一个字段
        all_seg_inf.ccd_depth.current_depth_ID++;
    }
    pSaxLine = (TY_SAX_LINE *)el;  // 废语句，为了消除告警项
}

//</feed>，
// el="feed"
// 处理 </>
static void XMLCALL ixml_ele_end(void *data, const char *el)
{
    TY_SAX_LINE *pSaxLine;

    pSaxLine = (TY_SAX_LINE *)data;

    memset(&(pSaxLine->marks[(uint8)pSaxLine->depth]), 0, sizeof(TY_SAX_MARK));
    if (pSaxLine->depth == 1)
    {
        all_seg_inf.seg_location.current_seg_ID1 = 0;
        all_seg_inf.seg_location.current_seg_ID2 = 0;
        all_seg_inf.seg_location.current_seg_ID3 = 0;
        all_seg_inf.seg_location.current_seg_ID4 = 0;
        all_seg_inf.seg_location.current_seg_ID5 = 0;
        all_seg_inf.seg_location.current_seg_ID6 = 0;
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }
    else if (pSaxLine->depth == 2)
    {
        all_seg_inf.seg_location.current_seg_ID2 = 0;
        all_seg_inf.seg_location.current_seg_ID3 = 0;
        all_seg_inf.seg_location.current_seg_ID4 = 0;
        all_seg_inf.seg_location.current_seg_ID5 = 0;
        all_seg_inf.seg_location.current_seg_ID6 = 0;
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }
    else if (pSaxLine->depth == 3)
    {
        all_seg_inf.seg_location.current_seg_ID3 = 0;
        all_seg_inf.seg_location.current_seg_ID4 = 0;
        all_seg_inf.seg_location.current_seg_ID5 = 0;
        all_seg_inf.seg_location.current_seg_ID6 = 0;
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }

    else if (pSaxLine->depth == 4)
    {
        all_seg_inf.seg_location.current_seg_ID4 = 0;
        all_seg_inf.seg_location.current_seg_ID5 = 0;
        all_seg_inf.seg_location.current_seg_ID6 = 0;
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }
    else if (pSaxLine->depth == 5)
    {
        all_seg_inf.seg_location.current_seg_ID5 = 0;
        all_seg_inf.seg_location.current_seg_ID6 = 0;
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }
    else if (pSaxLine->depth == 6)
    {
        all_seg_inf.seg_location.current_seg_ID6 = 0;
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }
    else if (pSaxLine->depth == 7)
    {
        all_seg_inf.seg_location.current_seg_ID7 = 0;
    }

    pSaxLine->depth--;
    if (all_seg_inf.ccd_depth.find_seg_ok_flag == SWITCH_ON)
    {  // 已找到第一个字段
        all_seg_inf.ccd_depth.current_depth_ID--;
    }
    pSaxLine = (TY_SAX_LINE *)el;  // 废语句，为了消除告警项
}

// 这个函数是设置处理一个<>和</>之间的字段的回调
static void XMLCALL ixml_char_data(void *data, const char *s, int len)
{
    while (len)
    {
        if ((*s != ' ') && (*s != '\t') && (*s != '\n') && (*s != '\r'))
            break;
        s++;
        len--;
    }

    if (len > 0)
    {
        ixml_text_pushback_main(data, s, len);
    }
}

/*
 * 解析CCD文件：
 * common 完成统一读文件后，仍复用本函数把 XML 内容映射到旧运行结构。
 * 这里不做额外 XML 框架化封装，保持现有语义和 Expat 使用方式不变。
 */
// 解析CCD文件
void read_ccd_file_main_prog(uint8 *p_ccd)
{
#ifdef GOOSESUB_FUNC_RUN
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;
#endif
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    TY_SAX_LINE              saxLine;
    XML_Parser               p;
    uint32                   send_Len = 0;
    uint32                   remain_Len;
    uint16                   len;
    int8                     isError = SWITCH_OFF;
    int                      loop_i;

    p = XML_ParserCreate(NULL);  // 创建XML句柄
    if (!p)
    {
        sprintf(s1, "read_ccd_file_main_prog prog");
        sprintf(s2, "XML FILE");
        sprintf(s3, "handle creat err ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }

    memset(&saxLine, 0, sizeof(saxLine));
    XML_SetUserData(p, &saxLine);                            //
    XML_SetElementHandler(p, ixml_ele_start, ixml_ele_end);  // 指定遇到开始或结束标签时执行的回调函数
    XML_SetCharacterDataHandler(p, ixml_char_data);          // 当解析器遇到字符时需要执行的函数

    //  第二个参数是用户指定的Buffer指针， 第三个是这块Buffer中实际内容的字节数，最后参数代表是否这块Buffer已经结束。
    // 比如要解析的XML文件太大，但内存比较吃紧，Buffer比较小，则可以循环读取文件，然后丢给Parser，
    // 在文件读取结束前，isFinal参数为FALSE，反之为TRUE。
    /*
    if(XML_Parse(p, (const char*)p_ccd, All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len, 1)==XML_STATUS_ERROR){			//用来解析XML文件
            sprintf(s1,"read_ccd_file_main");
            sprintf(s2,"XML_Parse err2");
            len=strlen(XML_ErrorString(XML_GetErrorCode(p)));
            if(len>=23){
                    len=23;
            }
            memcpy(s3,XML_ErrorString(XML_GetErrorCode(p)),len);
            s3[23]='\0';							//最后1个字符置0
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,&s1[0],&s2[0],&s3[0],1,0,0);
    }
    */

    // chengenmin 2025-10-17
    for (;;)
    {
        remain_Len = All_ccd_Equ_inf.ccd_crc_inf.ccd_file_len - send_Len;
        if (remain_Len > 4 * 1024)
        {
            //chengenmin 2026-06-10
                        //处理字符串分割的问题
            for (loop_i = 0; loop_i<4 * 1024; loop_i++)
            {
                if (p_ccd[send_Len + 4 * 1024 - 1 - loop_i] == 0x0A)
                    break;
            }
            if (XML_Parse(p, (const char *)(p_ccd + send_Len), 4 * 1024 - loop_i , 0) == XML_STATUS_ERROR)
            {  // 用来解析XML文件
                isError = SWITCH_ON;
                break;
            }
            send_Len += 4 * 1024 - loop_i;
        }
        else
        {
            if (XML_Parse(p, (const char *)(p_ccd + send_Len), remain_Len, 1) == XML_STATUS_ERROR)
            {  // 用来解析XML文件
                isError = SWITCH_ON;
                break;
            }
            send_Len += remain_Len;
            break;  // finish
        }
    }

    if (isError == SWITCH_ON)
    {
        sprintf(s1, "cal_ccd_crc_main prog");
        sprintf(s2, "XML_Parse err1");
        len = strlen(XML_ErrorString(XML_GetErrorCode(p)));
        if (len >= 23)
        {
            len = 23;
        }
        memcpy(s3, XML_ErrorString(XML_GetErrorCode(p)), len);
        // sprintf(s3,"CCD file err2");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }

#ifdef GOOSEPUB_FUNC_RUN
    if (all_ccd_GoosePub_inf.GoosePub_first_run_flag == SWITCH_ON)
    {
        all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number].cfg_flag = SWITCH_ON;
        all_ccd_GoosePub_inf.GoosePub_number++;  // 全部解析完后 加+1
        if (all_ccd_GoosePub_inf.GoosePub_number >= PII_MAX_GOOSE_PUB_NUM)
        {
            sprintf(s1, "read_ccd_file_main");
            sprintf(s2, "GOOSEPUB");
            sprintf(s3, "Num=%d>=8", all_ccd_GoosePub_inf.GoosePub_number);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            all_ccd_GoosePub_inf.GoosePub_number = PII_MAX_GOOSE_PUB_NUM - 1;
        }
    }
#endif

#ifdef GOOSESUB_FUNC_RUN
    if (all_ccd_GooseSub_inf.GooseSub_first_run_flag == SWITCH_ON)
    {
        p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
        if (p_GooseSub_inf->Max_GooseSub_Max_Do_Number < p_GooseSub_inf->current_GooseSub_DO_ID)
        {
            p_GooseSub_inf->Max_GooseSub_Max_Do_Number = p_GooseSub_inf->current_GooseSub_DO_ID;  // 选取最大个数
        }
        if (p_GooseSub_inf->GooseSub_dataset_ok_flag == SWITCH_ON)
        {
            p_GooseSub_inf->ChildCount++;
        }
        //		p_GooseSub_inf->GooseSub_data_Number++;
        all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number].cfg_flag = SWITCH_ON;
        all_ccd_GooseSub_inf.GooseSub_number++;  // 全部解析完后 加+1
        if (all_ccd_GooseSub_inf.GooseSub_number >= PII_MAX_GOOSE_SUB_NUM)
        {
            sprintf(s1, "read_ccd_file_main");
            sprintf(s2, "GOOSESUB");
            sprintf(s3, "Num=%d>=26", all_ccd_GooseSub_inf.GooseSub_number);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            all_ccd_GooseSub_inf.GooseSub_number = PII_MAX_GOOSE_SUB_NUM - 1;
        }
        p_GooseSub_inf                           = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
        p_GooseSub_inf->GooseSub_dataset_ok_flag = 0;
    }
    all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number].Max_GooseSub_Max_Do_Number = 0;
    all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number].current_GooseSub_DO_ID     = 0;
#endif

#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
	if(all_ccd_SVPub_inf.SVPub_first_run_flag==SWITCH_ON){
		all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number].cfgflag=SWITCH_ON;
		all_ccd_SVPub_inf.SVPub_number++;						//全部解析完后 加+1
		if(all_ccd_SVPub_inf.SVPub_number>PII_MAX_SVPUB_NUM){
			all_ccd_SVPub_inf.SVPub_number=PII_MAX_SVPUB_NUM;
			remain_Len = PII_MAX_SVPUB_NUM;
			sprintf(s1, "XML");
			sprintf(s2,"SVPUB Num large");
			sprintf(s3,"%d>%d",all_ccd_SVPub_inf.SVPub_number,remain_Len);
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
		}
	}
#endif

    XML_ParserFree(p);  // 释放xml_parser_create()函数分配的内存和句柄
}

// #################################################################################
// 解析ccd字段
void get_ccd_crc_1(void *data, const char **attr)
{
    CCD_CRC_INF_STRUCT     *p_ccd_crc_inf;
    CCD_CONTENT_INF_STRUCT *p_ccd_content_inf;
    uint8                   crc_ok_flag = 0;
    // uint8	time_ok_flag=0;
    uint8  ret_val;
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];
    uint16 loop_i;

    p_ccd_crc_inf = &All_ccd_Equ_inf.ccd_crc_inf;
    get_line_inf(data, attr);
    for (loop_i = 0; loop_i < all_seg_inf.ccd_line_inf.inf_number; loop_i++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i];
        if (strcmp((char *)p_ccd_content_inf->szName, "id") == 0)
        {  // GooseID
            ret_val = sscanf((char *)&p_ccd_content_inf->iec_61850_code[0], "%X", &(global_tmp_Val[0]));
            if (ret_val == 1)
            {
                crc_ok_flag            = SWITCH_ON;
                p_ccd_crc_inf->ccd_crc = global_tmp_Val[0];
            }
            continue;
        }
        if (strcmp((char *)p_ccd_content_inf->szName, "timestamp") == 0)
        {  // GooseID
            ret_val = sscanf((char *)&p_ccd_content_inf->iec_61850_code[0],
                             "%d-%d-%d %d:%d:%d",
                             &(global_tmp_Val[0]),
                             &(global_tmp_Val[1]),
                             &(global_tmp_Val[2]),
                             &(global_tmp_Val[3]),
                             &(global_tmp_Val[4]),
                             &(global_tmp_Val[5]));
            if (ret_val == 6)
            {
                //				time_ok_flag=SWITCH_ON;

                p_ccd_crc_inf->creat_time.Year  = global_tmp_Val[0] % 100;
                p_ccd_crc_inf->creat_time.Month = global_tmp_Val[1];
                p_ccd_crc_inf->creat_time.Date  = global_tmp_Val[2];
                p_ccd_crc_inf->creat_time.Hour  = global_tmp_Val[3];
                p_ccd_crc_inf->creat_time.Min   = global_tmp_Val[4];
                p_ccd_crc_inf->creat_time.Sec   = global_tmp_Val[5];
            }
            continue;
        }
    }
    if (crc_ok_flag != SWITCH_ON)
    {
        sprintf(s1, "get_ccd_crc_1 prog");
        sprintf(s2, "CRC");
        sprintf(s3, "id error ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }
    /*	if(time_ok_flag!=SWITCH_ON){
                    sprintf(s1,"CRC");
                    sprintf(s2,"timestamp error");
                    input_cfg_ini_err_sub(FILE_CCD_ERROR_FLAG,(int8 *)&s1[0],(int8 *)&s2[0],0);
            }
    */
}

// #####################################################################################
//  CCD GooseSub 各字段处理子程序区
// #####################################################################################
// 获得GooseSub gocbref字符串
// GOOSESUB=>GOCBref
#ifdef	GOOSESUB_FUNC_RUN
void get_GooseSub_gocbref_2(void)
{
    CCD_CONTENT_INF_STRUCT  *p_ccd_content_inf;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    uint8                   *p_uint8;
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;
    uint16                   len;

    if (strcmp((char *)all_seg_inf.ccd_line_inf.ccd_seg_name, "GOCBref") != 0)
    {
        sprintf(s1, "get_GooseSub_gocbref_2");
        sprintf(s2, "GOOSESUB");
        sprintf(s3, "GOCBref not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }

    p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[0];
    if (strcmp((char *)p_ccd_content_inf->szName, "name") != 0)
    {
        sprintf(s1, "GOOSESUB");
        sprintf(s2, "GOCBref ");
        sprintf(s3, "name not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }
    if (all_ccd_GooseSub_inf.GooseSub_first_run_flag == SWITCH_ON)
    {
        p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
        if (p_GooseSub_inf->Max_GooseSub_Max_Do_Number < p_GooseSub_inf->current_GooseSub_DO_ID)
        {
            p_GooseSub_inf->Max_GooseSub_Max_Do_Number = p_GooseSub_inf->current_GooseSub_DO_ID;  // 选取最大个数
        }
        if (p_GooseSub_inf->GooseSub_dataset_ok_flag == SWITCH_ON)
        {
            p_GooseSub_inf->ChildCount++;
        }
        all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number].cfg_flag = SWITCH_ON;
        all_ccd_GooseSub_inf.GooseSub_number++;  // GooseSub个数+1
        if (all_ccd_GooseSub_inf.GooseSub_number > PII_MAX_GOOSE_SUB_NUM - 1)
        {
            all_ccd_GooseSub_inf.GooseSub_number = PII_MAX_GOOSE_SUB_NUM - 1;
            sprintf(s1, "get_GooseSub_gocbref_2");
            sprintf(s2, "GOOSESUB");
            sprintf(s3, "GSub_num=%d>=39", all_ccd_GooseSub_inf.GooseSub_number);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        }
    }
    all_ccd_GooseSub_inf.GooseSub_first_run_flag                                                 = SWITCH_ON;
    all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number].GooseSub_data_Number = 0;  // 该数据集的个数

    p_GooseSub_inf                                                         = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&p_GooseSub_inf->GocbRef[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1);
    p_GooseSub_inf->GocbRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1] = 0;
    len                                                              = strlen((char *)&p_GooseSub_inf->GocbRef[0]);
    if ((len > IEC_61850_VISIBLE_STRING_MAX_LENGTH) || (len == 0))
    {  // GOCBref的最大长度为139
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "GOCBref");
        sprintf(s3, "len=%d>129or=0", len);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return;
    }
    // 获得Goose的公共块
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&p_GooseSub_inf->Goose_Common[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);
    p_GooseSub_inf->Goose_Common[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    p_uint8                                                           = (uint8 *)strchr((char *)&p_GooseSub_inf->Goose_Common[0], '$');
    if (p_uint8 != NULL)
    {
        *p_uint8 = '\0';  // 去除$后的字符
    }
}

// 获得GooseSub的相关字符串
// GOOSESUB=>GOCBref=>GSEControl
void get_GooseSub_GSEControl_3(void)
{
    uint16                   loop_i;
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;
    CCD_CONTENT_INF_STRUCT  *p_ccd_content_inf;
    uint16                   ret_val;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    uint8                    GooseId_name_flag = 0;
    uint8                    confRev_flag      = 0;
    uint8                    datSet_flag       = 0;
    int8                     temp_string[256];
    uint16                   len;

    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
    for (loop_i = 0; loop_i < all_seg_inf.ccd_line_inf.inf_number; loop_i++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i];
        if (strcmp((char *)p_ccd_content_inf->szName, "appID") == 0)
        {  // GooseID
            strncpy((char *)&p_GooseSub_inf->GoID[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_GOID_MAX_LENGTH + 1);
            p_GooseSub_inf->GoID[IEC_61850_GOID_MAX_LENGTH + 1] = 0;
            len                                                 = strlen((char *)&p_GooseSub_inf->GoID[0]);
            if ((len > IEC_61850_GOID_MAX_LENGTH) || (len == 0))
            {  // GOID的最大长度为65
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "GSECOntrol appID");
                sprintf(s3, "len=%d>65or=0", len);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            }

            GooseId_name_flag = SWITCH_ON;
            continue;
        }

        if (strcmp((char *)p_ccd_content_inf->szName, "confRev") == 0)
        {  // 版本号
            ret_val = sscanf((char *)&p_ccd_content_inf->iec_61850_code[0], "%u", &(global_tmp_Val[0]));
            if (ret_val != 1)
            {
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "GSECOntrol ");
                sprintf(s3, "confRev ");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
            }
            p_GooseSub_inf->ConfRev = global_tmp_Val[0];
            confRev_flag            = SWITCH_ON;
            continue;
        }
        if (strcmp((char *)p_ccd_content_inf->szName, "datSet") == 0)
        {  // datSet
            strncpy((char *)&temp_string[0], (char *)&p_GooseSub_inf->Goose_Common[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1);            
			temp_string[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1] = 0;
			if(strlen((char *)&p_ccd_content_inf->iec_61850_code[0])==0)
			{
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "GSECOntrol ");
                sprintf(s3, "datSet len=0 ");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
			}
            if ((p_ccd_content_inf->iec_61850_code[0] != '\0') && (temp_string[0] != '\0'))
            {
                strcat((char *)&temp_string[0], "$");
                //				sprintf((char *)&temp_string[0],"%s$",temp_string);
            }
            strcat((char *)temp_string, (char *)&p_ccd_content_inf->iec_61850_code[0]);
            temp_string[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
            memcpy((char *)p_GooseSub_inf->DataSetRef, (char *)&temp_string[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1);
            p_GooseSub_inf->DataSetRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1] = 0;
            datSet_flag                                                         = SWITCH_ON;
            continue;
        }
    }

    if (GooseId_name_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "GSECOntrol ");
        sprintf(s3, "appID not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }

    if (confRev_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "GSECOntrol ");
        sprintf(s3, "confRev not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }

    if (datSet_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "GSECOntrol ");
        sprintf(s3, "datSet not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
}

// GooseSub 第4层的CCD
// GOOSESUB=>GOCBref下的字段
void deal_GooseSub_seg_GocbRef_3(void)
{
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;

    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
    if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_GSECONTROL_ID_3)
    {
        get_GooseSub_GSEControl_3();  // 获得GoosePub的相关字符串
    }

    if (all_seg_inf.seg_location.current_seg_ID3 == GOOSESUB_DATASET_ID_3)
    {  // DataSet
        p_GooseSub_inf->ChildCount = 0;
    }
}

// GOCBref=>ConnectedAP=>GSE=>Address=>Mac,VLAN,APPID
void get_GooseSub_address_6(uint8 *buff)
{
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;
    uint16                   loop_i;
    uint16                   ret_val;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];

    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];

    // MAC地址
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "MAC-Address") == 0)
    {
        ret_val = sscanf((char *)buff,
                         "%X-%X-%X-%X-%X-%X",
                         &(global_tmp_Val[0]),
                         &(global_tmp_Val[1]),
                         &(global_tmp_Val[2]),
                         &(global_tmp_Val[3]),
                         &(global_tmp_Val[4]),
                         &(global_tmp_Val[5]));
        if (ret_val != 6)
        {
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "MAC-Address ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        for (loop_i = 0; loop_i < 6; loop_i++)
        {
            p_GooseSub_inf->Mac_addr[loop_i] = (unsigned char)(global_tmp_Val[loop_i] & 0xFF);
        }
    }
    // VLAN-ID
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "VLAN-ID") == 0)
    {
        ret_val = sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "VLAN-ID ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GooseSub_inf->VlanID = global_tmp_Val[0];
    }
    // APPID
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "APPID") == 0)
    {
        ret_val = sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "APPID ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GooseSub_inf->appid = global_tmp_Val[0];
    }
    // VLAN-PRIORITY
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "VLAN-PRIORITY") == 0)
    {
        ret_val = sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "VLAN-PRIORITY ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GooseSub_inf->Priority = global_tmp_Val[0];
    }
}

// GOCBref=>ConnectedAP=>GSE=>MinTime,MaxTime
void deal_GooseSub_seg_gse_Time_5(uint8 *buff)
{
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;
    uint16                   ret_val;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];

    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];

    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], "MinTime") == 0)
    {
        ret_val = sscanf((char *)buff, "%d", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "GOCBref ");
            sprintf(s3, "MinTime ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GooseSub_inf->MinTime = global_tmp_Val[0];
    }
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], "MaxTime") == 0)
    {
        ret_val = sscanf((char *)buff, "%d", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "GOCBref ");
            sprintf(s3, "MaxTime ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GooseSub_inf->MaxTime   = global_tmp_Val[0];
        p_GooseSub_inf->AliveTime = p_GooseSub_inf->MaxTime * 2;
    }
}

// 获得数据集DAI字段
// DataSet=>FCDA

void deal_GooseSub_DataSet_seg_fcda_4(void)
{
    uint16                   loop_i;
    uint16                   loop_j;
    CCD_GOOSESUB_INF_STRUCT *p_GooseSub_inf;
    CCD_CONTENT_INF_STRUCT  *p_ccd_content_inf;
    char                     s1[24];
    char                     s2[24];
    char                     s3[24];
    uint8                    b_Type_flag;

    b_Type_flag    = 0;
    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];

    for (loop_j = 0; loop_j < all_seg_inf.ccd_line_inf.inf_number; loop_j++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
        if (strcmp((char *)p_ccd_content_inf->szName, "bType") == 0)
        {  // 数据类型
            for (loop_i = 0; loop_i < GOOSE_DATA_TYPE_NUMBER; loop_i++)
            {
                if (strcmp((char *)&Goose_data_type[loop_i].data_type_name[0], (char *)&p_ccd_content_inf->iec_61850_code[0]) == 0)
                {                                                                          // datSet
                    p_GooseSub_inf->ccd_GoDataType_tmp = Goose_data_type[loop_i].data_ID;  // 数据类型 临时存放
                    b_Type_flag                        = SWITCH_ON;
                    break;
                }
            }
            break;
        }
    }

    if (b_Type_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d,error! ", p_GooseSub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
    if (p_GooseSub_inf->GooseSub_dataset_ok_flag == SWITCH_ON)
    {
        p_GooseSub_inf->ChildCount++;
    }
    p_GooseSub_inf->GooseSub_data_Number++;

    p_GooseSub_inf->GooseSub_dataset_ok_flag = 0;

    if (p_GooseSub_inf->Max_GooseSub_Max_Do_Number < p_GooseSub_inf->current_GooseSub_DO_ID)
    {
        p_GooseSub_inf->Max_GooseSub_Max_Do_Number = p_GooseSub_inf->current_GooseSub_DO_ID;
    }
    p_GooseSub_inf->current_GooseSub_DO_ID = 0;
}

// 获得数据集intAddr字段
// DataSet=>FCDA=>intAddr
//<intAddr desc="测控跳闸(开出1)" name="1-A:RPIT/GOINGGIO390.SPCSO.stVal">
void deal_GooseSub_intAddr_seg_5(void)
{
    uint16                        loop_j;
    uint16                        loop_net;
    CCD_CONTENT_INF_STRUCT       *p_ccd_content_inf;
    CCD_GOOSESUB_INF_STRUCT      *p_GooseSub_inf;
    CCD_GOOSESUB_DATA_INF_STRUCT *p_ccd_GooseSub_data_inf;
    char                          s1[24];
    char                          s2[24];
    char                          s3[24];
    uint8                         intAddr_flag;
    uint8                         error_flag;
    uint8                         net_port[3];
    uint8                         net_number;
    uint16                        buff_ID;
    uint16                        loop_i;
    uint16                        net_ID;

    intAddr_flag = 0;
    error_flag   = 0;
    net_number   = 0;

    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];

    p_ccd_GooseSub_data_inf = &p_GooseSub_inf->GooseSub_data_inf[p_GooseSub_inf->ChildCount][p_GooseSub_inf->current_GooseSub_DO_ID];
    for (loop_j = 0; loop_j < all_seg_inf.ccd_line_inf.inf_number; loop_j++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
        if (strcmp((char *)p_ccd_content_inf->szName, "name") == 0)
        {  // 数据类型
            if (strcmp((char *)p_ccd_content_inf->iec_61850_code, "NULL") == 0)
            {  // 该数据项没有订阅
                return;
            }
            buff_ID = 0;
            for (loop_net = 0; loop_net < 3; loop_net++)
            {
                net_ID = 0xff;
                for (loop_i = 0; loop_i < 5; loop_i++)
                {
                    if (p_ccd_content_inf->iec_61850_code[buff_ID] == '-')
                    {
                        net_ID = buff_ID;
                        buff_ID++;
                        break;
                    }
                    buff_ID++;
                }
                if (net_ID == 0xff)
                {  // 没有找到'-'
                    break;
                }

                if (p_ccd_content_inf->iec_61850_code[net_ID] != '-')
                {
                    break;
                }
                if ((p_ccd_content_inf->iec_61850_code[net_ID + 1] < 'A') || (p_ccd_content_inf->iec_61850_code[net_ID + 1] > 'P'))
                {
                    sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                    sprintf(s2, "DataSet=>FCDA%3d Add", p_GooseSub_inf->ChildCount + 1);
                    sprintf(s3, "port=%XH Over", p_ccd_content_inf->iec_61850_code[net_ID + 1]);
                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                }
                net_port[loop_net] = p_ccd_content_inf->iec_61850_code[net_ID + 1] - 'A' + 1;
                net_number++;
                if (p_ccd_content_inf->iec_61850_code[net_ID + 2] == '/')
                {  // 还有端口
                    buff_ID = net_ID + 2 + 1;
                    continue;
                }
                if (p_ccd_content_inf->iec_61850_code[net_ID + 2] == ':')
                {  // 结束
                    break;
                }

                error_flag = SWITCH_ON;  // 结束符出错
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "DataSet-FCDA%3d Add", p_GooseSub_inf->ChildCount + 1);
                sprintf(s3, "netport code not :or/");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                break;
            }

            intAddr_flag = SWITCH_ON;
            break;
        }
    }

    if (net_number == 0)
    {  // 没有网口
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d Addr Vport=0", p_GooseSub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        error_flag = SWITCH_ON;
    }

    if (net_number >= 3)
    {  // 大于3个网口
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d Addr Vport>2", p_GooseSub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        error_flag = SWITCH_ON;
    }

    if (net_number == 2)
    {  // 已设置为双网
        if ((net_port[0] != 1) || (net_port[1] != 2))
        {  // 双网必须为A网口和B网口
            sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
            sprintf(s2, "DataSet FCDA%3d Addr ", p_GooseSub_inf->ChildCount + 1);
            sprintf(s3, "Vport1=%2d,V2=%2derr", net_port[0], net_port[1]);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            error_flag = SWITCH_ON;
        }
    }

    if (intAddr_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d Addr Vport", p_GooseSub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        error_flag = SWITCH_ON;
    }
    // 正确
    if (error_flag == 0)
    {
        if (net_number == 2)
        {
            p_ccd_GooseSub_data_inf->GooseSub_net.net_number = 2;
            p_ccd_GooseSub_data_inf->GooseSub_net.GcbVport_A = net_port[0];
            p_ccd_GooseSub_data_inf->GooseSub_net.GcbVport_B = net_port[1];
        }
        else
        {
            p_ccd_GooseSub_data_inf->GooseSub_net.net_number = 1;
            p_ccd_GooseSub_data_inf->GooseSub_net.GcbVport_A = net_port[0];
            p_ccd_GooseSub_data_inf->GooseSub_net.GcbVport_B = 0xff;
        }
    }
    else
    {
        p_ccd_GooseSub_data_inf->GooseSub_net.net_number = 0;
        p_ccd_GooseSub_data_inf->GooseSub_net.GcbVport_A = 0xff;
        p_ccd_GooseSub_data_inf->GooseSub_net.GcbVport_B = 0xff;
    }
}

// 获得数据集DAI字段的短地址
// DataSet=>FCDA=>intAddr=>DAI
// sAddr="A.B.C.D.E.F.G".
// A—类型,B—插件序号,C—通道序号,D—成员名称、成员类型,E—数据类型,F--压板大表号，G—备用
void deal_GooseSub_DataSet_seg_DAI_6(void)
{
    uint16                        loop_j;
    CCD_CONTENT_INF_STRUCT       *p_ccd_content_inf;
    CCD_GOOSESUB_INF_STRUCT      *p_GooseSub_inf;
    CCD_GOOSESUB_DATA_INF_STRUCT *p_ccd_GooseSub_data_inf;
    CCD_SARRD_STRUCT             *p_sAddr;  // 短地址定义
    uint8                         ret_val;
    char                          s1[24];
    char                          s2[24];
    char                          s3[32];
    uint32                        Saddr_ok_flag;

    Saddr_ok_flag  = 0;
    p_GooseSub_inf = &all_ccd_GooseSub_inf.GooseSub_inf[all_ccd_GooseSub_inf.GooseSub_number];
    if (p_GooseSub_inf->current_GooseSub_DO_ID >= GOOSESUB_MAX_DO_NUMBER)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "GooseSub_DO_ID=%d>4", p_GooseSub_inf->current_GooseSub_DO_ID + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return;
    }
    p_ccd_GooseSub_data_inf = &p_GooseSub_inf->GooseSub_data_inf[p_GooseSub_inf->ChildCount][p_GooseSub_inf->current_GooseSub_DO_ID];

    for (loop_j = 0; loop_j < all_seg_inf.ccd_line_inf.inf_number; loop_j++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
        if (strcmp((char *)p_ccd_content_inf->szName, "sAddr") == 0)
        {  // 数据类型
            ret_val = sscanf((char *)&p_ccd_content_inf->iec_61850_code[0],
                             "%d.%d.%d.%d.%d.%d.%d",
                             &(global_tmp_Val[0]),
                             &(global_tmp_Val[1]),
                             &(global_tmp_Val[2]),
                             &(global_tmp_Val[3]),
                             &(global_tmp_Val[4]),
                             &(global_tmp_Val[5]),
                             &(global_tmp_Val[6]));
            if (ret_val != 7)
            {
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "DataSet num!=7");
                sprintf(s3, "sAddr_%d ", p_GooseSub_inf->GooseSub_data_Number + 1);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
            }
            // 检查短地址参数是否正确
            if (global_tmp_Val[0] == DO_SLOT_A_TYPE)
            {  // 开出插件
                if (global_tmp_Val[3] == DO_OUTPUT_D_MEMBER)
                {  // 成员名称，控制DO输出
                    if (global_tmp_Val[4] == TP_DO_OUTPUT_E_DATA_TYPE)
                    {
                        if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == TRUE)
                        {
                            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == TRUE)
                            {
                                if (check_GooseSub_slot_cfg_ok(global_tmp_Val[0], global_tmp_Val[1]) == FALSE)
                                {  // 检查DO点对应槽位是否已在G1.cfg的[Slot_Cfg]中配置
                                    sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                                    sprintf(s2, "sAddr_%d", p_GooseSub_inf->GooseSub_data_Number);
                                    sprintf(s3, "DO Slot=%d no cfg G1.cfg", global_tmp_Val[1]);
                                    input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                                    return;
                                }
                                Saddr_ok_flag = SWITCH_ON;
                            }
                        }
                    }
                }
            }

            if (global_tmp_Val[0] == VIRTUAL_DO_SLOT_COMMON_A_TYPE)
            {  // 虚拟公用开出
                if (global_tmp_Val[3] == VAL_D_MEMBER)
                {  // 成员名称，控制DO输出
                    if (global_tmp_Val[4] == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
                    {
                        if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == TRUE)
                        {
                            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == TRUE)
                            {
                                Saddr_ok_flag = SWITCH_ON;
                            }
                        }
                    }
                }
            }
#ifdef	KAIPU_TEST_MODE
			if (global_tmp_Val[0] == TIME_MANAGE_INF_A_TYPE)
            {  // 对时管理
                if (global_tmp_Val[3] == VAL_D_MEMBER)
                {  // 成员名称，控制DO输出
                    if (global_tmp_Val[4] == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
                    {
                        if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == TRUE)
                        {
                            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == TRUE)
                            {
                                Saddr_ok_flag = SWITCH_ON;
                            }
                        }
                    }
                }
            }
#endif

#ifdef RELAY_MMS_FUNC_RUN
//不订阅时间t
            if (global_tmp_Val[0] == VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
            {  // 虚拟开入插件单点
                if (global_tmp_Val[3] == VAL_D_MEMBER)
                {  // 成员名称，数值
//                  if ((global_tmp_Val[4] == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)||(global_tmp_Val[4] ==TP_TIMESTAMP_E_DATA_TYPE))
                    if (global_tmp_Val[4] == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
                    {
                        if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == TRUE)
                        {
                            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == TRUE)
                            {
                                Saddr_ok_flag = SWITCH_ON;
                            }
                        }
                    }
                }
            }

            if (global_tmp_Val[0] == VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
            {  // 虚拟开入插件双点
                if (global_tmp_Val[3] == DOUBLE_YX_ALL_D_MEMBER)
                {  // 成员名称，双位置
//                    if ((global_tmp_Val[4] == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)||(global_tmp_Val[4] ==TP_TIMESTAMP_E_DATA_TYPE))
                    if (global_tmp_Val[4] == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
                    {
                        if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == TRUE)
                        {
                            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == TRUE)
                            {
                                Saddr_ok_flag = SWITCH_ON;
                            }
                        }
                    }
                }
            }

            //chengenmin 2026-02-28
            //VIRTUAL
            if (global_tmp_Val[0] == VIRTUAL_AI_SLOT_A_TYPE || global_tmp_Val[0] == VIRTUAL_OPTICAL_POWER_INF_A_TYPE)  //chengenmin 2026-03-11 增加光功率类型
            {  // 虚端子 模拟量输入
                if (global_tmp_Val[3] == SEND_OPTICAL_POWER_VAL_D_MEMBER || global_tmp_Val[3] == REC_OPTICAL_POWER_VAL_D_MEMBER)
                {  // 成员名称，浮点数
                    if (global_tmp_Val[4] == TP_FLOAT32_TYPE_E_DATA_TYPE)
                    {
                        if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == TRUE)
                        {
                            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == TRUE)
                            {
                                Saddr_ok_flag = SWITCH_ON;
                            }
                        }
                    }
                }
            }

#endif

            if (Saddr_ok_flag != SWITCH_ON)
            {
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "DataSet Match err");
                sprintf(s3, "sAddr_%d", p_GooseSub_inf->GooseSub_data_Number);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
            }

            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == FALSE)
            {  // 检查插件序号的正确性
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "sAddr_%d", p_GooseSub_inf->GooseSub_data_Number);
                sprintf(s3, "B_Slot_ID=%d err", global_tmp_Val[2]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
            }

            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == FALSE)
            {  // 检查通道序号的正确性
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "sAddr_%d", p_GooseSub_inf->GooseSub_data_Number);
                sprintf(s3, "C_Road_ID=%d err", global_tmp_Val[2]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
            }
            if (check_bType_TP_E_Data_type_ok(p_GooseSub_inf->ccd_GoDataType_tmp, global_tmp_Val[4]) == FALSE)
            {  // vType比较数据类型与E是否匹配
                sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "DataSet data Type err");
                sprintf(s3, "sAddr_%d", p_GooseSub_inf->GooseSub_data_Number);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
            }
            p_sAddr                                    = &p_ccd_GooseSub_data_inf->GooseSub_sAddr;
            p_sAddr->A_Func_Slot_Type                  = global_tmp_Val[0];                         // A-插件类型
            p_sAddr->B_Slot_ID                         = global_tmp_Val[1] - 1;                     // B-插件序号
            p_sAddr->C_Road_ID                         = global_tmp_Val[2] - 1;                     // C-通道序号
            p_sAddr->D_member_ID                       = global_tmp_Val[3];                         // D--成员序号
            p_sAddr->E_GoDataType                      = global_tmp_Val[4];                         // E--数据类型
            p_sAddr->F_Yaban_ID                        = global_tmp_Val[5];                         // F-压板
            p_sAddr->G_Bak                             = global_tmp_Val[6];                         // 备用
            p_ccd_GooseSub_data_inf->GooseSub_DataSeq  = p_GooseSub_inf->GooseSub_data_Number - 1;  // Goose订阅序号
            p_ccd_GooseSub_data_inf->GooseSub_cfg_flag = SWITCH_ON;
            p_GooseSub_inf->GooseSub_dataset_ok_flag   = SWITCH_ON;
            p_GooseSub_inf->current_GooseSub_DO_ID++;
            break;
        }
    }

    if (Saddr_ok_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSESUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d sAddr No ", p_GooseSub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
}
#endif


// #####################################################################################
//  CCD GoosePub 各字段处理子程序区
// #####################################################################################
#ifdef	GOOSEPUB_FUNC_RUN
// 获得GoosePub gocbref字符串
// GOOSEPUB=>GOCBref
void get_GoosePub_gocbref_2(void)
{
    CCD_CONTENT_INF_STRUCT  *p_ccd_content_inf;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    uint8                   *p_uint8;
    CCD_GOOSEPUB_INF_STRUCT *p_GoosePub_inf;
    uint16                   len;

    if (strcmp((char *)all_seg_inf.ccd_line_inf.ccd_seg_name, "GOCBref") != 0)
    {
        sprintf(s1, "get_GoosePub_gocbref_2");
        sprintf(s2, "GOOSEPUB");
        sprintf(s3, "GOCBref ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }

    p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[0];
    if (strcmp((char *)p_ccd_content_inf->szName, "name") != 0)
    {
        sprintf(s1, "GOOSEPUB");
        sprintf(s2, "GOCBref ");
        sprintf(s3, "name ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }
    if (all_ccd_GoosePub_inf.GoosePub_first_run_flag == SWITCH_ON)
    {
        all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number].cfg_flag = SWITCH_ON;
        all_ccd_GoosePub_inf.GoosePub_number++;  // GoosePub个数+1
        if (all_ccd_GoosePub_inf.GoosePub_number > PII_MAX_GOOSE_PUB_NUM - 1)
        {
            all_ccd_GoosePub_inf.GoosePub_number = PII_MAX_GOOSE_PUB_NUM - 1;
            sprintf(s1, "get_GoosePub_gocbref_2");
            sprintf(s2, "GOOSEPUB");
            sprintf(s3, "Number Large");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        }
    }
    all_ccd_GoosePub_inf.GoosePub_first_run_flag = SWITCH_ON;

    p_GoosePub_inf                                                         = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&p_GoosePub_inf->GocbRef[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1);
    p_GoosePub_inf->GocbRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1] = 0;

    len = strlen((char *)&p_GoosePub_inf->GocbRef[0]);
    if ((len > IEC_61850_VISIBLE_STRING_MAX_LENGTH) || (len == 0))
    {  // GOCBref的最大长度为139
        sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
        sprintf(s2, "GOCBref");
        sprintf(s3, "len=%d>129or=0", len);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return;
    }

    // 获得Goose的公共块
    p_ccd_content_inf->iec_61850_code[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    memcpy((char *)&p_GoosePub_inf->Goose_Common[0], (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);
    p_GoosePub_inf->Goose_Common[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
    p_uint8                                                           = (uint8 *)strchr((char *)&p_GoosePub_inf->Goose_Common[0], '$');
    if (p_uint8 != NULL)
    {
        *p_uint8 = '\0';  // 去除$后的字符
    }
}

// 获得GoosePub的相关字符串
// GOOSEPUB=>GOCBref=>GSEControl
void get_GoosePub_GSEControl_3(void)
{
    uint16                   loop_i;
    CCD_GOOSEPUB_INF_STRUCT *p_GoosePub_inf;
    CCD_CONTENT_INF_STRUCT  *p_ccd_content_inf;
    uint16                   ret_val;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    uint8                    appid_flag;
    uint8                    confRev_flag;
    uint8                    datSet_flag;
    int8                     temp_string[256];
    uint16                   len;

    appid_flag   = 0;
    confRev_flag = 0;
    datSet_flag  = 0;

    p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];
    for (loop_i = 0; loop_i < all_seg_inf.ccd_line_inf.inf_number; loop_i++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i];
        if (strcmp((char *)p_ccd_content_inf->szName, "appID") == 0)
        {  // GooseID
            strncpy((char *)p_GoosePub_inf->Goid, (char *)&p_ccd_content_inf->iec_61850_code[0], IEC_61850_GOID_MAX_LENGTH + 1);
            p_GoosePub_inf->Goid[IEC_61850_GOID_MAX_LENGTH + 1] = 0;
            len                                                 = strlen((char *)&p_GoosePub_inf->Goid[0]);
            if ((len > IEC_61850_GOID_MAX_LENGTH) || (len == 0))
            {
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "GSEControl appID");
                sprintf(s3, "len=%d>65or=0", len);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            }
            appid_flag = SWITCH_ON;
            continue;
        }

        if (strcmp((char *)p_ccd_content_inf->szName, "confRev") == 0)
        {  // 版本号
            ret_val = sscanf((char *)&p_ccd_content_inf->iec_61850_code[0], "%u", &(global_tmp_Val[0]));
            if (ret_val != 1)
            {
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "GSEControl ");
                sprintf(s3, "confRev ");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                continue;
            }
            p_GoosePub_inf->ConfRev = global_tmp_Val[0];
            confRev_flag            = SWITCH_ON;

            continue;
        }
        if (strcmp((char *)p_ccd_content_inf->szName, "datSet") == 0)
        {  // datSet
            strncpy((char *)&temp_string[0], (char *)&p_GoosePub_inf->Goose_Common[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1);		          
			temp_string[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1] = 0;
			if(strlen((char *)&p_ccd_content_inf->iec_61850_code[0])==0)
			{
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GooseSub_inf.GooseSub_number + 1);
                sprintf(s2, "GSECOntrol ");
                sprintf(s3, "datSet len=0 ");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
                return;
			} 
            if ((p_ccd_content_inf->iec_61850_code[0] != '\0') && (temp_string[0] != '\0'))
            {
                strcat((char *)&temp_string[0], "$");  // 在末尾添加 $
                //				sprintf((char *)&temp_string[0],"%s$",&temp_string[0]);
            }
            strcat((char *)temp_string, (char *)&p_ccd_content_inf->iec_61850_code[0]);
            temp_string[IEC_61850_VISIBLE_STRING_MAX_LENGTH] = 0;
            memcpy((char *)p_GoosePub_inf->DataSetRef, (char *)&temp_string[0], IEC_61850_VISIBLE_STRING_MAX_LENGTH);
            p_GoosePub_inf->DataSetRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 1] = 0;
            datSet_flag                                                         = SWITCH_ON;
            continue;
        }
    }
    if (appid_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
        sprintf(s2, "GSEControl ");
        sprintf(s3, "appID not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
    if (confRev_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
        sprintf(s2, "GSEControl ");
        sprintf(s3, "confRev not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
    if (datSet_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
        sprintf(s2, "GSEControl ");
        sprintf(s3, "datSet not found ");
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
}

// GoosePub 第4层的CCD
// GOOSEPUB=>GOCBref下的字段
void deal_GoosePub_seg_GocbRef_3(void)
{
    CCD_GOOSEPUB_INF_STRUCT *p_GoosePub_inf;

    p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];
    if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_GSECONTROL_ID_3)
    {
        get_GoosePub_GSEControl_3();  // 获得GoosePub的相关字符串
    }

    if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_CONNECTEDAP_ID_3)
    {
        p_GoosePub_inf->port_number = 0;
    }

    if (all_seg_inf.seg_location.current_seg_ID3 == GOOSEPUB_DATASET_ID_3)
    {  // DataSet
        p_GoosePub_inf->ChildCount = 0;
    }
}

// GOCBref=>ConnectedAP=>GSE=》Address=>MAC,VLAN,APPID
void get_GoosePub_address_6(uint8 *buff)
{
    CCD_GOOSEPUB_INF_STRUCT *p_GoosePub_inf;
    uint16                   loop_i;
    uint16                   ret_val;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];

    p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];

    // MAC地址
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "MAC-Address") == 0)
    {
        ret_val = sscanf((char *)buff,
                         "%X-%X-%X-%X-%X-%X",
                         &(global_tmp_Val[0]),
                         &(global_tmp_Val[1]),
                         &(global_tmp_Val[2]),
                         &(global_tmp_Val[3]),
                         &(global_tmp_Val[4]),
                         &(global_tmp_Val[5]));
        if (ret_val != 6)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "MAC-Address ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        for (loop_i = 0; loop_i < 6; loop_i++)
        {
            p_GoosePub_inf->Mac_addr[loop_i] = (unsigned char)(global_tmp_Val[loop_i] & 0xFF);
        }
    }
    // VLAN-ID
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "VLAN-ID") == 0)
    {
        ret_val = sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "VLAN-ID ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GoosePub_inf->VlanID = global_tmp_Val[0];
    }
    // APPID
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "APPID") == 0)
    {
        ret_val = sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "APPID ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GoosePub_inf->appid = global_tmp_Val[0];
    }
    // VLAN-PRIORITY
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "VLAN-PRIORITY") == 0)
    {
        ret_val = sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "Address ");
            sprintf(s3, "VLAN-PRIORITY ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GoosePub_inf->Priority = global_tmp_Val[0];
    }
}

// GOCBref=>ConnectedAP=>GSE=>MinTime,MaxTime
void deal_GoosePub_seg_gse_Time_5(uint8 *buff)
{
    CCD_GOOSEPUB_INF_STRUCT *p_GoosePub_inf;
    uint16                   ret_val;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];

    p_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];

    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], "MinTime") == 0)
    {
        ret_val = sscanf((char *)buff, "%d", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "GOCBref ");
            sprintf(s3, "MinTime ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GoosePub_inf->MinTime = global_tmp_Val[0];
    }
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_seg_name[0], "MaxTime") == 0)
    {
        ret_val = sscanf((char *)buff, "%d", &(global_tmp_Val[0]));
        if (ret_val != 1)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "GOCBref ");
            sprintf(s3, "MaxTime ");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }
        p_GoosePub_inf->MaxTime   = global_tmp_Val[0];
        p_GoosePub_inf->AliveTime = p_GoosePub_inf->MaxTime * 2;
    }
}

// GOCBref=>ConnectedAP=>PhysConn
void deal_GoosePub_seg_physconn_5(uint8 *buff)
{
    CCD_GOOSEPUB_INF_STRUCT *p_ccd_GoosePub_inf;
    int8                     s1[32];
    int8                     s2[32];
    int8                     s3[32];
    uint16                   loop_i;
    uint16                   net_ID;

    p_ccd_GoosePub_inf = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];
    if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "Port") == 0)
    {
        net_ID = 0xff;
        for (loop_i = 0; loop_i < 5; loop_i++)
        {
            if (buff[loop_i] == '-')
            {
                net_ID = loop_i + 1;
                break;
            }
        }
        if (net_ID == 0xff)
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "PhysConn Port");
            sprintf(s3, "Not Found -");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }

        if ((buff[net_ID] < 'A') || (buff[net_ID] > 'P'))
        {
            sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
            sprintf(s2, "PhysConn ");
            sprintf(s3, "Port=%XH Over", buff[net_ID]);
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return;
        }

        p_ccd_GoosePub_inf->net_port_ID[p_ccd_GoosePub_inf->port_number] = buff[net_ID] - 'A';
        p_ccd_GoosePub_inf->port_number++;
        if (p_ccd_GoosePub_inf->port_number >= MAX_ETH_NETPORT_NUMBER)
        {
            p_ccd_GoosePub_inf->port_number = MAX_ETH_NETPORT_NUMBER;
        }
    }
}

// 获得数据集DAI字段
// DataSet=>FCDA

void deal_GoosePub_DataSet_seg_fcda_4(void)
{
    uint16                        loop_i;
    uint16                        loop_j;
    CCD_GOOSEPUB_INF_STRUCT      *p_GoosePub_inf;
    CCD_CONTENT_INF_STRUCT       *p_ccd_content_inf;
    CCD_GOOSEPUB_DATA_INF_STRUCT *p_ccd_GoosePub_data_inf;
    uint8                         b_Type_flag = 0;
    char                          s1[24];
    char                          s2[24];
    char                          s3[24];

    p_GoosePub_inf          = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];
    p_ccd_GoosePub_data_inf = &p_GoosePub_inf->GoosePub_data_inf[p_GoosePub_inf->ChildCount];

    for (loop_j = 0; loop_j < all_seg_inf.ccd_line_inf.inf_number; loop_j++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
        if (strcmp((char *)p_ccd_content_inf->szName, "bType") == 0)
        {  // 数据类型
            for (loop_i = 0; loop_i < GOOSE_DATA_TYPE_NUMBER; loop_i++)
            {
                if (strcmp((char *)&Goose_data_type[loop_i].data_type_name[0], (char *)&p_ccd_content_inf->iec_61850_code[0]) == 0)
                {                                                                                   // datSet
                    p_ccd_GoosePub_data_inf->ccd_GoDataType_tmp = Goose_data_type[loop_i].data_ID;  // 数据类型
                    b_Type_flag                                 = SWITCH_ON;
                    break;
                }
            }

            break;
        }
    }

    if (b_Type_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d,bType err", p_GoosePub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }
}

// 获得数据集DAI字段，GoosePub短地址
// DataSet=>FCDA=>DAI
// sAddr="A.B.C.D.E.F.G".
// A—类型,B—插件序号,C—通道序号,D—成员名称、成员类型,E—数据类型,F--压板大表号，G—备用
void deal_GoosePub_DataSet_seg_DAI_5(void)
{
    uint16                        loop_j;
    CCD_CONTENT_INF_STRUCT       *p_ccd_content_inf;
    CCD_GOOSEPUB_INF_STRUCT      *p_GoosePub_inf;
    CCD_GOOSEPUB_DATA_INF_STRUCT *p_ccd_GoosePub_data_inf;
    CCD_SARRD_STRUCT             *p_ccd_sAddr;
    uint8                         ret_val;
    int8                          s1[32];
    int8                          s2[32];
    int8                          s3[32];
    uint8                         sAddr_flag;

    sAddr_flag              = 0;
    p_GoosePub_inf          = &all_ccd_GoosePub_inf.GoosePub_inf[all_ccd_GoosePub_inf.GoosePub_number];
    p_ccd_GoosePub_data_inf = &p_GoosePub_inf->GoosePub_data_inf[p_GoosePub_inf->ChildCount];

    for (loop_j = 0; loop_j < all_seg_inf.ccd_line_inf.inf_number; loop_j++)
    {
        p_ccd_content_inf = &all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
        if (strcmp((char *)p_ccd_content_inf->szName, "sAddr") == 0)
        {  // 数据类型
            ret_val = sscanf((char *)&p_ccd_content_inf->iec_61850_code[0],
                             "%d.%d.%d.%d.%d.%d.%d",
                             &(global_tmp_Val[0]),
                             &(global_tmp_Val[1]),
                             &(global_tmp_Val[2]),
                             &(global_tmp_Val[3]),
                             &(global_tmp_Val[4]),
                             &(global_tmp_Val[5]),
                             &(global_tmp_Val[6]));
            if (ret_val != 7)
            {
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "sAddr Num!=7");
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }

            if (check_A_type_ok(global_tmp_Val[0]) == FALSE)
            {  // 检查类型A的正确性
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "A_Type=%d,err", global_tmp_Val[0]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }

            if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == FALSE)
            {  // 检查插件序号的正确性
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "A_Type=%d,B_Slot=%d err", global_tmp_Val[0], global_tmp_Val[1]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }

            if (check_GoosePub_slot_cfg_ok(global_tmp_Val[0], global_tmp_Val[1]) == FALSE)
            {  // 检查DI/OP/AI点对应槽位是否已在G1.cfg的[Slot_Cfg]中配置
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                if (global_tmp_Val[0] == DI_SLOT_A_TYPE)
                {
                    sprintf(s3, "DI Slot=%d no cfg G1.cfg", global_tmp_Val[1]);
                }
                else if (global_tmp_Val[0] == OP_SLOT_A_TYPE)
                {
                    sprintf(s3, "OP Slot=%d no cfg G1.cfg", global_tmp_Val[1]);
                }
                else
                {
                    sprintf(s3, "AI Slot=%d no cfg G1.cfg", global_tmp_Val[1]);
                }
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
                p_GoosePub_inf->ChildCount++;
                return;
            }

            if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == FALSE)
            {  // 检查通道序号的正确性
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "A_Type=%d,C_Road=%d err", global_tmp_Val[0], global_tmp_Val[2]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }

            if (check_D_member_ok(global_tmp_Val[0], global_tmp_Val[3]) == FALSE)
            {  // 检查D成员类型的正确性
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "A_Type=%d,D_Mem=%d err", global_tmp_Val[0], global_tmp_Val[3]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }

            if (check_E_data_type_ok(global_tmp_Val[0], global_tmp_Val[4]) == FALSE)
            {  // 检查E数据类型的正确性
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "A_Type=%d,E_TP=%d err", global_tmp_Val[0], global_tmp_Val[4]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }
            if (check_bType_TP_E_Data_type_ok(p_ccd_GoosePub_data_inf->ccd_GoDataType_tmp, global_tmp_Val[4]) == FALSE)
            {  // vType比较数据类型与E是否匹配
                sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
                sprintf(s2, "DataSet sAddr_%d", p_GoosePub_inf->ChildCount + 1);
                sprintf(s3, "E DType=%d!=%d", p_ccd_GoosePub_data_inf->ccd_GoDataType_tmp, global_tmp_Val[4]);
                input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
				p_GoosePub_inf->ChildCount++;
                return;
            }

            p_ccd_sAddr = &p_ccd_GoosePub_data_inf->GoosePub_sAddr;

            p_ccd_sAddr->A_Func_Slot_Type              = global_tmp_Val[0];      // A-插件类型
            p_ccd_sAddr->B_Slot_ID                     = global_tmp_Val[1] - 1;  // B-插件序号 CCD从1开始
            p_ccd_sAddr->C_Road_ID                     = global_tmp_Val[2] - 1;  // C-通道序号 CCD从1开始
            p_ccd_sAddr->D_member_ID                   = global_tmp_Val[3];      // D--成员序号
            p_ccd_sAddr->E_GoDataType                  = global_tmp_Val[4];      // E--数据类型
            p_ccd_sAddr->F_Yaban_ID                    = global_tmp_Val[5];      // F--压板大表号
            p_ccd_sAddr->G_Bak                         = global_tmp_Val[6];      // G--备用
            p_ccd_GoosePub_data_inf->GoosePub_cfg_flag = SWITCH_ON;
            sAddr_flag                                 = SWITCH_ON;
            break;
        }
    }

    if (sAddr_flag != SWITCH_ON)
    {
        sprintf(s1, "GOOSEPUB_%d", all_ccd_GoosePub_inf.GoosePub_number + 1);
        sprintf(s2, "DataSet");
        sprintf(s3, "FCDA%3d sAddr no find", p_GoosePub_inf->ChildCount + 1);
        input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
    }

    p_GoosePub_inf->ChildCount++;
}

#endif

// #########################################################################################################
//			SVPub程序区
// #########################################################################################################
#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
void deal_SVPub_seg_SampledValueControl_3(void)
{
uint16	loop_i;
CCD_SVPUB_INF_STRUCT		*p_SvPub_inf;
CCD_CONTENT_INF_STRUCT	*p_ccd_content_inf;
uint16	ret_val;
char s1[32];
char s2[32];
char s3[32];
uint8	confRev_flag;
uint8	smv_ID_flag;
uint16	len;

	confRev_flag=0;
	smv_ID_flag=0;

	if(all_ccd_SVPub_inf.SVPub_first_run_flag==SWITCH_ON){
		all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number].cfgflag=SWITCH_ON;
		all_ccd_SVPub_inf.SVPub_number++;				//SvPub个数+1
		if(all_ccd_SVPub_inf.SVPub_number>PII_MAX_SVPUB_NUM-1){
			all_ccd_SVPub_inf.SVPub_number=PII_MAX_SVPUB_NUM-1;
			sprintf(s1, "SampledValueControl_3");
			sprintf(s2,"SVPUB Num large");
			sprintf(s3,"%d>1",all_ccd_SVPub_inf.SVPub_number);
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
		}
	}

	p_SvPub_inf=&all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number];
	for(loop_i=0;loop_i<all_seg_inf.ccd_line_inf.inf_number;loop_i++){
		p_ccd_content_inf =&all_seg_inf.ccd_line_inf.ccd_content_inf[loop_i];

		if (strcmp((char *)p_ccd_content_inf->szName, "confRev")==0){			//版本号
			ret_val=sscanf((char *)&p_ccd_content_inf->iec_61850_code[0] , "%u", &(global_tmp_Val[0]));
			if(ret_val!=1){
				sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
				sprintf(s2,"SampledValueControl");
				sprintf(s3,"confRev error");
				input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
				continue;
			}
			p_SvPub_inf->ConfRev=global_tmp_Val[0];
			confRev_flag = SWITCH_ON;
			continue;
		}
		if (strcmp((char *)p_ccd_content_inf->szName, "smvID")==0){			//datSet
			strncpy((char *)p_SvPub_inf->svID,(char *)&p_ccd_content_inf->iec_61850_code[0],IEC_61850_VISIBLE_STRING_MAX_LENGTH +1 );	
			p_SvPub_inf->svID[IEC_61850_VISIBLE_STRING_MAX_LENGTH+1]=0;
			len =strlen((char *)&p_SvPub_inf->svID[0]);
			if((len >IEC_61850_VISIBLE_STRING_MAX_LENGTH)||(len==0)){			//GOCBref的最大长度为139
				sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
				sprintf(s2,"SampledValue smvID");
				sprintf(s3,"len=%d>129or=0",len);
				input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);								
				return;
			}
			smv_ID_flag =SWITCH_ON;
			continue;
		}
	}
	

	if(confRev_flag != SWITCH_ON){
		sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
		sprintf(s2,"SampledValueControl ");
		sprintf(s3,"confRev not found ");
		input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
	}

	if(smv_ID_flag !=SWITCH_ON){
		sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
		sprintf(s2,"SampledValueControl ");
		sprintf(s3,"smvID not found ");
		input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
	}

	if((confRev_flag == SWITCH_ON)&&(smv_ID_flag==SWITCH_ON)){
		all_ccd_SVPub_inf.SVPub_first_run_flag=SWITCH_ON;
		all_ccd_SVPub_inf.SVPub_ccd_define_flag=SWITCH_ON;
	}
}

//GOCBref=>ConnectedAP=>PhysConn
void deal_SVPub_seg_physconn_5(uint8 *buff)
{
CCD_SVPUB_INF_STRUCT		*p_SvPub_inf;
char s1[32];
char s2[32];
char s3[32];

	p_SvPub_inf=&all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number];
	if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0] , "Port")==0){
		if((buff[2]<'A' )||(buff[2]>'P')){		
			sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
			sprintf(s2,"PhysConn ");
			sprintf(s3,"Port Over");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}
		p_SvPub_inf->net_port_ID[p_SvPub_inf->port_number] = buff[2]-'A';
		p_SvPub_inf->port_number++;
		if(p_SvPub_inf->port_number>=MAX_ETH_NETPORT_NUMBER){
			p_SvPub_inf->port_number=MAX_ETH_NETPORT_NUMBER;
		}
	}
}


void get_SVPub_address_6(uint8 *buff)
{
CCD_SVPUB_INF_STRUCT		*p_SVPub_inf;
uint16	loop_i;
uint16	ret_val;
char s1[32];
char s2[32];
char s3[32];

	p_SVPub_inf=&all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number];

//MAC地址
	if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0], "MAC-Address")==0){
		ret_val=sscanf((char *)buff, "%X-%X-%X-%X-%X-%X", &(global_tmp_Val[0]), &(global_tmp_Val[1]), &(global_tmp_Val[2]), &(global_tmp_Val[3]), &(global_tmp_Val[4]), &(global_tmp_Val[5]));
		if(ret_val!=6){
			sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
			sprintf(s2,"Address ");
			sprintf(s3,"MAC-Address ");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}
		for (loop_i=0; loop_i<6; loop_i++)
		{
			p_SVPub_inf->Mac_addr[loop_i] = (unsigned char)(global_tmp_Val[loop_i] & 0xFF);
		}
	}
//VLAN-ID
	if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0] , "VLAN-ID")==0){
		ret_val=sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
		if(ret_val!=1){
			sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
			sprintf(s2,"Address ");
			sprintf(s3,"VLAN-ID ");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}
		p_SVPub_inf->VlanID  = global_tmp_Val[0];

	}
//APPID
	if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0] , "APPID")==0){
		ret_val=sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
		if(ret_val!=1){
			sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
			sprintf(s2,"Address ");
			sprintf(s3,"APPID ");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}
		p_SVPub_inf->appid  = global_tmp_Val[0];

	}
//VLAN-PRIORITY
	if (strcmp((char *)&all_seg_inf.ccd_line_inf.ccd_content_inf[0].iec_61850_code[0] , "VLAN-PRIORITY")==0){
		ret_val=sscanf((char *)buff, "%X", &(global_tmp_Val[0]));
		if(ret_val!=1){
			sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
			sprintf(s2,"Address ");
			sprintf(s3,"VLAN-PRIORITY ");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}
		p_SVPub_inf->Priority = global_tmp_Val[0];

	}
}

//获得数据集DAI字段
//DataSet=>FCDA

void deal_SVPub_DataSet_seg_fcda_4(void)
{
uint16	loop_j;
CCD_SVPUB_INF_STRUCT		*p_SVPub_inf;
CCD_CONTENT_INF_STRUCT		*p_ccd_content_inf;
CCD_SVPUB_DATA_NAME_STRUCT		*p_ccd_SVPub_data_inf;
uint8	b_sv_name_flag=0;
char s1[24];
char s2[24];
char s3[24];
int8  temp_nuff[60];
char split = '!';
int32	len;
char * p;

	
	p_SVPub_inf=&all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number];
	p_ccd_SVPub_data_inf=&p_SVPub_inf->SVPub_data_inf[p_SVPub_inf->ChildCount];
	
	for(loop_j=0;loop_j<all_seg_inf.ccd_line_inf.inf_number;loop_j++){
		p_ccd_content_inf =&all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
//判断是定义到DA 先判断数据类型 为Quality 则丢弃，否则和DO一样查找desc的描述
		if (strcmp((char *)p_ccd_content_inf->szName, "bType")==0){			//测点名称
			if (strcmp((char *)&p_ccd_content_inf->iec_61850_code[0],"Quality")==0){			//定义到DA的品质位，丢弃
				return;														
			}
			if (strcmp((char *)&p_ccd_content_inf->iec_61850_code[0],"INT32")==0){			//定义到DA的数据，置模型到DA标志
				all_seg_inf.SVPub_Da_flag=SWITCH_ON;
			}
			continue;
		}
//
		if (strcmp((char *)p_ccd_content_inf->szName, "desc")==0){			//测点名称
			if(p_SVPub_inf->ChildCount==0){
				sprintf((char *)&p_ccd_content_inf->iec_61850_code[0],"%s","Tdelay");
			}
			
			memcpy((char *)&temp_nuff[0], (char *)&p_ccd_content_inf->iec_61850_code[0],60-1);
			p = (char *)ini_splitStr((char *)&temp_nuff[0], split, 1, &len);
			if(len==0){
				memcpy((char *)&p_ccd_SVPub_data_inf->svpub_name[0], (char *)&p_ccd_content_inf->iec_61850_code[0],MU_SV_LIB_XUHAO_NAME_NUMBER-1);
			}
			else{
				memcpy((char *)&p_ccd_SVPub_data_inf->svpub_name[0], (char *)p,MU_SV_LIB_XUHAO_NAME_NUMBER-1);
			}
			p_ccd_SVPub_data_inf->svpub_name[MU_SV_LIB_XUHAO_NAME_NUMBER-1]=0;
			b_sv_name_flag = SWITCH_ON;
			break;
		}
	}

	if(b_sv_name_flag !=SWITCH_ON){			//描述不在库内
		memset(&p_ccd_SVPub_data_inf->svpub_name[0],0,MU_SV_LIB_XUHAO_NAME_NUMBER);		
		sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
		sprintf(s2,"DataSet");
		sprintf(s3,"FCDA%d ,desc error! ",p_SVPub_inf->ChildCount+1);
		input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);

	}
}


//将间隔的短地址转换为采样来源的短地址
int8 gap_sAddr_2_src_sAddr(CCD_SARRD_STRUCT *p_ccd_sAddr)
{
uint32	lib_name_ID;

	if(p_ccd_sAddr->A_Func_Slot_Type==AD_SAMP_A_TYPE){			//来源AD采样，不用转换
		return TRUE;
	}
	if(p_ccd_sAddr->A_Func_Slot_Type==FT3_SUB_SAMP_A_TYPE){			//来源FT3Sub，不用转换
		return TRUE;
	}

	if(p_ccd_sAddr->A_Func_Slot_Type==T_DELAY_SAMP_A_TYPE){			//来源延时通道
		return TRUE;
	}
	if((p_ccd_sAddr->A_Func_Slot_Type<AC_U_GAP_SAMP_A_TYPE)||(p_ccd_sAddr->A_Func_Slot_Type>DC_I_SINGLE_SAMP_A_TYPE)){			//超范围
		return FALSE;
	}
	if(p_ccd_sAddr->A_Func_Slot_Type==AC_U_GAP_SAMP_A_TYPE){			//AC电压间隔组
		if(p_ccd_sAddr->B_Slot_ID>=MAX_AC_U_GAP_GROUP_NUMBER){
			return FALSE;
		}
		if(p_ccd_sAddr->C_Road_ID >=MAX_AC_U_GAP_ROAD_NUMBER){
			return FALSE;
		}
		lib_name_ID = (p_ccd_sAddr->B_Slot_ID * MAX_AC_U_GAP_ROAD_NUMBER) + p_ccd_sAddr->C_Road_ID;
		if(all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].cfg_flag!=SWITCH_ON){
			return FALSE;
		}
		memcpy(p_ccd_sAddr,&all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
		return TRUE;
	}
	if(p_ccd_sAddr->A_Func_Slot_Type==AC_I_GAP_SAMP_A_TYPE){			//AC电流间隔组
		if(p_ccd_sAddr->B_Slot_ID >=MAX_AC_I_GAP_GROUP_NUMBER){
			return FALSE;
		}
		if(p_ccd_sAddr->C_Road_ID >=MAX_AC_I_GAP_ROAD_NUMBER){
			return FALSE;
		}
		lib_name_ID = 90 + (p_ccd_sAddr->B_Slot_ID * MAX_AC_I_GAP_ROAD_NUMBER) + p_ccd_sAddr->C_Road_ID;
		if(all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].cfg_flag!=SWITCH_ON){
			return FALSE;
		}
		memcpy(p_ccd_sAddr,&all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
		return TRUE;
	}
	if(p_ccd_sAddr->A_Func_Slot_Type==AC_U_SINGLE_SAMP_A_TYPE){			//AC电压单独
		if(p_ccd_sAddr->B_Slot_ID >=MAX_AC_U_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		if(p_ccd_sAddr->C_Road_ID >=MAX_AC_U_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		lib_name_ID = 55 + (p_ccd_sAddr->B_Slot_ID * MAX_AC_U_SINGLE_ROAD_NUMBER) + p_ccd_sAddr->C_Road_ID;
		if(all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].cfg_flag!=SWITCH_ON){
			return FALSE;
		}
		memcpy(p_ccd_sAddr,&all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
		return TRUE;
	}
	if(p_ccd_sAddr->A_Func_Slot_Type==AC_I_SINGLE_SAMP_A_TYPE){			//AC电流单独
		if(p_ccd_sAddr->B_Slot_ID >=MAX_AC_I_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		if(p_ccd_sAddr->C_Road_ID >=MAX_AC_I_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		lib_name_ID = 178 + (p_ccd_sAddr->B_Slot_ID * MAX_AC_I_SINGLE_ROAD_NUMBER) + p_ccd_sAddr->C_Road_ID;
		if(all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].cfg_flag!=SWITCH_ON){
			return FALSE;
		}
		memcpy(p_ccd_sAddr,&all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[lib_name_ID].ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
		return TRUE;

	}
	if(p_ccd_sAddr->A_Func_Slot_Type==DC_U_SINGLE_SAMP_A_TYPE){			//DC电压单独
		if(p_ccd_sAddr->B_Slot_ID >=MAX_DC_U_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		if(p_ccd_sAddr->C_Road_ID >=MAX_DC_U_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		lib_name_ID = p_ccd_sAddr->C_Road_ID;
		if(all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[lib_name_ID].cfg_flag!=SWITCH_ON){
			return FALSE;
		}
		memcpy(p_ccd_sAddr,&all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[lib_name_ID].ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
		return TRUE;
	}
	if(p_ccd_sAddr->A_Func_Slot_Type==DC_I_SINGLE_SAMP_A_TYPE){			//DC电流单独
		if(p_ccd_sAddr->B_Slot_ID >=MAX_DC_I_SINGLE_GROUP_NUMBER){
			return FALSE;
		}
		if(p_ccd_sAddr->C_Road_ID >=MAX_DC_I_SINGLE_ROAD_NUMBER){
			return FALSE;
		}
		lib_name_ID =80 + p_ccd_sAddr->C_Road_ID;
		if(all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[lib_name_ID].cfg_flag!=SWITCH_ON){
			return FALSE;
		}
		memcpy(p_ccd_sAddr,&all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[lib_name_ID].ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
		return TRUE;
	}

	return FALSE;
}

//获得短地址
void deal_SVPub_DataSet_fcda_doi_sdi_dai_sAddr_7(void)
{
uint16	loop_j;
CCD_SVPUB_INF_STRUCT		*p_SVPub_inf;
CCD_CONTENT_INF_STRUCT		*p_ccd_content_inf;
CCD_SVPUB_DATA_NAME_STRUCT		*p_ccd_SVPub_data_inf;
uint8	b_sv_name_flag=0;
char s1[24];
char s2[24];
char s3[24];
uint8	ret_val;


		p_SVPub_inf=&all_ccd_SVPub_inf.SVPub_inf[all_ccd_SVPub_inf.SVPub_number];
		p_ccd_SVPub_data_inf=&p_SVPub_inf->SVPub_data_inf[p_SVPub_inf->ChildCount];

		for(loop_j=0;loop_j<all_seg_inf.ccd_line_inf.inf_number;loop_j++){
			p_ccd_content_inf =&all_seg_inf.ccd_line_inf.ccd_content_inf[loop_j];
	//判断是定义到DA 先判断数据类型 为Quality 则丢弃，否则和DO一样查找desc的描述
			if (strcmp((char *)p_ccd_content_inf->szName, "name")==0){			//测点名称
				if (strcmp((char *)&p_ccd_content_inf->iec_61850_code[0],"i")!=0){			//定义到DA的品质位，丢弃
					return;
				}
				continue;
			}	
			if (strcmp((char *)p_ccd_content_inf->szName, "sAddr")==0){			//测点名称
				ret_val=sscanf((char *)&p_ccd_content_inf->iec_61850_code[0] , "%d.%d.%d.%d.%d.%d.%d", &(global_tmp_Val[0]), &(global_tmp_Val[1]), &(global_tmp_Val[2]), &(global_tmp_Val[3]), &(global_tmp_Val[4]), &(global_tmp_Val[5]),&(global_tmp_Val[6]));				
				if(ret_val!=7){
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet_%d",loop_j+1);
					sprintf(s3,"DAI sAddr =%d!=7 ",ret_val);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
					return;
				}
				
				if(global_tmp_Val[0]==T_DELAY_SAMP_A_TYPE){										//Tdelay 延时通道
					if(p_SVPub_inf->ChildCount!=0){						//不是第0通道 出错
						sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
						sprintf(s2,"DataSet_%d",loop_j+1);
						sprintf(s3,"DAI Tdelay is not 0");
						input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
						return;
					}
				}
/*
				if(p_SVPub_inf->ChildCount==0){							//第0通道
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.A_Func_Slot_Type =53;
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.B_Slot_ID = 1;
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.C_Road_ID = 1;
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.D_member_ID = 1;
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.E_GoDataType = 10;
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.F_Yaban_ID =0;
					p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.G_Bak =255;
					sprintf((char *)&p_ccd_SVPub_data_inf->svpub_name[0],"%s","T_Delay");
					p_ccd_SVPub_data_inf->cfg_flag				= SWITCH_ON;							 //置已配置标志
					p_SVPub_inf->ChildCount++;						
					return;					
				}
*/
				if (check_A_type_ok(global_tmp_Val[0]) == FALSE)
				{
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet_%d",loop_j+1);
					sprintf(s3,"sAddr1 A_Type=%d Err",global_tmp_Val[0]);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
					p_SVPub_inf->ChildCount++;	
					return;
				}

				if (check_B_Slot_ID_ok(global_tmp_Val[0], global_tmp_Val[1]) == FALSE)
				{  // 检查插件序号的正确性
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet_%d",loop_j+1);
					sprintf(s3, "A_Type=%d,B_Slot=%d err", global_tmp_Val[0], global_tmp_Val[1]);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
					p_SVPub_inf->ChildCount++;	
					return;
				}

				if (check_C_Road_ID_ok(global_tmp_Val[0], global_tmp_Val[2]) == FALSE)
				{  // 检查通道序号的正确性
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet_%d",loop_j+1);
					sprintf(s3, "A_Type=%d,C_Road=%d err", global_tmp_Val[0], global_tmp_Val[2]);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
					p_SVPub_inf->ChildCount++;	
					return;
				}

				if (check_D_member_ok(global_tmp_Val[0], global_tmp_Val[3]) == FALSE)
				{  // 检查D成员类型的正确性
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet_%d",loop_j+1);
					sprintf(s3, "A_Type=%d,D_Mem=%d err", global_tmp_Val[0], global_tmp_Val[3]);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
					p_SVPub_inf->ChildCount++;	
					return;
				}

				if (check_E_data_type_ok(global_tmp_Val[0], global_tmp_Val[4]) == FALSE)
				{  // 检查E数据类型的正确性
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet_%d",loop_j+1);
					sprintf(s3, "A_Type=%d,E_TP=%d err", global_tmp_Val[0], global_tmp_Val[4]);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_j + 1, 0, 0);
					p_SVPub_inf->ChildCount++;	
					return;
				}
			
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.A_Func_Slot_Type=global_tmp_Val[0];					// A-插件类型
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.B_Slot_ID=global_tmp_Val[1] - 1;							 // B-插件序号
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.C_Road_ID=global_tmp_Val[2] - 1;							 // C-通道序号
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.D_member_ID=global_tmp_Val[3];						 // D--成员序号
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.E_GoDataType=global_tmp_Val[4];						 // E-点数据类型
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.F_Yaban_ID=global_tmp_Val[5];						 // F-压板大表号
				p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.G_Bak=global_tmp_Val[6];								 // G-备用
				p_ccd_SVPub_data_inf->cfg_flag				= SWITCH_ON;							 //置已配置标志


				if(gap_sAddr_2_src_sAddr(&p_ccd_SVPub_data_inf->SVPub_ccd_sAddr)==FALSE){
					sprintf(s1,"SVPUB_%d sAddr",all_ccd_SVPub_inf.SVPub_number+1);					
					sprintf(s2,"A=%d,b=%d,c=%d no cfg",p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.A_Func_Slot_Type , p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.B_Slot_ID+1 , p_ccd_SVPub_data_inf->SVPub_ccd_sAddr.C_Road_ID+1);
					sprintf(s3,"FCDA%d ",p_SVPub_inf->ChildCount+1);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
					p_SVPub_inf->ChildCount++;	
					return;
				}

				b_sv_name_flag =SWITCH_ON;
				p_SVPub_inf->ChildCount++;
				if(p_SVPub_inf->ChildCount>=MAX_MU_OUTPUT_ROAD_NUMBER){						//发布个数超范围
					sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
					sprintf(s2,"DataSet");
					sprintf(s3,"FCDA%d number over ",p_SVPub_inf->ChildCount+1);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
				}
				break;
			}
		}

		if(b_sv_name_flag !=SWITCH_ON){			//描述不在库内
			memset(&p_ccd_SVPub_data_inf->SVPub_ccd_sAddr,0xFE,sizeof(p_ccd_SVPub_data_inf->SVPub_ccd_sAddr));
			sprintf(s1,"SVPUB_%d",all_ccd_SVPub_inf.SVPub_number+1);
			sprintf(s2,"FCDA%d ",p_SVPub_inf->ChildCount+1);
			sprintf(s3,"DAI sAddr not found ");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
	
		}
}

//SVPub 部分解析主程序
void XMLCALL ixml_element_begin_SVPub(void *data, const char *el, const char **attr)
{
int loop_i;
const TY_SAX_LINE* pSaxLine;
const TY_SAX_MARK* pSaxMark;
uint8    mark_ID;

	
	pSaxLine = (const TY_SAX_LINE* )data;
	mark_ID = pSaxLine->depth;
	pSaxMark =(const TY_SAX_MARK*) &(pSaxLine->marks[mark_ID]);

	//标记路标防止迷路
	switch (all_seg_inf.ccd_depth.current_depth_ID)				//搜索深度
	{
	case 1:
		if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
			for(loop_i=0;loop_i<SVPUB_SEG_NUMBER ;loop_i++){
				if (strcmp((const char *)pSaxMark->szName, (char *)SVPUB_SMVCBref_Seg_2[loop_i].seg_name) == 0) {
					all_seg_inf.seg_location.current_seg_ID2=SVPUB_SMVCBref_Seg_2[loop_i].seg_ID;					
					break;
				}
			}
		}
		break;
	case 2:
		if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
			if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){			
				for(loop_i=0;loop_i<SVPUB_SMVCBREF_SEG_NUMBER ;loop_i++){
					if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_SMVCBref_seg_3[loop_i].seg_name) == 0) {
						all_seg_inf.seg_location.current_seg_ID3=SVPub_SMVCBref_seg_3[loop_i].seg_ID;
						if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_SAMPCONTROL_ID_3){
							get_line_inf(data,attr);
							deal_SVPub_seg_SampledValueControl_3();	
						}
						break;
					}
				}
			}
		}
		break;	
	case 3:
		if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
			if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){
				if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_CONNECTEDAP_ID_3){
					for(loop_i=0;loop_i<SVPUB_CONNECTAP_SEG_NUMBER ;loop_i++){
						if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_connectap_4[loop_i].seg_name) == 0) {
							all_seg_inf.seg_location.current_seg_ID4=SVPub_connectap_4[loop_i].seg_ID;	
							get_line_inf(data,attr);
							break;
						}
					}
				}

				if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_DATASET_ID_3){
					all_seg_inf.SVPub_Da_flag =0;
					for(loop_i=0;loop_i<SVPUB_DATASET_NUMBER ;loop_i++){
						if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_dataset_4[loop_i].seg_name) == 0) {
							all_seg_inf.seg_location.current_seg_ID4=SVPub_dataset_4[loop_i].seg_ID;
							get_line_inf(data,attr);
							deal_SVPub_DataSet_seg_fcda_4();					//读SV发布数据集
							break;
						}
					}
				}
			}
		}

		break;
	case 4:
		if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
			if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){
				if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_CONNECTEDAP_ID_3){
					if(all_seg_inf.seg_location.current_seg_ID4 ==SVPUB_PHYSCONN_ID_4){					
						get_line_inf(data,attr);
						break;
					}

					if(all_seg_inf.seg_location.current_seg_ID4 ==SVPUB_SMV_ID_4){
						for(loop_i=0;loop_i<SVPUB_ADDRESS_SEG_NUMBER ;loop_i++){
							if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_Address_5[loop_i].seg_name) == 0) {
								all_seg_inf.seg_location.current_seg_ID5=SVPub_Address_5[loop_i].seg_ID;	
								get_line_inf(data,attr);
								break;
							}
						}
					}
				}
				if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_DATASET_ID_3){
					if(all_seg_inf.seg_location.current_seg_ID4 ==SVPUB_FCDA_ID_4){
						if(all_seg_inf.SVPub_Da_flag==SWITCH_ON){				//定义到DA
							get_line_inf(data,attr);	
							deal_SVPub_DataSet_fcda_doi_sdi_dai_sAddr_7();
							all_seg_inf.SVPub_Da_flag =0;
							break;
						}
						all_seg_inf.SVPub_Da_flag =0;
						for(loop_i=0;loop_i<SVPUB_DATASET_FCDA_DOI_NUMBER ;loop_i++){
							if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_FCDA_Doi_5[loop_i].seg_name) == 0) {
								all_seg_inf.seg_location.current_seg_ID5=SVPub_FCDA_Doi_5[loop_i].seg_ID;									
								break;
							}
						}
					}					
				}
			}
		}
		break;
	case 5:
		if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
			if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){
				if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_CONNECTEDAP_ID_3){						
					if(all_seg_inf.seg_location.current_seg_ID4 ==SVPUB_SMV_ID_4){
						if(all_seg_inf.seg_location.current_seg_ID5 ==SVPUB_ADDRESS_ID_5){
							get_line_inf(data,attr);
							break;
						}							
					}
				}
				else if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_DATASET_ID_3){
					if(all_seg_inf.seg_location.current_seg_ID4 ==SVPUB_FCDA_ID_4){
						if(all_seg_inf.seg_location.current_seg_ID5 ==SVPUB_FCDA_DOI_ID_5){
							for(loop_i=0;loop_i<SVPUB_DATASET_FCDA_DOI_SDI_NUMBER ;loop_i++){
								if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_FCDA_Doi_Sdi_6[loop_i].seg_name) == 0) {
									all_seg_inf.seg_location.current_seg_ID6=SVPub_FCDA_Doi_Sdi_6[loop_i].seg_ID;									
									break;
								}
							}
						}
					}					
				}				
			}
		}
		break;
	case 6:
		if(all_seg_inf.seg_location.current_seg_ID1==SVPUB_SEG_ID_1){
			if(all_seg_inf.seg_location.current_seg_ID2==SVPUB_SMVCBREF_SEG_ID_2){														
				if(all_seg_inf.seg_location.current_seg_ID3==SVPUB_DATASET_ID_3){
					if(all_seg_inf.seg_location.current_seg_ID4 ==SVPUB_FCDA_ID_4){
						if(all_seg_inf.seg_location.current_seg_ID5 ==SVPUB_FCDA_DOI_ID_5){
							if(all_seg_inf.seg_location.current_seg_ID6 ==SVPUB_FCDA_DOI_SDI_ID_6){
								for(loop_i=0;loop_i<SVPUB_DATASET_FCDA_DOI_SDI_DAI_NUMBER ;loop_i++){
									if (strcmp((const char *)pSaxMark->szName, (char *)SVPub_FCDA_DOI_SDI_DAI_7[loop_i].seg_name) == 0) {
										get_line_inf(data,attr);	
										deal_SVPub_DataSet_fcda_doi_sdi_dai_sAddr_7();
										break;
									}
								}
							}
						}
					}										
				}
			}
		}
		break;
	default:

		break;
	}
	
	pSaxLine=(const TY_SAX_LINE*)el;			//废语句，为了消除告警
}


#endif