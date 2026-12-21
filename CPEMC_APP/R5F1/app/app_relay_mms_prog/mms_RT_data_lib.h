#ifndef __MMS_RT_DATA_LIB_H
#define __MMS_RT_DATA_LIB_H                  1

#define MAX_VIRTUAL_DICPU_NUMBER            1    // 最大虚拟DI插件数
#define MAX_VIRTUAL_DI_NUM_IN_BORAD         255  // 每个虚拟DI插件的开入个数

#define MAX_VIRTUAL_DOCPU_NUMBER            1    // 最大虚拟DO插件数
#define MAX_VIRTUAL_DO_NUM_IN_BORAD         255  // 每个虚拟DO插件的开出个数


#define  MAX_GOOSE_SUB_NUMBER               32

typedef struct
{
    uint8  val;  // 应用数据 ,SWITCH_ON-合 SWITCH_OFF-分
    uint16 q;    // 数据品质
} EACH_MMS_LIB_STRUCT;


//chengenmin 2026-02-28
//增加FLOAT32 模拟量数据的支持
#define MAX_VIRTUAL_AI_CPU_NUMBER            1    // 最大虚拟AI插件数
#define MAX_VIRTUAL_AI_NUM_IN_BORAD          255  // 每个虚拟AI插件的开入个数

typedef struct
{
    float32  val;  // 应用数据
    uint16 q;    // 数据品质
} MMS_LIB_FLOAT_STRUCT;

//END

// DIO实时数据库
typedef struct
{
	uint32					MMS_data_lib_flag;

#ifdef RELAY_MMS_FUNC_RUN
	//chengenmin 2025-12-25
	//在DI前面加上 每路GooseSub的状态 虚DI点
    EACH_MMS_LIB_STRUCT Virtual_GooseSub_DI_Boolean_State[MAX_VIRTUAL_DICPU_NUMBER][MAX_GOOSE_SUB_NUMBER*8 + MAX_VIRTUAL_DI_NUM_IN_BORAD];  // GooseSub虚拟开入DI单点，
    EACH_MMS_LIB_STRUCT Virtual_GooseSub_DI_Dbpos_State[MAX_VIRTUAL_DICPU_NUMBER][MAX_VIRTUAL_DI_NUM_IN_BORAD];    // GooseSub虚拟开入DI双点


    //chengenmin 2026-02-28
    MMS_LIB_FLOAT_STRUCT Virtual_GooseSub_AI_Value[MAX_VIRTUAL_AI_CPU_NUMBER] [MAX_VIRTUAL_AI_NUM_IN_BORAD];  // GooseSub虚拟开入AI


    EACH_MMS_LIB_STRUCT Virtual_GoosePub_DO_Boolen_State[MAX_VIRTUAL_DOCPU_NUMBER]
                                                        [MAX_VIRTUAL_DO_NUM_IN_BORAD];  // 控保发布DO点，通过动作、收回报文填写的状态

    uint32              Relay_MMS_Virtual_GoosePub_DO_number;                           // DO通道个数
    EACH_MMS_LIB_STRUCT Relay_MMS_Virtual_GoosePub_DO_Boolen_all_State[MAX_VIRTUAL_DOCPU_NUMBER]
                                                                  [MAX_VIRTUAL_DO_NUM_IN_BORAD];  // 控保发布DO点，通过全状态报文填写的状态

#endif

} MMS_RT_DATA_LIB_STRUCT;


extern MMS_RT_DATA_LIB_STRUCT MMS_RT_data_lib;      // 控保主机实时数据库
extern MMS_RT_DATA_LIB_STRUCT MMS_RT_data_lib_bak;  // 控保主机实时数据库备份


#endif
