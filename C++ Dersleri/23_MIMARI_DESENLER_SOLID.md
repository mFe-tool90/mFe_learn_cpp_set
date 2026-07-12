# 23 — Mimari, SOLID ve Tasarım Desenleri

Mimari, klasör adlarından önce bağımlılıkların yönüdür. İş kuralları kullanıcı arayüzü, veritabanı veya oyun motoru ayrıntısına doğrudan bağlıysa test ve değişiklik pahalılaşır.

## Katman sınırı

Basit uygulama:

    UI/CLI -> Uygulama Servisi -> Alan Modeli
                       |
                       v
                 Depolama Arayüzü
                       ^
                       |
                  Dosya/DB Uyarlayıcı

Alan modeli dosya açmayı bilmez; harcama, sipariş veya oyuncu kurallarını bilir. Dış dünya ayrıntıları arayüz arkasında kalır.

## SOLID'i kural listesi değil soru olarak kullan

- S: Bu sınıfın değişmesi için kaç farklı neden var?
- O: Yeni davranış eklemek mevcut doğrulanmış kodu sürekli değiştiriyor mu?
- L: Türetilmiş tür tabanın sözleşmesini gerçekten koruyor mu?
- I: Kullanıcılar ihtiyaç duymadığı büyük arayüzlere zorlanıyor mu?
- D: Üst düzey iş kuralı somut altyapıya mı bağlı?

Her sınıf için arayüz üretmek SOLID değildir. Gereksiz soyutlama, kodu izlemeyi zorlaştırır.

## Dependency injection

    class SkorServisi {
    public:
        explicit SkorServisi(ISkorDeposu& depo) : depo_{depo} {}

        void kaydet(const Skor& skor)
        {
            if (skor.puan < 0) {
                throw std::invalid_argument("Negatif skor");
            }
            depo_.ekle(skor);
        }
    private:
        ISkorDeposu& depo_;
    };

Servis somut SQL veya dosya sınıfı oluşturmuyor; ihtiyacını constructor üzerinden alıyor. Testte bellek içi sahte depo verilebilir.

## Desenlerden seçmeler

- Strategy: Değişebilir algoritmayı arayüz/değer olarak verme; farklı hareket veya fiyatlandırma.
- Observer: Olayı dinleyicilere yayma; yaşam süresi ve abonelik iptali kritiktir.
- Command: Eylemi nesne olarak temsil; geri alma, kuyruk ve input eşleme.
- State: Duruma göre davranışı ayrı türlerde toplama; dev if zincirini azaltabilir.
- Factory: Oluşturma ayrıntısını tek noktada tutma.

Desen, problem adı koyar; hazır kalıp dayatmaz. İki basit if için State sınıfları üretmek aşırı tasarımdır.

## Veri akışı ve hata sınırları

Katmanlar arasında domain türleri taşı. UI metnini en iç katmana sokma. Hataları her katmanda aynı biçimde bırakmak zorunda değilsin: dosya bulunamadı hatası uygulama katmanında “kayıt yüklenemedi” sonucuna çevrilebilir; teknik ayrıntı logda kalır.

## Refactor güvenliği

Mimariyi tek büyük yeniden yazımla değil:

1. Mevcut davranışa test ekle.
2. Bir bağımlılık sınırı seç.
3. Küçük arayüz çıkar.
4. Çağrıları taşı.
5. Test ve performansı doğrula.

## Sık yapılan hatalar

- Tasarım desenini özgeçmiş için kullanmak.
- Global service locator ile bağımlılıkları gizlemek.
- Her sınıfa Manager, Helper veya Util adı vermek.
- Katmanlar arasında aynı dev veri nesnesini dolaştırmak.
- Test doubles ile gerçek entegrasyon testlerini tamamen değiştirmek.

## Alıştırmalar

1. Dosyaya bağlı öğrenci projesinde depo arayüzü çıkar.
2. Hesap makinesinde işlemleri Strategy olarak modelle; basit switch ile kıyasla.
3. Oyun komutlarını Command ile kuyrukla ve geri alma tasarla.
4. Bir sınıfını sorumluluk nedenlerine göre böl, önce/sonra bağımlılık şeması çiz.

Sonraki ders: [Oyun programlama için C++ ve ECS](24_OYUN_PROGRAMLAMA_ECS_MATEMATIK.md).
