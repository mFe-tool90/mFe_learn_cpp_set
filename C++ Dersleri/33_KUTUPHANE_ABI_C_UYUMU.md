# 33 — Statik/Dinamik Kütüphane, ABI ve C Uyumu

Yeniden kullanılabilir kodu kütüphaneye ayırmak, public API ile uygulama ayrıntısını ayırmayı gerektirir. Kaynak uyumluluğu ile binary uyumluluğu aynı değildir.

## Statik ve paylaşılan kütüphane

Statik kütüphane link sırasında uygulama binary'sine alınır. Paylaşılan kütüphane Windows'ta DLL, Linux'ta çoğunlukla .so olarak çalışma zamanında yüklenir.

Statik yaklaşım dağıtımı kolaylaştırabilir fakat binary ve güncelleme tekrarına yol açar. Paylaşılan yaklaşım modüler güncellemeye izin verebilir; sürüm, arama yolu ve ABI yönetimi ister.

Temel CMake:

    add_library(matematik src/Vec2.cpp)
    target_include_directories(matematik
        PUBLIC
            include
    )
    target_compile_features(matematik PUBLIC cxx_std_20)

    add_executable(ornek examples/main.cpp)
    target_link_libraries(ornek PRIVATE matematik)

BUILD_SHARED_LIBS veya açık STATIC/SHARED seçimiyle tür belirlenebilir. Public bağımlılık tüketiciye taşınır; private yalnız implementasyon içindir.

## API ve ABI

API, kaynak kodun gördüğü sınıf/fonksiyon sözleşmesidir. ABI; isim mangling, çağrı kuralı, class layout, exception ve runtime ayrıntıları gibi binary sözleşmedir. Şunlar ABI'yi bozabilir:

- Public sınıfa alan eklemek.
- Virtual fonksiyon sırasını değiştirmek.
- Derleyici/runtime veya bayrak değiştirmek.
- Template uygulamasını değiştirmek.
- Struct packing farkı.

Kütüphane ve uygulamayı birlikte derliyorsan sorun daha yönetilebilir. Üçüncü taraf eklenti ABI'sinde açık sürüm politikası gerekir.

## C arayüzü

Kararlı sınır için C uyumlu opaque handle kullanılabilir:

    extern "C" {
        typedef struct Akademi_Oyun Akademi_Oyun;

        Akademi_Oyun* akademi_oyun_olustur(void);
        void akademi_oyun_yok_et(Akademi_Oyun*);
        int akademi_oyun_guncelle(Akademi_Oyun*, double dt);
    }

extern "C" C++ name mangling'i kapatır; işlevi otomatik olarak C dilinde yazılmış yapmaz. Sınırdan exception kaçırma. Hata kodu ve ayrıca hata metni sorgulama API'si tasarla.

## Bellek kuralı

Bir modülde ayrılan belleği başka runtime'da serbest bırakmak sorun çıkarabilir. Oluşturan tarafın yok etme fonksiyonunu sunması güvenlidir. STL container, std::string veya C++ exception'ı farklı derleyici sınırından geçirmekten kaçın.

## Sembol görünürlüğü

Windows DLL export/import makrosu:

    #if defined(AKADEMI_BUILD)
    #  define AKADEMI_API __declspec(dllexport)
    #else
    #  define AKADEMI_API __declspec(dllimport)
    #endif

Yalnız public sembolleri dışa aç. PImpl deseni public sınıf yerleşimini saklayabilir, fakat ek allocation/indirection ve özel üye fonksiyon ayrıntıları getirir.

## Sık yapılan hatalar

- DLL sınırından STL türü geçirip her ortamda kararlı sanmak.
- Factory sunup eşleşen destroy fonksiyonu sunmamak.
- extern C'nin bellek düzenini otomatik sabitlediğini sanmak.
- Bütün sembolleri export etmek.
- ABI değişimini patch sürümünde habersiz yapmak.

## Alıştırmalar

1. Küçük matematik kodunu static library ve örnek executable olarak derle.
2. Opaque C API ile sayaç kütüphanesi tasarla.
3. Public struct alanı eklemenin binary etkisini araştırıp sürüm politikasına yaz.
4. Aynı kütüphaneyi install/export ile başka CMake projesinden tüket.

Sonraki ders: [Paket yönetimi, CI ve çapraz platform](34_PAKET_CI_CAPRAZ_PLATFORM.md).
