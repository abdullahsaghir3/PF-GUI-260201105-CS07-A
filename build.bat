@echo off
cd /d "%~dp0"

"C:\msys64\ucrt64\bin\g++.exe" main.cpp -o main.exe -IC:\msys64\ucrt64\include -LC:\msys64\ucrt64\lib -lraylib -lopengl32 -lgdi32 -lwinmm

if errorlevel 1 (
    echo Compilation failed!
    pause
    exit /b 1
)

echo Compilation successful!
main.exe
pause
