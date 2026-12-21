#ifndef __FT3SUB_REC_REPORT_PROG_H_
#define __FT3SUB_REC_REPORT_PROG_H_ 1


//FT3Sub类型库
#define	FT3SUB_TYPE_LIB_NANRUI_24BIT_1ROAD_100K_20M			1			//南瑞继保100K24Bi   1通道规约，数据速率为20M
#define	FT3SUB_TYPE_LIB_NANRUI_24BIT_4ROAD_100K_20M			2			//南瑞继保100K24Bit  3通道规约，数据速率为20M
//#define	FT3SUB_TYPE_LIB_YONGCHEN_24BIT_4ROAD_100K_20M		3			//长沙永成100K24Bit  4通道规约，数据速率为20M


//GD 282合并单元标准规约4K
//#define	FT3SUB_TYPE_LIB_GD_282_THREE_PHASE_U_I_4K_5M		0x10		//国标三相电压、电流规约
//#define	FT3SUB_TYPE_LIB_GD_282_ONE_PHASE_U_I_4K_5M			0x11		//国标单相电压、电流规约

void init_FT3Sub_main_prog(void);
bool app_recvfrom_FT3Sub_main(uint8 *p_car_FT3Sub);
typedef bool (*callback_recvfrom_ft3)(uint8_t *p_car_FT3);

#endif
