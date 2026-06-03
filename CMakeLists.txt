cmake_minimum_required(VERSION 3.20)
project(easyout-receipt-parser VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(receipt_parser
    src/receipt_parser.cpp
    src/receipt_parser_c.cpp
)
target_include_directories(receipt_parser PUBLIC include)
target_compile_options(receipt_parser PRIVATE -Wall -Wextra -Wpedantic)

option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
