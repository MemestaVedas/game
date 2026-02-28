cmake_minimum_required(VERSION 3.16)
project(HollowKnightPvP VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)
include_directories(lib/websocketpp)
include_directories(lib/json/include)

# SFML Configuration
# Option 1: Set SFML_ROOT environment variable or CMake variable
# Option 2: Place SFML in lib/SFML-2.6.1
# Option 3: Use vcpkg (it will find SFML automatically)

if(NOT DEFINED SFML_ROOT)
    # Check common locations
    if(EXISTS "${CMAKE_SOURCE_DIR}/lib/SFML-2.6.1/include/SFML/Graphics.hpp")
        set(SFML_ROOT "${CMAKE_SOURCE_DIR}/lib/SFML-2.6.1")
    elseif(EXISTS "$ENV{SFML_ROOT}/include/SFML/Graphics.hpp")
        set(SFML_ROOT "$ENV{SFML_ROOT}")
    endif()
endif()

if(SFML_ROOT)
    message(STATUS "SFML_ROOT: ${SFML_ROOT}")
    set(CMAKE_PREFIX_PATH ${SFML_ROOT})
endif()

# Try to find SFML
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

# If not found via find_package, try manual configuration
if(NOT SFML_FOUND)
    if(SFML_ROOT AND EXISTS "${SFML_ROOT}/include/SFML/Graphics.hpp")
        message(STATUS "Configuring SFML manually from ${SFML_ROOT}")
        include_directories("${SFML_ROOT}/include")
        link_directories("${SFML_ROOT}/lib")
        set(SFML_LIBRARIES sfml-graphics sfml-window sfml-system)
        set(SFML_FOUND TRUE)
    endif()
endif()

if(NOT SFML_FOUND)
    message(FATAL_ERROR "SFML not found! Please install SFML:\n"
        "Option 1: Download from https://www.sfml-dev.org/download/sfml/2.6.1/\n"
        "         Extract to ${CMAKE_SOURCE_DIR}/lib/SFML-2.6.1\n"
        "Option 2: Set SFML_ROOT environment variable to your SFML path\n"
        "Option 3: Install via vcpkg: vcpkg install sfml:x64-windows")
endif()

set(SFML_LIBRARIES sfml-graphics sfml-window sfml-system)

# Source files
file(GLOB_RECURSE SOURCES src/*.cpp)
# Exclude NetworkManager for now (requires Boost)
list(REMOVE_ITEM SOURCES "${CMAKE_SOURCE_DIR}/src/NetworkManager.cpp")

# Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    ${SFML_LIBRARIES}
    ws2_32  # Windows sockets for WebSocket++
)

# Copy SFML DLLs on Windows
if(WIN32 AND EXISTS "${SFML_ROOT}/bin")
    file(GLOB SFML_DLLS "${SFML_ROOT}/bin/*.dll")
    foreach(DLL ${SFML_DLLS})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${DLL} $<TARGET_FILE_DIR:${PROJECT_NAME}>
        )
    endforeach()
endif()

# Copy assets to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)
