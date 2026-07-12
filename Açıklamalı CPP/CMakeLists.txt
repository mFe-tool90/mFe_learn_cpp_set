cmake_minimum_required(VERSION 3.20)
project(aciklamali_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ORNEKLER
    01_merhaba_degisken
    02_if_dongu_fonksiyon
    03_ogrenci_sistemi
    04_atm
    05_stok_takip
    06_pointer_class_raii
)

foreach(ORNEK IN LISTS ORNEKLER)
    add_executable(${ORNEK} ${ORNEK}.cpp)
    if(MSVC)
        target_compile_options(${ORNEK} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${ORNEK} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()

