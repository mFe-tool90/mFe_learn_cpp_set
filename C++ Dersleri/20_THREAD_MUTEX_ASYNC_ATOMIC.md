# 20 — Thread, Mutex, async ve Atomic

Eşzamanlı programlama, birden fazla işin zaman aralıklarının örtüşmesidir. Paralellik gerçekten aynı anda yürütülmesidir. Birden fazla thread eklemek otomatik hız sağlamaz; koordinasyon, hata ve ölçüm maliyeti getirir.

## Basit thread

    #include <thread>

    void isiYap(int id)
    {
        // Yalnız bu göreve ait veriyi işle
    }

    int main()
    {
        std::jthread birinci{isiYap, 1};
        std::jthread ikinci{isiYap, 2};
    }

std::jthread C++20'de destructor sırasında join eder. std::thread kullanırsan join veya detach sorumluluğu sendedir; join edilebilir thread yok edilirse program terminate olur. detach, yaşam süresini takip etmeyi zorlaştırdığı için çoğu uygulama işinde iyi varsayılan değildir.

## Veri yarışı

İki thread aynı bellek konumuna eşzamanlı erişiyor, en az biri yazıyor ve uygun senkronizasyon yoksa data race oluşur; davranış tanımsızdır.

    std::mutex kilit;
    int toplam{};

    void ekle(int deger)
    {
        std::lock_guard koruma{kilit};
        toplam += deger;
    }

lock_guard RAII ile kilidi açar. Kilit altında dosya/ağ işlemi veya uzun hesap yapmak diğer threadleri gereksiz bekletir. Önce yerel hesapla, yalnız ortak sonucu birleştirirken kilitle.

## Deadlock

Thread A önce kilit1 sonra kilit2, Thread B ters sırada alırsa birbirini sonsuza kadar bekleyebilir. std::scoped_lock birden fazla mutex'i güvenli biçimde birlikte alabilir:

    std::scoped_lock koruma{kilit1, kilit2};

Kilit sırası politikasını belgelemek ve paylaşılan durumu azaltmak daha temeldir.

## async ve future

    auto gelecek = std::async(std::launch::async, [] {
        return pahaliHesap();
    });

    baskaIs();
    const auto sonuc = gelecek.get();

future değeri veya exception'ı taşır. launch politikasını yazmazsan uygulama ertelenmiş çalışmayı seçebilir. Çok sayıda kısa görev için her görevde yeni thread yerine thread pool gerekir; standart C++20 doğrudan genel thread pool sunmaz.

## atomic

Basit sayaç için:

    std::atomic<int> tamamlanan{};
    ++tamamlanan;

Atomic tek işlemlerde data race'i önler, fakat birden fazla değişkeni kapsayan iş kuralını kendiliğinden atomik yapmaz. Bellek sıralaması ileri konudur; kanıtlanmış gerekçe yoksa varsayılan sıralamayı kullan ve mutex ile daha açık çözümü tercih et.

## İptal

jthread stop_token ile işbirlikçi iptal destekler. Thread zorla kesilmez; görev belirli noktalarda durdurma isteğini kontrol eder ve kaynaklarını normal biçimde bırakır.

## Sık yapılan hatalar

- Referans yakalayan lambdayı, yakalanan nesneden daha uzun yaşatmak.
- bool bayrağı atomic olmadan threadler arasında paylaşmak.
- Mutex'i elle lock edip exception yolunda unlock'a ulaşamamak.
- Her işi paralelleştirip küçük görev maliyetini büyütmek.
- Deadlock sorununu rastgele sleep ile “çözmek”.

## Alıştırmalar

1. İki dosyayı ayrı async görevlerinde sayıp sonuçları birleştir.
2. Bilerek yarışan sayacı ThreadSanitizer destekli ortamda incele, sonra mutex ve atomic ile ayrı ayrı düzelt.
3. jthread ve stop_token ile iptal edilebilir uzun hesap yap.
4. [Paralel log analiz mini projesini](KURS_HARITASI.md) tamamla ve ölç.

Sonraki ders: [Bellek modeli, UB ve performans](21_BELLEK_MODELI_UB_PERFORMANS.md).
