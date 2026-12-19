@echo off
cd /d "%~dp0"
gcc -o number_puzzle.exe main.c game.c ui.c storage.c -Wall
if exist number_puzzle.exe (
    copy number_puzzle.exe ..\release\
    echo Build successful!
) else (
    echo Build failed!
)
pause