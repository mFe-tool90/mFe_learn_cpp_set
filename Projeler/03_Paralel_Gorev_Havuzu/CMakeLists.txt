cmake_minimum_required(VERSION 3.20)
project(gorev_havuzu LANGUAGES CXX)

add_executable(gorev_havuzu main.cpp)
target_compile_features(gorev_havuzu PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(gorev_havuzu PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(gorev_havuzu PRIVATE -Wall -Wextra -Wpedantic)
endif()

