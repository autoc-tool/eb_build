#   (c) Copyright 2020 NXP
#
#   NXP Confidential. This software is owned or controlled by NXP and may only be used strictly
#   in accordance with the applicable license terms.
#
#   This file contains sample code only. It is not part of the production code deliverables.
#
##################################################################################################################
#
#   对应原 project_parameters.mk 的工程参数，全部可在 configure 时用 -DXXX=... 覆盖
#
##################################################################################################################

# Tresos 插件目录 / add-on 插件目录
set(PLUGINS_DIR "D:/NXP/SW32K3_S32M27x_RTD_R23-11_7.0.1/eclipse/plugins" CACHE PATH "Path to the Tresos plugins directory")
set(PLUGINS_DIR_ADDON "D:/NXP/SW32K3_RTD_R23-11_7.0.1_P02/eclipse/plugins" CACHE PATH "Path to the Tresos add-on plugins directory")

# 额外的 include 目录
set(ADDITIONAL_INCLUDE_DIRS "" CACHE STRING "Additional include directories")

# 加载到 ram 还是 flash： flash 或 ram
set(LOAD_TO "flash" CACHE STRING "Load project to ram or flash")
set_property(CACHE LOAD_TO PROPERTY STRINGS flash ram)

# ------------------------------------------------------------------------------------
# Example specific parameters - do not modify

# 用到的 MCAL 模块（默认从 config/*.xdm 文件名自动推导，可用 -DMCAL_MODULE_LIST=... 覆盖）
set(_mcal_module_list_default "")
set(_config_dir "${CMAKE_SOURCE_DIR}/config")
if(IS_DIRECTORY "${_config_dir}")
    file(GLOB _config_xdm_files LIST_DIRECTORIES false "${_config_dir}/*.xdm")
    foreach(_xdm ${_config_xdm_files})
        get_filename_component(_mod "${_xdm}" NAME_WE)
        list(APPEND _mcal_module_list_default "${_mod}")
    endforeach()
endif()
if(NOT _config_xdm_files)
    message(WARNING "未在 ${_config_dir} 下找到 .xdm 配置文件，MCAL_MODULE_LIST 仅包含始终需要的模块")
endif()

# Det 模块始终需要（开发错误追踪），无论 config/ 中是否配置
list(APPEND _mcal_module_list_default "Det")
list(APPEND _mcal_module_list_default "Rte")

# 手动追加的额外 MCAL 模块（可用 -DEXTRA_MCAL_MODULES=Mod1;Mod2 追加，或直接在此填写）
set(EXTRA_MCAL_MODULES "MemIf" CACHE STRING "Extra MCAL modules to append manually (semicolon-separated)")
if(EXTRA_MCAL_MODULES)
    list(APPEND _mcal_module_list_default ${EXTRA_MCAL_MODULES})
endif()

list(REMOVE_DUPLICATES _mcal_module_list_default)
list(SORT _mcal_module_list_default)

# 每次 configure 都从 config/*.xdm 重新推导，避免删除 xdm 后缓存里仍残留旧模块（如 Mcu、Port）
# 如需完全手动指定模块列表，可用 -DMCAL_MODULE_LIST_OVERRIDE=Mod1;Mod2
set(MCAL_MODULE_LIST_OVERRIDE "" CACHE STRING "Override auto-detected MCAL module list (semicolon-separated, leave empty for auto)")
if(MCAL_MODULE_LIST_OVERRIDE)
    set(MCAL_MODULE_LIST "${MCAL_MODULE_LIST_OVERRIDE}")
else()
    set(MCAL_MODULE_LIST "${_mcal_module_list_default}")
endif()
unset(_mcal_module_list_default)
unset(_config_dir)
unset(_config_xdm_files)
unset(_xdm)
unset(_mod)

# 用到的 MCAL 模块 - 仅用于基于两个软件包的示例
set(MCAL_MODULE_LIST_ADDON "" CACHE STRING "MCAL modules used - addon")

# MCAL release 的包名
set(AR_PKG_NAME "TS_T40D34M70I1R0" CACHE STRING "The package name for the MCAL release")

# MCAL release 的包名 - 仅用于基于两个软件包的示例
set(AR_PKG_NAME_ADDON "TS_T40D34M70I1R0" CACHE STRING "The package name for the MCAL release - addon")

# 芯片型号 (derivative)
set(EXAMPLE_DERIVATIVE "S32K344" CACHE STRING "The derivative of the device")

# 内核类型
set(EXAMPLE_CORE_TYPE "M7" CACHE STRING "The core type of the device")

# 生成的 elf 文件名（不含后缀）
set(ELFNAME "main" CACHE STRING "The name of the elf file")
