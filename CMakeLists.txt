# Init CMake (require at least version 3.22)
CMAKE_MINIMUM_REQUIRED(VERSION 3.22)

# Project name and version
PROJECT(dv-example-cpp
	VERSION 1.0.0
	LANGUAGES C CXX)

FIND_PACKAGE(dv 1.5.0 REQUIRED)

# Compile this module (standard C++ file, no additional dependencies)
ADD_LIBRARY(example SHARED ExampleModule.cpp)

SET_TARGET_PROPERTIES(example
	PROPERTIES
	PREFIX "user_"
)

TARGET_COMPILE_OPTIONS(example PRIVATE ${SYSTEM_WARN_CXX_FLAGS})

TARGET_LINK_LIBRARIES(example PRIVATE dv::sdk)

INSTALL(TARGETS example DESTINATION ${DV_MODULES_DIR})
