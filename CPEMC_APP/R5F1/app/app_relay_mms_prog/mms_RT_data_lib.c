#include "../app_common_prog/must_all_include.h"

MMS_RT_DATA_LIB_STRUCT MMS_RT_data_lib;      // 控保主机实时数据库
MMS_RT_DATA_LIB_STRUCT MMS_RT_data_lib_bak;  // 控保主机实时数据库备份


void init_MMS_RT_data_lib_prog(void)
{
	memset((char *)&MMS_RT_data_lib, 0, sizeof(MMS_RT_data_lib));
    memset((char *)&MMS_RT_data_lib_bak, 0, sizeof(MMS_RT_data_lib_bak));
}
