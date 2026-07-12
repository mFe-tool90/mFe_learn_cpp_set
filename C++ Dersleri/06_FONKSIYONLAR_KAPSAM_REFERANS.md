# 06 — Fonksiyonlar, Kapsam ve Referanslar

Fonksiyon, belirli bir işi isimlendirip tekrar kullanmanı sağlar. İyi bir fonksiyon tek bir sorumluluğu taşır, girdisini açıkça alır ve sonucunu açıkça döndürür.

## Bildirim ve tanım

    double daireAlani(double yaricap);

    int main()
    {
        std::cout << daireAlani(3.0) << '\n';
    }

    double daireAlani(double yaricap)
    {
        constexpr double pi{3.141592653589793};
        return pi * yaricap * yaricap;
    }

İlk satır bildirimdir: derleyiciye fonksiyonun adını, parametresini ve dönüş türünü söyler. Gövdeli bölüm tanımdır. Küçük projede tanımı main önüne koyabilirsin; büyük projede bildirim genellikle başlık dosyasında, tanım .cpp dosyasındadır.

## Değer, const referans ve değiştirilebilir referans

    void yazdir(std::string metin);                // kopya alır
    void yazdir(const std::string& metin);         // kopyalamadan okur
    void buyukHarfeCevir(std::string& metin);      // asıl nesneyi değiştirir

int gibi küçük türleri değerle geçirmek genellikle doğrudur. Büyük string veya vector yalnız okunacaksa const referans gereksiz kopyayı önler. Değiştirilebilir referans, çağıranın verisinin değişeceğini imzada gösterir; seyrek ve bilinçli kullan.

Birden fazla sonucu “çıktı referansı” ile doldurmak yerine küçük bir struct döndürmek daha açıktır:

    struct Istatistik {
        int enKucuk;
        int enBuyuk;
        double ortalama;
    };

    Istatistik hesapla(const std::vector<int>& sayilar);

Modern C++ dönüş değerini verimli taşıyabilir. Bu yüzden performans kaygısıyla anlaşılmaz çıktı parametreleri üretme.

## Kapsam ve yaşam süresi

Bir blok içinde oluşturulan yerel isim o blok dışında görünmez:

    if (hazir) {
        int deneme{3};
    }
    // deneme burada yoktur

Kapsam, ismin nereden erişilebildiğidir. Yaşam süresi, nesnenin ne kadar var olduğudur. Aynı şey değildir. Global değişkenler uzun yaşar ve her yerden değiştirilebildiğinde bağımlılıkları gizler. Gerekli veriyi parametreyle geçirmek test edilebilirliği artırır.

## Fonksiyon sözleşmesi

Bir fonksiyon için şunları belirle:

- Hangi girdiler geçerlidir?
- Başarısızlık nasıl bildirilir?
- Çağıranın hangi verisi değişir?
- Dönüş değeri neyi temsil eder?

    double ortalama(const std::vector<int>& degerler)
    {
        if (degerler.empty()) {
            throw std::invalid_argument("Bos listenin ortalamasi yoktur");
        }

        const int toplam = std::accumulate(
            degerler.begin(), degerler.end(), 0);
        return static_cast<double>(toplam) / degerler.size();
    }

## Overload ve varsayılan parametre

Aynı kavram farklı türlerde anlamlıysa overload kullanılabilir. Yalnızca isim bulmamak için overload yapma. Varsayılan parametreyi genellikle bildirimde bir kez yaz:

    void logYaz(std::string_view mesaj, int seviye = 1);

## Sık yapılan hatalar

- Referansla döndürülen yerel değişkene erişmek; fonksiyon bitince nesne yoktur.
- Her parametreyi referans yapmak.
- Fonksiyona yirmi parametre verip tek sorumluluk ilkesini bozmak.
- Başlıkta tanımsız varsayılan parametreleri farklı yerlerde tekrarlamak.
- Hata bildirebilen fonksiyonun sonucunu kontrol etmemek.

## Alıştırmalar

1. Bir sayının asal olup olmadığını döndüren saf fonksiyon yaz.
2. vector içindeki min, max ve ortalamayı struct olarak döndür.
3. Metindeki sesli harf sayısını const referans alan fonksiyonla bul.
4. Hesap makinesini her işlem ayrı fonksiyon olacak biçimde düzenle.

Sonraki ders: [Diziler, string ve string_view](07_DIZILER_STRING_STRING_VIEW.md).
