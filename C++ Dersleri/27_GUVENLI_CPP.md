# 27 — Güvenli ve Dayanıklı C++

Güvenlik sonradan eklenen bir kontrol değildir. Güven sınırlarını, kaynak limitlerini ve hata davranışını tasarım aşamasında belirlemektir.

## Tehdit modeli

Önce şu soruları yaz:

- Korunan varlık nedir: hesap, dosya, kişisel veri, sistem bütünlüğü?
- Girdi nereden gelir ve hangisine güvenilmez?
- Saldırgan ne kazanabilir?
- İşlem hangi yetkiyle çalışır?
- Hata olduğunda güvenli durum nedir?

Yerel masaüstü aracında bile açılan proje dosyası veya eklenti güvenilmeyen kaynak olabilir.

## Sınır ve taşma

    bool guvenliBoyut(std::size_t adet, std::size_t elemanBoyutu)
    {
        return elemanBoyutu == 0
            || adet <= std::numeric_limits<std::size_t>::max() / elemanBoyutu;
    }

adet * elemanBoyutu işlemini yaptıktan sonra kontrol etmek geç olabilir; çarpım taşmış olabilir. Boyutu bellek ayırmadan önce sınırla. Dosya içindeki uzunluğu doğrudan vector resize'a verme.

## Yaşam süresi ve sahiplik

Use-after-free, double-free ve buffer overflow C++ güvenliğinin temel riskleridir. Öncelik:

1. Değerler, string, vector ve array.
2. Görünümler için span/string_view, fakat kaynak ömrü belgeli.
3. Sahiplik için unique_ptr.
4. Gerçek ortak sahiplik varsa shared_ptr.
5. Ham pointer aritmetiği yalnız dar ve testli düşük seviye sınırda.

C++ Core Guidelines ve statik analiz bu kararları denetlemeye yardımcı olur.

## En az yetki

Programı gereksiz yönetici yetkisiyle çalıştırma. Yazma gerekmiyorsa salt okunur aç. Yalnız belirlenmiş klasöre yaz. Ağ hizmetini gereksiz arayüzlerde dinletme. Yetki düşürme ve işletim sistemi erişim kontrollerini uygulama içi kontrollerin yerine değil yanına koy.

## Komut ve yol enjeksiyonu

Kullanıcı metnini shell komutuna eklemek tehlikelidir. Mümkünse shell kullanmadan süreç API'sine ayrı argümanlar ver. Dosya yolunu normalize ederken hedef kök içinde kaldığını doğrula; yalnız ".." metnini silmek yeterli değildir. Sembolik bağlantı ve yarış koşulları yüksek riskli işlemlerde ayrıca incelenmelidir.

## Gizli bilgi

API anahtarını kaynak koda, Git geçmişine veya log'a koyma. Ortam değişkeni tek başına her durumda gizli kasa değildir; dağıtım ortamının secret yönetimini kullan. Hata mesajında token, parola, kişisel veri veya tam hassas payload yazma.

## Bağımlılık ve tedarik zinciri

- Sürümü kilitle ve kaynak kaydını tut.
- Güvenlik güncellemelerini izle.
- Kullanılmayan bağımlılığı kaldır.
- Build ve release'i tekrarlanabilir yap.
- İndirilen binary/hash/imza doğrulama politikasını belirle.
- Lisans koşullarını incele.

## Test stratejisi

Normal örneklerin yanında sınır, bozuk ve düşmanca girdiler üret. Parser için fuzzing; matematik özellikleri için property-based test; sanitizer ve statik analiz kullan. Fuzz testin çökme bulmaması güvenlik kanıtı değildir.

## Sık yapılan hatalar

- “Yerel uygulama, saldırı olmaz” demek.
- Sınırı parse ettikten sonra değil, allocation sonrasında kontrol etmek.
- Hata ayrıntısında gizli bilgiyi kullanıcıya göstermek.
- Sertifika doğrulamasını geliştirme kolaylığı için kapatıp unutmak.
- Güvenliği yalnız try-catch sanmak.

## Alıştırmalar

1. Eski projendeki bütün dış girdi noktalarını listele ve limit yaz.
2. Dosya parserına maksimum satır, alan ve kayıt sayısı ekle.
3. Log mesajlarını gizli bilgi açısından inceleyen kontrol listesi oluştur.
4. Bir mini proje için veri akış diyagramı ve üç tehdit yaz.

Başvuru: [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines).

Sonraki ders: [Windows kernel sürücüsü öğrenme yolu](28_KERNEL_DRIVER_YOL_HARITASI.md).
