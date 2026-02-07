@echo off
setlocal

:: Clear CL env var to prevent MSYS path mangling (e.g. /MP -> C:/Program Files/Git/MP)
set "CL="
set "Qt5_DIR=C:\Qt\5.15.2\msvc2019_64\lib\cmake\Qt5"
set "PATH=C:\Qt\5.15.2\msvc2019_64\bin;C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"

set "CMAKE_EXE=E:\Microsoft_Visual_Studio_2022_Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
set "SRC_DIR=C:\Users\Vladimir\source\repos\QtCategorizer\Categorizer"

echo Configuring CMake...
"%CMAKE_EXE%" -B "%SRC_DIR%\build" -S "%SRC_DIR%" -G "Visual Studio 17 2022" -A x64 -DQt5_DIR="%Qt5_DIR%"
if %ERRORLEVEL% NEQ 0 (
    echo Configuration failed!
    exit /b 1
)

echo.
echo Building Debug configuration...
"%CMAKE_EXE%" --build "%SRC_DIR%\build" --config Debug
if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /b 1
)

echo.
echo Build completed successfully!
