@echo off
g++ main.cpp Computer.cpp CPU.cpp GPU.cpp Motherboard.cpp RAM.cpp Storage.cpp TextEditor.cpp UserManager.cpp -o bmo.exe
if %ERRORLEVEL% EQU 0 (
    echo Build successful! bmo.exe created.
) else (
    echo Build failed.
)
