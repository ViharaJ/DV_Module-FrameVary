# Init CMake (require at least version 3.22)
CMAKE_MINIMUM_REQUIRED(VERSION 3.22)

# Project name and version
PROJECT(EV-Frame-Vary
	VERSION 1.0.0
	LANGUAGES C CXX)

FIND_PACKAGE(dv 1.5.0 REQUIRED)

# Compile this module (standard C++ file, no additional dependencies)
ADD_LIBRARY(example SHARED FrameVaryModule.cpp)

SET_TARGET_PROPERTIES(example
	PROPERTIES
	PREFIX "vihara_"
	OUTPUT_NAME "frame_vary"
)

TARGET_COMPILE_OPTIONS(example PRIVATE ${SYSTEM_WARN_CXX_FLAGS})

TARGET_LINK_LIBRARIES(example PRIVATE dv::sdk)

INSTALL(TARGETS example DESTINATION ${DV_MODULES_DIR})
