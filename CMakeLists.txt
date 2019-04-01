# Init CMake (require at least version 2.8.12)
CMAKE_MINIMUM_REQUIRED(VERSION 2.8.12)

# General build settings
IF (NOT CMAKE_BUILD_TYPE)
    SET(CMAKE_BUILD_TYPE "Release" CACHE STRING "Possible build types: None Debug Release RelWithDebInfo MinSizeRel")
ENDIF()

IF (NOT CMAKE_INSTALL_PREFIX)
    IF (UNIX AND NOT APPLE)
        SET(CMAKE_INSTALL_PREFIX "/usr" CACHE STRING "CMake default install prefix, set to /usr on Unix/Linux")
    ELSE()
        MESSAGE(FATAL_ERROR "CMAKE_INSTALL_PREFIX is not set")
    ENDIF()
ENDIF()

# Project name and version
PROJECT(dv-example-cpp C CXX)
SET(PROJECT_VERSION_MAJOR 1)
SET(PROJECT_VERSION_MINOR 9)
SET(PROJECT_VERSION_PATCH 9)
SET(PROJECT_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH})

# Define installation paths
INCLUDE(GNUInstallDirs)

# Custom CMake base module
SET(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH}
        ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_DATAROOTDIR}/dv /usr/${CMAKE_INSTALL_DATAROOTDIR}/dv
        ${CMAKE_INSTALL_PREFIX}/share/dv /usr/share/dv
        /usr/local/${CMAKE_INSTALL_DATAROOTDIR}/dv /usr/local/share/dv)

# Basic setup
INCLUDE(dv-modules)
DV_MODULE_SETUP()

# Set include/library paths for successive compilation.
INCLUDE_DIRECTORIES(${DV_INCDIRS})
LINK_DIRECTORIES(${DV_LIBDIRS})

MESSAGE(STATUS "Include directories: ${DV_INCDIRS}")
MESSAGE(STATUS "Link directories: ${DV_LIBDIRS}")

# Set full RPATH, modules are libraries for DV
SET(CMAKE_INSTALL_RPATH ${DV_MODULES_DIR})

# Compile this module (standard C++ file, no additional dependencies)
ADD_LIBRARY(example SHARED ExampleModule.cpp)

SET_TARGET_PROPERTIES(example
        PROPERTIES
        PREFIX "user_"
        )

TARGET_LINK_LIBRARIES(example ${DV_LIBS})

INSTALL(TARGETS example DESTINATION ${DV_MODULES_DIR})
