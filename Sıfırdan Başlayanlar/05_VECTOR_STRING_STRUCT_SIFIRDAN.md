# 05 — vector, string ve struct Sıfırdan

## Neden birden fazla değer gerekir?

Beş öğrencinin notunu ayrı değişkenlerle tutabilirsin:

    int not1, not2, not3, not4, not5;

Ama öğrenci sayısı 500 olduğunda bu yöntem kullanışsızdır. Aynı türden çok sayıda değeri koleksiyonda tutarız.

## vector

    #include <vector>

    std::vector<int> notlar{70, 85, 90};
    notlar.push_back(60);

vector boyutu çalışma sırasında büyüyebilen bir dizidir. Notlara indeksle erişilir:

    std::cout << notlar[0]; // ilk eleman

İndeks sıfırdan başlar. Üç eleman varsa geçerli indeksler 0, 1 ve 2'dir. notlar[3] sınır dışıdır ve undefined behavior oluşturabilir. Başlangıçta at kullanmak hatayı görünür yapar:

    std::cout << notlar.at(0);

## range-for

    for (int notDegeri : notlar) {
        std::cout << notDegeri << '\n';
    }

Koleksiyondaki değeri değiştirmek istiyorsan referans kullan:

    for (int& notDegeri : notlar) {
        notDegeri += 5;
    }

## string

std::string metni yönetir:

    std::string ad{"Ahmet"};
    ad += " Yilmaz";
    std::cout << ad.size();

Metin de karakter koleksiyonu gibi dolaşılabilir:

    for (char harf : ad) {
        std::cout << harf << '\n';
    }

## struct ile ilişkili verileri birleştirme

Bir öğrencinin adı, numarası ve notu birbirine aittir:

    struct Ogrenci {
        int numara{};
        std::string ad;
        double ortalama{};
    };

    Ogrenci ogrenci{101, "Zeynep", 87.5};

Şimdi öğrencilerin vector'ünü oluşturabiliriz:

    std::vector<Ogrenci> ogrenciler;
    ogrenciler.push_back({101, "Zeynep", 87.5});
    ogrenciler.push_back({102, "Mert", 72.0});

## Konuların birleşmesi

    void basarililariYazdir(const std::vector<Ogrenci>& ogrenciler) {
        for (const Ogrenci& ogrenci : ogrenciler) {
            if (ogrenci.ortalama >= 50.0) {
                std::cout << ogrenci.ad << '\n';
            }
        }
    }

Bu fonksiyonda:

- vector çok öğrenciyi tutuyor.
- struct her öğrencinin alanlarını birleştiriyor.
- const referans gereksiz kopyayı engelliyor.
- for tüm öğrencileri dolaşıyor.
- if başarılı öğrencileri seçiyor.
- fonksiyon bu işi anlamlı bir isim altında topluyor.

## Arama

    const Ogrenci* bul(std::vector<Ogrenci>& ogrenciler, int numara) {
        for (Ogrenci& ogrenci : ogrenciler) {
            if (ogrenci.numara == numara) return &ogrenci;
        }
        return nullptr;
    }

Bu örnek pointer içerir. Bulunursa öğrencinin adresi, bulunmazsa nullptr döner. Başlangıçta optional veya iterator tabanlı tasarım da kullanılabilir; pointer burada “sahip olmayan, bulunmayabilir referans” anlamındadır.

## Alıştırmalar

1. Ürün struct'ı oluştur: kod, ad, fiyat, stok.
2. vector içine beş ürün ekle.
3. Stoku sıfır olanları yazdır.
4. En pahalı ürünü bul.
5. Ada göre arama fonksiyonu yaz.

