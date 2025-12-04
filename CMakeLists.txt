cmake_minimum_required(VERSION 3.15)
project(LibraryManagementSystem C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 编译选项
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -g")

# 解决Windows路径中包含中文字符的问题
# 设置临时目录为系统临时目录（不包含中文）
if(WIN32)
    # 设置临时文件目录为C盘根目录下的临时目录
    set(CMAKE_C_COMPILER_LAUNCHER_ENV_VAR "TMPDIR")
    # 如果路径包含中文，尝试设置临时目录
    if(CMAKE_SOURCE_DIR MATCHES "[一-龠]+")
        set(ENV{TMP} "C:/tmp")
        set(ENV{TEMP} "C:/tmp")
        message(WARNING "检测到路径包含中文字符，建议使用英文路径以避免编译问题")
    endif()
endif()

# 源文件
set(SOURCES
    src/main.c
    src/data.c
    src/store.c
    src/logic.c
    src/cli.c
)

# 头文件目录
include_directories(include)

# 可执行文件
add_executable(library_management ${SOURCES})

# 设置输出目录
set_target_properties(library_management PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
