@echo off
echo Setting up Hollow Knight PvP Clone...
echo.

REM Check if SFML is already present
if exist "lib\SFML-2.6.1\include\SFML\Graphics.hpp" (
    echo SFML already installed.
    goto :build
)

REM Check for SFML in environment variable
if defined SFML_ROOT (
    if exist "%SFML_ROOT%\include\SFML\Graphics.hpp" (
        echo SFML found at SFML_ROOT: %SFML_ROOT%
        goto :build
    )
)

echo.
echo ==========================================
echo SFML NOT FOUND - MANUAL SETUP REQUIRED
echo ==========================================
echo.
echo Please download and install SFML 2.6.1:
echo.
echo Option 1 - Manual Download:
echo   1. Go to: https://www.sfml-dev.org/download/sfml/2.6.1/
echo   2. Download: "GCC 64-bit" version (for MinGW)
echo              OR "Visual C++ 17 (2022) - 64-bit" (for Visual Studio)
echo   3. Extract to: %CD%\lib\SFML-2.6.1\
echo.
echo Option 2 - Using vcpkg:
echo   vcpkg install sfml:x64-windows
echo.
echo Option 3 - Set Environment Variable:
echo   Set SFML_ROOT to your SFML installation path
echo.
echo ==========================================
echo.

REM Try to open browser for download
start https://www.sfml-dev.org/download/sfml/2.6.1/

pause
exit /b 1

:build
echo.
echo Now building the project...
call build.bat
