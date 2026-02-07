@echo off
setlocal

:: Set Qt path
set Qt5_DIR=C:\Qt\5.15.2\msvc2019_64\lib\cmake\Qt5
set PATH=C:\Qt\5.15.2\msvc2019_64\bin;%PATH%

:: Find and run Visual Studio Developer Command Prompt
call "E:\Microsoft_Visual_Studio_2022_Community\Common7\Tools\VsDevCmd.bat" -arch=amd64

:: Configure and build
echo Configuring CMake...
cmake -B build -G "Visual Studio 17 2022" -A x64 -DQt5_DIR=%Qt5_DIR%
if %ERRORLEVEL% NEQ 0 (
    echo Configuration failed!
    exit /b 1
)

echo.
echo Building Debug configuration...
cmake --build build --config Debug
if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b 1
)

echo.
echo Build completed successfully!
