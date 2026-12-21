#宏函数定义文件

#宏：全局定义变量
macro(global_set Name Value)
    set(${Name} "${Value}" CACHE STRING "NoDesc" FORCE)
endmacro()

#宏：根据条件定义变量
macro(condition_set Name Value)
    if (NOT ${Name})
        global_set(${Name} ${Value})
    endif ()
endmacro()

#宏：添加头文件目录
macro(header_directories parent)
    file(GLOB_RECURSE newList ${parent}/*.h)    #递归搜索.h文件，保存在newList
    set(dir_list "")                            #定义一个变量dir_list，不赋值
    foreach (file_path ${newList})
        get_filename_component(dir_path ${file_path} DIRECTORY)
        set(dir_list ${dir_list} ${dir_path})   #设置变量dir_list的值
    endforeach ()
    list(REMOVE_DUPLICATES dir_list)            #去掉dir_list中重复的值

    include_directories(${dir_list})
endmacro()

function(JOIN VALUES GLUE OUTPUT)
    string(REGEX REPLACE "([^\\]|^);" "\\1${GLUE}" _TMP_STR "${VALUES}")
    string(REGEX REPLACE "[\\](.)" "\\1" _TMP_STR "${_TMP_STR}") #fixes escaping
    set(${OUTPUT} "${_TMP_STR}" PARENT_SCOPE)
endfunction()

# 置空默认参数
global_set(CMAKE_C_FLAGS "")
global_set(CMAKE_CXX_FLAGS "")
global_set(CMAKE_ASM_FLAGS "")
global_set(CMAKE_EXE_LINKER_FLAGS "")

# 追加编译参数
macro(add_compile_flags WHERE)
    JOIN("${ARGN}" " " STRING_ARGS)
    if (${WHERE} STREQUAL C)    # STREQUAL表示字符串相等为真 #c源文件参数
        global_set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${STRING_ARGS}")
    elseif (${WHERE} STREQUAL ASM) #汇编文件参数
        global_set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} ${STRING_ARGS}")
    elseif (${WHERE} STREQUAL LD)   #连接器参数
        global_set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${STRING_ARGS}")
    elseif (${WHERE} STREQUAL BOTH) #c和asm源文件参数
        add_compile_flags(C ${ARGN})
        add_compile_flags(ASM ${ARGN})
    elseif (${WHERE} STREQUAL DEFINE)	#c源文件宏
        JOIN("${ARGN}" " -D" STRING_ARGS)
        set(STRING_ARGS "-D${STRING_ARGS}")
        add_compile_flags(C ${STRING_ARGS})
    else () #未指定类型报错
        message(FATAL_ERROR "add_compile_flags - only support: C, CXX, BOTH, LD, ALL")
    endif ()
endmacro()

