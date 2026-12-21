#ifndef __FUNC_SUB_PROG_H_
#define __FUNC_SUB_PROG_H_

int8   judge_qd_cnt_add(uint8 report_cnt_new, uint8 report_cnt_old);

int8   check_A_type_ok(uint8 A_type_val);
int8   check_B_Slot_ID_ok(uint8 A_type_val, uint32 B_Slot_ID_val);
int8   check_C_Road_ID_ok(uint8 A_type_val, uint32 C_Road_ID_val);
int8   check_GoosePub_slot_cfg_ok(uint8 A_type_val, uint32 B_Slot_ID_val);
int8   check_GooseSub_slot_cfg_ok(uint8 A_type_val, uint32 B_Slot_ID_val);
int8   check_D_member_ok(uint8 A_type_val, uint32 D_member_val);
int8   check_E_data_type_ok(uint8 A_type_val, uint32 E_data_type_val);
int8   check_bType_TP_E_Data_type_ok(uint8 bType, uint32 TP_E_Data_type);
int8   check_Led_Color_ok(uint32 Led_color_val);

int8 judge_can_cnt_add_uint16(uint16 report_cnt_new, uint16 report_cnt_old);
#endif