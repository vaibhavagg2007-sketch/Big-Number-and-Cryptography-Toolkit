@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -O2 main.c bigint.c prime.c rsa.c hash.c -o Toolkit.exe
if errorlevel 1 goto done
Toolkit.exe
:done
pause
