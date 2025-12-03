@echo off
echo Compiling CSS Press...
if not exist bin mkdir bin
g++ src/main.cpp -o bin/csspress.exe -O2
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo Executable created at bin/csspress.exe
) else (
    echo Compilation failed!
)
pause