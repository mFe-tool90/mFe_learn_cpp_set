# 29 — Portföy, Sürümleme ve Açık Kaynak Hazırlığı

GitHub'a kod koymak, projeyi anlaşılır bir ürüne dönüştürmenin başlangıcıdır. İyi portföy projesi; hangi problemi çözdüğünü, nasıl kurulacağını, hangi kararların alındığını ve hangi sınırların bulunduğunu gösterir.

## Proje README yapısı

1. Projenin adı ve tek cümlelik amacı.
2. Ekran görüntüsü veya kısa terminal örneği.
3. Özellikler ve özellikle desteklenmeyenler.
4. Gereksinimler: işletim sistemi, derleyici, CMake sürümü.
5. Temiz kurulum ve derleme komutları.
6. Kullanım örneği.
7. Test çalıştırma.
8. Mimari özeti.
9. Yol haritası ve bilinen sorunlar.
10. Lisans ve katkı bilgisi.

“Bende çalışıyor” yerine sıfırdan clone eden kişinin adımlarını CI ortamında doğrula.

## Lisans ve telif

Lisans yoksa başkalarının kodu kullanma, değiştirme ve dağıtma hakkı otomatik olarak açık değildir. MIT, Apache-2.0 veya GPL gibi lisansların koşulları farklıdır; amaca göre bilinçli seç ve LICENSE dosyasını tam metinle ekle.

Başka eğitim sitesinden paragraf veya kodu kopyalayıp sahiplenme. Kısa alıntıyı gerektiren durumda kaynağı ve lisansı belirt; tercihen kavramı öğrenip özgün örnek yaz. Üçüncü taraf asset, model, font ve seslerin lisanslarını da THIRD_PARTY_NOTICES gibi dosyada kaydet.

## Sürüm

Semantic Versioning yaklaşımı:

- MAJOR: Uyumsuz API değişikliği.
- MINOR: Geriye uyumlu özellik.
- PATCH: Geriye uyumlu düzeltme.

0.x geliştirme sürümünde bile değişiklik günlüğü tut. Tag ile release oluştur, kaynak arşivi ve gerekiyorsa binary checksum yayınla. Debug binary ve yerel yapılandırmayı release'e karıştırma.

## CI kontrolü

Bir pull request için:

- Desteklenen derleyicilerle temiz configure/build.
- Otomatik testler.
- Formatter veya biçim kontrolü.
- Statik analiz.
- Sanitizer için uygun ayrı job.
- Release paketinin smoke testi.

Matrix build, Windows/Linux ve farklı derleyicilerde taşınabilirlik hatalarını erken gösterir. Her kombinasyonu desteklemek zorunda değilsin; desteklenenleri README'de açık yaz.

## Katkı akışı

CONTRIBUTING dosyasında geliştirme kurulumu, branch/commit beklentisi, test ve kod stili anlat. Issue şablonu ortam, tekrar adımları, beklenen/gerçek sonuç ister. Davranış kuralları topluluk sağlığı için yararlıdır.

Güvenlik açığının herkese açık issue ile bildirilmesini istemiyorsan SECURITY dosyasında özel rapor kanalını ve desteklenen sürümleri belirt. Yanıt süresi sözü vereceksen sürdürebileceğin kadarını yaz.

## Portföy anlatısı

Mülakatta kod satırı sayısını değil şunları anlat:

- Problem ve kısıtlar.
- Seçtiğin mimari ve reddettiğin alternatif.
- Karşılaştığın ölçülebilir hata.
- Test/profil sonucuyla yaptığın değişiklik.
- Bugün yeniden yapsan neyi farklı yapacağın.

Bu, öğrenme ve mühendislik muhakemesini gösterir.

## Sık yapılan hatalar

- Build çıktısı, IDE cache'i ve gizli anahtarı commit etmek.
- Çalışmayan kurulum talimatı yazmak.
- Başka projelerin README veya ders metnini kopyalamak.
- Her değişiklikte API'yi bozup sürüm notu yazmamak.
- Onlarca yarım repo yerine tamamlanmış tek proje sunmamak.

## Alıştırmalar

1. En iyi mini projen için yukarıdaki on bölümlü README'yi yaz.
2. Temiz bir klasörde clone/build/test prova et.
3. CHANGELOG ve ilk 0.1.0 tag planı hazırla.
4. [Kurs haritasındaki](KURS_HARITASI.md) değerlendirmeyle projeni puanla ve 8 altındaki alanları düzelt.

Kurs burada bitmiyor. Eksiklerini [kurs haritasıyla](KURS_HARITASI.md) belirle, bir bitirme projesi seç ve gerçek kullanıcı geri bildirimiyle ikinci sürümü üret.
