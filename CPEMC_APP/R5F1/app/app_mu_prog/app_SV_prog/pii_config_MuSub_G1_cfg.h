#ifndef __PII_CONFIG_MUSUB_G1_CFG_H_
#define __PII_CONFIG_MUSUB_G1_CFG_H_ 1



#define	MAX_MU_AC_LIB_NAME_NUMBER			233						//交流量名称库最大个数
#define	MAX_MU_DC_LIB_NAME_NUMBER			190						//直流量名称库最大个数
#define	MU_LIB_XUHAO_NAME_NUMBER			13						//每个名称的长度
#define	AC_U_TYPE_NUMBER					90						//交流电压个数
#define	AC_ABC_U_TYPE_NUMBER				55						//交流电压ABC成组电压个数
#define	DC_U_TYPE_NUMBER					80						//直流电压个数

typedef struct
{
	uint32				cfg_flag;							//配置标志 SWITCH_ON--已配置
	CCD_SARRD_STRUCT	ccd_sAddr;							//短地址
	float32				first_rated_value;					//额定码值对应于一次额定值V,A为单位，交流电压为线电压
	float32             rated_code;                        //额定码值对应于码值,用于FT3Sub
	int16				zero_code;							//零漂
}EACH_NAME_LIB_CFG_STRUCT;


//MU数据库输入的配置
typedef struct  
{
	EACH_NAME_LIB_CFG_STRUCT				AC_sub_name_cfg_lib_inf[MAX_MU_AC_LIB_NAME_NUMBER];		//MU交流量输入库通道定义
	EACH_NAME_LIB_CFG_STRUCT				DC_sub_name_cfg_lib_inf[MAX_MU_DC_LIB_NAME_NUMBER];		//MU直流量输入库通道定义
}ALL_CFG_MU_LIB_SUB_NAME_STRUCT;

extern	ALL_CFG_MU_LIB_SUB_NAME_STRUCT	all_cfg_mu_lib_sub_name;

/* FT3Sub配置条目名映射表：数组下标=Uart_ID-1，存G1.cfg中实际条目名(MU_FT3Sub%d_Inf)。
 * init_FT3Sub_main_prog下发失败上报时据此显示用户实际写的那行，
 * 即使Uart_ID配错也能指回实际条目，便于用户在G1.cfg中搜索定位。 */
extern int8 ft3sub_cfg_entry_name[MAX_FT3_PORT_NUMBER][24];

int8 read_G1_cfg_mu_Sub_lib_main(void);

#endif
