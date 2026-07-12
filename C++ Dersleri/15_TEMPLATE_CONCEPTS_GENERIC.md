# 15 — Template, Generic Programlama ve Concepts

Generic programlama, aynı algoritmayı gerekli davranışı sunan farklı türlerle kullanmaktır. Amaç kodu körü körüne genellemek değil; gerçek ortaklığı bir kez ifade etmektir.

## Fonksiyon template

    template <typename T>
    T enBuyuk(const T& a, const T& b)
    {
        return (a < b) ? b : a;
    }

    int x = enBuyuk(3, 8);
    std::string y = enBuyuk(std::string{"Ada"}, std::string{"Can"});

Derleyici kullanılan tür için uygun fonksiyonu üretir. T türünün < karşılaştırmasını ve kopyalanabilir sonucu desteklemesi gerekir. Eski template hataları bu gereksinimi uzun mesajlarla anlatabilirdi.

## Concepts ile gereksinimi adlandırmak

    #include <concepts>

    template <std::integral T>
    T ebob(T a, T b)
    {
        while (b != 0) {
            T kalan = a % b;
            a = b;
            b = kalan;
        }
        return a;
    }

std::integral yalnız integral türleri kabul eder. Kendi conceptini de oluşturabilirsin:

    template <typename T>
    concept Boyutlu = requires(const T& deger) {
        { deger.size() } -> std::convertible_to<std::size_t>;
    };

Concept, yalnız hata mesajını iyileştirmez; arayüzün hangi işlemlere dayandığını belgeler.

## Sınıf template

    template <typename T>
    class Kutu {
    public:
        explicit Kutu(T deger) : deger_{std::move(deger)} {}
        const T& getir() const { return deger_; }
    private:
        T deger_;
    };

    Kutu<int> sayi{42};
    Kutu<std::string> metin{"merhaba"};

Template tanımları genellikle başlıkta görünür olmalıdır; derleyici somutlaştırma sırasında gövdeyi görmelidir.

## auto ve tür çıkarımı

auto, türü ifadenin kendisinden çıkartır:

    auto it = isimler.find("Ada");

Uzun iterator türünü yazmayı önler. Fakat auto ile kopya mı referans mı aldığını bilinçli seç:

    for (auto oyuncu : oyuncular)        // kopya
    for (const auto& oyuncu : oyuncular) // salt okunur referans

## Perfect forwarding'e kontrollü giriş

Kütüphane düzeyinde wrapper yazarken T&& ve std::forward argümanın değer kategorisini korur. Bunu uygulama kodundaki her fonksiyona yayma; overload veya değer alıp move etme çoğu zaman daha okunur.

## Sık yapılan hatalar

- Yalnız iki satır tekrarı var diye anlaşılmaz template üretmek.
- Template tanımını .cpp içine koyup linker hatası almak.
- Concept'i ayrıntılı iş mantığına dönüştürmek.
- auto ile istemeden pahalı kopya almak.
- Her tür için çalışması gerekmeyen alan kodunu aşırı genellemek.

## Alıştırmalar

1. integral türler için clamp fonksiyonu yaz.
2. Toplanabilir türler için vector toplamı alan template tasarla; boş başlangıç değerini düşün.
3. size ve empty gerektiren kendi ContainerLike conceptini oluştur.
4. Kutu sınıfına map benzeri dönüşüm davranışı eklemeyi tasarla.

Sonraki ders: [Lambda, algoritmalar ve ranges](16_LAMBDA_ALGORITHM_RANGES.md).
