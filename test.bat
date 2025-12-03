@echo off
echo Testing CSS Press...
echo.
echo Sample CSS content:
type test\sample.css
echo.
echo.
echo Compressed CSS:
bin\csspress.exe < test\sample.css
echo.
pause