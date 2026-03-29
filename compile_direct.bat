@echo off
echo Compiling Penny-Wise Money Manager directly...

REM Try different compilers
where g++ >nul 2>nul
if %errorlevel% equ 0 (
    echo Using g++ compiler...
    g++ -std=c++17 -O2 -o pennywise.exe main.cpp Transaction.cpp Budget.cpp MoneyManager.cpp
    if %errorlevel% equ 0 (
        echo Compilation successful with g++!
        echo Run with: pennywise.exe
        goto :end
    )
)

where cl >nul 2>nul
if %errorlevel% equ 0 (
    echo Using Visual Studio compiler...
    cl /EHsc /std:c++17 /O2 main.cpp Transaction.cpp Budget.cpp MoneyManager.cpp /Fe:pennywise.exe
    if %errorlevel% equ 0 (
        echo Compilation successful with Visual Studio!
        echo Run with: pennywise.exe
        goto :end
    )
)

where gcc >nul 2>nul
if %errorlevel% equ 0 (
    echo Using gcc compiler...
    gcc -std=c++17 -O2 -o pennywise.exe main.cpp Transaction.cpp Budget.cpp MoneyManager.cpp -lstdc++
    if %errorlevel% equ 0 (
        echo Compilation successful with gcc!
        echo Run with: pennywise.exe
        goto :end
    )
)

echo No suitable C++ compiler found!
echo Please install one of the following:
echo 1. MinGW-w64 (includes g++)
echo 2. Visual Studio Build Tools
echo 3. Microsoft Visual Studio
echo 4. Or install CMake and use the build.bat script

:end
pause
