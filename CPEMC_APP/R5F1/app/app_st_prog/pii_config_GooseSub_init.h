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
#ifndef _PII_CONFIG_CCD_GOOSESUB_INIT_H_
#define _PII_CONFIG_CCD_GOOSESUB_INIT_H_ 1

#define GOOSESUB_NO_ETH_PORT             0  //	0：无此端口或者端口无数据；

#define GOOSE_TAG_BOOLEAN                0x83  // Goose单点Tag号
#define GOOSE_TAG_DBPOS                  0x84  // Goose双点Tag号
#define GOOSE_TAG_FLOAT32                0x87  // Goose FLOAT32 Tag号              //chengenmin 2026-02-28

// GooseSub datastruct for sub
typedef struct
{
    uint8            GooseSub_cfg_flag;  // 已配置标志
    CCD_SARRD_STRUCT GooseSub_sAddr;     // 短地址定义
    uint32            seat_id;            // 数据集的第几个ASN.1包，配置保证其递增性
    int32            merge_no;           // 订阅一对多时，对应的序号(0-31)
    int32            vport;              // 发送端口
} tGooseDataSub;

// 双网定义
typedef struct
{
    uint8 Goose_Double_mode;  // GooseSub双网模式
    uint8 net_number;         // 网口个数
    uint8 net_cpu_slot;       // 网口在CPU槽号（从开始）
    uint8 GcbVport_A;         // A网口号
    uint8 GcbVport_B;         // B网口号
} GOOSESUB_NET_STRUCT;

// Goose订阅的实时信息
typedef struct
{
    uint32 TTLtime[2];
    uint32 TTLtime_bak[2];
    uint32 StNum;
    uint32 SqNum;
    uint32 stNum_port_new[2];        // 用于判GOOSE重启
    uint32 sqNum_port_new[2];        // 用于判GOOSE重启
    uint8  repeat_number[2];         // 重启时判重复次数
    uint8  judge_repeat_delay_10ms;  // 判重启延时 10ms
    uint8  judge_repeat_flag[2];     // 判重启标志 SWITCH_ON
	uint8	last_port_AB;			 //上次收到的网口
} tGOOSESUB_STSQ_STRUCT;

// goose received configure
typedef struct
{
    uint32              cfgFlag;
    uint32              maxDelay;              // 超时时间，ms
    uint32              confVer;
    int                 Priority;  // 0=低优先级(测控)，1=高优先级(保护)
    uint16              appid;
    uint16              GooseSub_ID;  // GooseSub序号
    char                GoID[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    char                DatSet[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    char                gocbRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint32              GcbChildCount;  // 数据集的个数
    uint32              ChildCount;     // 需要读取的data个数
    uint8               DstMac[6];      // 目的mac地址
    tGooseDataSub       SubData[PII_MAX_GOOSE_SUBDATA];
    GOOSESUB_NET_STRUCT Goosesub_net;  // Goose订阅网口
} tGooseSubCfg;

// GooseSub一对多告警信息，以防重复写报告
typedef struct
{
    uint8 Test_unsame_alm;  // 检修不一致
    uint8 Com_break_alm;    // Goose接收断链
    uint8 RcvCfg_err_alm;   // 接收配置出错
    uint8 Dataset_err_alm;  // 数据出错
    uint8 Stsq_err_alm;     // 长期出错
} GOOSESUB_ONE_2_MULTI_INF_STRUCT;

// GooseSub双网定义
typedef struct
{
    uint8  net_a;  // GOOSE订阅同源双网A网口号
    uint8  net_b;  // GOOSE订阅同源双网B网口号
    uint32 bak1;   // 备用1
    uint32 bak2;   // 备用2
} GOOSESUB_DOUBLE_NET_STRUCT;

// GooseSub短地址信息
typedef struct
{
    uint8               GooseSub_cfg_flag;  //=SWITCH_ON 配置标志
    uint8               ccd_GoDataType;     // CCD的数据类型
    uint16              GooseSub_DataSeq;   // Goose订阅的序号
    CCD_SARRD_STRUCT    GooseSub_sAddr;     // 短地址定义
    GOOSESUB_NET_STRUCT GooseSub_net;       // 端口号
} CCD_GOOSESUB_DATA_INF_STRUCT;

typedef struct
{
    uint8  cfg_flag;                                               // 已配置标志
    uint8  Goose_Common[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];  // 公用部分
    uint8  GocbRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint8  DataSetRef[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint8  GoID[IEC_61850_VISIBLE_STRING_MAX_LENGTH + 5];
    uint8  Mac_addr[6];  // 发送MAC地址
    uint32 AliveTime;    // 生存时间
    uint16 appid;        // 如压板没有投则为0xffff
    uint32 ConfRev;
    uint16 ChildCount;            // 订阅GooseSub的成员总个数
    uint16 GooseSub_data_Number;  // 订阅的GooseSub数据集个数
    uint8  ccd_GoDataType_tmp;    // 数据类型
    uint16 Priority;              // 优先级
    uint16 VlanID;
    uint32 MinTime;
    uint32 MaxTime;
    uint16 Max_GooseSub_Max_Do_Number;  // 最大开出个数
    uint16 current_GooseSub_DO_ID;      // 当前开出序号
    uint8  GooseSub_dataset_ok_flag;    // GooseSub标志
    uint8  rec_gooseSub_flag;           // GooseSub接收标志
    uint32 sub_cfgNum;                  // 数据集序号

    CCD_GOOSESUB_DATA_INF_STRUCT GooseSub_data_inf[PII_MAX_GOOSE_SUBDATA][GOOSESUB_MAX_DO_NUMBER];  // 订阅的各成员信息
} CCD_GOOSESUB_INF_STRUCT;

typedef struct
{
    uint8                   GooseSub_first_run_flag;              // 第一次进入GooseSub GOCBref
    uint32                  GooseSub_number;                      // 配置文件配置GooseSub个数
    CCD_GOOSESUB_INF_STRUCT GooseSub_inf[PII_MAX_GOOSE_SUB_NUM];  // GooseSub信息
} ALL_CCD_GOOSESUB_INF_STRUCT;

extern ALL_CCD_GOOSESUB_INF_STRUCT all_ccd_GooseSub_inf;
extern GOOSESUB_DOUBLE_NET_STRUCT  goosesub_double_net;
extern tGooseSubCfg                pii_gooseSub[PII_MAX_GOOSE_SUB_NUM];
extern tGOOSESUB_STSQ_STRUCT       gooseSub_stsq[PII_MAX_GOOSE_SUB_NUM];

extern uint32 ccd_crc_wr_number;

void input_Go_ini_from_ccd_sub_pub(void);
void cal_ccd_crc_main(uint32 *crc, uint8 *p_ccd);

int8  pii_goosePubConfigure_ccd(uint8 first_run_flag);
int8  pii_gooseSubConfigure_ccd(void);
uint8 judge_Mac_valid(uint8 *p_Mac, uint8 goose_Mac_flag);
int8  judge_APPID_valid(uint16 appid, uint8 goose_Appid_flag);

void init_GooseSub_param_prog(void);

#endif