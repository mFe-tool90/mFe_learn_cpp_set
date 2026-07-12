# 07 — Diziler, string ve string_view

Koleksiyon, aynı türden birden fazla değeri düzenli tutar. C++ farklı sahiplik ve boyut ihtiyaçları için C dizisi, std::array, std::vector ve std::string gibi araçlar sunar.

## Sabit boyutlu array

Boyut derleme zamanında belliyse std::array güvenli ve kullanışlıdır:

    #include <array>

    std::array<int, 5> notlar{70, 80, 90, 65, 95};
    for (const int notu : notlar) {
        std::cout << notu << '\n';
    }

notlar.size() eleman sayısını verir. notlar[2] hızlıdır fakat sınır kontrolü yapmaz. notlar.at(2) hatalı indekste exception üretir.

Ham dizi:

    int notlar[5]{};

Eski API ve düşük seviyeli kodda karşına çıkar, ancak boyut bilgisini kolay kaybeder. Yeni uygulama kodunda std::array veya std::vector çoğunlukla daha açık seçimdir.

## std::string bir karakter koleksiyonudur

    std::string ad{"Deniz"};
    ad += " Kaya";
    std::cout << ad.size() << '\n';
    std::cout << ad.substr(0, 5) << '\n';

Metinleri + ile birleştirebilir, find ile arayabilir ve range-for ile karakter karakter gezebilirsin. Türkçe karakterlerin UTF-8'de birden fazla byte olabileceğini unutma: string::size kullanıcıya görünen harf sayısını garanti etmez.

## string_view: sahip olmadan bakmak

std::string_view karakterleri kopyalamadan bir metin aralığını gösterir:

    #include <string_view>

    bool komutMu(std::string_view metin)
    {
        return metin.starts_with('/');
    }

Parametre olarak yalnız okuyacağın metinlerde etkilidir; string, metin sabiti ve başka view kaynaklarını kabul eder. Fakat view veriye sahip değildir. Gösterdiği string yok olur veya yeniden yerleşirse view geçersiz kalır:

    std::string_view hatali()
    {
        std::string gecici{"merhaba"};
        return gecici;  // fonksiyon bitince gösterilen veri yok
    }

Bu bir yaşam süresi hatasıdır.

## İndeks türleri ve sınırlar

size() çoğunlukla işaretsiz size_t döndürür. Baştan sona gezerken range-for tercih et. İndeks gerekiyorsa koşulu dikkatle kur:

    for (std::size_t i = 0; i < ad.size(); ++i) {
        std::cout << i << ": " << ad[i] << '\n';
    }

Geriye doğru unsigned sayaçla i >= 0 koşulu daima doğru olabilir. std::ssize ile işaretli boyut almak veya ters iterator kullanmak daha güvenlidir.

## Metin parçalama örneği

    std::vector<std::string> kelimeler;
    std::istringstream akis{"C++ ile temiz kod"};
    std::string kelime;

    while (akis >> kelime) {
        kelimeler.push_back(kelime);
    }

Bu yöntem boşlukla ayrılmış basit metin içindir. CSV, tırnak ve kaçış karakterleri içeriyorsa gerçek biçimin kurallarını uygulayan parser gerekir.

## Sık yapılan hatalar

- Son indeksi size() sanmak; son indeks size() - 1'dir ve boş koleksiyonda bu ifade tehlikelidir.
- C metninde sonlandırıcı sıfır karakterini unutmak.
- string_view içinde geçici veriyi saklamak.
- UTF-8 byte sayısını kullanıcı karakter sayısı sanmak.
- at hatasını her yerde exception ile gizlemek yerine indeks mantığını düzeltmemek.

## Alıştırmalar

1. Bir metni ters sırada yazdır.
2. Kelime frekansını büyük-küçük harfi normalleştirerek say.
3. std::array ile yedi günlük sıcaklık ortalaması çıkar.
4. string_view alan startsWithIgnoreCase benzeri fonksiyon tasarla; ASCII sınırını belgele.

Sonraki ders: [vector, container ve iterator](08_VECTOR_CONTAINER_ITERATOR.md).
