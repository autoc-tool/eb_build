@echo off
setlocal

set "ROOT=%~dp0"
set "GCC_DIR=D:\NXP\S32DS.3.6.4\S32DS\build_tools\gcc_v10.2\gcc-10.2-arm32-eabi"
set "BUILD_DIR=%ROOT%build"

set "PATH=D:\tools\cmake-3.26.4-windows-x86_64\bin;D:\tools\ninja-win;%PATH%"

cd /d "%ROOT%"

if not exist "%GCC_DIR%\bin\arm-none-eabi-gcc.exe" (
    echo [ERROR] GCC not found: %GCC_DIR%\bin\arm-none-eabi-gcc.exe
    exit /b 1
)

echo [INFO] GCC_DIR  = %GCC_DIR%
echo [INFO] BUILD_DIR = %BUILD_DIR%

if exist "%BUILD_DIR%\CMakeCache.txt" (
    findstr /C:"CMAKE_GENERATOR:INTERNAL=Ninja" "%BUILD_DIR%\CMakeCache.txt" >nul 2>&1
    if errorlevel 1 (
        echo [INFO] Removing stale CMake cache ^(generator changed^)
        rd /s /q "%BUILD_DIR%"
    )
)

cmake -S . -B "%BUILD_DIR%" -G Ninja ^
    -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-arm-none-eabi-gcc.cmake ^
    -DGCC_DIR=%GCC_DIR%
if errorlevel 1 exit /b 1

cmake --build "%BUILD_DIR%"
if errorlevel 1 exit /b 1

echo.
echo [OK] Output: %BUILD_DIR%\out\main.elf
exit /b 0
