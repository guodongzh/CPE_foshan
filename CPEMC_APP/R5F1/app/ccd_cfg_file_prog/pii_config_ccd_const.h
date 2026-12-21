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
#ifndef _PII_CONFIG_CCD_CONST_H_
#define _PII_CONFIG_CCD_CONST_H_ 1

typedef struct
{
    int8  seg_name[50];  // 段名称
    int16 seg_ID;        // 段序号
    int16 depth;         // 该段的深度
} EACH_SEG_NAME_STRUCT;

typedef struct
{
    int8 data_type_name[50];  // 数据类型名称
    int8 data_ID;             // 数据类型序号
} GOOSEPUB_DATA_TYPE_STRUCT;

extern uint8 CCD_TITLE[100];

// #########################################################################
//		计算CCD的CRC
// #########################################################################
#define CCD_CRC_DELET_SEG_NAME_NUMBER 3
extern const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_seg_name[CCD_CRC_DELET_SEG_NAME_NUMBER];

// IED
#define CCD_CRC_DEL_IED_NUMBER 4
extern const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_IED_name[CCD_CRC_DEL_IED_NUMBER];

// FCDA
#define CCD_CRC_DEL_FCDA_NUMBER 1
extern const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_FCDA_name[CCD_CRC_DEL_FCDA_NUMBER];

// intAddr
#define CCD_CRC_DEL_intAddr_NUMBER 1
extern const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_intAddr_name[CCD_CRC_DEL_FCDA_NUMBER];

// ##########################################################################
//  Goose CCD解析字段区
// ##########################################################################

// ####################################################################
//	数据类型
// ####################################################################
#define GOOSE_DATA_TYPE_NUMBER 9
extern const GOOSEPUB_DATA_TYPE_STRUCT Goose_data_type[GOOSE_DATA_TYPE_NUMBER];

// ######################################################################
//			第一层字段
// ######################################################################
// 第一字段 总字段
#define TOTAL_SEG_NUMBER  5

#define IED_SEG_ID_1      1

#define GOOSEPUB_SEG_ID_1 101
#define GOOSESUB_SEG_ID_1 102
#define CCD_CRC_SEG_ID_1  103
#define SVPUB_SEG_ID_1    104
#define SVSUB_SEG_ID_1    105

extern const EACH_SEG_NAME_STRUCT IED_Seg_0;

extern const EACH_SEG_NAME_STRUCT Total_Seg_1[TOTAL_SEG_NUMBER];
// ######################################################################
//		 GoosePub第二层字段
// ######################################################################
#define GOOSEPUB_SEG_NUMBER 1

#define GOCBREFf_SEG_ID_2   201
extern const EACH_SEG_NAME_STRUCT GoosePub_Seg_2[GOOSEPUB_SEG_NUMBER];
// ######################################################################
//		 GooseSub第二层字段
// ######################################################################
#define GOOSESUB_SEG_NUMBER        1

#define GOOSESUB_GOCBREFf_SEG_ID_2 251
extern const EACH_SEG_NAME_STRUCT GooseSub_Seg_2[GOOSESUB_SEG_NUMBER];
// ######################################################################
//		 SVPUB第二层字段
// ######################################################################
#define SVPUB_SEG_NUMBER        1

#define SVPUB_SMVCBREF_SEG_ID_2 261
extern const EACH_SEG_NAME_STRUCT SVPUB_SMVCBref_Seg_2[SVPUB_SEG_NUMBER];

// ######################################################################
//		 SVSUB第二层字段
// ######################################################################
#define SVSUB_SEG_NUMBER        1

#define SVSUB_SMVCBREF_SEG_ID_2 271
extern const EACH_SEG_NAME_STRUCT SVSUB_SMVCBref_Seg_2[SVSUB_SEG_NUMBER];

// ###############################################################################
//			 GoosePub第三层字段
// ###############################################################################
// GoosePub 第三层字段
#define GOCBREF_SEG_NUMBER        3

#define GOOSEPUB_GSECONTROL_ID_3  301
#define GOOSEPUB_CONNECTEDAP_ID_3 302
#define GOOSEPUB_DATASET_ID_3     303
extern const EACH_SEG_NAME_STRUCT GocbRef_seg_3[GOCBREF_SEG_NUMBER];

// ###############################################################################
//			 GooseSub第三层字段
// ###############################################################################
#define GOOSESUB_GOCBREF_SEG_NUMBER 3

#define GOOSESUB_GSECONTROL_ID_3    351
#define GOOSESUB_CONNECTEDAP_ID_3   352
#define GOOSESUB_DATASET_ID_3       353
extern const EACH_SEG_NAME_STRUCT GooseSub_GocbRef_seg_3[GOCBREF_SEG_NUMBER];
// ###############################################################################
//			 SVPub第三层字段
// ###############################################################################
// SVPub 第三层字段
#define SVPUB_SMVCBREF_SEG_NUMBER 3

#define SVPUB_SAMPCONTROL_ID_3    361
#define SVPUB_CONNECTEDAP_ID_3    362
#define SVPUB_DATASET_ID_3        363
extern const EACH_SEG_NAME_STRUCT SVPub_SMVCBref_seg_3[SVPUB_SMVCBREF_SEG_NUMBER];
// ###############################################################################
//			 SVSub第三层字段
// ###############################################################################
// SVSub 第三层字段
#define SVSUB_SMVCBREF_SEG_NUMBER 3

#define SVSUB_SAMPCONTROL_ID_3    371
#define SVSUB_CONNECTEDAP_ID_3    372
#define SVSUB_DATASET_ID_3        373
extern const EACH_SEG_NAME_STRUCT SVSub_SMVCBref_seg_3[SVSUB_SMVCBREF_SEG_NUMBER];

// ############################################################################
//				 GoosePub第四层字段
// ###############################################################################
#define GOOSEPUB_CONNECTAP_SEG_NUMBER 2

#define GOOSEPUB_GSE_ID_4             401
#define GOOSEPUB_PHYSCONN_ID_4        402
extern const EACH_SEG_NAME_STRUCT GoosePub_connectap_4[GOOSEPUB_CONNECTAP_SEG_NUMBER];

// GoosePub 数据集区 DataSet
#define GOOSEPUB_DATASET_NUMBER 1

#define GOOSEPUB_FCDA_ID_4      410
extern const EACH_SEG_NAME_STRUCT GoosePub_dataset_4[GOOSEPUB_DATASET_NUMBER];

// ############################################################################
//				 GooseSub第四层字段
// ###############################################################################
#define GOOSESUB_CONNECTAP_SEG_NUMBER 1

#define GOOSESUB_GSE_ID_4             451
extern const EACH_SEG_NAME_STRUCT GooseSub_connectap_4[GOOSESUB_CONNECTAP_SEG_NUMBER];

// GoosePub 数据集区 DataSet
#define GOOSESUB_DATASET_NUMBER 1

#define GOOSESUB_FCDA_ID_4      460
extern const EACH_SEG_NAME_STRUCT GooseSub_dataset_4[GOOSESUB_DATASET_NUMBER];

// ############################################################################
//				 SVPub第四层字段
// ###############################################################################
#define SVPUB_CONNECTAP_SEG_NUMBER 2
#define SVPUB_PHYSCONN_ID_4        471
#define SVPUB_SMV_ID_4             472
extern const EACH_SEG_NAME_STRUCT SVPub_connectap_4[SVPUB_CONNECTAP_SEG_NUMBER];

// SVPub 数据集区 DataSet
#define SVPUB_DATASET_NUMBER 1
#define SVPUB_FCDA_ID_4      475
extern const EACH_SEG_NAME_STRUCT SVPub_dataset_4[SVPUB_DATASET_NUMBER];
// ############################################################################
//				 SVSub第四层字段
// ###############################################################################
#define SVSUB_CONNECTAP_SEG_NUMBER 1

#define SVSUB_SMV_ID_4             480
extern const EACH_SEG_NAME_STRUCT SVSub_connectap_4[SVSUB_CONNECTAP_SEG_NUMBER];
// SVSub 数据集区 DataSet
#define SVSUB_DATASET_NUMBER 1

#define SVSUB_FCDA_ID_4      430
extern const EACH_SEG_NAME_STRUCT SVSub_dataset_4[SVSUB_DATASET_NUMBER];
// ############################################################
//			 GoosePub第五层字段
// ############################################################
// GoosePub 配置区
// GOCBref =>ConnectedAP=>GSE
#define GOOSEPUB_GSE_SEG_NUMBER 3

#define GOOSEPUB_MINTIME_ID_5   501
#define GOOSEPUB_MAXTIME_ID_5   502
#define GOOSEPUB_ADDRESS_ID_5   503
extern const EACH_SEG_NAME_STRUCT GoosePub_Gse_5[GOOSEPUB_GSE_SEG_NUMBER];
// GOCBref =>ConnectedAP=>PhysConn
#define GOOSEPUB_PHYSCONN_SEG_NUMBER 1

#define GOOSEPUB_PHYSCONN_P_ID_5     510
extern const EACH_SEG_NAME_STRUCT GoosePub_Physconn_5[GOOSEPUB_PHYSCONN_SEG_NUMBER];

// ############################################################
//			 GooseSub第五层字段
// ############################################################
// GooseSub 配置区
// GOCBref =>ConnectedAP=>GSE
#define GOOSESUB_GSE_SEG_NUMBER 3

#define GOOSESUB_MINTIME_ID_5   551
#define GOOSESUB_MAXTIME_ID_5   552
#define GOOSESUB_ADDRESS_ID_5   553
extern const EACH_SEG_NAME_STRUCT GooseSub_Gse_5[GOOSESUB_GSE_SEG_NUMBER];

// GooseSub 数据集区 DataSet=>intAddr
#define GOOSESUB_INTADDR_NUMBER 1
#define GOOSESUB_INTADDR_ID_5   560
extern const EACH_SEG_NAME_STRUCT GooseSub_intAddr_4[GOOSESUB_INTADDR_NUMBER];

// #########################################################
//			SVPub第五层字段
// #########################################################
#define SVPUB_PHYSCONN_SEG_NUMBER 1

#define SVPUB_PHYSCONN_P_ID_5     570
extern const EACH_SEG_NAME_STRUCT SVPub_Physconn_5[SVPUB_PHYSCONN_SEG_NUMBER];

#define SVPUB_ADDRESS_SEG_NUMBER 1

#define SVPUB_ADDRESS_ID_5       571
extern const EACH_SEG_NAME_STRUCT SVPub_Address_5[SVPUB_ADDRESS_SEG_NUMBER];

// SVPub 数据集区 DataSet--FCDA
#define SVPUB_DATASET_FCDA_DOI_NUMBER 1
#define SVPUB_FCDA_DOI_ID_5           572
extern const EACH_SEG_NAME_STRUCT SVPub_FCDA_Doi_5[SVPUB_DATASET_FCDA_DOI_NUMBER];

/*
// #########################################################
//			SVSub第五层字段
// #########################################################
#define	SVSUB_PHYSCONN_SEG_NUMBER	1

#define	SVSUB_PHYSCONN_P_ID_5			575
extern EACH_SEG_NAME_STRUCT SVSub_Physconn_5[SVSUB_PHYSCONN_SEG_NUMBER]={
        {"P",	SVSUB_PHYSCONN_P_ID_5 , 2},
};
*/
#define SVSUB_ADDRESS_SEG_NUMBER 1

#define SVSUB_ADDRESS_ID_5       576
extern const EACH_SEG_NAME_STRUCT SVSub_Address_5[SVSUB_ADDRESS_SEG_NUMBER];

// SVSub 数据集区 DataSet=>intAddr
#define SVSUB_INTADDR_NUMBER 1
#define SVSUB_INTADDR_ID_5   580
extern const EACH_SEG_NAME_STRUCT SVSub_intAddr_5[SVSUB_INTADDR_NUMBER];

// ############################################################
//			 GoosePub第六层字段
// ############################################################
// GoosePub 配置区
// GOCBref =>ConnectedAP=>GSE=>ADDRESS=>P
#define GOOSEPUB_ADDRESS_SEG_NUMBER 1

#define GOOSEPUB_ADDRESS_P_ID_6     601
extern const EACH_SEG_NAME_STRUCT GoosePub_Gse_Address_6[GOOSEPUB_ADDRESS_SEG_NUMBER];

// ############################################################
//			 GooseSub第六层字段
// ############################################################
// GOCBref =>ConnectedAP=>GSE=>ADDRESS=>P
#define GOOSESUB_ADDRESS_SEG_NUMBER 1

#define GOOSESUB_ADDRESS_P_ID_6     651
extern const EACH_SEG_NAME_STRUCT GooseSub_Gse_Address_6[GOOSESUB_ADDRESS_SEG_NUMBER];

// ############################################################
//			 SVPub第六层字段
// ############################################################
#define SVPUB_ADDRESS_P_SEG_NUMBER 1

#define SVPUB_ADDRESS_P_ID_6       660
extern const EACH_SEG_NAME_STRUCT SVPub_Address_6[SVPUB_ADDRESS_P_SEG_NUMBER];

// SVPub 数据集区 DataSet--FCDA
#define SVPUB_DATASET_FCDA_DOI_SDI_NUMBER 1
#define SVPUB_FCDA_DOI_SDI_ID_6           665
extern const EACH_SEG_NAME_STRUCT SVPub_FCDA_Doi_Sdi_6[SVPUB_DATASET_FCDA_DOI_SDI_NUMBER];

// #########################################################
//			SVSub第六层字段
// #########################################################
// SVSub 数据集区 DataSet=>intAddr
#define SVSUB_INTADDR_DOI_NUMBER 1
#define SVSUB_INTADDR_DOI_ID_6   667
extern const EACH_SEG_NAME_STRUCT SVSub_intAddr_doi_6[SVSUB_INTADDR_DOI_NUMBER];

// ############################################################
//			 SVPub第七层字段
// ############################################################
// SVPub 数据集区 DataSet--FCDA
#define SVPUB_DATASET_FCDA_DOI_SDI_DAI_NUMBER 1
#define SVPUB_FCDA_DOI_SDI_DAI_ID_7           701
extern const EACH_SEG_NAME_STRUCT SVPub_FCDA_DOI_SDI_DAI_7[SVPUB_DATASET_FCDA_DOI_SDI_DAI_NUMBER];

// #########################################################
//			SVSub第七层字段
// #########################################################
// SVSub 数据集区 DataSet=>intAddr
#define SVSUB_INTADDR_DOI_SDI_NUMBER 1
#define SVSUB_INTADDR_DOI_SDI_ID_7   710
extern const EACH_SEG_NAME_STRUCT SVSub_intAddr_Doi_Sdi_7[SVSUB_INTADDR_DOI_SDI_NUMBER];

// #########################################################
//			SVSub第八层字段
// #########################################################
// SVSub 数据集区 DataSet=>intAddr
#define SVSUB_INTADDR_DOI_SDI_DAI_NUMBER 1
#define SVSUB_INTADDR_DOI_SDI_DAI_ID_8   801
extern const EACH_SEG_NAME_STRUCT SVSub_intAddr_Doi_Sdi_Dai_8[SVSUB_INTADDR_DOI_SDI_DAI_NUMBER];

#endif