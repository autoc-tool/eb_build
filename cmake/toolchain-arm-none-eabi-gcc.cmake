#   (c) Copyright 2020 NXP
#
#   NXP Confidential. This software is owned or controlled by NXP and may only be used strictly
#   in accordance with the applicable license terms.
#
#   This file contains sample code only. It is not part of the production code deliverables.
#
##################################################################################################################
#
#   独立的 GCC ARM 交叉编译工具链文件 (arm-none-eabi-gcc)
#   用法：cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-arm-none-eabi-gcc.cmake -DGCC_DIR=C:/gcc
#
##################################################################################################################

# 交叉编译，目标是裸机 (无操作系统)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# GCC_DIR 对应原 Makefile 中 project_parameters.mk 里的 GCC_DIR
# 可以在命令行用 -DGCC_DIR=... 覆盖，也可以用环境变量 GCC_DIR
if(NOT DEFINED GCC_DIR)
    if(DEFINED ENV{GCC_DIR})
        set(GCC_DIR $ENV{GCC_DIR})
    else()
        set(GCC_DIR "C:/gcc" CACHE PATH "Path to the GCC arm-none-eabi installation dir")
    endif()
endif()
set(GCC_DIR ${GCC_DIR} CACHE PATH "Path to the GCC arm-none-eabi installation dir" FORCE)

if(WIN32)
    set(TOOLCHAIN_EXT ".exe")
else()
    set(TOOLCHAIN_EXT "")
endif()

set(TOOLCHAIN_PREFIX arm-none-eabi-)

set(CMAKE_C_COMPILER   "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}gcc${TOOLCHAIN_EXT}")
set(CMAKE_ASM_COMPILER "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}gcc${TOOLCHAIN_EXT}")
set(CMAKE_CXX_COMPILER "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}g++${TOOLCHAIN_EXT}")
set(CMAKE_LINKER       "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}gcc${TOOLCHAIN_EXT}")
set(CMAKE_OBJCOPY      "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}objcopy${TOOLCHAIN_EXT}" CACHE FILEPATH "objcopy")
set(CMAKE_OBJDUMP      "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}objdump${TOOLCHAIN_EXT}" CACHE FILEPATH "objdump")
set(CMAKE_SIZE         "${GCC_DIR}/bin/${TOOLCHAIN_PREFIX}size${TOOLCHAIN_EXT}" CACHE FILEPATH "size")

# 裸机环境下，链接测试程序在配置阶段大概率会因为缺少启动代码/链接脚本而失败，
# 因此让 CMake 只做静态库编译测试，不做完整链接测试
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# 只在指定目录中搜索程序/库/头文件，不使用宿主机路径
set(CMAKE_FIND_ROOT_PATH ${GCC_DIR})
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# .s/.S 汇编文件也使用 gcc 前端(带 C 预处理器)编译，对应原 Makefile 里的 ASOPT
set(CMAKE_ASM_SOURCE_FILE_EXTENSIONS s;S)
