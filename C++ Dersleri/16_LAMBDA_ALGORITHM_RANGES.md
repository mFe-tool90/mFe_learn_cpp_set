# 16 — Lambda, STL Algoritmaları ve Ranges

Standart algoritmalar “nasıl dolaşılacağını” tekrar tekrar yazmak yerine “ne yapılacağını” ifade eder. Lambda, kısa davranışı kullanıldığı yerde tanımlamana yarar.

## Lambda yapısı

    int esik{70};
    auto gectiMi = [esik](int notu) {
        return notu >= esik;
    };

Köşeli parantez capture listesidir. [esik] değeri kopyalar, [&esik] referans alır. [=] veya [&] ile her şeyi örtük yakalamak kısa örnekte rahat görünse de yaşam süresi ve istemsiz bağımlılığı gizleyebilir.

## Algoritmayla niyeti anlatmak

    std::vector<int> notlar{45, 88, 72, 61, 95};

    const auto gecenSayisi = std::ranges::count_if(
        notlar,
        [](int notu) { return notu >= 50; });

    std::ranges::sort(notlar, std::greater{});

    const auto bulundu = std::ranges::find(notlar, 72);
    if (bulundu != notlar.end()) {
        std::cout << "72 bulundu\n";
    }

count_if sayar, find arar, sort sıralar. transform değerleri dönüştürür; any_of, all_of ve none_of koşul sorgular. Önce standart algoritma var mı diye bakmak, sınır hatalarını azaltabilir.

## Projection

Bir nesne alanına göre sıralarken özel karşılaştırma yerine projection kullanılabilir:

    struct Urun {
        std::string ad;
        double fiyat;
    };

    std::ranges::sort(urunler, {}, &Urun::fiyat);

İkinci argüman varsayılan karşılaştırma, üçüncü alanı seçen projectiondır.

## View ile tembel işlem zinciri

    namespace views = std::views;

    auto sonuc = sayilar
               | views::filter([](int x) { return x % 2 == 0; })
               | views::transform([](int x) { return x * x; });

View çoğunlukla yeni container oluşturmaz; eleman istendiğinde hesabı yapar. Bu verimli olabilir fakat view'ın dayandığı kaynağın yaşam süresi devam etmelidir. Sonucu kalıcı vector gerekiyorsa açıkça dönüştür.

## Lambda yaşam süresi

Yerel değişkeni referans yakalayan lambda, değişken öldükten sonra saklanırsa dangling referans taşır. Özellikle callback, thread ve olay sistemlerinde değer capture veya açık sahiplik tasarımı gerekir.

## Sık yapılan hatalar

- std::sort'a yanlış son iterator vermek.
- Sıralama karşılaştırmasının strict weak ordering kuralını bozması; <= kullanmak buna yol açabilir.
- remove algoritmasının containerdan gerçekten sildiğini sanmak.
- Referans capture içeren lambdayı uzun süre saklamak.
- Beş basamaklı ranges zincirini okunabilirlik pahasına tek satıra sıkıştırmak.

## Alıştırmalar

1. Ürünleri önce kategori, eşitse fiyat sırasına koy.
2. Metin listesindeki boşları sil, kalanları uzunluğa göre sırala.
3. any_of ile listede negatif değer var mı bul.
4. 1–100 arası sayıların çift karelerini views ile üretip yazdır.

Sonraki ders: [Dosyalar, filesystem ve serialization](17_DOSYA_SISTEMI_SERIALIZATION.md).
