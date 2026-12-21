
#ifndef _EQU_VER_COMMON_MANAGE_H_
#define _EQU_VER_COMMON_MANAGE_H_    1


typedef struct
{
    uint32 mctrl_slot_ver_number;  // 主控插件版本个数
    uint32 DI_slot_ver_number;     // 开入插件版本个数
    uint32 DO_slot_ver_number;     // 开出插件版本个数
    uint32 AI_slot_ver_number;     // AI插件版本个数
	uint32 OP_slot_ver_number;		//操作插件版本个数
    uint32 total_ver_number;       // 总的版本个数
    uint32 socket_number;          // 发送的帧数
    uint32 send_slot_type;         // 发送插件类型
} ALL_SLOT_VER_NUMBER_STRUCT;

extern ALL_SLOT_VER_NUMBER_STRUCT all_slot_ver_number;

void GoosePub_Equ_ver_CRC_Init(UTC_TIME *RtUtcTime, uint8 UsedVal);
int8 input_st_2_tools_prog_ver_report_12_X_X(uint8 *p_buff, uint32 *p_report_len);
void get_slot_ver_number(uint32 user_ver_flag);
uint8* dis_DIO_not_rec_default_ver(uint8 *p_ver_buff);
#endif