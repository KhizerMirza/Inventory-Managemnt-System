@echo off
echo Compiling Inventory Management System...
if not exist data mkdir data
g++ -std=c++17 -Wall -Wextra -o inventory.exe main.cpp Product.cpp InventoryManager.cpp
if %ERRORLEVEL% EQU 0 (
    echo Build successful! Run: inventory.exe
) else (
    echo Build failed. Make sure g++ is installed and in PATH.
)
pause
