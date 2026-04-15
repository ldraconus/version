cmake_minimum_required(VERSION 3.21)
project(version LANGUAGES CXX)

if(POLICY CMP0169)
    cmake_policy(SET CMP0169 OLD)
endif()

# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Qt setup
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
    PrintSupport
    TextToSpeech
)
qt_standard_project_setup()


# Include directories
if (UNIX)
else()
    if(MSVC)
        include_directories(
            E:/QtSource/include
            E:/QtSource/libzip/build
            E:/QtSource/libzip/lib
            E:/QtSource/vcpkg/packages/hunspell_x64-windows/include
            ${CMAKE_SOURCE_DIR}
        )
    else()
        include_directories(
            E:/QtSource/include
            E:/QtSource/libzip/build
            E:/QtSource/libzip/lib
            E:/QtSource/Spelling/hunspell
            E:/QtSource/Spelling/parsers
            E:/QtSource/Spelling/tools
            ${CMAKE_SOURCE_DIR}
        )
    endif()
endif()

# Sources
set(SOURCES
    main.cpp
)

# Add executable
qt_add_executable(version
    ${SOURCES}
)


