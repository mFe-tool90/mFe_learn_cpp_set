# 18 — CMake, Git, Test ve Kod Kalitesi

Profesyonel proje yalnız kaynak dosyalarından ibaret değildir. Başkasının tek komutla derleyebilmesi, davranışın testle doğrulanması ve değişiklik geçmişinin anlaşılması gerekir.

## Önerilen küçük proje yapısı

    HarcamaAnaliz/
      CMakeLists.txt
      README.md
      include/harcama/Rapor.hpp
      src/Rapor.cpp
      src/main.cpp
      tests/RaporTests.cpp

Başlıkları include, uygulamaları src, testleri tests altında tutmak büyümeyi kolaylaştırır. Her projeyi aynı kalıba zorlamak gerekmez; sınırlar görünür olsun.

## Temel CMake

    cmake_minimum_required(VERSION 3.24)
    project(HarcamaAnaliz VERSION 1.0 LANGUAGES CXX)

    add_executable(harcama
        src/main.cpp
        src/Rapor.cpp
    )

    target_compile_features(harcama PRIVATE cxx_std_20)
    target_include_directories(harcama PRIVATE include)

Modern CMake hedef odaklıdır. Global flags ve include yolları yerine target_compile_features, target_link_libraries ve target_include_directories ile gereksinimi hedefe bağla.

Derleme:

    cmake -S . -B build
    cmake --build build --config Debug
    ctest --test-dir build --output-on-failure

build klasörünü Git'e ekleme; .gitignore kullan.

## Testin yapısı

İyi bir test:

- Tek davranışı açık isimle anlatır.
- Girdiyi hazırlar.
- Davranışı çalıştırır.
- Gözlenebilir sonucu doğrular.
- Başka testlerin sırasına bağlı değildir.

Örnek düşünce:

    void bosSepetinToplamiSifirdir()
    {
        Sepet sepet;
        assert(sepet.toplam() == 0);
    }

assert öğretici küçük testte yeterli olabilir; gerçek projede Catch2, GoogleTest veya doctest gibi bir test çatısı raporlama sağlar. Kritik iş mantığını kullanıcı arayüzünden ayırırsan test etmek kolaylaşır.

## Git alışkanlığı

Her commit tek anlaşılır değişiklik taşısın:

    git add src/Rapor.cpp tests/RaporTests.cpp
    git commit -m "Kategori toplamı hesabını ekle"

“son”, “düzeltme2” gibi mesajlar geçmişi anlatmaz. Branch üzerinde çalış, değişiklikleri incele, gizli anahtar ve build çıktısı commit etme. Git yedektir ama tek yedek planı değildir; uzak depo kullan.

## Kalite araçları

- Derleyici uyarıları: GCC/Clang için -Wall -Wextra -Wpedantic; MSVC için /W4.
- Formatter: clang-format.
- Statik analiz: clang-tidy ve MSVC analiz araçları.
- Sanitizer: AddressSanitizer ve UndefinedBehaviorSanitizer desteklenen ortamda.
- CI: Her push/PR'da temiz derleme ve test.

Araç uyarısını körlemesine susturma. Önce nedenini anla; gerçekten yanlış pozitifse dar kapsamlı ve belgeli bastır.

## Sık yapılan hatalar

- Yalnız kendi bilgisayarındaki IDE dosyalarına güvenmek.
- Testi implementasyon ayrıntısına bağlamak.
- Tek committe biçimlendirme, yeniden adlandırma ve özellik karıştırmak.
- API anahtarını repoya göndermek.
- Debug ve Release farklarını hiç test etmemek.

## Alıştırmalar

1. Önceki mini projelerden birine CMake ekle.
2. Üç normal, iki sınır ve bir hata testi yaz.
3. Temiz build klasöründe sıfırdan derleme talimatını doğrula.
4. [Harcama analiz mini projesini](KURS_HARITASI.md) tamamlayıp README yaz.

Resmî devam kaynakları: [CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/) ve [Git kitabı](https://git-scm.com/book/tr/v2).

Sonraki ders: [Veri yapıları, algoritmalar ve karmaşıklık](19_VERI_YAPILARI_ALGORITMA_KARMASIKLIK.md).
