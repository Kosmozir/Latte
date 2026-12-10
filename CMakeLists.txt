cmake_minimum_required(VERSION 4.0.0)
project(Latte)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
    PRIVATE
        src/main.cc
        src/entry.cc
        include/entry.h
)
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_compile_options(${PROJECT_NAME} PRIVATE -Wall -Werror -Wextra -pedantic)