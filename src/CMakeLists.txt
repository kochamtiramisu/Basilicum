cmake_minimum_required(VERSION 3.13)

if(NOT DEFINED PICO_SDK_PATH)
	set(PICO_SDK_PATH "${CMAKE_CURRENT_SOURCE_DIR}/pico-sdk")
endif()

include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(blink C CXX ASM)

pico_sdk_init()

add_executable(blink main.c)

target_link_libraries(blink
	pico_stdlib
	hardware_gpio
)

pico_add_extra_outputs(blink)