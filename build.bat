@echo off
REM CSS Press Build Script
REM Requires Visual Studio to be installed

REM Set Visual Studio environment variables
call "%VS160COMNTOOLS%..\..\VC\Auxiliary\Build\vcvars64.bat"

REM Create build directory if not exists
if not exist build mkdir build
cd build

REM Generate project files with CMake
cmake .. -G "Visual Studio 16 2019" -A x64

REM Build the project
cmake --build . --config Release

REM Check if build succeeded
if %ERRORLEVEL% equ 0 (
    echo Build completed successfully!
    echo Executable can be found at: build\Release\css-press.exe
) else (
    echo Build failed with error code %ERRORLEVEL%
)

pause