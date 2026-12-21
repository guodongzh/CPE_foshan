#连接器参数配置
set(MAP_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map)

add_compile_flags(LD
        -Wl,-m"${MAP_FILE}" -Wl,--reread_libs -Wl,--diag_suppress=10063 -Wl,--diag_wrap=off -Wl,--display_error_number
        -Wl,--warn_sections  -Wl,--xml_link_info="linkInfo.xml" -Wl,--rom_model -Wl,--define=CORE_R5F=0 -Wl,"${LINKER_SCRIPT}"
        )
