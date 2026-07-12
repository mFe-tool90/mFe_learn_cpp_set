# Unreal Engine 5.x Öğretme — Türkçe Uygulamalı Kurs

Bu klasör, Unreal Engine'i ilk kez açan bir öğrenciyi küçük ama yayınlanabilir bir oyun geliştirebilecek düzeye taşımak için hazırlanmıştır. Dersler yalnızca düğme isimlerini ezberletmez; bir oyun sisteminin neden o sınıfa, o Blueprint'e veya o veri yapısına ait olduğunu da açıklar.

## Sürüm ve uyumluluk

- Uygulama hedefi: **Unreal Engine 5.6.1**.
- Kaynak bağlantıları: Epic'in güncel **Unreal Engine 5.x** belgeleri. Belgelerin üst kısmındaki sürüm seçicisinden gerektiğinde `5.6` seçilebilir.
- 5.7/5.8'de arayüzde küçük isim veya konum değişiklikleri olabilir. Bir seçenek görünmüyorsa önce `Edit > Plugins`, sonra `Edit > Project Settings` içinde arayın.
- Deneysel/Beta özellikler yerine temel ve kararlı sistemler öğretilir. Iris, PCG, StateTree gibi gelişmiş sistemler tanıtılır; üretim projesine eklemeden önce kullandığınız sürümün belgeleri kontrol edilmelidir.
- Kod örneklerinde proje API makrosu `KURSPROJESI_API` olarak yazılmıştır. Bunu kendi proje adınızın ürettiği makroyla değiştirin.

## Gerekenler

- Unreal Engine 5.6.1
- C++ dersleri için Visual Studio 2022: `Desktop development with C++`, `Game development with C++` ve Windows SDK bileşenleri
- En az 60 GB boş alan; Derived Data Cache ve paket çıktıları büyüyebilir
- Git; büyük `.uasset` ve `.umap` dosyaları paylaşılacaksa Git LFS

## Nasıl çalışılmalı?

Her ders için şu düzeni uygulayın:

1. **Oku:** Kavramları ve terimleri kendi cümlenizle özetleyin.
2. **Yap:** Dersteki mini uygulamayı boş bir projede tekrarlayın.
3. **Boz:** Bir bağlantıyı veya ayarı kasıtlı değiştirip hatayı gözlemleyin.
4. **Düzelt:** Output Log, Blueprint Debugger veya Visual Studio ile sebebi bulun.
5. **Genişlet:** Alıştırmalardan en az birini yardım almadan tamamlayın.
6. **Kaydet:** Küçük ve anlamlı bir Git commit'i oluşturun.

Blueprint düğümlerini metinde `Event BeginPlay -> Create Widget -> Add to Viewport` biçiminde gösteriyoruz. Ok işareti, yürütme kablosunun izlediği sıradır. Veri bağlantıları ayrıca açıklanır.

## Kurs rotası

| Aşama | Dersler | Ortaya çıkan ürün |
|---|---|---|
| Başlangıç | 00–04 | Düzenli proje, etkileşimli kapı, olay tabanlı Blueprint sistemi |
| Oynanış | 05–09 | C++ tabanlı karakter, kurallar ve yeniden eşlenebilir giriş |
| Görsel/karakter | 10–12 | Parametreli materyal, çalışan animasyon ve devriye gezen düşman |
| Oyun sistemleri | 13–16 | HUD, kayıt, efekt ve iki oyunculu prototip |
| Yayına hazırlık | 17–19 | Ölçülmüş performans, Windows paketi ve tekrar kullanılabilir eklenti |
| Bitirme | Proje kilometre taşları | Dikey dilim ve GitHub sunumu |

## En önemli ilke

Unreal projesinde her şeyi Character Blueprint içine koymak başlangıçta hızlı görünür, fakat proje büyüdükçe bağımlılıkları yönetilemez hâle getirir. Bu kursta sorumluluklar ayrılır: girdi PlayerController/Enhanced Input tarafında, kalıcı profil SaveGame'de, eşleşme kuralları GameMode'da, ağda görülecek ortak durum GameState/PlayerState'te ve tekrar kullanılabilir davranış Actor Component'te tutulur.

## GitHub'a koyarken

- `Binaries/`, `DerivedDataCache/`, `Intermediate/`, `Saved/` ve IDE geçici dosyalarını commit etmeyin.
- `Config/`, `Content/`, `Plugins/`, `Source/` ve `.uproject` dosyasını commit edin.
- Lisansı size ait olmayan Marketplace/Fab varlıklarını depoya yüklemeyin.
- Ekran görüntüleri, kısa bir oynanış videosu, kullanılan UE sürümü, kurulum adımları ve kontroller ana proje README'sinde bulunsun.
- Üçüncü taraf içeriklerin lisanslarını `THIRD_PARTY_NOTICES.md` içinde belirtin.

## Resmî başlangıç kaynakları

- [Unreal Engine belgeleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-5-8-documentation)
- [Unreal Editor arayüzü](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-editor-interface)
- [C++ ile programlama](https://dev.epicgames.com/documentation/en-us/unreal-engine/programming-with-cplusplus-in-unreal-engine)
- [Blueprint Visual Scripting](https://dev.epicgames.com/documentation/en-us/unreal-engine/blueprints-visual-scripting-in-unreal-engine)

Sonraki adım: [Ders indeksi](DERS_INDEKSI.md).

Okurken yabancı bir kavramla karşılaşırsanız [Unreal terimleri sözlüğü](UNREAL_TERIMLERI_SOZLUGU.md) bölümüne bakın.
