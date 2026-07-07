cmake_minimum_required(VERSION 3.20)

if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/toolchain-arm-none-eabi-gcc.cmake)
endif()

project(mcal_example C ASM)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/project_parameters.cmake)

string(TOLOWER ${EXAMPLE_DERIVATIVE} DERIVATIVE_LOWER)

set(PLATFORM_PLUGIN ${PLUGINS_DIR}/Platform_${AR_PKG_NAME})
set(BASENXP_PLUGIN ${PLUGINS_DIR}/BaseNXP_${AR_PKG_NAME})
set(OUT_DIR ${CMAKE_BINARY_DIR}/out)

set(INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/generate/include
    ${BASENXP_PLUGIN}/include
    ${PLATFORM_PLUGIN}/startup/include
    ${BASENXP_PLUGIN}/header
    ${BASENXP_PLUGIN}/wizard_data/${EXAMPLE_DERIVATIVE}
)
if(ADDITIONAL_INCLUDE_DIRS)
    list(APPEND INCLUDE_DIRS ${ADDITIONAL_INCLUDE_DIRS})
endif()

set(ALL_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c
    ${PLATFORM_PLUGIN}/startup/src/m7/gcc/startup_cm7.s
    ${PLATFORM_PLUGIN}/startup/src/m7/gcc/Vector_Table.s
    ${PLATFORM_PLUGIN}/startup/src/m7/startup.c
    ${PLATFORM_PLUGIN}/startup/src/m7/exceptions.c
    ${PLATFORM_PLUGIN}/startup/src/sys_init.c
    ${PLATFORM_PLUGIN}/startup/src/system.c
    ${PLATFORM_PLUGIN}/startup/src/nvic.c
)

set(_has_generated_code FALSE)
if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/generate/include")
    file(GLOB _gen_headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/generate/include/*.h")
    if(_gen_headers)
        set(_has_generated_code TRUE)
    endif()
endif()

macro(eb_collect_mcal_modules plugins_dir pkg_name module_list)
    foreach(mod IN LISTS ${module_list})
        set(_mod_root "${plugins_dir}/${mod}_${pkg_name}")
        if(IS_DIRECTORY "${_mod_root}/include")
            list(APPEND INCLUDE_DIRS "${_mod_root}/include")
        endif()
        if(IS_DIRECTORY "${_mod_root}/src")
            file(GLOB_RECURSE _mod_sources CONFIGURE_DEPENDS
                "${_mod_root}/src/*.c"
                "${_mod_root}/src/*.s"
                "${_mod_root}/src/*.S")
            list(APPEND ALL_SOURCES ${_mod_sources})
        endif()
    endforeach()
endmacro()

if(_has_generated_code)
    message(STATUS "generate/ detected: full MCAL build")
    eb_collect_mcal_modules("${PLUGINS_DIR}" "${AR_PKG_NAME}" "${MCAL_MODULE_LIST}")
    eb_collect_mcal_modules("${PLUGINS_DIR_ADDON}" "${AR_PKG_NAME_ADDON}" "${MCAL_MODULE_LIST_ADDON}")
    file(GLOB_RECURSE _project_sources CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/generate/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/generate/src/*.s"
        "${CMAKE_CURRENT_SOURCE_DIR}/generate/src/*.S")
    list(APPEND ALL_SOURCES ${_project_sources})
else()
    message(STATUS "generate/ not found: building main.c + Platform startup only")
endif()

if(LOAD_TO STREQUAL "ram")
    set(LINKER_SCRIPT ${PLATFORM_PLUGIN}/build_files/gcc/linker_ram_${DERIVATIVE_LOWER}.ld)
else()
    set(LINKER_SCRIPT ${PLATFORM_PLUGIN}/build_files/gcc/linker_flash_${DERIVATIVE_LOWER}.ld)
endif()

set(SYSROOT ${GCC_DIR}/arm-none-eabi/lib)
set(SPECS nano.specs nosys.specs)
set(MCU_FLAGS
    -mcpu=cortex-m7
    -mthumb
    -mfpu=fpv5-sp-d16
    -mfloat-abi=hard
)

set(C_FLAGS
    -DS32K3XX
    -D${EXAMPLE_DERIVATIVE}
    -DGCC
    -DEU_DISABLE_ANSILIB_CALLS
    -DUSE_SW_VECTOR_MODE
    -DD_CACHE_ENABLE
    -DI_CACHE_ENABLE
    -DBTB_ENABLE
    -DENABLE_FPU
    -DMPU_ENABLE
    -DSINTRAM
    -DDISABLE_MCAL_INTERMODULE_ASR_CHECK
    ${MCU_FLAGS}
    -std=c99
    -Os
    -ggdb3
    -mlittle-endian
    -Wall
    -Wextra
    -Wstrict-prototypes
    -Wundef
    -Wunused
    -Werror=implicit-function-declaration
    -Wsign-compare
    -Wdouble-promotion
    -fno-short-enums
    -funsigned-char
    -funsigned-bitfields
    -fomit-frame-pointer
    -fno-common
    -fstack-usage
    --sysroot=${SYSROOT}
)
foreach(spec IN LISTS SPECS)
    list(APPEND C_FLAGS -specs=${spec})
endforeach()

set(ASM_FLAGS
    ${MCU_FLAGS}
    -x assembler-with-cpp
    -DSINTRAM
)

set(LINK_FLAGS
    ${MCU_FLAGS}
    --entry=Reset_Handler
    --sysroot=${SYSROOT}
    -nostartfiles
    -ggdb3
    -mlittle-endian
    -T${LINKER_SCRIPT}
    -Wl,-Map,${OUT_DIR}/${ELFNAME}.map
)
foreach(spec IN LISTS SPECS)
    list(APPEND LINK_FLAGS -specs=${spec})
endforeach()

add_executable(${ELFNAME} ${ALL_SOURCES})

set_target_properties(${ELFNAME} PROPERTIES
    OUTPUT_NAME ${ELFNAME}
    SUFFIX ".elf"
    RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR}
    LINK_DEPENDS ${LINKER_SCRIPT}
)

target_include_directories(${ELFNAME} PRIVATE ${INCLUDE_DIRS})
target_compile_options(${ELFNAME} PRIVATE
    $<$<COMPILE_LANGUAGE:C>:${C_FLAGS}>
    $<$<COMPILE_LANGUAGE:ASM>:${ASM_FLAGS}>
)
target_link_options(${ELFNAME} PRIVATE ${LINK_FLAGS})
target_link_libraries(${ELFNAME} PRIVATE c m gcc)

message(STATUS "GCC_DIR          = ${GCC_DIR}")
message(STATUS "PLUGINS_DIR      = ${PLUGINS_DIR}")
message(STATUS "MCAL_MODULE_LIST = ${MCAL_MODULE_LIST}")
message(STATUS "LINKER_SCRIPT    = ${LINKER_SCRIPT}")
message(STATUS "Output           = ${OUT_DIR}/${ELFNAME}.elf")
