# 08 — vector, Container ve Iterator Mantığı

std::vector, elemanlarını bellekte art arda tutan, çalışma zamanında büyüyebilen bir koleksiyondur. Genel amaçlı ilk container seçimi olarak çoğu durumda uygundur.

## Temel işlemler

    std::vector<std::string> gorevler;
    gorevler.push_back("C++ dersi oku");
    gorevler.emplace_back("Alistirma yap");

    for (const auto& gorev : gorevler) {
        std::cout << "- " << gorev << '\n';
    }

    if (!gorevler.empty()) {
        std::cout << gorevler.front() << '\n';
    }

size eleman sayısını, capacity yeniden bellek ayırmadan tutulabilecek eleman sayısını gösterir. reserve, yaklaşık eleman sayısını biliyorsan yeniden ayırmaları azaltabilir:

    std::vector<int> sayilar;
    sayilar.reserve(1000);

reserve eleman oluşturmaz; yalnız kapasite ayırır. resize ise boyutu değiştirir ve yeni elemanlar oluşturabilir.

## Iterator nedir?

Iterator, koleksiyondaki bir konumu temsil eden standartlaştırılmış bir araçtır:

    auto bulundu = std::find(gorevler.begin(), gorevler.end(), "Alistirma yap");
    if (bulundu != gorevler.end()) {
        std::cout << "Bulundu: " << *bulundu << '\n';
    }

end son eleman değildir; sonun bir ilerisi anlamındaki nöbetçi konumdur ve dereference edilmez. Iteratorlar farklı containerları aynı algoritmalarla kullanmayı sağlar.

## Iterator geçersizleşmesi

vector büyürken daha büyük bellek alanına taşınabilir. Bu durumda eski eleman adresleri, referanslar ve iteratorlar geçersiz olur:

    auto ilk = gorevler.begin();
    gorevler.push_back("Yeni gorev");
    // ilk artık geçersiz olabilir

erase de silinen yerden sonraki iteratorları geçersiz kılabilir. Container değişikliği sırasında tuttuğun konumların hâlâ geçerli olup olmadığını o containerın kurallarından kontrol et.

## Doğru container seçimi

- vector: sıralı, bitişik bellek, hızlı indeks ve sona ekleme.
- deque: iki uçtan ekleme/çıkarma.
- list: düğümlü yapı; seyrek özel ihtiyaçlarda, cache açısından çoğu zaman vector kadar iyi değildir.
- map: anahtarlar sıralı, ağaç tabanlı.
- unordered_map: hash tabanlı, ortalama hızlı anahtar erişimi.
- set: benzersiz değerler.

Containerı alışkanlıkla değil, erişim ve değişiklik biçimine göre seç.

## Silme örneği

C++20 ile belirli değerleri silmek:

    std::erase_if(gorevler, [](const std::string& g) {
        return g.empty();
    });

Daha eski standartlarda remove-erase kalıbı kullanılır. remove algoritmasının container boyutunu tek başına küçültmediğini bilmek önemlidir.

## Sık yapılan hatalar

- Boş vector üzerinde front veya back çağırmak.
- reserve ile resize'ı karıştırıp ayrılmış ama oluşturulmamış elemana indeksle yazmak.
- Döngü içinde push_back yaparken iteratoru kullanmaya devam etmek.
- map içinde olmayan anahtarı yalnız kontrol etmek için operator[] kullanıp yanlışlıkla eleman oluşturmak.
- list'in her zaman hızlı olduğunu sanmak.

## Alıştırmalar

1. Kullanıcıdan alınan sayılarda tekrarları unordered_set ile ayıkla.
2. Öğrenci numarasından öğrenci adına erişen unordered_map oluştur.
3. vector içinde negatif değerleri std::erase_if ile sil.
4. 100.000 elemanda reserve olan ve olmayan ekleme sürelerini ölç; tek ölçüme kesin sonuç gözüyle bakma.

Sonraki ders: [Hata ayıklama ve exception](09_HATA_AYIKLAMA_EXCEPTIONS.md).
