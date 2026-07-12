# 05 — Döngüler ve Kontrollü Tekrar

Döngü, aynı kodu kopyalamadan tekrar çalıştırır. for tekrar sayısı veya koleksiyon belliyken, while ise sürme koşulu ön plandayken uygundur.

## Üç temel biçim

Sayaçlı for:

    for (int i = 1; i <= 5; ++i) {
        std::cout << i << '\n';
    }

Koşullu while:

    int bakiye{100};
    while (bakiye > 0) {
        bakiye -= 10;
    }

En az bir kez çalışan do-while:

    int secim{};
    do {
        menuGoster();
        std::cin >> secim;
    } while (secim != 0);

Bir koleksiyonun her elemanını gezmek için range-based for daha güvenlidir:

    std::vector<int> notlar{70, 85, 92};
    int toplam{};

    for (const int notu : notlar) {
        toplam += notu;
    }

Eleman büyük nesneyse kopyalamamak için const auto& kullanılabilir. Elemanı değiştireceksen auto& gerekir.

## Döngü değişmezi düşüncesi

Döngünün her turunun başında doğru kalması gereken ifadeye döngü değişmezi denir. Örneğin ilk i elemanın toplamını hesaplıyorsan, her tur başında toplam değişkeni daha önce işlenen elemanların toplamı olmalıdır. Bu düşünce, sınır ve sıra hatalarını yakalamaya yardım eder.

## Güvenli giriş döngüsü

    #include <limits>

    int deger{};
    while (true) {
        std::cout << "1-10 arasi sayi: ";
        if (std::cin >> deger && deger >= 1 && deger <= 10) {
            break;
        }

        std::cout << "Gecersiz giris, tekrar dene.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

Başarısız akışın hata bayrağını clear temizler; ignore hatalı satırın kalanını atar. Bunlar olmadan döngü aynı hatayı sonsuza dek tekrarlayabilir.

## break ve continue

break en yakın döngüyü bitirir. continue mevcut turu bırakıp sonraki tura geçer. İkisi de yerinde kullanışlıdır, fakat çok sayıda olduğunda döngünün akışını takip etmek zorlaşır. Karmaşık gövdeyi anlamlı fonksiyona ayırmak daha iyi olabilir.

## Sık yapılan hatalar

- i <= vector.size() kullanıp son geçerli indeksin dışına çıkmak; çoğunlukla i < size gerekir.
- Bir artırmayı unutup sonsuz while oluşturmak.
- size_t ile geriye doğru sayarken sıfırın altına düşeceğini sanmak.
- Koleksiyon gezerken onu geçersiz iterator oluşturacak şekilde değiştirmek.
- İç içe döngülerin maliyetini düşünmemek.

## Alıştırmalar

1. 1–100 arasındaki 3 veya 5'e bölünen sayıları yazdır.
2. Girilen sayının asal olup olmadığını, gereksiz denemeleri azaltarak kontrol et.
3. Yıldızlarla sağ üçgen çiz.
4. Kullanıcı 0 girene kadar sayıları alıp min, max ve ortalama hesapla.
5. [Kurs haritasındaki](KURS_HARITASI.md) sayı tahmin oyununu tamamla.

Sonraki ders: [Fonksiyonlar, kapsam ve referanslar](06_FONKSIYONLAR_KAPSAM_REFERANS.md).
