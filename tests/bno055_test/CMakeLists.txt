cmake_minimum_required(VERSION 3.20.0)

# Add BNO055 driver as external module BEFORE find_package
list(APPEND ZEPHYR_EXTRA_MODULES
    ${CMAKE_CURRENT_SOURCE_DIR}/modules/bno055
)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(bno055_test)

target_sources(app PRIVATE src/main.c)