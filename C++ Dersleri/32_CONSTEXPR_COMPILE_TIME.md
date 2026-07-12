# 32 — constexpr ve Compile-Time Programlama

Compile-time hesap, mümkün olduğunda hatayı program çalışmadan bulmayı ve sabit veriyi önceden üretmeyi sağlar. Amaç her hesabı derleme zamanına taşımak değil; gerçekten sabit kuralları tür sistemiyle doğrulamaktır.

## constexpr fonksiyon

    constexpr int faktoriyel(int n)
    {
        int sonuc{1};
        for (int i = 2; i <= n; ++i) {
            sonuc *= i;
        }
        return sonuc;
    }

    static_assert(faktoriyel(5) == 120);

constexpr fonksiyon sabit girdilerle derleme zamanında değerlendirilebilir; runtime girdilerle normal fonksiyon gibi de çalışabilir. static_assert koşul yanlışsa derleme başarısız olur.

## consteval ve constinit

consteval fonksiyon her çağrıda compile-time değerlendirilmelidir:

    consteval std::uint32_t kimlik(std::string_view metin)
    {
        std::uint32_t sonuc{2166136261u};
        for (char c : metin) {
            sonuc = (sonuc ^ static_cast<unsigned char>(c)) * 16777619u;
        }
        return sonuc;
    }

Bu hash güvenlik amacı taşımaz; sabit kimlik örneğidir. Collision olabileceği için benzersizlik garantisi verme.

constinit, statik depolamalı değişkenin statik olarak başlatılmasını ister; const olması gerekmez. Global initialization order sorunlarını azaltmada yardımcı olabilir, fakat global mutable state'i haklı çıkarmaz.

## Type traits

    template <typename T>
    constexpr bool sayisal_v =
        std::is_integral_v<T> || std::is_floating_point_v<T>;

Type traits tür hakkında compile-time bilgi verir. if constexpr ile geçersiz dal somutlaştırılmaz:

    template <typename T>
    void yaz(const T& deger)
    {
        if constexpr (std::is_pointer_v<T>) {
            if (deger) std::cout << *deger;
        } else {
            std::cout << deger;
        }
    }

Çoğu public gereksinimde type-trait yığını yerine okunabilir concept tercih et.

## Template metaprogramming sınırı

Eski C++ kodunda recursive template ve SFINAE yoğun görülebilir. Modern C++ constexpr, concepts ve standart traits ile aynı niyeti daha açık ifade edebilir. Compile-time işin maliyeti derleme süresi, hata mesajı ve binary boyutu olabilir.

## Compile-time tablo

    constexpr auto kareler()
    {
        std::array<int, 10> sonuc{};
        for (std::size_t i = 0; i < sonuc.size(); ++i) {
            sonuc[i] = static_cast<int>(i * i);
        }
        return sonuc;
    }

    constexpr auto tablo = kareler();

Bu teknik sabit lookup tablolarında yararlı olabilir. Büyük veriyi kaynak kodunda üretmenin derleme ve binary etkisini ölç.

## Sık yapılan hatalar

- constexpr yazınca fonksiyonun daima compile-time çalışacağını sanmak.
- Runtime hatayı anlaşılmaz template hatasına dönüştürmek.
- Compile-time hash'i güvenli veya çakışmasız kimlik sanmak.
- Her branch için if constexpr kullanıp normal polymorphism'i bozmak.
- Derleme süresini ölçmeden ağır metaprogramming yapmak.

## Alıştırmalar

1. Derece-radyan sabit dönüşümünü constexpr yap ve static_assert ile test et.
2. Derleme zamanında küçük asal sayı tablosu üret.
3. integral türlerle sınırlı constexpr mutlak değer fonksiyonu yaz.
4. Eski enable_if örneğini concept ile daha okunur hale getir.

Sonraki ders: [Kütüphane, ABI ve C uyumu](33_KUTUPHANE_ABI_C_UYUMU.md).
