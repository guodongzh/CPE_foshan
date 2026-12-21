#ifndef DEBUG_CONFIG_H_
#define DEBUG_CONFIG_H_

#define APP_PRINTF_DEBUG_RUN 1
#define APP_DEBUG            0


#if (APP_PRINTF_DEBUG_RUN == 1)

#include <kernel/dpl/DebugP.h>

#define RUN_PRINT(x) x

#else

#define RUN_PRINT(x)

#endif

#if (APP_DEBUG == 1)
#define APP_RUN(x) RUN_PRINT(x)
#else
#define APP_RUN(x)
#endif

#define APP_log(fmt, ...) APP_RUN(DebugP_log(fmt, ##__VA_ARGS__))

#endif /* DEBUG_CONFIG_H_ */