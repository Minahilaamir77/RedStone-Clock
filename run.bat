@echo off
cd /d "%~dp0"
g++ -std=c++11 -O2 src/main.cpp -o redstone.exe -lpsapi
if errorlevel 1 (echo Compilation failed. & pause & exit /b 1)
redstone.exe
pause
