@echo off
setlocal

echo Checking for C++ compiler (g++)...
where g++ >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Compiling T-Rex C++ version...
    g++ t-rex.cpp -o t-rex.exe
    if %ERRORLEVEL% EQU 0 (
        echo Compilation successful! Starting game...
        t-rex.exe
        goto :eof
    ) else (
        echo C++ compilation failed.
    )
) else (
    echo g++ not found.
)

echo.
echo Checking for Python...
where python >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Starting T-Rex Python version...
    python Name.py
    goto :eof
) else (
    echo Python not found.
)

echo.
echo Error: Neither a C++ compiler (g++) nor Python was found on your system.
echo Please install one of them to play the game.
pause
