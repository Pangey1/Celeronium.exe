@echo off
chcp 65001 >nul
cd /d "%~dp0"

set "GPP=C:\TDM-GC~1\bin\g++.exe"

if not exist "%GPP%" (
    echo [ERROR] g++ NOT FOUND
    pause
    exit /b 1
)

echo [OK] g++ = %GPP%
echo.

echo [1/2] Compiling Celeronium-safety.cpp (32-bit) ...
"%GPP%" Celeronium-safety.cpp -o Celeronium-safety.exe -std=c++11 -O2 -static -mwindows -lwinmm -lgdi32 -luser32 -lkernel32 2> build_errors.txt
if %errorlevel% neq 0 (
    echo [FAIL] Compile error. See build_errors.txt
    type build_errors.txt
    pause
    exit /b 1
)
echo [OK] Compiled.

if exist Resources.o (
    echo [2/2] Linking Resources.o ...
    "%GPP%" Celeronium-safety.cpp Resources.o -o Celeronium-safety.exe -std=c++11 -O2 -static -mwindows -lwinmm -lgdi32 -luser32 -lkernel32 2> build_errors.txt
    if %errorlevel% neq 0 (
        echo [FAIL] Link error. See build_errors.txt
        type build_errors.txt
        pause
        exit /b 1
    )
    echo [OK] Linked with Resources.o
) else (
    echo [INFO] No Resources.o — building plain.
)

if %errorlevel% neq 0 (
    echo [FAIL] Final link error. See build_errors.txt
    type build_errors.txt
    pause
    exit /b 1
)

echo.
echo ============================================
echo  OK: Celeronium-safety.exe (32-bit) built!
echo  Works on Win7/10/11 x86 AND x64
echo  NO destructive actions
echo ============================================
pause