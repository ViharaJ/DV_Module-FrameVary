cmake_minimum_required(VERSION 3.1.0)

set(CMAKE_CXX_STANDARD 17)

# General build settings
IF (NOT CMAKE_BUILD_TYPE)
    SET(CMAKE_BUILD_TYPE "Release" CACHE STRING "Possible build types: None Debug Release RelWithDebInfo MinSizeRel")
ENDIF()

# Set default prefix to /usr
IF (NOT CMAKE_INSTALL_PREFIX AND UNIX AND NOT APPLE)
    SET(CMAKE_INSTALL_PREFIX "/usr" CACHE STRING "CMake default install prefix, set to /usr on Unix/Linux")
ENDIF()

# Project version
project(dv_example_module_cpp C CXX)
set(PROJECT_VERSION_MAJOR 1)
set(PROJECT_VERSION_MINOR 0)
set(PROJECT_VERSION_PATCH 0)
set(PROJECT_VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH})

add_definitions(-DMODULE_NAME=${PROJECT_NAME})

# Define installation paths
include(GNUInstallDirs)

# Custom CMake base module
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH}
        ${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_DATAROOTDIR}/caer /usr/${CMAKE_INSTALL_DATAROOTDIR}/caer /usr/local/${CMAKE_INSTALL_DATAROOTDIR}/caer
        ${CMAKE_INSTALL_PREFIX}/share/caer /usr/share/caer /usr/local/share/caer)


include(caer-base)
caer_setup(true)
include(FindPkgConfig)

# Set include/library paths for successive compilation.
include_directories(${CAER_INCDIRS})
link_directories(${CAER_LIBDIRS})

message(STATUS "Include directories: ${CAER_INCDIRS}")
message(STATUS "Link directories: ${CAER_LIBDIRS}")

set(DV_MODULES_DIR /usr/share/dv/modules)

# Set full RPATH, modules are libraries for cAER
set(CMAKE_INSTALL_RPATH ${DV_MODULES_DIR})

# Add files to compile
add_library(${PROJECT_NAME} SHARED ExampleModule.cpp ExampleModule.h)

target_link_libraries(${PROJECT_NAME} ${CAER_LIBS})


install(TARGETS ${PROJECT_NAME} DESTINATION ${DV_MODULES_DIR})
