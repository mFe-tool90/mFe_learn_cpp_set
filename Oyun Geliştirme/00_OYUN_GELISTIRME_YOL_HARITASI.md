# 00 — Oyun Geliştirme Yol Haritası

Oyun yapmak yalnız kod yazmak değildir. Programlama, tasarım, matematik, görsel üretim, ses, test ve performans aynı üründe birleşir. Tek kişinin hepsinde uzman olması gerekmez; fakat her alanın temel dilini bilmesi gerekir.

## Temel alanlar

- Gameplay programming: hareket, savaş, envanter, görev ve kurallar
- Engine programming: render, fizik, bellek, asset ve araç altyapısı
- Game design: hedef, karar, ödül, zorluk ve oyuncu deneyimi
- Level design: mekân, tempo, yönlendirme ve karşılaşma düzeni
- Art: model, texture, material, rig, animation ve VFX
- Audio: efekt, müzik, ortam ve miks
- UI/UX: menü, HUD, erişilebilirlik ve geri bildirim
- Production: kapsam, görev takibi, sürüm kontrolü ve build
- QA: hata bulma, tekrar üretme ve regression testi

## Doğru başlangıç sırası

1. C++ temelini öğren.
2. Konsolda küçük oyun mantığı yaz.
3. Vektör ve zaman matematiğini öğren.
4. Küçük bir motor/framework veya Unreal ile hareketli prototip yap.
5. Bir mekaniği baştan sona bitir.
6. Asset, ses, UI, save ve paketleme ekle.
7. Küçük oyunu yayınlanabilir build haline getir.

## İlk oyun kapsamı

İlk oyun için açık dünya, MMORPG veya rekabetçi çevrimiçi FPS seçme. Şunlardan biri uygundur:

- Tek ekran hedef toplama
- Küçük 2B platform bölümü
- Üçüncü şahıs engel parkuru
- Dalga tabanlı arena
- Kısa bulmaca odası

İlk hedef 10–15 dakikalık tamamlanabilir deneyimdir.

## Prototip ve üretim farkı

Prototip bir fikrin eğlenceli olup olmadığını hızlı test eder. Geçici görsel ve kötü düzen kabul edilebilir. Üretim aşamasında kod mimarisi, asset isimleri, performans, hata yolları, save, ayarlar ve kullanıcı deneyimi gerekir. Prototipi temizlemeden büyütmek teknik borcu hızla artırır.

## Dikey dilim

Dikey dilim oyunun küçük ama bitmiş parçasıdır: giriş, oynanış, ses, görsel, UI ve başarısızlık/başarı akışı birlikte çalışır. Tüm haritaları yapıp sonra mekanik eklemek yerine bir odayı tam bitirmek daha öğreticidir.

## Haftalık çalışma

- 2 gün programlama
- 1 gün oyun matematiği ve fizik
- 1 gün Unreal/engine araçları
- 1 gün model/texture/animation
- 1 gün proje özelliği
- 1 gün test, düzenleme ve öğrendiklerini yazma

