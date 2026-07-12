# 34 — Paket Yönetimi, CI ve Çapraz Platform

Gerçek proje test, log, grafik veya ağ için bağımlılıklar kullanır. Bir kütüphaneyi bilgisayarına elle kopyalamak hızlı başlar ama sürüm ve CI tekrarını bozar.

## Bağımlılık stratejileri

- Sistem paketi: Linux dağıtımı veya işletim sistemi sağlar.
- Paket yöneticisi: vcpkg, Conan gibi araç sürüm/build bilgisi yönetir.
- CMake FetchContent: Kaynağı configure sırasında getirir.
- Git submodule/vendor: Kaynağı repo ilişkisiyle sabitlersin.

Tek doğru yöntem yoktur. Şu sorulara göre seç:

- Offline ve tekrarlanabilir build gerekiyor mu?
- Binary cache var mı?
- Lisans ve güvenlik güncellemesi nasıl izlenecek?
- Kullanıcı kendi bağımlılık sürümünü sağlayacak mı?
- CI ve desteklenen platformlar aynı çözümü kullanabiliyor mu?

Sürümü commit/lockfile ile sabitle. Ana branchin değişken en son halini her buildde çekmek tekrarlanabilir değildir.

## Platform sınırı

    // platform/DosyaIzleyici.hpp
    class IDosyaIzleyici {
    public:
        virtual ~IDosyaIzleyici() = default;
        virtual std::vector<Olay> bekle() = 0;
    };

Windows implementasyonu Win32, Linux implementasyonu inotify kullanabilir. İş mantığı bu ayrıntıyı görmez. Her satırı preprocessor koşuluna boğmak yerine platform kodunu ayrı .cpp dosyalarında ve hedeflerde tut.

    if(WIN32)
      target_sources(uygulama PRIVATE src/windows/DosyaIzleyici.cpp)
    elseif(UNIX)
      target_sources(uygulama PRIVATE src/unix/DosyaIzleyici.cpp)
    endif()

## CI matrix

CI'da en az:

- Temiz configure.
- Debug/Release veya seçilmiş yapılandırmalar.
- GCC/Clang/MSVC'den desteklediklerin.
- Unit test.
- Formatter/statik analiz.
- Uygun ortamda sanitizer.

Matrix'i sonsuza büyütme. README'de desteklenen ve yalnız “best effort” platformları ayır. En eski desteklenen derleyicide dil özelliği ve standart kütüphane desteğini test et.

## Reproducibility

Derleyici, paket sürümü, CMake preset ve seçenekleri kaydet. CMakePresets.json geliştirici ve CI configure ayarlarını adlandırabilir. Tarih, rastgele sıra veya mutlak yerel yolun binary çıktısına girmesi yeniden üretilebilirliği bozabilir.

## Dependency güvenliği

Bağımlılığı eklemeden:

- Bakım ve release geçmişini incele.
- Lisans uyumunu kontrol et.
- Yalnız gereken featureları aç.
- CVE/güvenlik duyurularını izle.
- Hash veya güvenilir kayıt doğrulaması kullan.
- Transitive bağımlılıkları da listele.

## Sık yapılan hatalar

- include ve .lib dosyasını elle proje klasörüne kopyalamak.
- CI'ın yalnız tek debug derlemesi yapması.
- Platform koşullarını iş mantığının her yerine yaymak.
- En yeni C++ özelliğini destek matrisi olmadan kullanmak.
- Paket güncellemesini testsiz otomatik birleştirmek.

## Alıştırmalar

1. Test kütüphanesini seçtiğin paket yöntemiyle sürümü sabit ekle.
2. Windows ve Linux matrix build taslağı oluştur.
3. Platforma özel tek davranışı arayüz arkasına taşı.
4. CMake preset ile developer-debug ve ci-release ayarları tanımla.

Sonraki ders: [İleri test, fuzzing ve benchmark](35_ILERI_TEST_FUZZ_BENCHMARK.md).
