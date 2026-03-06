@echo off
g++ -std=c++17 main.cpp lexer.cpp parser.cpp error_handler.cpp -o compiler.exe
if %ERRORLEVEL% equ 0 (
    echo Build successful. Run: compiler.exe input.c
) else (
    echo Build failed.
    exit /b 1
)
