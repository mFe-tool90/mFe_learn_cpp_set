# 35 — İleri Test, Fuzzing ve Benchmark

Örnek tabanlı unit test belirli girişleri doğrular. Property test genel bir özelliği, fuzzing ise çok sayıda beklenmedik byte dizisinde güvenlik ve sağlamlığı arar. Benchmark performans iddiasını ölçer. Bu araçlar birbirinin yerine geçmez.

## Test piramidi

- Unit: Küçük ve hızlı iş kuralı.
- Integration: Dosya, ağ, veritabanı veya modüllerin birlikte çalışması.
- End-to-end: Kullanıcının gerçek akışı.
- Smoke: Release paketinin başlayıp temel işi yapması.

Unit test çok olsun diye private fonksiyonları açma; public davranışı test et. Integration testte geçici klasör/port kullan ve test sonrasında RAII ile temizle.

## Property-based düşünce

Bir sıralama algoritması için yalnız örnek liste değil:

- Çıktı sıralıdır.
- Çıktı boyutu girdiye eşittir.
- Her değerin çokluğu korunur.
- İkinci kez sıralama sonucu değiştirmez.

Framework rastgele birçok girdi üretir ve hata bulunca küçültmeye çalışır. Özelliği yanlış tanımlarsan test yanlış güven verir.

## Fuzz hedefi

Parser iyi fuzz hedefidir:

    extern "C" int LLVMFuzzerTestOneInput(
        const std::uint8_t* veri, std::size_t boyut)
    {
        std::span<const std::byte> girdi{
            reinterpret_cast<const std::byte*>(veri), boyut};
        (void)mesajCoz(girdi);
        return 0;
    }

Fuzzer; sanitizer ile crash, taşma ve use-after-free arar. Hedef deterministik, hızlı ve dış ağa/disk durumuna bağımsız olmalı. Corpus gerçekçi küçük örnekler içerir. Bulunan girdiyi regression test olarak sakla.

Fuzzer yalnız “çökmedi”yi gözleyebilir; yanlış yetkilendirme gibi mantık sonucu için oracle/property gerekir.

## Benchmark

    auto baslangic = std::chrono::steady_clock::now();
    auto sonuc = hesapla(veri);
    sonucuTuket(sonuc);
    auto bitis = std::chrono::steady_clock::now();

Bu basit ölçüm öğreticidir; güvenilir mikro benchmark için Google Benchmark gibi çatı ısınma, tekrar ve optimizer engellerini yönetir. Yine de:

- Release ve gerçekçi CPU yükü.
- Birden çok örneklem ve dağılım.
- Aynı veri/ön koşul.
- I/O ile hesap süresini ayırma.
- Regresyon eşiğinde gürültü payı.

Ortalama tek başına kuyruk gecikmesini saklar; median ve p95/p99 gereken hizmetlerde önemlidir.

## Mutation ve coverage

Coverage, hangi satır/dalın çalıştığını söyler; doğrulandığını söylemez. Mutation testing koşulu ters çevirme gibi küçük bozulmalar yapar; test hâlâ geçiyorsa doğrulama zayıftır. Coverage hedefini oyunlaştırmak yerine riskli davranışları kapsa.

## Sık yapılan hatalar

- Zaman veya global sıraya bağlı flaky test.
- Fuzz girdisine limitsiz allocation izni vermek.
- Debug build benchmarkını yayınlamak.
- Tek çalıştırmayı yüzde performans iddiası yapmak.
- Coverage yüzde 100 diye hatasız sanmak.

## Alıştırmalar

1. Uzunluk önekli ağ parserı için propertyler yaz.
2. Dosya parserını küçük corpus ve AddressSanitizer ile fuzz et.
3. vector ve unordered_set aramasını güvenilir benchmark çatısıyla karşılaştır.
4. Bir koşulu bilerek boz; mevcut test yakalamıyorsa regression test ekle.

Bu modülden sonra [kurs haritasındaki](KURS_HARITASI.md) yeniden kullanılabilir kütüphane uzmanlık projesine geç.
