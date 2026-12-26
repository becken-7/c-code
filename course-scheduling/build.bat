@echo off
cd /d "%~dp0"
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -static -s main.cpp Scheduler.cpp Storage.cpp -o schedule.exe
exit /b %errorlevel%
