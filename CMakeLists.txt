#*******************************************************************************
#  Implementation of QR code generator
#
#  Filename   : CMakeLists.txt
#  Description:
#    This C++ program implements a simple QR code generator.
#
#    This file specifies the CMake sources and target, and CPack info.
#
#  Change log:
#    2026-12-28  KSM  Initial version 1.0.0
#
#  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
#
#  Licensed under the MIT License. See the LICENSE file in the project root
#  for full license information.
#*******************************************************************************

# ==========================================
# CMAKE SECTION
# ==========================================

cmake_minimum_required(VERSION 3.15)

# Set the internal project identifier
project(QR_generator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generate QR_gen_version.h from the template
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/QR_gen_version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/QR_gen_version.h"
)

# Target environment explicit routing
set(wxWidgets_ROOT_DIR "C:/Tools/wxWidgets")
set(wxWidgets_USE_STATIC ON)

# Point CMake directly to the compiled MSVC static library binaries folder.
# (If your build is 64-bit, this folder is usually named "vc_x64_lib" instead of "vc_lib")
set(wxWidgets_LIB_DIR "C:/Tools/wxWidgets/lib/vc_x64_lib")
set(wxWidgets_CONFIGURATION msvc)

# Find your wxWidgets installation
find_package(wxWidgets REQUIRED COMPONENTS net core base)
include(${wxWidgets_USE_FILE})

# Gather all source files in the root folder
set(SOURCES
	"src/qrcodegen/qrcodegen.cpp"
    "src/main.cpp"
    "src/QR_gen_frame.cpp"
    "src/generated/QR_generator_ui.cpp"
    "src/QR_gen_panel.cpp"
    "src/QR_gen_app.rc"
)

# This routes the executable to ../dist/debug or ../dist/release based on the active variant
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/dist/debug")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/dist/release")

# Define the final executable name
add_executable(QR_generator WIN32 ${SOURCES})

# Add MSVC-specific compiler options for your executable target
if(MSVC)
    target_compile_options(QR_generator PRIVATE /utf-8)
endif()

# Include directory helper for the subdirectory files
#target_include_directories(QR_generator PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_include_directories(QR_generator PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/generated")
target_include_directories(QR_generator PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/qrcodegen")
target_include_directories(QR_generator PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

# Link the compiled wxWidgets libraries to your executable
target_link_libraries(QR_generator PRIVATE ${wxWidgets_LIBRARIES})

# install the executable
install(TARGETS QR_generator DESTINATION .)


# ==========================================
# CPACK SECTION
# ==========================================

# Includes standard MSVC/system runtime library dlls (like vcruntime140.dll)
# comment out to disable
include(InstallRequiredSystemLibraries)

# Configure packaging details
set(CPACK_PACKAGE_NAME "QR_generator")
set(CPACK_PACKAGE_VENDOR "WWES")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "QR Generator")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")

# Choose installer formats (e.g., ZIP archive and NSIS setup wizard for Windows)
set(CPACK_GENERATOR "ZIP")

# Set the destination
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/dist")

# Finally, generate the packaging targets
include(CPack)


#*******************************************************************************
#  Copyright © 2027 Kerry S Martin, wssm243@gmail.com
#  Licensed under the MIT License. See the LICENSE file in the project root
#  for full license information.
#*******************************************************************************