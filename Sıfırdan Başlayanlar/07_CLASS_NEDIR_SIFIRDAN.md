# 07 — class Nedir? Sıfırdan Nesne Mantığı

## Sorun

Bir banka hesabını yalnız double değişkeniyle tutarsan her kod parçası bakiyeyi negatif yapabilir:

    double bakiye{100};
    bakiye = -999999;

Sınıf, veriyi ve verinin kurallarını aynı yerde toplar.

## İlk sınıf

    class BankaHesabi {
    public:
        explicit BankaHesabi(double ilkBakiye)
            : bakiye_{ilkBakiye} {
        }

        void paraYatir(double miktar) {
            if (miktar > 0) bakiye_ += miktar;
        }

        double bakiye() const {
            return bakiye_;
        }

    private:
        double bakiye_{};
    };

## class ve object farkı

Class bir plandır; object bu plana göre oluşturulan gerçek örnektir. Ev planı class, o planla yapılan her ev object gibidir:

    BankaHesabi benimHesabim{1000};
    BankaHesabi seninHesabin{500};

İki nesne aynı davranışlara ama ayrı bakiyelere sahiptir.

## public ve private

public dışarıdan kullanılabilen arayüzdür. private yalnız sınıfın kendi içinden erişilen ayrıntıdır. Bakiye private olduğu için dış kod kuralları atlayıp doğrudan değiştiremez.

## Constructor

Constructor nesne oluşturulurken çalışır ve sınıfla aynı adı taşır. Görevi nesneyi geçerli duruma getirmektir. Geçersiz ilk bakiye kabul edilmeyecekse constructor kontrol edip hata vermelidir.

## Üye fonksiyon

paraYatir nesnenin davranışıdır. Fonksiyon içindeki bakiye_ o nesneye aittir. bakiye() sonundaki const, bu çağrının nesnenin gözlemlenebilir durumunu değiştirmediğini söyler.

## Encapsulation

Encapsulation yalnız “her alanı private yap” değildir. Sınıfın kurallarını koruyan küçük ve anlamlı bir public arayüz tasarlamaktır.

## struct mı class mı?

Basit veri grupları için struct:

    struct Nokta { double x; double y; };

Kurallı davranış ve gizli durum için class yaygındır. Teknik ana fark, varsayılan erişimin struct'ta public, class'ta private olmasıdır.

## Composition

Bir Araba sınıfı Motor içerir. Bu “Araba bir Motordur” değil, “Arabanın Motoru vardır” ilişkisidir. Composition çoğu zaman kalıtımdan daha anlaşılırdır.

    class Araba {
        Motor motor_;
    };

## Alıştırmalar

1. Sicaklik sınıfı yaz; mutlak sıfırın altını reddetsin.
2. Ogrenci sınıfı yaz; not eklesin ve ortalama hesaplasın.
3. Sepet sınıfı yaz; ürün eklesin ve toplam döndürsün.
4. Her sınıfın geçersiz durumlarını listele.

