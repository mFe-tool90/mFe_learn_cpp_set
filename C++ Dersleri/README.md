# Türkçe C++ Dersleri

Bu klasör, daha önce hiç kod yazmamış birinin C++ ile ilk programından başlayıp modern C++, yazılım mimarisi, oyun programlama ve güvenli sistem programlama konularına ilerleyebilmesi için hazırlanmıştır. Metinler özgün Türkçe anlatımdır. Amaç ezberletmek değil; bir kavramın neden var olduğunu, ne zaman kullanılacağını ve hangi hatalara yol açabileceğini örneklerle göstermektir.

Bu eğitim “C++ içindeki her şeyi bitirdim” iddiasında değildir. Dil ve ekosistem çok geniştir. Buradaki rota, sağlam temelden gerçek proje geliştirebilecek seviyeye ulaşmak için seçilmiş kapsamlı bir çekirdektir.

## Nasıl çalışmalısın?

1. Dersleri numara sırasıyla oku.
2. Her örneği kendin yazarak derle. Kopyalayıp çalıştırmak tek başına öğrenmek değildir.
3. Örnekte bir değeri veya koşulu değiştirip sonucu tahmin et.
4. Ders sonundaki alıştırmalardan en az ikisini çöz.
5. Her beş-altı derste bir [kurs haritasındaki](KURS_HARITASI.md) mini projeyi tamamla.
6. Anlamadığın terimi ana paketteki [Terimler Sözlüğü](../Terimler%20Sözlüğü/) bölümünde ara.

Örnekleri C++20 ile derlemek için:

    g++ -std=c++20 -Wall -Wextra -Wpedantic dosya.cpp -o program

Visual Studio kullanıyorsan yeni bir “Console App” projesi oluşturabilir ve dil standardını C++20 seçebilirsin. Uyarıları açık tut; uyarı, program henüz bozulmamışken gelen erken haberdir.

## Ders haritası

### Başlangıç

- [01 — Derleyici, kaynak kod ve ilk program](01_DERLEYICI_VE_ILK_PROGRAM.md)
- [02 — Değişkenler, veri türleri ve giriş/çıkış](02_DEGISKENLER_TURLER_GIRIS_CIKIS.md)
- [03 — Operatörler, tür dönüşümleri ve const](03_OPERATORLER_DONUSUMLER_CONST.md)
- [04 — Koşullar ve karar verme](04_KOSULLAR_VE_KARAR_VERME.md)
- [05 — Döngüler ve kontrollü tekrar](05_DONGULER_VE_KONTROLLU_TEKRAR.md)
- [06 — Fonksiyonlar, kapsam ve referanslar](06_FONKSIYONLAR_KAPSAM_REFERANS.md)
- [07 — Diziler, string ve string_view](07_DIZILER_STRING_STRING_VIEW.md)
- [08 — vector, container ve iterator mantığı](08_VECTOR_CONTAINER_ITERATOR.md)
- [09 — Hata ayıklama, hata yönetimi ve exception](09_HATA_AYIKLAMA_EXCEPTIONS.md)
- [10 — struct, enum ve anlamlı tür tasarımı](10_STRUCT_ENUM_TIP_TASARIMI.md)

### Nesne yönelimli ve modern C++

- [11 — Sınıflar, nesneler ve RAII](11_SINIFLAR_NESNELER_RAII.md)
- [12 — Kalıtım, çok biçimlilik ve composition](12_KALITIM_POLIMORFIZM_COMPOSITION.md)
- [13 — Pointer, bellek ve akıllı pointerlar](13_POINTER_BELLEK_SMART_POINTER.md)
- [14 — Kopyalama, taşıma ve Rule of Zero](14_COPY_MOVE_RULE_OF_ZERO.md)
- [15 — Template, generic programlama ve concepts](15_TEMPLATE_CONCEPTS_GENERIC.md)
- [16 — Lambda, STL algoritmaları ve ranges](16_LAMBDA_ALGORITHM_RANGES.md)
- [17 — Dosyalar, filesystem ve serialization](17_DOSYA_SISTEMI_SERIALIZATION.md)
- [18 — CMake, Git, test ve kod kalitesi](18_CMAKE_GIT_TEST_KALITE.md)

### İleri seviye, proje ve sistem

- [19 — Veri yapıları, algoritmalar ve karmaşıklık](19_VERI_YAPILARI_ALGORITMA_KARMASIKLIK.md)
- [20 — Thread, mutex, async ve atomic](20_THREAD_MUTEX_ASYNC_ATOMIC.md)
- [21 — Bellek modeli, tanımsız davranış ve performans](21_BELLEK_MODELI_UB_PERFORMANS.md)
- [22 — Modern C++20/23 araçları](22_MODERN_CPP20_23.md)
- [23 — Mimari, SOLID ve tasarım desenleri](23_MIMARI_DESENLER_SOLID.md)
- [24 — Oyun programlama için C++ ve ECS](24_OYUN_PROGRAMLAMA_ECS_MATEMATIK.md)
- [25 — Windows sistem programlamaya giriş](25_WINDOWS_SISTEM_PROGRAMLAMA.md)
- [26 — Ağ programlama ve protokol düşüncesi](26_AG_PROGRAMLAMA.md)
- [27 — Güvenli ve dayanıklı C++](27_GUVENLI_CPP.md)
- [28 — Windows kernel sürücüsü öğrenme yolu](28_KERNEL_DRIVER_YOL_HARITASI.md)
- [29 — Portföy, sürümleme ve açık kaynak hazırlığı](29_PORTFOLYO_RELEASE_DOKUMANTASYON.md)

### Derinleşme modülleri

- [30 — Derleme modeli, başlıklar, namespace ve ODR](30_DERLEME_MODELI_BASLIKLAR_ODR.md)
- [31 — Operatör aşırı yükleme ve dönüşüm tasarımı](31_OPERATOR_OVERLOAD_DONUSUM.md)
- [32 — constexpr ve compile-time programlama](32_CONSTEXPR_COMPILE_TIME.md)
- [33 — Statik/dinamik kütüphane, ABI ve C uyumu](33_KUTUPHANE_ABI_C_UYUMU.md)
- [34 — Paket yönetimi, CI ve çapraz platform](34_PAKET_CI_CAPRAZ_PLATFORM.md)
- [35 — İleri test, fuzzing ve benchmark](35_ILERI_TEST_FUZZ_BENCHMARK.md)

## Bir dersi bitirdim diyebilmek için

- Örneği bakmadan tekrar yazabiliyor musun?
- Kodun her satırının görevini kendi cümlenle anlatabiliyor musun?
- En az bir hatalı girdiyi ele aldın mı?
- Derleyici uyarısız çalışıyor mu?
- Aynı kavramı küçük başka bir problemde kullanabiliyor musun?

Bu beş sorudan biri “hayır” ise başarısız değilsin; o ders henüz pratik istiyor demektir.

## Güvenilir başvuru kaynakları

- [ISO C++ başlangıç ve topluluk sayfası](https://isocpp.org/get-started)
- [C++ dil ve standart kütüphane referansı](https://en.cppreference.com/w/cpp)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Microsoft C++ belgeleri](https://learn.microsoft.com/cpp/)
- [CMake resmî eğitim rehberi](https://cmake.org/cmake/help/latest/guide/tutorial/)
- [Git resmî kitabı](https://git-scm.com/book/tr/v2)

Kaynaklar kavram doğrulamak ve daha derine inmek içindir. Ders metinleri bu sayfalardan kopyalanmamış, başlangıç seviyesine göre özgün biçimde yazılmıştır.
