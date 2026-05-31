@echo off
REM Compile single-file project using Visual Studio Build Tools (MSVC)
set "VSCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"

if not exist "%VSCMD%" (
    echo Visual Studio Build Tools not found.
    echo Install "Desktop development with C++" from Visual Studio Installer.
    exit /b 1
)

call "%VSCMD%" >nul
cl /EHsc /std:c++17 /W4 main.cpp /Fe:infrastructure.exe
if %ERRORLEVEL% EQU 0 (
    echo Build successful: infrastructure.exe
    echo Run with: infrastructure.exe
) else (
    echo Build failed.
    exit /b 1
)
