#ifndef __GOOSESUB_PROG_QD_H_
#define __GOOSESUB_PROG_QD_H_ 1

// 实时数据区
typedef struct
{
    GOOSESUB_DO_DATA_STRUCT GooseSub_Do_dataBuffer[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // GOOSE订阅开出数据库
    uint32                  GooseSub_Do_Datachg_flag[MAX_DOCPU_NUM];                     // 每个插件Goose订阅数据变化标志
} ALL_RT_GOOSESUB_DATA_LIB_STRUCT_QD;

extern ALL_RT_GOOSESUB_DATA_LIB_STRUCT_QD all_rt_GooseSub_data_lib_qd;  // 实时数据区
extern GOOSESUB_STORM_STRUCT              g_GooseSub_Strom_qd[PII_MAX_GOOSE_SUB_NUM][2];
extern tGOOSESUB_STSQ_STRUCT              gooseSub_stsq_qd[PII_MAX_GOOSE_SUB_NUM];
extern tGooseSubCfg                       pii_gooseSub_qd[PII_MAX_GOOSE_SUB_NUM];
extern GOOSESUB_TESTUNSAME_STRUCT         GooseSub_testunsame_qd;  // 检修不一致


void GooseSub_Break_Alm_prog_qd(void);
void GooseSub_Test_unsame_Alm_prog_qd(void);

int8 pii_EthDecode_GooseSub_qidong(NET_RAW_PKG_INFO *pInfo);
void pii_DoCmdfillCanBuf_int_qd(void);
void CSDdoQProcess_int_qd(void);
void init_GooseSub_qd_param_prog(void);
void init_GooseSub_qd_prog(void);
void GooseSub_break_set_St_Sq_qd(uint32 GooseSub_ID, uint32 Port_ID);
void Equ_TestEnaChgDef_qd_prog(void);
void add_judge_repeat_GooseSub_delay_qd_1ms(void);
#endif