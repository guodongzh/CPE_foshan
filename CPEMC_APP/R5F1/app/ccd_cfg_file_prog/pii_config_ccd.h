/******************************************************************************************
// Beijing Sifang Automation Co.,Ltd.
// Building 9,Fourth Avenue,Shangdi Information Industry Base,Haidian District
// (C) Copyright 2009-2010,Beijing
// All Rights Reserved
//
//
// FileName:        pii_config_ccd.h
// Programmer(s):   XiaoZQ ,2009-8-5
// Description:     配置信息的数据结构定义
*******************************************************************************************/
#ifndef _PII_CONFIG_CCD_H_
#define _PII_CONFIG_CCD_H_    1

// #######################################################################
//							XML区
// ######################################################################
#define XML_MAX_NAME_LEN      32
#define XML_MAX_DEPTH         32

#define MAX_CCD_STRING_LENGTH 256  // CCD的字符串长度

// CCD短地址定义
typedef struct
{
    uint8 A_Func_Slot_Type;  // A-插件类型
    uint8 B_Slot_ID;         // B-插件序号
    uint8 C_Road_ID;         // C-通道序号
    uint8 D_member_ID;       // D--成员序号

    uint8 E_GoDataType;      // E-点数据类型
    uint8 F_Yaban_ID;        // F-压板大表号
    uint8 G_Bak;             // G-备用
	uint8 reverse;			 //保留
} CCD_SARRD_STRUCT;

// CCD的文件信息
typedef struct
{
    uint32   rec_core1_file_crc;     // 接收文件的CRC
    uint32   rec_core1_file_len;     // 接收文件的长度
    uint8    rec_core1_check_state;  // 接收到的检修状态
    uint8    rec_core1_ver;          // 接收到的版本号
    uint32   new_ccd_file_crc;       // 最新文件的CCD的CRC
    uint32   new_ccd_file_len;       // 最新文件的CCD的长度
    uint32   ccd_file_crc;           // CCD文件的CRC
    uint32   ccd_file_len;           // 文件长度
    uint32   cal_ccd_crc;            // 根据规范精简后计算的crc
    uint32   cal_ccd_len;            // 根据规范精简后的长度
    uint32   ccd_crc;                // 从文件中获取的CCD的CRC
    StruTime creat_time;             // 从文件中获取的CCD创建的时间
} CCD_CRC_INF_STRUCT;

typedef struct
{
    uint8 Equ_ccd_ver[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];      // CCD的版本号
    uint8 Equ_ccd_Factory[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];  // CCD的制造厂家
    uint8 Ied_LdName[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];       // Ldname
    uint8 Equ_ccd_type[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];     // Equ_Type 装置类型

    CCD_CRC_INF_STRUCT ccd_crc_inf;  // CCD的CRC
} ALL_CCD_EQU_INF_STRUCT;

typedef struct
{
    int8 szName[XML_MAX_NAME_LEN];
    int8 szSign[XML_MAX_NAME_LEN];
} TY_SAX_MARK;

typedef struct
{
    TY_SAX_MARK marks[XML_MAX_DEPTH];
    int8        depth;
} TY_SAX_LINE;

typedef struct
{
    int8   szName[XML_MAX_NAME_LEN];               // 字段名称
    uint32 value[10];                              // 值
    int8   iec_61850_code[MAX_CCD_STRING_LENGTH];  // 字符内容
} CCD_CONTENT_INF_STRUCT;

// CCD每行的内容
#define MAX_CCD_LINE_INF_NUMBER 20
typedef struct
{
    uint8                  inf_number;                                             // 信息个数
    uint8                  ccd_seg_name[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];  // CCD的字段名
    CCD_CONTENT_INF_STRUCT ccd_content_inf[MAX_CCD_LINE_INF_NUMBER];
} CCD_LINE_INF_STRUCT;

typedef struct
{
    uint8 find_seg_ok_flag;
    uint8 return_depth_flag;  // 启用返回深度标志  SWITCH_ON--需要返回
    uint8 current_depth_ID;   // 当前深度序号
    uint8 return_depth_ID;    // 返回的深度序号
} CCD_DEPTH_INF_SSTRUCT;

// 当前字段位置
typedef struct
{
    uint16 current_seg_ID1;  // 第一层字段
    uint16 current_seg_ID2;  // 第二层字段
    uint16 current_seg_ID3;  // 第三层字段
    uint16 current_seg_ID4;  // 第四层字段
    uint16 current_seg_ID5;  // 第五层字段
    uint16 current_seg_ID6;  // 第六层字段
    uint16 current_seg_ID7;  // 第七层字段
} SEG_LOCATION_STRUCT;

// 处理CCD过程中的信息
typedef struct
{
    CCD_LINE_INF_STRUCT   ccd_line_inf;
    CCD_DEPTH_INF_SSTRUCT ccd_depth;
    SEG_LOCATION_STRUCT   seg_location;
    uint8                 SVPub_Da_flag;  // SV模型定义到DA标志
} ALL_SEG_INF_STRUCT;

extern ALL_CCD_EQU_INF_STRUCT All_ccd_Equ_inf;

extern ALL_SEG_INF_STRUCT all_seg_inf;

void XMLCALL ixml_element_begin(void *data, const char *el, const char **attr);

void XMLCALL ixml_element_end(void *data, const char *el);

void XMLCALL ixml_text_pushback_main(void *data, const char *s, int len);

void get_GoosePub_gocbref_2(void);
void deal_GoosePub_seg_GocbRef_3(void);
void deal_GoosePub_DataSet_seg_fcda_4(void);

void deal_GoosePub_DataSet_seg_DAI_5(void);
void deal_GoosePub_seg_gse_Time_5(uint8 *buff);
void deal_GoosePub_seg_physconn_5(uint8 *buff);

void get_GoosePub_address_6(uint8 *buff);
// GooseSub

void get_GooseSub_gocbref_2(void);
void deal_GooseSub_seg_GocbRef_3(void);
void deal_GooseSub_DataSet_seg_fcda_4(void);

void deal_GooseSub_DataSet_seg_DAI_6(void);
void deal_GooseSub_seg_gse_Time_5(uint8 *buff);

/* common 在统一读文件后仍复用本函数，完成 configured.ccd 的旧结构映射。 */
void   read_ccd_file_main_prog(uint8 *p_ccd);
/* 根据 CCD 规范化规则计算模型 CRC，结果回填到 All_ccd_Equ_inf.ccd_crc_inf。 */
void   cal_ccd_crc_main(uint32 *crc, uint8 *p_ccd);
void   get_GooseSub_address_6(uint8 *buff);
void   get_ccd_crc_1(void *data, const char **attr);
/* 兼容保留：旧的整文件读取入口，当前主路径已切到 common 统一读取。 */
uint8 *read_ccd_file(void);
void   get_ccd_equ_type(void *data, const char **attr);
void   init_ccd_param(void);

#endif
