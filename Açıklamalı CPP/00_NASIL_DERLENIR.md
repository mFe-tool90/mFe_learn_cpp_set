# Açıklamalı CPP Örnekleri

Bu klasördeki dosyalar tek tek çalışabilen küçük programlardır. Yorumları silmeden önce programı çalıştır, sonra aynı kodu yeni boş dosyaya bakmadan yaz.

Developer PowerShell for Visual Studio içinde tek dosya:

    cl /std:c++20 /EHsc /W4 /utf-8 01_merhaba_degisken.cpp
    .\01_merhaba_degisken.exe

GCC/MinGW:

    g++ -std=c++20 -Wall -Wextra -Wpedantic 01_merhaba_degisken.cpp -o ornek.exe
    .\ornek.exe

CMake ile klasörün tamamı:

    cmake -S . -B build
    cmake --build build --config Debug

## Çalışma yöntemi

1. Programın çıktısını kodu çalıştırmadan tahmin et.
2. Çalıştır ve farkı bul.
3. Her satırı Türkçe cümleyle açıkla.
4. Bir özellik ekle.
5. Bilerek hata üretip debugger ile düzelt.

