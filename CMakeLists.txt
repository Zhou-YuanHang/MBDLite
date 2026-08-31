cmake_minimum_required(VERSION 4.3)
project(MBDLite C)

set(CMAKE_C_STANDARD 11)

# 说明：本文件仅供 CLion 代码索引使用，不产出固件。
# 最终编译请使用 build.bat（Keil UV4 后台编译）。
# 所有文件列表自动收集（CONFIGURE_DEPENDS）：新增/删除 .c/.h 文件后无需修改本文件，
# CLion 中点击 Reload CMake Project 即可识别。

include_directories(Asw/inc)
include_directories(drivers/cmsis/Device/HDSC/hc32f4xx/Include)
include_directories(drivers/cmsis/Include)
include_directories(drivers/hc32_ll_driver/inc)
include_directories(Drv/inc)
include_directories(Interface)
include_directories(MDK)
include_directories(MDK/RTE)
include_directories(MDK/RTE/_Motor)

# ---- 源文件自动收集 ----
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/Asw/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/drivers/hc32_ll_driver/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/drivers/cmsis/Device/HDSC/hc32f4xx/Source/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/Drv/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/Interface/*.c")

# ---- 头文件自动收集（仅为 CLion 文件树展示） ----
file(GLOB_RECURSE APP_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/Asw/inc/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/drivers/cmsis/Include/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/drivers/cmsis/Device/HDSC/hc32f4xx/Include/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/drivers/hc32_ll_driver/inc/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/Drv/inc/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/Interface/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/MDK/RTE/*.h")

# ---- Simulink / Embedded Coder 生成代码（Model/）----
# 自动收集所有 .c；凡含 .h 的目录自动注册为 include 路径。
# 后续新增 MCU_FOC_ert_rtw / MCU_BSW_ert_rtw 等模型子包，
# 直接丢进 Model/ 即可，无需改动本文件。
file(GLOB_RECURSE MODEL_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/Model/*.c")
file(GLOB_RECURSE MODEL_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/Model/*.h")

set(MODEL_INCLUDE_DIRS "")
foreach(_model_header ${MODEL_HEADERS})
    get_filename_component(_model_dir "${_model_header}" DIRECTORY)
    list(APPEND MODEL_INCLUDE_DIRS "${_model_dir}")
endforeach()
if(MODEL_INCLUDE_DIRS)
    list(REMOVE_DUPLICATES MODEL_INCLUDE_DIRS)
    include_directories(${MODEL_INCLUDE_DIRS})
endif()

add_executable(MBDLite ${APP_SOURCES} ${APP_HEADERS} ${MODEL_SOURCES} ${MODEL_HEADERS}
        Model/Common/MCU_BSW_OutPorts.h)
