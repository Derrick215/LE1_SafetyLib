cmake_minimum_required(VERSION 3.16)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# cmake -DCMAKE_PREFIX_PATH="." -DCMAKE_TOOLCHAIN_FILE="../cmake/gcc.cmake" -DARM_CPU="cortex-m0plus" -G "Ninja" ..


project(LE1_Safetytst_demo)

# USER CODE BEGIN start

# USER CODE END start

set(PROJ_DIR ${CMAKE_SOURCE_DIR})
set(SDK_VER 1_4_1)
set(SDK_DIR C:/Users/ytmicro/AppData/Roaming/yt_config_tool/sdk/YTM32B1LE1_1_4_1)

include(${CMAKE_SOURCE_DIR}/cmake/config.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/targets/GENERATED_CONFIG_TARGET.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/targets/GENERATED_SDK_TARGET.cmake)

# USER CODE BEGIN include
# include(...)
# USER CODE END include

set(project_elf LE1_Safetytst_demo.elf)
add_executable(${project_elf} app/main.c)
#add app as include path
target_include_directories(${project_elf} PRIVATE app)
#add all source files in app folder 
file(GLOB dir_sources "app/*.c" "app/*.cpp" "app/*.S")
if(dir_sources)
    foreach(src ${dir_sources})
        target_sources(${project_elf} PRIVATE ${src})
    endforeach()
endif()

# USER CODE BEGIN add_executable
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/stktst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/stktst/StkTst.c)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/board/stktst_config.c)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/clktst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/clktst/clktst.c)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/crctst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/crctst/crctst.c)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/ecctst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/ecctst/ecctst.c)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/ecctst/ecctst_fls.c)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/ecctst/ecctst_ram.c)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/flstst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/flstst/flstst.c)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/ramtst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/ramtst/ramtst.c)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/ramtst/ramtst_asm.S)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/wdgtst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/wdgtst/wdgtst.c)
target_include_directories(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/inc/cortst)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/cortst/cortst.c)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/cortst/m0_cst_data.c)
target_sources(${project_elf} PRIVATE ${PROJ_DIR}/middleware/SafLib/src/cortst/m0_cst_test_shell.c)
file(GLOB cortst_asm_sources "${PROJ_DIR}/middleware/SafLib/src/cortst/asm/*.S" "${PROJ_DIR}/middleware/SafLib/src/cortst/asm/core_tests/*.S")
foreach(asm_src ${cortst_asm_sources})
    target_sources(${project_elf} PRIVATE ${asm_src})
endforeach()
# clktst_config.c, crctst_config.c, ecctst_config.c, flstst_config.c, wdgtst_config.c already included in GENERATED_CONFIG_TARGET
# USER CODE END add_executable

configcore(${project_elf} ${CMAKE_SOURCE_DIR})


# USER CODE BEGIN target_compile_definitions
# target_compile_definitions(...)
# USER CODE END target_compile_definitions

target_compile_definitions(${project_elf} PUBLIC
    "YTM32B1LE1"
    "CPU_YTM32B1LE1"
)

# USER CODE BEGIN target_compile_options
# target_compile_options(...)
# USER CODE END target_compile_options


target_link_libraries(${project_elf} "-Wl,--whole-archive" GENERATED_CONFIG_TARGET GENERATED_SDK_TARGET  "-Wl,--no-whole-archive")

# USER CODE BEGIN target_link_libraries
# target_link_libraries(...)
# USER CODE END target_link_libraries


if (CORTEXM)
    compilerSpecificPlatformConfigAppForM(${project_elf} ${CMAKE_SOURCE_DIR} )
elseif(CORTEXA)
    compilerSpecificPlatformConfigAppForA(${project_elf} ${CMAKE_SOURCE_DIR} )
else()
    compilerSpecificPlatformConfigAppForR(${project_elf} ${CMAKE_SOURCE_DIR} )
endif()

target_link_libraries(${project_elf} "--entry=Reset_Handler;-T${PROJ_DIR}/board/yt_linker.ld")
target_link_libraries(${project_elf} "-Wl,-Map=LE1_Safetytst_demo.map;-Wl,--end-group")
add_custom_command(TARGET ${project_elf} POST_BUILD COMMAND arm-none-eabi-size --format=berkeley ${project_elf})
add_custom_target(genbin
    DEPENDS ${project_elf}
    COMMAND ${CMAKE_OBJCOPY} -F elf32-littlearm -O binary ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.elf ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.bin
)
add_custom_target(genhex
    DEPENDS ${project_elf}
    COMMAND ${CMAKE_OBJCOPY} -F elf32-littlearm -O ihex ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.elf ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.hex
)
add_custom_command(
    TARGET ${project_elf} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -F elf32-littlearm -O ihex ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.elf ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.hex
)
add_custom_target(gens19
    DEPENDS ${project_elf}
    COMMAND ${CMAKE_OBJCOPY} -F elf32-littlearm -O srec ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.elf ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.s19
)
add_custom_target(genlist
    DEPENDS ${project_elf}
    COMMAND ${CMAKE_OBJDUMP}  --source --all-headers --demangle --line-numbers --wide ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.elf > ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.lst
)

# ozone target 
if (CMAKE_HOST_WIN32)
    set(OZONE_PATHS 
        "$ENV{PROGRAMFILES}/SEGGER/Ozone"
        "$ENV{PROGRAMFILES\(X86\)}/SEGGER/Ozone"
    )
    if(EXISTS "D:/")
        # 如果D盘存在,将其添加到搜索路径中
        list(APPEND OZONE_PATHS 
            "D:/Program Files/SEGGER/Ozone"
            "D:/Program Files (x86)/SEGGER/Ozone"
        )
    endif()
    list(APPEND OZONE_PATHS "C:\\Users\\ytmicro\\Desktop\\demo\\demo\\LE15\\1_4_1\\SAFETY")
endif()
find_program(OZONE_EXECUTABLE 
    NAMES Ozone
    PATHS ${OZONE_PATHS}
)
if(OZONE_EXECUTABLE)
add_custom_target(Ozone
    DEPENDS ${project_elf} 
    COMMAND ${CMAKE_SOURCE_DIR}/.scripts/ozone ${OZONE_EXECUTABLE} ${CMAKE_SOURCE_DIR}/${CMAKE_PROJECT_NAME}.jdebug
)
else()
message(WARNING "Ozone not found, additional search paths: ${OZONE_PATHS}")
endif()


# yct file as depend
file(GLOB yct_files "${CMAKE_SOURCE_DIR}/*.yct")
if(yct_files)
    list(APPEND CMAKE_CONFIGURE_DEPENDS ${yct_files})
endif()

# USER CODE BEGIN others

# USER CODE END others