#include	"../include/all_DIO_include.h"

ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib_qd;
ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib_qd_bak;
ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib;      // 智能终端实时数据库
ST_DIO_RT_DATA_LIB_STRUCT ST_DIO_RT_data_lib_bak;  // 智能终端实时数据库备份
EQU_ALL_SLOT_VER_INF_STRUCT         Equ_all_slot_ver_inf;


void init_st_DIO_RT_data_lib_prog(void)
{
	memset((char *)&ST_DIO_RT_data_lib, 0, sizeof(ST_DIO_RT_data_lib));
    memset((char *)&ST_DIO_RT_data_lib_bak, 0, sizeof(ST_DIO_RT_data_lib_bak));
    memset((char *)&ST_DIO_RT_data_lib_qd, 0, sizeof(ST_DIO_RT_data_lib_qd));
    memset((char *)&ST_DIO_RT_data_lib_qd_bak, 0, sizeof(ST_DIO_RT_data_lib_qd_bak));
}