# 30 — Derleme Modeli, Başlıklar, namespace ve ODR

Küçük tek dosyalı örneklerde derleme ayrıntıları görünmez. Proje büyüdüğünde aynı ismin iki kez tanımlanması, eksik sembol ve yavaş derleme sorunlarını çözmek için translation unit modelini anlamalısın.

## Translation unit

Her .cpp dosyası, ön işlemcinin include ettiği başlık metinleriyle birlikte ayrı bir translation unit olarak derlenir. Derleyici o anda diğer .cpp dosyalarının gövdesini görmez. Sonra linker nesne dosyalarını birleştirir.

    // Matematik.hpp
    #pragma once
    int topla(int a, int b);

    // Matematik.cpp
    #include "Matematik.hpp"
    int topla(int a, int b) { return a + b; }

    // main.cpp
    #include "Matematik.hpp"
    int main() { return topla(2, 3); }

Başlık bildirim, kaynak tanım taşır. Linker “unresolved external” diyorsa bildirim görünmüş ama uygun tanım linke girmemiş veya imza eşleşmemiş olabilir.

## Include guard

#pragma once yaygın desteklenir. Tam taşınabilir klasik biçim:

    #ifndef PROJE_MATEMATIK_HPP
    #define PROJE_MATEMATIK_HPP

    int topla(int a, int b);

    #endif

Guard aynı başlığın bir translation unit içinde tekrar işlenmesini önler. Fakat farklı .cpp dosyalarında aynı non-inline tanımı başlığa koyarsan linker çakışması hâlâ oluşur.

## One Definition Rule

ODR kabaca, programdaki varlıkların izin verilen sayıda ve uyumlu tanıma sahip olması kuralıdır. Başlıkta tanımlanan küçük fonksiyon inline olabilir:

    inline int ikiKati(int x) { return x * 2; }

Class gövdesi içinde tanımlanan fonksiyon örtük inline'dır. C++17 inline variable, başlıkta paylaşılan değişken tanımına izin verir:

    inline constexpr int surum{1};

inline yalnız performans isteği değildir; ODR/linkage anlamı vardır.

## İç ve dış linkage

Kaynak dosyasına özel yardımcıları unnamed namespace içine koy:

    namespace {
        int yerelYardimci(int x) { return x + 1; }
    }

static de namespace kapsamındaki isme internal linkage verebilir, fakat unnamed namespace modern C++'ta daha genel seçimdir. Public isimleri proje namespace'i altında tut:

    namespace akademi::matematik {
        int topla(int, int);
    }

Başlık dosyasında using namespace yazma; include eden herkesin isim alanını kirletir.

## Forward declaration

Bir başlık yalnız pointer veya referans tutuyorsa tam class tanımı yerine forward declaration derleme bağımlılığını azaltabilir:

    class Motor;

    class Araba {
        Motor* motor_;
    };

Değer üyesi, base class veya sizeof gereken yerde tam tanım gerekir. Include-what-you-use ilkesi, başlığın kullandığı türü tesadüfen başka başlıktan almak yerine doğrudan bildirmesini/include etmesini hedefler.

## Sık yapılan hatalar

- .cpp dosyasını include etmek.
- Non-inline global değişkeni başlıkta tanımlamak.
- İmzada const veya namespace farkı yüzünden linker hatası almak.
- Başlıkta using namespace std yazmak.
- Döngüsel include sorununu bütün sınıfları tek başlığa toplayarak gizlemek.

## Alıştırmalar

1. Tek dosyalı projeyi iki başlık ve üç .cpp dosyasına böl.
2. Bilerek ODR ihlali üret, linker mesajını kaydet ve inline ile doğru biçimde düzelt.
3. Başlık bağımlılık grafiğini çizip gereksiz iki include'u forward declaration ile azalt.
4. Public ve detail namespace'leri olan küçük kütüphane düzeni kur.

Sonraki ders: [Operatör aşırı yükleme ve dönüşüm](31_OPERATOR_OVERLOAD_DONUSUM.md).
