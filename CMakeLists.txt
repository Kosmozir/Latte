cmake_minimum_required(VERSION 4.0.0)
project(latte)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v7.0.3
)
FetchContent_MakeAvailable(ftxui)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
    PRIVATE
        src/main.cc
        src/entry.cc
        src/notebook.cc
        src/interactiveui.cc

        include/entry.h
        include/notebook.h
        include/interactiveui.h
)
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ftxui::ftxui
)

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Werror -Wextra -pedantic)