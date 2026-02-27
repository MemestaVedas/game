@echo off
echo Building Hollow Knight PvP Clone...
echo.

REM Create build directory if it doesn't exist
if not exist build mkdir build

REM Navigate to build directory
cd build

REM Run CMake
echo Running CMake...
cmake .. -G "MinGW Makefiles" 2>nul
if errorlevel 1 (
    echo Trying with Visual Studio...
    cmake .. -G "Visual Studio 17 2022" 2>nul
    if errorlevel 1 (
        cmake ..
    )
)

if errorlevel 1 (
    echo CMake configuration failed!
    echo Make sure SFML is installed and CMAKE_PREFIX_PATH is set correctly.
    pause
    exit /b 1
)

REM Build the project
echo.
echo Building project...
cmake --build . --config Release

if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo Build successful!
echo Executable location: build\Release\HollowKnightPvP.exe or build\HollowKnightPvP.exe
echo.
pause
