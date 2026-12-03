@echo off
setlocal
cd /d "%~dp0"

echo ============================================
echo  YimMenuV2 (Chinese) - Build Script
echo  Requires: Visual Studio 2022 with
echo  "Desktop development with C++" workload
echo ============================================
echo.

where cmake >nul 2>nul
if errorlevel 1 (
    echo [ERROR] cmake not found. Install CMake or use the
    echo         "x64 Native Tools Command Prompt for VS 2022".
    goto :error
)

echo [1/2] Configuring CMake (x64, MSVC, RelWithDebInfo)...
cmake -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=RelWithDebInfo
if errorlevel 1 goto :error

echo.
echo [2/2] Building...
cmake --build build --config RelWithDebInfo
if errorlevel 1 goto :error

echo.
echo ============================================
echo  BUILD SUCCEEDED
echo  DLL located at: build\RelWithDebInfo\YimMenuV2.dll
echo ============================================
goto :eof

:error
echo.
echo ============================================
echo  BUILD FAILED - see errors above
echo ============================================
exit /b 1
