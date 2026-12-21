#include "../app_common_prog/must_all_include.h"

uint8 CCD_TITLE[100] = {"<?xmlversion=\"1.0\"encoding=\"UTF-8\"?>"};

// #########################################################################
//		计算CCD的CRC
// #########################################################################
const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_seg_name[CCD_CRC_DELET_SEG_NAME_NUMBER] = {
    {"IED", 0},              // 0--删除
    {"FCDA", SWITCH_ON},     // SWITCH_ON--选择，GooseSub、GoosePub、Sv
    {"intAddr", SWITCH_ON},  // SWITCH_ON--选择

};

// IED
const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_IED_name[CCD_CRC_DEL_IED_NUMBER] = {
    {"configVersion", 1},
    {"desc", 2},
    {"manufacturer", 3},
    {"type", 4},
};

// FCDA
const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_FCDA_name[CCD_CRC_DEL_FCDA_NUMBER] = {
    // 只有在GOOSESUB 和SVSUB
    {"bType", 1},
};

// intAddr
const GOOSEPUB_DATA_TYPE_STRUCT ccd_crc_del_intAddr_name[CCD_CRC_DEL_FCDA_NUMBER] = {
    {"name", 1},
};

// ##########################################################################
//  Goose CCD解析字段区
// ##########################################################################

// ####################################################################
//	数据类型
// ####################################################################
const GOOSEPUB_DATA_TYPE_STRUCT Goose_data_type[GOOSE_DATA_TYPE_NUMBER] = {
    // 总的字段
    {"BOOLEAN", 1},     // 布尔量
    {"Dbpos", 2},       // 双点
    {"INT8U", 5},       // 无符号8位整型
    {"INT8", 6},        // 8位整形
    {"INT32U", 9},      // 无符号32位整型
    {"INT32", 10},      // 32位整形数
    {"FLOAT32", 15},    // 浮点数
    {"Timestamp", 30},  // 时间戳
    {"Quality", 40},    // 质量
};

// ######################################################################
//			IED字段
// ######################################################################
// 第0字段

const EACH_SEG_NAME_STRUCT IED_Seg_0 = {"IED", IED_SEG_ID_1, 1};  // 总的字段

// ######################################################################
//			第一层字段
// ######################################################################
// 第一字段 总字段

const EACH_SEG_NAME_STRUCT Total_Seg_1[TOTAL_SEG_NUMBER] = {
    // 总的字段
    {"GOOSEPUB", GOOSEPUB_SEG_ID_1, 1},  // GoosePub 字段区
    {"GOOSESUB", GOOSESUB_SEG_ID_1, 1},  // GooseSub 字段区
    {"CRC", CCD_CRC_SEG_ID_1, 1},        // CCD的CRC 字段区
    {"SVPUB", SVPUB_SEG_ID_1, 1},        // SV发布 字段区
    {"SVSUB", SVSUB_SEG_ID_1, 1},        // SV订阅 字段区

};
// ######################################################################
//		 GoosePub第二层字段
// ######################################################################

#define GOCBREFf_SEG_ID_2 201
const EACH_SEG_NAME_STRUCT GoosePub_Seg_2[GOOSEPUB_SEG_NUMBER] = {
    // GoosePub字段
    {"GOCBref", GOCBREFf_SEG_ID_2, 2},  // Gocbref 字段区
};
// ######################################################################
//		 GooseSub第二层字段
// ######################################################################
const EACH_SEG_NAME_STRUCT GooseSub_Seg_2[GOOSESUB_SEG_NUMBER] = {
    // GoosePub字段
    {"GOCBref", GOOSESUB_GOCBREFf_SEG_ID_2, 2},  // Gocbref 字段区
};

// ######################################################################
//		 SVPUB第二层字段
// ######################################################################
const EACH_SEG_NAME_STRUCT SVPUB_SMVCBref_Seg_2[SVPUB_SEG_NUMBER] = {
    // GoosePub字段
    {"SMVCBref", SVPUB_SMVCBREF_SEG_ID_2, 2},  // Gocbref 字段区
};

// ######################################################################
//		 SVSUB第二层字段
// ######################################################################
const EACH_SEG_NAME_STRUCT SVSUB_SMVCBref_Seg_2[SVSUB_SEG_NUMBER] = {
    // GoosePub字段
    {"SMVCBref", SVSUB_SMVCBREF_SEG_ID_2, 2},  // Gocbref 字段区
};

// ###############################################################################
//			 GoosePub第三层字段
// ###############################################################################
// GoosePub 第三层字段
const EACH_SEG_NAME_STRUCT GocbRef_seg_3[GOCBREF_SEG_NUMBER] = {
    {"GSEControl", GOOSEPUB_GSECONTROL_ID_3, 3},
    {"ConnectedAP", GOOSEPUB_CONNECTEDAP_ID_3, 3},
    {"DataSet", GOOSEPUB_DATASET_ID_3, 3},
};

// ###############################################################################
//			 GooseSub第三层字段
// ###############################################################################
const EACH_SEG_NAME_STRUCT GooseSub_GocbRef_seg_3[GOCBREF_SEG_NUMBER] = {
    {"GSEControl", GOOSESUB_GSECONTROL_ID_3, 3},
    {"ConnectedAP", GOOSESUB_CONNECTEDAP_ID_3, 3},
    {"DataSet", GOOSESUB_DATASET_ID_3, 3},
};

// ###############################################################################
//			 SVPub第三层字段
// ###############################################################################
// SVPub 第三层字段
const EACH_SEG_NAME_STRUCT SVPub_SMVCBref_seg_3[SVPUB_SMVCBREF_SEG_NUMBER] = {
    {"SampledValueControl", SVPUB_SAMPCONTROL_ID_3, 3},
    {"ConnectedAP", SVPUB_CONNECTEDAP_ID_3, 3},
    {"DataSet", SVPUB_DATASET_ID_3, 3},
};

// ###############################################################################
//			 SVSub第三层字段
// ###############################################################################
// SVSub 第三层字段
const EACH_SEG_NAME_STRUCT SVSub_SMVCBref_seg_3[SVSUB_SMVCBREF_SEG_NUMBER] = {
    {"SampledValueControl", SVSUB_SAMPCONTROL_ID_3, 3},
    {"ConnectedAP", SVSUB_CONNECTEDAP_ID_3, 3},
    {"DataSet", SVSUB_DATASET_ID_3, 3},
};

// ############################################################################
//				 GoosePub第四层字段
// ###############################################################################
const EACH_SEG_NAME_STRUCT GoosePub_connectap_4[GOOSEPUB_CONNECTAP_SEG_NUMBER] = {
    {"GSE", GOOSEPUB_GSE_ID_4, 4},
    {"PhysConn", GOOSEPUB_PHYSCONN_ID_4, 4},
};

// GoosePub 数据集区 DataSet
const EACH_SEG_NAME_STRUCT GoosePub_dataset_4[GOOSEPUB_DATASET_NUMBER] = {
    {"FCDA", GOOSEPUB_FCDA_ID_4, 4},
};

// ############################################################################
//				 GooseSub第四层字段
// ###############################################################################
const EACH_SEG_NAME_STRUCT GooseSub_connectap_4[GOOSESUB_CONNECTAP_SEG_NUMBER] = {
    {"GSE", GOOSESUB_GSE_ID_4, 4},
};

// GoosePub 数据集区 DataSet
const EACH_SEG_NAME_STRUCT GooseSub_dataset_4[GOOSESUB_DATASET_NUMBER] = {
    {"FCDA", GOOSESUB_FCDA_ID_4, 4},
};

// ############################################################################
//				 SVPub第四层字段
// ###############################################################################
const EACH_SEG_NAME_STRUCT SVPub_connectap_4[SVPUB_CONNECTAP_SEG_NUMBER] = {
    {"PhysConn", SVPUB_PHYSCONN_ID_4, 4},
    {"SMV", SVPUB_SMV_ID_4, 4},
};

// SVPub 数据集区 DataSet
const EACH_SEG_NAME_STRUCT SVPub_dataset_4[SVPUB_DATASET_NUMBER] = {
    {"FCDA", SVPUB_FCDA_ID_4, 4},
};

// ############################################################################
//				 SVSub第四层字段
// ###############################################################################
const EACH_SEG_NAME_STRUCT SVSub_connectap_4[SVSUB_CONNECTAP_SEG_NUMBER] = {
    {"SMV", SVSUB_SMV_ID_4, 4},
};

// SVSub 数据集区 DataSet
const EACH_SEG_NAME_STRUCT SVSub_dataset_4[SVSUB_DATASET_NUMBER] = {
    {"FCDA", SVSUB_FCDA_ID_4, 4},
};

// ############################################################
//			 GoosePub第五层字段
// ############################################################
// GoosePub 配置区
// GOCBref =>ConnectedAP=>GSE
const EACH_SEG_NAME_STRUCT GoosePub_Gse_5[GOOSEPUB_GSE_SEG_NUMBER] = {
    {"MinTime", GOOSEPUB_MINTIME_ID_5, 5},
    {"MaxTime", GOOSEPUB_MAXTIME_ID_5, 5},
    {"Address", GOOSEPUB_ADDRESS_ID_5, 5},
};

// GOCBref =>ConnectedAP=>PhysConn
const EACH_SEG_NAME_STRUCT GoosePub_Physconn_5[GOOSEPUB_PHYSCONN_SEG_NUMBER] = {
    {"P", GOOSEPUB_PHYSCONN_P_ID_5, 5},
};

// ############################################################
//			 GooseSub第五层字段
// ############################################################
// GooseSub 配置区
// GOCBref =>ConnectedAP=>GSE
const EACH_SEG_NAME_STRUCT GooseSub_Gse_5[GOOSESUB_GSE_SEG_NUMBER] = {
    {"MinTime", GOOSESUB_MINTIME_ID_5, 5},
    {"MaxTime", GOOSESUB_MAXTIME_ID_5, 5},
    {"Address", GOOSESUB_ADDRESS_ID_5, 5},
};

// GooseSub 数据集区 DataSet=>intAddr
const EACH_SEG_NAME_STRUCT GooseSub_intAddr_4[GOOSESUB_INTADDR_NUMBER] = {
    {"intAddr", GOOSESUB_INTADDR_ID_5, 4},
};

// #########################################################
//			SVPub第五层字段
// #########################################################
const EACH_SEG_NAME_STRUCT SVPub_Physconn_5[SVPUB_PHYSCONN_SEG_NUMBER] = {
    {"P", SVPUB_PHYSCONN_P_ID_5, 2},
};

const EACH_SEG_NAME_STRUCT SVPub_Address_5[SVPUB_ADDRESS_SEG_NUMBER] = {
    {"Address", SVPUB_ADDRESS_ID_5, 2},
};

// SVPub 数据集区 DataSet--FCDA
const EACH_SEG_NAME_STRUCT SVPub_FCDA_Doi_5[SVPUB_DATASET_FCDA_DOI_NUMBER] = {
    {"DOI", SVPUB_FCDA_DOI_ID_5, 4},
};

/*
// #########################################################
//			SVSub第五层字段
// #########################################################
EACH_SEG_NAME_STRUCT SVSub_Physconn_5[SVSUB_PHYSCONN_SEG_NUMBER]={
        {"P",	SVSUB_PHYSCONN_P_ID_5 , 2},
};
*/

const EACH_SEG_NAME_STRUCT SVSub_Address_5[SVSUB_ADDRESS_SEG_NUMBER] = {
    {"Address", SVSUB_ADDRESS_ID_5, 2},
};

// SVSub 数据集区 DataSet=>intAddr
const EACH_SEG_NAME_STRUCT SVSub_intAddr_5[SVSUB_INTADDR_NUMBER] = {
    {"intAddr", SVSUB_INTADDR_ID_5, 4},
};

// ############################################################
//			 GoosePub第六层字段
// ############################################################
// GoosePub 配置区
// GOCBref =>ConnectedAP=>GSE=>ADDRESS=>P
const EACH_SEG_NAME_STRUCT GoosePub_Gse_Address_6[GOOSEPUB_ADDRESS_SEG_NUMBER] = {
    {"P", GOOSEPUB_ADDRESS_P_ID_6, 6},
};

// ############################################################
//			 GooseSub第六层字段
// ############################################################
// GOCBref =>ConnectedAP=>GSE=>ADDRESS=>P
const EACH_SEG_NAME_STRUCT GooseSub_Gse_Address_6[GOOSESUB_ADDRESS_SEG_NUMBER] = {
    {"P", GOOSESUB_ADDRESS_P_ID_6, 6},
};

// ############################################################
//			 SVPub第六层字段
// ############################################################
const EACH_SEG_NAME_STRUCT SVPub_Address_6[SVPUB_ADDRESS_P_SEG_NUMBER] = {
    {"P", SVPUB_ADDRESS_P_ID_6, 2},
};

// SVPub 数据集区 DataSet--FCDA
const EACH_SEG_NAME_STRUCT SVPub_FCDA_Doi_Sdi_6[SVPUB_DATASET_FCDA_DOI_SDI_NUMBER] = {
    {"SDI", SVPUB_FCDA_DOI_SDI_ID_6, 4},
};

// #########################################################
//			SVSub第六层字段
// #########################################################
// SVSub 数据集区 DataSet=>intAddr
const EACH_SEG_NAME_STRUCT SVSub_intAddr_doi_6[SVSUB_INTADDR_DOI_NUMBER] = {
    {"DOI", SVSUB_INTADDR_DOI_ID_6, 4},
};

// ############################################################
//			 SVPub第七层字段
// ############################################################
// SVPub 数据集区 DataSet--FCDA
const EACH_SEG_NAME_STRUCT SVPub_FCDA_DOI_SDI_DAI_7[SVPUB_DATASET_FCDA_DOI_SDI_DAI_NUMBER] = {
    {"DAI", SVPUB_FCDA_DOI_SDI_DAI_ID_7, 4},
};

// #########################################################
//			SVSub第七层字段
// #########################################################
// SVSub 数据集区 DataSet=>intAddr
const EACH_SEG_NAME_STRUCT SVSub_intAddr_Doi_Sdi_7[SVSUB_INTADDR_DOI_SDI_NUMBER] = {
    {"SDI", SVSUB_INTADDR_DOI_SDI_ID_7, 4},
};

// #########################################################
//			SVSub第八层字段
// #########################################################
// SVSub 数据集区 DataSet=>intAddr
const EACH_SEG_NAME_STRUCT SVSub_intAddr_Doi_Sdi_Dai_8[SVSUB_INTADDR_DOI_SDI_DAI_NUMBER] = {
    {"DAI", SVSUB_INTADDR_DOI_SDI_DAI_ID_8, 4},
};