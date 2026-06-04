@echo off
setlocal
cd /d "%~dp0"

:: --- Configuration ---
set QT_DIR=C:/Qt/6.7.2/msvc2019_64
set CMAKE_DIR=C:/Qt/Tools/CMake_64
set CMAKE_GENERATOR=Visual Studio 17 2022
set CMAKE_PLATFORM=x64

:: --- Ensure Qt + CMake are in PATH ---
set PATH=%QT_DIR%\bin;%CMAKE_DIR%\bin;%PATH%

:: --- Configure ---
echo [1/2] Configuring...
cmake -B build -G "%CMAKE_GENERATOR%" -A %CMAKE_PLATFORM% ^
    -DCMAKE_PREFIX_PATH="%QT_DIR%" ^
    -DCMAKE_BUILD_TYPE=Release

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configure failed
    exit /b 1
)

:: --- Build ---
echo [2/2] Building...
cmake --build build --config Release

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Build failed
    exit /b 1
)

echo Build completed successfully.
echo Executable: %~dp0build\bin\Release\OGGStudio.exe
endlocal
