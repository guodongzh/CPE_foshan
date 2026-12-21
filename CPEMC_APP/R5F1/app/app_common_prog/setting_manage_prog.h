#ifndef __SETTING_MANAGE_PROG_H__
#define __SETTING_MANAGE_PROG_H__

// 定值区Flash的分配
#define SETTING_FLASH_SECTOR_ID			0		// 定值区扇区偏移序号
#define SETTING_BAK_FLASH_SECTOR_ID		1		// 备份定值区扇区偏移序号

#define BIAOBIAN_FLASH_SECTOR_ID		3		// 标变区扇区偏移序号
#define BIAOBIAN_BAK_FLASH_SECTOR_ID    4		// 备份标变区扇区偏移序号

#define SETTING_CFG_FLAG				0x12345678
#define BIAOBIAN_CFG_FLAG				0x22345678

#define MAX_SETTING_ITEM				24  // 每个插件定值最大个数
				
// Must主控CPU的定值
typedef enum
{
	SET_GOOSEPUB_PORT		=       0,  // 1 GoosePub发布网口定义，每2位表示1个网口,从Bit0-A开始，不包含内网
	SET_SVPUB_PORT					,	  //2 SVPub发布网口定义，每2位表示1个网口,从Bit0-A开始，不包含内网
	SET_GTHPUB_PORT					,	  //3 千兆Pub发布网口定义，每2位表示1个网口,从Bit0-A开始，不包含内网

	SET_BAK4		,
	SET_BAK5		,
	SET_BAK6		,
	SET_BAK7		,
	SET_BAK8		,

	RT_SETTING_ITEM_NUMBER				 //实际定值个数	
}SETTING_ITEM_ENUM;

typedef struct
{
    union
    {
        float32 Value_float;   // 翻译过的值 浮点 全局用
        uint32  Value_uint32;  // 翻译过的值 整形 全局用
    } setting_value;
} SETTING_PROPERTY_STRUCT;

typedef struct
{
    uint32                  setting_number;              // 定值项数
    SETTING_PROPERTY_STRUCT Settings[MAX_SETTING_ITEM];  // 定值
} EACH_FUNC_SETTING_STRUCT;

typedef struct
{
    uint32                   cfg_flag;         // 已配置标志
    EACH_FUNC_SETTING_STRUCT Must_cpu_Settbl;  // 主DSP定值
    uint32                   sum;              // 校验和
} EQU_ALL_SETTING_STRUCT;

void  init_equ_setting_prog(void);
void  refresh_equ_setting_app(void);
int32 check_setting_param_ok(EQU_ALL_SETTING_STRUCT *p_equ_setting, uint32 *p_param_ID,uint32 set_setting_err_flag);

extern EQU_ALL_SETTING_STRUCT Equ_all_Setting;

#endif