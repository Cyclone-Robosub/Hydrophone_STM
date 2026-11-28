cmake_minimum_required(VERSION 3.22)
#  Layout this file expects (CubeMX writes ONLY into cubemx/):
#
#    hydrophone-fw/
#    ├── CMakeLists.txt               <- this file
#    ├── CMakePresets.json            <- named configs (debug / release)
#    ├── cmake/arm-gcc-toolchain.cmake
#    ├── cubemx/                      <- CubeMX "Project location" (Makefile or CMake output)
#    │   ├── Core/Inc, Core/Src
#    │   ├── Drivers/{CMSIS, STM32G4xx_HAL_Driver}
#    │   ├── startup_stm32g474xx.s
#    │   └── STM32G474XX_FLASH.ld     (name varies by CubeMX version; found by glob)
#    └── src/                         <- your DSP / application code
if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-gcc-toolchain.cmake")
endif()

project(hydrophone VERSION 0.1.0 LANGUAGES C ASM)
 
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)             
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   
 
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()
 

set(CMAKE_C_FLAGS_DEBUG     "-Og -g3")
set(CMAKE_C_FLAGS_RELEASE   "-O2 -g -DNDEBUG")
set(CMAKE_ASM_FLAGS_DEBUG   "-g3")
set(CMAKE_ASM_FLAGS_RELEASE "-g")
 
# -----------------------------------------------------------------------------
#  Project parameters  (override from CMakePresets.json "cacheVariables")
#  These become #defines your C code can use, so the sample rate / buffer
#  size live in ONE place instead of being hard-coded in several files.
# -----------------------------------------------------------------------------
#set(HYDRO_FS_HZ   "500000" CACHE STRING "Per-channel ADC sample rate in Hz (TIM1 TRGO)")
#set(HYDRO_BUF_LEN "1024"   CACHE STRING "Samples per ping-pong half-buffer, per ADC pair")
 
# -----------------------------------------------------------------------------
#  Paths
# -----------------------------------------------------------------------------
set(CUBEMX_DIR "${CMAKE_CURRENT_SOURCE_DIR}/cubemx")
set(APP_DIR    "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(HAL_DIR    "${CUBEMX_DIR}/Drivers/STM32G4xx_HAL_Driver")
 
# Startup file + linker script: names differ between CubeMX versions and
# toolchain choices, so find them instead of hard-coding. Anything under
# Drivers/ is excluded - CMSIS ships template copies there that must NOT be used.
file(GLOB_RECURSE STARTUP_CANDIDATES "${CUBEMX_DIR}/startup_stm32g474*.s")
file(GLOB_RECURSE LINKER_CANDIDATES  "${CUBEMX_DIR}/*FLASH.ld")
list(FILTER STARTUP_CANDIDATES EXCLUDE REGEX "/Drivers/")
list(FILTER LINKER_CANDIDATES  EXCLUDE REGEX "/Drivers/")
 
list(LENGTH STARTUP_CANDIDATES n_startup)
list(LENGTH LINKER_CANDIDATES  n_ld)
if(NOT n_startup EQUAL 1)
    message(FATAL_ERROR "Expected exactly 1 startup_stm32g474*.s in cubemx/, found ${n_startup}: ${STARTUP_CANDIDATES}")
endif()
if(NOT n_ld EQUAL 1)
    message(FATAL_ERROR "Expected exactly 1 *FLASH.ld in cubemx/, found ${n_ld}: ${LINKER_CANDIDATES}")
endif()
set(STARTUP_FILE  "${STARTUP_CANDIDATES}")
set(LINKER_SCRIPT "${LINKER_CANDIDATES}")
message(STATUS "Startup file : ${STARTUP_FILE}")
message(STATUS "Linker script: ${LINKER_SCRIPT}")
 
# -----------------------------------------------------------------------------
#  mcu_options: one INTERFACE target that carries every flag that must be the
#  same everywhere. Anything that links to it inherits these flags, so the HAL
#  library and the app can never be built for different CPUs / float ABIs.
# -----------------------------------------------------------------------------
set(MCU_FLAGS
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16  
    -mfloat-abi=hard        # pass floats in FPU registers
)
 
add_library(mcu_options INTERFACE)
 
target_compile_definitions(mcu_options INTERFACE
    STM32G474xx            
    USE_HAL_DRIVER
    HYDRO_FS_HZ=${HYDRO_FS_HZ}
    HYDRO_BUF_LEN=${HYDRO_BUF_LEN}
)
 
target_compile_options(mcu_options INTERFACE
    ${MCU_FLAGS}
    $<$<COMPILE_LANGUAGE:C>:-ffunction-sections -fdata-sections> 
    $<$<COMPILE_LANGUAGE:ASM>:-x assembler-with-cpp>
)

target_link_options(mcu_options INTERFACE ${MCU_FLAGS})
 
target_include_directories(mcu_options INTERFACE
    "${CUBEMX_DIR}/Core/Inc"                                 # main.h, stm32g4xx_hal_conf.h
    "${HAL_DIR}/Inc"
    "${HAL_DIR}/Inc/Legacy"
    "${CUBEMX_DIR}/Drivers/CMSIS/Device/ST/STM32G4xx/Include"
    "${CUBEMX_DIR}/Drivers/CMSIS/Include"
)
 

file(GLOB HAL_SOURCES CONFIGURE_DEPENDS "${HAL_DIR}/Src/*.c")
list(FILTER HAL_SOURCES EXCLUDE REGEX "_template\\.c$")
 
add_library(stm32g4_hal STATIC ${HAL_SOURCES})
target_link_libraries(stm32g4_hal PUBLIC mcu_options)
target_compile_options(stm32g4_hal PRIVATE -w)   # vendor code: silence warnings
 
# -----------------------------------------------------------------------------
#  Firmware executable
# -----------------------------------------------------------------------------
file(GLOB CORE_SOURCES CONFIGURE_DEPENDS "${CUBEMX_DIR}/Core/Src/*.c")
file(GLOB APP_SOURCES  CONFIGURE_DEPENDS "${APP_DIR}/*.c")
 
add_executable(${PROJECT_NAME}
    ${STARTUP_FILE}
    ${CORE_SOURCES}
    ${APP_SOURCES}
)
set_target_properties(${PROJECT_NAME} PROPERTIES
    SUFFIX ".elf"
    LINK_DEPENDS "${LINKER_SCRIPT}"   # relink when the linker script changes
)
 
target_include_directories(${PROJECT_NAME} PRIVATE "${APP_DIR}")
 
target_link_libraries(${PROJECT_NAME} PRIVATE
    stm32g4_hal
    mcu_options
    m                                  # libm: sqrtf, atan2f, sinf/cosf for the DSP
)
 
# Strict warnings for code you write (not applied to HAL).
target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-Wall -Wextra -Wshadow -Wdouble-promotion>
)
# -Wdouble-promotion flags accidental double math (e.g. 0.5 instead of 0.5f),
# which the single-precision FPU would emulate in slow software.
 
target_link_options(${PROJECT_NAME} PRIVATE
    -T${LINKER_SCRIPT}
    --specs=nano.specs                 # newlib-nano: smaller printf/malloc
    --specs=nosys.specs                # stub syscalls (no OS underneath)
    -Wl,--gc-sections                  # drop unused functions/data
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map,--cref
    -Wl,--print-memory-usage           # FLASH / RAM / CCMRAM usage after every link
)
 
# GNU ld >= 2.39 warns about RWX segments with ST's linker scripts. Harmless.
if(CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL 12)
    target_link_options(${PROJECT_NAME} PRIVATE -Wl,--no-warn-rwx-segments)
endif()
 
# -----------------------------------------------------------------------------
#  Post-build: .hex / .bin for flashing, and a size report
# -----------------------------------------------------------------------------
find_program(ARM_SIZE arm-none-eabi-size)
if(NOT CMAKE_OBJCOPY)
    find_program(CMAKE_OBJCOPY arm-none-eabi-objcopy REQUIRED)
endif()
 
set(OUT_HEX "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.hex")
set(OUT_BIN "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin")
 
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}> ${OUT_HEX}
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${OUT_BIN}
    BYPRODUCTS ${OUT_HEX} ${OUT_BIN}
    COMMENT "Generating ${PROJECT_NAME}.hex / .bin"
    VERBATIM
)
if(ARM_SIZE)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${ARM_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
        VERBATIM
    )
endif()
 
# -----------------------------------------------------------------------------
#  Optional: `cmake --build --preset debug --target flash`
#  (needs `brew install stlink`; skipped quietly if st-flash isn't installed)
# -----------------------------------------------------------------------------
find_program(ST_FLASH st-flash)
if(ST_FLASH)
    add_custom_target(flash
        COMMAND ${ST_FLASH} --reset write ${OUT_BIN} 0x08000000
        DEPENDS ${PROJECT_NAME}
        COMMENT "Flashing ${PROJECT_NAME}.bin via ST-LINK"
        VERBATIM
    )
endif()
 