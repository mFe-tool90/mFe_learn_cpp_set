# 10 — struct, enum ve Anlamlı Tip Tasarımı

Bir program yalnız sayılar ve metinlerden oluşmaz; oyuncu, tarih, para, renk ve sipariş gibi alan kavramlarından oluşur. Bu kavramları kendi türlerinle ifade etmek hatalı durumları azaltır.

## struct ile ilişkili veriyi birleştirmek

    struct Ogrenci {
        int numara{};
        std::string ad;
        std::vector<int> notlar;
    };

    double ortalama(const Ogrenci& ogrenci)
    {
        if (ogrenci.notlar.empty()) {
            return 0.0;
        }
        const int toplam = std::accumulate(
            ogrenci.notlar.begin(), ogrenci.notlar.end(), 0);
        return static_cast<double>(toplam) / ogrenci.notlar.size();
    }

Üç ayrı vector içinde numara, ad ve not tutmak senkronizasyon hatası üretir. Tek Ogrenci nesnesi ilgili verileri birlikte taşır.

## enum class ile geçerli seçenekleri sınırlandırmak

    enum class Zorluk {
        kolay,
        normal,
        zor
    };

    std::string_view ad(Zorluk zorluk)
    {
        switch (zorluk) {
            case Zorluk::kolay:  return "Kolay";
            case Zorluk::normal: return "Normal";
            case Zorluk::zor:    return "Zor";
        }
        return "Bilinmeyen";
    }

enum class isimleri çevre kapsama sızdırmaz ve başka enumlarla yanlışlıkla karışmaz. Kullanıcıdan gelen int değeri doğrudan cast etmeden önce geçerliliğini kontrol et.

## “Primitive obsession” sorunu

Her şeyi string veya int tutmak farklı anlamları karıştırır:

    void paraGonder(int kaynak, int hedef, double miktar);

Parametre sırasını yanlış vermek kolaydır. Güçlü türlerle niyet belirginleşir:

    struct HesapId { int deger; };
    struct Kurus { std::int64_t deger; };

    void paraGonder(HesapId kaynak, HesapId hedef, Kurus miktar);

Artık Kurus yanlışlıkla hesap kimliği yerine geçemez. Kuralları constructor veya factory fonksiyonda doğrulamak geçersiz nesne oluşmasını engeller.

## Invariant

Invariant, nesne geçerliyken daima doğru kalması gereken koşuldur. Örneğin banka bakiyesi belirli sistemde negatif olamıyorsa bütün public işlemler bu kuralı korumalıdır. Veriyi public bırakmak yerine davranışla korumak için bir sonraki derste class kullanacağız.

## Aggregate ve structured binding

Basit veri taşıyıcı struct kolayca başlatılabilir:

    struct Nokta { double x; double y; };
    Nokta konum{10.0, 20.0};
    auto [x, y] = konum;

Alan sırası zamanla değişebilecekse designated initializer C++20'de adı görünür kılar:

    Nokta hedef{.x = 5.0, .y = 7.0};

## Sık yapılan hatalar

- Aynı birimi temsil etmeyen sayıları aynı double türüyle karıştırmak.
- enum değerinin her zaman geçerli olduğunu varsaymak.
- Davranış ve kuralları rastgele yardımcı fonksiyonlara dağıtmak.
- Büyük “her şeyi tutan” struct oluşturmak.
- Veri modeliyle ekranda gösterim metnini birbirine kilitlemek.

## Alıştırmalar

1. Saat, dakika, saniye alanlarına sahip ve geçerliliği kontrol edilen Zaman türü tasarla.
2. TL tutarını kuruş olarak saklayan Para türü oluştur; toplama davranışı ekle.
3. SiparisDurumu enum class ve metne çevirme fonksiyonu yaz.
4. [Kurs haritasındaki](KURS_HARITASI.md) öğrenci takip projesini struct kullanarak tamamla.

Sonraki ders: [Sınıflar, nesneler ve RAII](11_SINIFLAR_NESNELER_RAII.md).
