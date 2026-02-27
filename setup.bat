@echo off
echo Setting up Hollow Knight PvP Clone...
echo.

REM Check if SFML is already present
if exist "lib\SFML-2.6.1" (
    echo SFML already installed.
    goto :build
)

REM Download SFML
echo Downloading SFML 2.6.1...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/SFML/SFML/releases/download/2.6.1/SFML-2.6.1-windows-gcc-64-bit.zip' -OutFile 'lib\sfml.zip' -UseBasicParsing"

if errorlevel 1 (
    echo Failed to download SFML automatically.
    echo.
    echo Please manually download SFML 2.6.1:
    echo 1. Go to https://www.sfml-dev.org/download/sfml/2.6.1/
    echo 2. Download "GCC 64-bit" version
    echo 3. Extract to lib\SFML-2.6.1\
    echo.
    pause
    exit /b 1
)

REM Extract SFML
echo Extracting SFML...
powershell -Command "Expand-Archive -Path 'lib\sfml.zip' -DestinationPath 'lib' -Force"

REM Clean up
del lib\sfml.zip

echo SFML installed successfully!

:build
echo.
echo Now building the project...
call build.bat
