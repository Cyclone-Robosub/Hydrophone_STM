# Target system: "Generic" = bare metal, no operating system.
set(CMAKE_SYSTEM_NAME      Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
 
# Compiler + binutils from the Homebrew gcc-arm-embedded cask.
# These must be on your PATH (check with: which arm-none-eabi-gcc).
# If they aren't, replace each name with its full path.
set(CMAKE_C_COMPILER   arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)   # gcc assembles .s files too
set(CMAKE_OBJCOPY      arm-none-eabi-objcopy)
set(CMAKE_SIZE         arm-none-eabi-size)
 
# CMake test-compiles a tiny program to check the compiler works. Linking it
# would fail without our linker script, so test by building a static library.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
 
# Search rules: find TOOLS (st-flash, size) on the Mac, but never pick up the
# Mac's own libraries or headers by mistake - they're for the wrong CPU.
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
 