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
#ifndef _PII_CONFIG_CCD_GOOSEPUB_INIT_H_
#define _PII_CONFIG_CCD_GOOSEPUB_INIT_H_ 1

#define POS_Q_INVALID_BIT                0x0000C000
#define POS_Q_INVALID                    0x00004000
#define POS_Q_TEST                       0x00000010

// GoosePub装置版本
typedef enum
{
    GOOSEPUB_BRDINF_CCD_CRC = 0,    // 1  CCD的CRC
    GOOSEPUB_BRDINF_CCD_DATE,       // 2  CCD生成日期
    GOOSEPUB_BRDINF_SOFTWARE_VER,   // 3	 软件版本
    GOOSEPUB_BRDINF_SOFTWARE_CRC,   // 4	 软件的CRC
    GOOSEPUB_BRDINF_SOFTWARE_DATE,  // 5	 软件生成日期
    MAX_EQU_VER_NUMBER
} GOOSEPUB_EQU_VER_ENUM;

typedef struct
{

    uint16 appid;    /* 0x0000~0x3FFF */
    uint16 length;   /* = 8+ sizeof(apdu) */
    uint32 reserved; /* = 0 */
    uint8  pdat[1];
} tGooseFrameHead;

typedef struct
{

    uint16 eth_length;  // 以太网包长 byte 个数
    uint8  apdu[1800];  // 发送缓存区
} tGooseFrame;

typedef struct
{
    uint8            cfg_flag;  // 已配置标志
    tAsn1Datan      *p;
    CCD_SARRD_STRUCT GoosePub_sAddr;  // 短地址定义

} tGooseDataPub;

/* goose APDU */
typedef struct
{
    tAsn1Datan *pIncTime;
    tAsn1Datan *pStNum; /* 运行中长度会发生变化，配置时设len=4 */
    tAsn1Datan *pSqNum; /* 运行中长度会发生变化，配置时设len=4 */
    tAsn1Datan *pTest;
    tAsn1Datan *pApdulen;
    tAsn1Datan *pdataset;  // 数据集的地址

    uint8  dest_mac[6];
    uint8  src_mac[6];
    uint16 tpid;
    uint16 tci;
    uint16 EtherType;
    uint32 tpid_tci;

    uint32        ChildCount;
    tGooseDataPub PubData[PII_MAX_GOOSE_PUBDATA];
} tGooseApduCfg;

// Goose发布配置结构
#define MAX_CURVE_OFFSET 24
typedef struct
{
    uint32           stNum;
    uint32           sqNum;
    uint32           test;
    uint32           datachg;         /*数据变化*/
    uint32           retrans_timeout; /*重发计数*/
    uint32           retrans_curve_offset;
    uint32           firstRun;
} tGoosePubCfg_change_param;

typedef struct
{
    uint32           cfgFlag;
    uint32           nEthMask;  // 发送网口号
    uint32           Priority;  // 0=低优先级，1=高优先级(跳闸)
    uint32           minTime;         /* ms */
    uint32           maxTime;         /* ms */
    uint32           apduLength;      /* 配置期apdu的value长度，StNum、SqNum长度为4 */
    uint32           timecurve[MAX_CURVE_OFFSET]; /*重发时间曲线*/
    tGooseApduCfg    apdu;
    tGooseFrameHead *head;
    tGooseFrame     *data;
    int              send_len;
} tGoosePubCfg;


extern tGoosePubCfg_change_param pii_goosePub_change_param[PII_MAX_GOOSE_PUB_NUM];
extern tGoosePubCfg pii_goosePub[PII_MAX_GOOSE_PUB_NUM];
extern tGooseFrame  pii_goosePub_Data[PII_MAX_GOOSE_PUB_NUM];

// ##############################################################################
//			一个GoosePub缓存区
// ##############################################################################
// GoosePub的短地址信息
typedef struct
{
    uint8            GoosePub_cfg_flag;   //=SWITCH_ON 配置标志
    uint8            ccd_GoDataType_tmp;  // 数据类型
    CCD_SARRD_STRUCT GoosePub_sAddr;      // 短地址定义
} CCD_GOOSEPUB_DATA_INF_STRUCT;

typedef struct
{
    uint8  cfg_flag;                                               // 已配置标志
    uint16 GoosePub_len;                                           // Goose报文发布长度
    uint8  Goose_Common[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];  // 公用部分
    uint8  GocbRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint8  DataSetRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint8  Goid[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint8  Mac_addr[6];  // MAC地址
    uint8  port_number;

    uint8  net_cpu_slot[MAX_ETH_NETPORT_NUMBER];  // 网口在CPU槽号（从1开始）
    uint8  net_port_ID[MAX_ETH_NETPORT_NUMBER];   // 网口在本板序号 从0开始
    uint32 AliveTime;                             // 生存时间
    uint16 appid;                                 // 如压板没有投则为0xffff
    uint32 ConfRev;
    uint16 ChildCount;  // GoosePub的成员个数
    uint16 Priority;    // 优先级
    uint16 VlanID;
    uint32 MinTime;
    uint32 MaxTime;

    CCD_GOOSEPUB_DATA_INF_STRUCT GoosePub_data_inf[PII_MAX_GOOSE_PUBDATA];  // 发布的各成员信息
} CCD_GOOSEPUB_INF_STRUCT;

typedef struct
{
    uint32                   GoosePub_first_run_flag;              // 第一次进入GoosePub GOCBref
    uint32                   GoosePub_Init_Over_Flag;              // GoosePub初始化任务完成标志
    uint32                  GoosePub_number;                      // 配置文件配置GoosePub个数
    uint32                  all_GoosePub_number;                  // 实际的总的GoosePub个数
		
    CCD_GOOSEPUB_INF_STRUCT GoosePub_inf[PII_MAX_GOOSE_PUB_NUM];  // GoosePub信息

} ALL_CCD_GOOSEPUB_INF_STRUCT;

extern ALL_CCD_GOOSEPUB_INF_STRUCT all_ccd_GoosePub_inf;
extern uint32                      ccd_crc_wr_number;

void input_Go_ini_from_ccd_sub_pub(void);
void cal_ccd_crc_main(uint32 *crc, uint8 *p_ccd);

int8  pii_goosePubConfigure_ccd(uint8 first_run_flag);
uint8 judge_Mac_valid(uint8 *p_Mac, uint8 goose_Mac_flag);
int8  judge_APPID_valid(uint16 appid, uint8 goose_Appid_flag);
void init_GoosePub_param_prog(void);

void GoosePub_Di_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_Equ_Alm_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_Dt_Init(float32 f32Val, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_Equ_ver_CRC_Init(UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_Init_main(void);
void GoosePub_DO_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_OP_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_ST_Logic_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_ST_Logic_Total_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_Rec_GooseSub_Alm_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
void GoosePub_Equ_Logic_state_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);

#endif