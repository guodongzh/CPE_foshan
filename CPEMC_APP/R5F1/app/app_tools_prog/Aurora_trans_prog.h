#ifndef __AURORA_TRANS_PROG_H_
#define __AURORA_TRANS_PROG_H_ 1

#ifdef  AURORA_RTDS_FUNC_RUN

#define AURORA_MAX_BLK_NUM  16U
#define AURORA_BLK_DATA_NUM 8U
#define AURORA_PAYLOAD_LEN  512U
#define AURORA_SFP_NUM      8U
#define AURORA_MAX_BLOCK_NUM      5U
#define AURORA_MAX_ENTRY_NUM      16U
#define AURORA_MAX_DIO_NUM      11U


#pragma pack(push, 1)
typedef struct _aurora_data
{
    uint32_t data[AURORA_BLK_DATA_NUM];
} aurora_data_t;

typedef struct _std_aurora_frm
{
    aurora_data_t blk_data[AURORA_MAX_BLK_NUM];
}  aurora_frm_t;

#pragma pack(pop)

uint32_t ST_AURORA_TO_DO_RT_data_lib[AURORA_MAX_DIO_NUM];
uint32_t ST_AURORA_TO_DO_RT_data_lib_bak[AURORA_MAX_DIO_NUM];

uint32_t ST_DI_TO_AURORA_RT_data_lib[AURORA_MAX_DIO_NUM];
uint32_t ST_DI_TO_AURORA_RT_data_lib_bak[AURORA_MAX_DIO_NUM];

uint8_t AURORA_DO_Seq[AURORA_MAX_DIO_NUM];
bool Process_Aurora_Trans_main(AURORA_RAW_PKG_INFO *pInfo);
int32_t Trans_DI_To_Aurora();
int32_t Init_Aurora_Prog();
#endif
#endif