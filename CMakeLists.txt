# Author: Koorosh Nobakhtfar
# Created: 2026-11-19
#
# Copyright (C) 2026 Koorosh Nobakhtfar
# SPDX-License-Identifier: GPL-3.0-only

# Specify the minimum CMake version required to build the project.
cmake_minimum_required(VERSION 4.3)

# Define the project and enable C++ as its programming language.
project(Autumn_Leaves LANGUAGES CXX)

# Reject unsupported platforms during configuration.
if(NOT WIN32)
    message(FATAL_ERROR "Autumn Leaves currently supports only Windows.")
endif()

# Enforce the C++17 standard without compiler-specific extensions.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Create the executable from the source file.
add_executable(Autumn_Leaves main.cpp)

# Copy runtime DLLs when building on Windows with the GNU compiler (MinGW).
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

    # Locate the MinGW installation directory containing the compiler
    # and its runtime DLLs.
    get_filename_component(
            MINGW_BIN_DIR
            "${CMAKE_CXX_COMPILER}"
            DIRECTORY
    )

    # Copy the required runtime DLLs to the executable's output directory
    # after a successful build, allowing it to run without a MinGW installation.
    # Existing DLLs are replaced only if their contents differ.
    add_custom_command(TARGET Autumn_Leaves POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll"
            "${MINGW_BIN_DIR}/libstdc++-6.dll"
            "${MINGW_BIN_DIR}/libwinpthread-1.dll"
            "$<TARGET_FILE_DIR:Autumn_Leaves>"
            COMMENT "Copying MinGW runtime DLLs"
            VERBATIM
    )
endif()