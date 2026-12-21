#ifndef __APP_TOOLS_PROG_TOOLS_MENU_ITEM_WRAPPER_H_
#define __APP_TOOLS_PROG_TOOLS_MENU_ITEM_WRAPPER_H_ 1

/*
 * 解耦说明：
 *   本文件原来直接定义调试工具菜单尺寸、接口声明以及 pToolFunCall 函数表。
 *   这些内容已经迁移到：
 *     CPEMC_2A/common/middleware/tools_monitor/include/tools_menu_item.h
 *
 * 保留这个应用侧历史头文件作为 wrapper，是为了让 st_monitor_sub.c 等旧代码
 * 继续按原 include 路径编译，同时避免应用侧再次定义 pToolFunCall 造成重复符号。
 * 具体监视数据实现仍保留在 app_tools_prog/st_monitor_sub.c、
 * app_tools_prog/memory_Falsify_prog.c 等应用文件中，并通过同名强函数覆盖
 * common 中的 weak 默认实现。
 */
#include "tools_monitor/include/tools_menu_item.h"

#endif
