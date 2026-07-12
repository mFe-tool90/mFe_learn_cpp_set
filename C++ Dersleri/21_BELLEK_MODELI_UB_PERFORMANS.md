# 21 — Bellek Modeli, Tanımsız Davranış ve Performans

C++ performans ve donanım kontrolü verir; bunun karşılığında yaşam süresi, sınır ve eşzamanlılık kurallarını ihlal eden bazı kodlar için sonuç tanımlamaz. **Undefined behavior (UB)**, yalnız çökme demek değildir: Program bazen çalışabilir, farklı optimizasyonda bozulabilir veya güvenlik açığına dönüşebilir.

## Yaygın UB kaynakları

    int dizi[3]{1, 2, 3};
    std::cout << dizi[3];       // sınır dışı

    int* p = nullptr;
    std::cout << *p;            // null dereference

    int* sarkan;
    {
        int yerel{42};
        sarkan = &yerel;
    }
    std::cout << *sarkan;       // yaşam süresi bitti

İşaretli tam sayı taşması ve data race de UB olabilir. Derleyici “bu olamaz” varsayımıyla kodu optimize edebilir; sonradan kontrol koymuş olman her zaman korumaz.

## Tanımlı ama şaşırtıcı davranış

Unsigned taşma modüler olarak tanımlıdır, fakat boyut hesabında güvenlik açığına yol açabilir. Kayan nokta hassasiyeti sınırlıdır. Implementation-defined davranışta derleyici/platform seçim yapar ve belgeler; unspecified davranışta izinli seçeneklerden biri seçilir. Bu terimleri UB ile karıştırma.

## Bellek yerelliği

CPU cache, yakın adreslere erişimi sever. vector elemanları bitişik olduğundan ardışık gezme genellikle hızlıdır. Her nesneyi ayrı heap tahsisinde tutan pointer ağı, cache miss ve allocation maliyeti yaratabilir.

    struct Dusman {
        Pozisyon konum;
        Hız hiz;
        int can;
    };

AoS biçimi tek düşmanın bütün alanlarını birlikte kullanıyorsan iyi olabilir. Yalnız binlerce konumu işliyorsan SoA biçimi ayrı pozisyon dizileriyle daha iyi yerellik sunabilir. Kararı profiler verisiyle ver.

## Ölçmeden optimizasyon yok

1. Gerçekçi iş yükü belirle.
2. Release build ile profil çıkar.
3. En pahalı sıcak noktayı bul.
4. Algoritma/veri yapısı düzeyinde iyileştir.
5. Aynı testlerle doğruluk ve performansı yeniden ölç.

Mikro benchmarkta sabit disk, ısınma, turbo frekansı, debug çıktısı ve optimizer etkileri sonucu bozar.

## Allocation azaltma

reserve, nesne havuzu veya arena bazı yoğun sistemlerde işe yarar; fakat kendi allocatorını erken yazmak karmaşıklık getirir. Önce gereksiz kopyayı, yanlış containerı ve O(n²) algoritmayı düzelt. std::pmr kaynakları, gerçekten ölçülmüş allocation baskısında incelenebilir.

## Sanitizer ve araçlar

- AddressSanitizer: sınır, use-after-free gibi bellek hataları.
- UndefinedBehaviorSanitizer: bazı UB türleri.
- ThreadSanitizer: veri yarışları, desteklenen platformlarda.
- Profiler: CPU zamanı, allocation ve cache davranışı.

Araçlar bütün hataları kanıtlayamaz; testin çalıştırmadığı yol incelenmez.

## Sık yapılan hatalar

- “Debug'da çalıştı” sonucunu doğruluk kanıtı sanmak.
- Pointer aritmetiğini container sınırı dışında yapmak.
- Performans için const_cast veya reinterpret_cast ile kuralları aşmak.
- Profiler olmadan inline, branch hint veya custom allocator eklemek.
- Hız uğruna doğruluk testini kaldırmak.

## Alıştırmalar

1. Sınır dışı erişimi AddressSanitizer ile yakala.
2. AoS ve SoA düzenlerini büyük konum güncellemesinde ölç.
3. vector reserve etkisini farklı eleman boyutlarında karşılaştır.
4. Bir eski projeyi profiler ile inceleyip yalnız kanıtlanan tek sıcak noktayı iyileştir.

Sonraki ders: [Modern C++20/23 araçları](22_MODERN_CPP20_23.md).
