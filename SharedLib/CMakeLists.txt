cmake_minimum_required(VERSION 3.20)

set(TARGET_NAME SharedLib)

project(${TARGET_NAME} LANGUAGES C CXX)

add_library(${TARGET_NAME} INTERFACE
		ShortTypes.h
		SharedLib.h
		SharedMath.h
)

target_include_directories(${TARGET_NAME} INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}
)