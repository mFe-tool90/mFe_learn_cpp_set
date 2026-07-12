# 31 — Operatör Aşırı Yükleme ve Dönüşüm Tasarımı

Kendi türün matematiksel veya değer benzeri davranış taşıyorsa operatörler kullanımı doğal kılabilir. Operatörün alışılmış anlamını değiştirmek ise şaşırtıcı ve hataya açık API üretir.

## Değer türü örneği

    struct Vec2 {
        float x{};
        float y{};

        Vec2& operator+=(const Vec2& diger)
        {
            x += diger.x;
            y += diger.y;
            return *this;
        }
    };

    Vec2 operator+(Vec2 sol, const Vec2& sag)
    {
        sol += sag;
        return sol;
    }

Önce += üye operatörünü yazıp + işlemini onun üzerinden kurmak tutarlılık sağlar. Sol operandı değer almak, çağıranın kopyası üzerinde çalışıp sonuç döndürür; rvalue ise taşıma avantajı olabilir.

## Eşitlik ve sıralama

Basit aggregate C++20'de:

    struct Surum {
        int major{};
        int minor{};
        int patch{};

        auto operator<=>(const Surum&) const = default;
    };

Default three-way comparison alan sırasına göre karşılaştırır ve ilgili ilişkisel operatörleri sağlar. Fakat domain sırası alan sırası değilse açık davranış yaz. Kayan nokta ve NaN içeren türlerde tam sıralama varsayma.

Hash container kullanacaksan eşitlik ile hash uyumlu olmalıdır: a == b ise hash sonuçları aynı olmalı.

## Stream operatörü

    std::ostream& operator<<(std::ostream& out, const Vec2& v)
    {
        return out << '(' << v.x << ", " << v.y << ')';
    }

ostream sol operand olduğu için non-member yazılır. Format, debug amaçlı mı kalıcı veri biçimi mi açıkça belirlenmelidir. İnsan çıktısını serialization sözleşmesi olarak yanlışlıkla kullanma.

## Dönüşümler

Tek parametreli constructorlar çoğunlukla explicit olmalıdır:

    class Metre {
    public:
        explicit Metre(double deger) : deger_{deger} {}
    private:
        double deger_;
    };

Bu, double değerinin her yerde istemsiz Metre olmasını engeller. Dönüşüm operatörleri de şaşırtıcı zincirler oluşturabilir:

    explicit operator bool() const noexcept;

explicit bool, if koşulunda kullanılabilir ama rastgele sayısal dönüşüme daha az açıktır.

## Hangi operatörler overload edilmemeli?

Dil bazı operatörlere izin vermez; izin verilenlerde de anlamı koru. Virgül, adres alma veya &&/|| overload etmek kısa devre beklentisini bozabilir. new/delete overload yalnız ölçülmüş allocation stratejisi ve çok sıkı sözleşmeyle yapılmalıdır.

## Sık yapılan hatalar

- + operatörünün sol operandı değiştirmesi.
- == ile hash'in farklı alanlara bakması.
- operator< içinde <= kullanıp sıralama kurallarını bozmak.
- Her constructorı implicit bırakmak.
- Operatörle gizli I/O veya pahalı ağ işlemi yapmak.

## Alıştırmalar

1. Kurus para türüne +, -, += ve == ekle; farklı para birimini tür düzeyinde engelle.
2. Surum türünü semantic version sırasıyla karşılaştır.
3. Vec2 stream çıktısı ve yaklaşık eşitlik için ayrı isimli fonksiyon yaz.
4. İstemeden çalışan implicit dönüşüm örneği üretip explicit ile düzelt.

Sonraki ders: [constexpr ve compile-time programlama](32_CONSTEXPR_COMPILE_TIME.md).
