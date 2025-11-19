@echo off
REM Script para compilar y ejecutar el proyecto AST

echo Compilando el proyecto AST...
g++ -o traductor traductor.cpp ast.cpp checker.cpp error.cpp lexer.cpp parser.cpp symtable.cpp -std=c++17

if %errorlevel% neq 0 (
    echo Error en la compilacion
    exit /b 1
)

echo.
echo Compilacion exitosa!
echo.
echo Ejecutando programa con teste_conversion.cpp...
echo.

if "%1"=="" (
    .\traductor Testes\teste_conversion.cpp
) else (
    .\traductor %1
)
