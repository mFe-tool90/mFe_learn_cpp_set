cmake_minimum_required(VERSION 3.20)
project(not_defteri LANGUAGES CXX)

add_executable(not_defteri main.cpp)
target_compile_features(not_defteri PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(not_defteri PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(not_defteri PRIVATE -Wall -Wextra -Wpedantic)
endif()

