cmake_minimum_required(VERSION 3.20)
project(dosya_indeksleyici LANGUAGES CXX)

add_executable(dosya_indeksleyici main.cpp)
target_compile_features(dosya_indeksleyici PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(dosya_indeksleyici PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(dosya_indeksleyici PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MINGW)
    target_link_options(dosya_indeksleyici PRIVATE -municode)
endif()
