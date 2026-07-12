# 22 — Modern C++20/23 Araçları

Modern standartlar, niyeti tür sistemiyle anlatmayı ve tekrar eden altyapı kodunu azaltmayı hedefler. Derleyici ve standart kütüphane desteği değişebildiği için projenin destek matrisini kontrol et.

## optional, variant ve expected

Değer bulunmayabilir:

    std::optional<Oyuncu> bul(OyuncuId id);

    if (auto oyuncu = bul(id)) {
        std::cout << oyuncu->ad;
    }

Bir değer sınırlı türlerden biri olabilir:

    using Mesaj = std::variant<Baglandi, Metin, Ayrildi>;

    std::visit([](const auto& olay) {
        olayiIsle(olay);
    }, mesaj);

C++23 std::expected<T, E>, beklenen başarısızlıkta değer veya ayrıntılı hata taşır. Exception'ın kapatıldığı veya hata akışının görünür istendiği API'lerde yararlıdır.

## span

std::span bitişik bir eleman aralığını sahiplenmeden gösterir:

    int toplam(std::span<const int> degerler)
    {
        return std::accumulate(degerler.begin(), degerler.end(), 0);
    }

vector, array ve ham dizi çağrılabilir. Pointer + uzunluk çiftini tek nesnede tutar. string_view gibi span da yaşam süresini uzatmaz.

## concepts ve ranges

Önceki derslerde görülen concepts template gereksinimlerini, ranges ise aralık algoritmalarını sadeleştirir. Range view'ların tembel olduğunu ve dangling riskini hatırla.

## chrono ve takvim

Süreleri çıplak int yerine türle ifade et:

    using namespace std::chrono_literals;
    auto zamanAsimi = 250ms;
    auto toplam = zamanAsimi + 2s;

milliseconds ile seconds yanlışlıkla karışmaz. steady_clock süre ölçümü için monotoniktir; system_clock takvim zamanı içindir.

## format

Desteklenen ortamda std::format tür güvenli biçimlendirme sağlar:

    std::string mesaj = std::format(
        "Oyuncu: {}, puan: {}", ad, puan);

Eski derleyicide fmt kütüphanesi veya stream yaklaşımı kullanılabilir. Kullanıcıdan gelen metni doğrudan format şablonu yapmak yerine veri argümanı olarak geçir.

## Modules

Modules, başlıkların metinsel include modeline alternatif olarak bağımlılık ve derleme süresini iyileştirmeyi hedefler. Basit görünüm:

    export module matematik;
    export int topla(int a, int b) { return a + b; }

Araç zinciri ve CMake desteği hızla gelişmektedir. Yeni projede kullanmadan önce hedef derleyiciler, IDE, paket yöneticisi ve CI üzerinde dene. Geleneksel başlık modelini anlamadan modüllere kaçma.

## Coroutines

Coroutine, fonksiyonun çalışmasını askıya alıp devam ettirebilmesini sağlayan dil altyapısıdır. Tek başına hazır task veya generator türü değildir; promise type ve kütüphane katmanı gerekir. Ağ/oyun görev sisteminde güçlü olabilir, fakat yaşam süresi ve cancellation tasarımı şarttır. Önce kullanılan frameworkün coroutine türünü öğren.

## Sık yapılan hatalar

- Yeni özellik var diye problem olmadan kullanmak.
- optional içeriğini kontrol etmeden value çağırmak.
- span veya view'ı kaynağından uzun yaşatmak.
- system_clock ile benchmark yapmak.
- Modules desteğini bütün derleyicilerde aynı sanmak.

## Alıştırmalar

1. Arama fonksiyonunu sentinel değer yerine optional döndürecek biçimde değiştir.
2. Oyun olaylarını variant ve visit ile modelle.
3. Pointer + size alan fonksiyonu span kabul edecek biçimde düzenle.
4. Süre birimlerini chrono ile tür güvenli hale getir.

Resmî özellik durumunu derleyicinin sürüm belgelerinden ve [C++ referansının compiler support tablosundan](https://en.cppreference.com/w/cpp/compiler_support) doğrula.

Sonraki ders: [Mimari, SOLID ve tasarım desenleri](23_MIMARI_DESENLER_SOLID.md).
