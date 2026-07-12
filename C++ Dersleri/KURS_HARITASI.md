# Kurs Haritası ve Proje Kilometre Taşları

Bu harita, dersleri yalnız okumak yerine ürün çıkararak ilerlemeni sağlar. Süreler tahmindir; hızlı bitirmekten çok anlayarak ilerlemek önemlidir.

## Aşama 1 — Programla konuşmak

Dersler: 01–05  
Hedef: Kaynak kodu derlemek, değişken kullanmak, karar vermek ve tekrar kurmak.

**Mini proje: Sayı tahmin oyunu**

- Program 1–100 arasında rastgele sayı seçsin.
- Kullanıcıdan tahmin alsın.
- “Daha büyük” veya “daha küçük” ipucu versin.
- Hatalı metin girişinde çökmek yerine tekrar sorsun.
- Kaç denemede bilindiğini göstersin.

Teslim ölçütü: Uyarısız derlenmeli; oyunun bitiş ve yeniden başlama koşulları açık olmalı.

## Aşama 2 — Kodu parçalara ayırmak

Dersler: 06–10  
Hedef: Fonksiyon, koleksiyon, metin ve kendi veri türlerini birlikte kullanmak.

**Mini proje: Konsol tabanlı öğrenci takip**

Bir öğrenciyi ad, numara ve not listesiyle temsil et. Öğrenci ekleme, arama, ortalama hesaplama ve sınıf raporu işlerini ayrı fonksiyonlara böl. Verileri vector içinde tut. Olmayan öğrenci arandığında anlaşılır mesaj ver.

Teslim ölçütü: main yalnızca uygulamanın akışını yönetsin; hesap ayrıntıları fonksiyonlarda olsun.

## Aşama 3 — Kaynak ömrünü yönetmek

Dersler: 11–14  
Hedef: Sınıf tasarlamak, sahiplik ve yaşam süresini anlamak.

**Mini proje: Envanter ve eşya sistemi**

Item tabanı yerine önce basit composition düşün: ad, ağırlık ve değer taşıyan Item; kapasitesi olan Inventory sınıfı oluştur. Eşya ekleme başarısız olabilsin. Aynı nesneye iki yerin sahip olması gerekip gerekmediğini açıkla. Gerekmiyorsa smart pointer ekleme.

Teslim ölçütü: new/delete kullanılmamalı; sınıfın geçerli durumu constructor ile kurulmalı.

## Aşama 4 — Standart kütüphaneyle üretkenlik

Dersler: 15–18  
Hedef: Tekrarlı kodu generic hale getirmek, algoritmaları kullanmak, kalıcı veri ve test eklemek.

**Mini proje: Harcama analiz aracı**

CSV benzeri bir dosyadan tarih, kategori ve miktar oku. Kategoriye göre toplam çıkar, en büyük harcamaları sırala ve raporu başka dosyaya yaz. Bozuk satırları raporla. En az üç hesaplama fonksiyonuna test yaz. CMake ile tek komutta derle.

Teslim ölçütü: Veri okuma, iş kuralları ve çıktı katmanları birbirinden ayrılmalı.

## Aşama 5 — Ölçek ve eşzamanlılık

Dersler: 19–22  
Hedef: Doğru veri yapısını seçmek, maliyeti ölçmek ve paylaşılan veriyi güvenle kullanmak.

**Mini proje: Paralel log analizcisi**

Birden fazla metin dosyasını ayrı görevlerde tara. Hata seviyelerini say ve en sık hata kodlarını çıkar. Sonuç birleştirmeyi mutex veya görev sonuçlarıyla güvenli yap. Tek thread ve çok thread sürelerini aynı veriyle ölç.

Teslim ölçütü: “Daha hızlı oldu” demek yerine ölçüm tablosu sun; veri yarışını analiz et.

## Aşama 6 — Gerçek ürün düşüncesi

Dersler: 23–29  
Hedef: Mimari sınırlar, oyun/sistem alanları, güvenlik ve dağıtım.

**Bitirme projesi seçenekleri**

1. Küçük 2B oyun çekirdeği: sabit zaman adımı, component tabanlı varlıklar, çarpışma ve kayıt.
2. Windows sistem gözlemcisi: süreç listesini salt okunur gösterme, kaynakları RAII ile kapatma ve Unicode arayüz.
3. Ağ üzerinden sohbet prototipi: mesaj çerçeveleme, uzunluk sınırı, bağlantı kopması ve timeout yönetimi.
4. Çapraz platform komut satırı aracı: filesystem, yapılandırma, test, CMake install ve GitHub Actions.

Kernel sürücüsü bu aşamanın doğrudan bitirme projesi değildir. Önce kullanıcı modu sistem programlama, debugger, bellek güvenliği ve sanal makine laboratuvarı tamamlanmalıdır.

## Aşama 7 — Kütüphane ve altyapı derinleşmesi

Dersler: 30–35  
Hedef: Çok dosyalı projelerde derleme/link sınırlarını, kararlı API tasarımını, bağımlılık ve kalite otomasyonunu öğrenmek.

**Uzmanlık projesi: Yeniden kullanılabilir C++ kütüphanesi**

Bir alan seç: 2B matematik, komut satırı ayrıştırma, kayıt biçimi veya küçük olay sistemi. Public başlıkları uygulama ayrıntısından ayır, hem statik hem paylaşılan kütüphane derle, CMake install/export ekle, bir örnek tüketici proje yaz. Unit, property ve fuzz hedefleriyle sınırları doğrula. En az Windows ve bir başka CI ortamında derle.

Teslim ölçütü: Kullanıcı yalnız belgelenmiş public API'yi include etmeli; paket sürümü, desteklenen derleyiciler ve ABI politikan README'de açık olmalı.

## Haftalık çalışma düzeni

| Gün | Çalışma |
|---|---|
| 1 | Yeni kavram ve küçük örnek |
| 2 | Örneği bakmadan yeniden yazma |
| 3 | İki alıştırma |
| 4 | Mini projeye özellik ekleme |
| 5 | Debug, test ve refactor |
| 6 | README ve öğrendiklerini yazma |
| 7 | Dinlenme veya eksik tamamlama |

## Proje değerlendirme puanı

Her maddeye 0–2 puan ver:

- Doğruluk: Normal ve hatalı girdilerde beklenen sonuç.
- Okunabilirlik: İsimler niyeti anlatıyor, fonksiyonlar küçük.
- Güvenlik: Sınırlar, yaşam süreleri ve hatalar yönetiliyor.
- Test: Kritik davranışlar otomatik doğrulanıyor.
- Yapı: Derleme talimatı ve bağımlılıklar açık.
- Belgeleme: Kurulum, kullanım ve bilinen kısıtlar yazılı.

8 puan altındaysa yeni özellik eklemeden önce mevcut projeyi iyileştir. Profesyonellik özellik sayısından çok, var olan davranışın güvenilirliğidir.
