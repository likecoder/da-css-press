@echo off
echo 正在编译CSS Press...
if not exist bin mkdir bin
g++ src/main.cpp -o bin/csspress.exe -O2
if %errorlevel% equ 0 (
    echo 编译成功！
    echo 可执行文件已生成在 bin/csspress.exe
    echo.
    echo 测试压缩功能：
    bin\csspress.exe < test\sample.css > test\output.min.css
    echo 测试完成！压缩结果已保存到 test/output.min.css
    echo.
    echo 原始文件大小：
    for %%A in (test\sample.css) do echo %%~zA 字节
    echo 压缩后文件大小：
    for %%A in (test\output.min.css) do echo %%~zA 字节
) else (
    echo 编译失败！
)
pause