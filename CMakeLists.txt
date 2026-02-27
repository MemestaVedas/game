cmake_minimum_required(VERSION 3.16)
project(HollowKnightPvP VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set SFML path - user should set this to their SFML installation
if(NOT DEFINED SFML_ROOT)
    set(SFML_ROOT "${CMAKE_SOURCE_DIR}/lib/SFML-2.6.1")
endif()

# Find SFML
set(CMAKE_PREFIX_PATH ${SFML_ROOT})
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

# Include directories
include_directories(include)
include_directories(lib/websocketpp)
include_directories(lib/json/include)

# If SFML not found, provide instructions
if(NOT SFML_FOUND)
    message(STATUS "SFML not found. Looking in ${SFML_ROOT}")
    # Try to find SFML manually in lib folder
    if(EXISTS "${SFML_ROOT}/include/SFML/Graphics.hpp")
        message(STATUS "Found SFML in lib folder")
        include_directories("${SFML_ROOT}/include")
        link_directories("${SFML_ROOT}/lib")
        set(SFML_LIBRARIES sfml-graphics sfml-window sfml-system)
    else()
        message(FATAL_ERROR "SFML not found! Please:\n"
            "1. Download SFML 2.6.1 from https://www.sfml-dev.org/download.php\n"
            "2. Extract to ${CMAKE_SOURCE_DIR}/lib/SFML-2.6.1\n"
            "3. Or set SFML_ROOT to your SFML installation path")
    endif()
else()
    set(SFML_LIBRARIES sfml-graphics sfml-window sfml-system)
endif()

# Source files
file(GLOB_RECURSE SOURCES src/*.cpp)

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
