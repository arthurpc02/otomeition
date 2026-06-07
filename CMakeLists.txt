cmake_minimum_required(VERSION 3.16)

project(firmware_lab_sim C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(firmware_core
    src/board.c
    src/flash.c
    src/gpio.c
    src/sensor.c
)

target_include_directories(firmware_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(firmware_core
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_executable(firmware_lab src/main.c)

target_link_libraries(firmware_lab PRIVATE firmware_core)

target_compile_options(firmware_lab
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
