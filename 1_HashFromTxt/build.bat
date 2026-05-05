@echo off
chcp 65001 >nul
echo 正在编译 SHA1 工程...
gcc -o sha1_calc.exe main.c HexFileRead.c
if %errorlevel% neq 0 (
    echo.
    echo 编译失败！请检查您的GCC编译器安装。
    pause
    exit /b %errorlevel%
)
echo.
echo 编译成功！生成了 sha1_calc.exe
echo.
pause