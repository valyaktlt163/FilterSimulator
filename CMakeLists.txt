cmake_minimum_required(VERSION 3.14)
project(FilterSimulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

add_executable(filter_sim
    src/main.cpp
    src/Signal.cpp
    src/Circuit.cpp
    src/Analyzer.cpp
    src/CsvExporter.cpp
)
