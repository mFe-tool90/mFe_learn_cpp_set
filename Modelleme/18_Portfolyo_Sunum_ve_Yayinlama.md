# 18 — Portfolyo, Sunum ve GitHub'da Yayınlama

İyi model üretmek ile iyi modeli anlaşılır biçimde göstermek farklı becerilerdir. Portfolyo sunumu, yalnız final render değil; sanat ve teknik kararların kısa, güvenilir kanıtıdır. İşveren, ekip arkadaşı veya öğrenci modelin ne kadarını senin yaptığını, hangi kısıtlarla çalıştığını ve oyun motorunda gerçekten çalışıp çalışmadığını hızlıca anlayabilmelidir.

## Portfolyo parçasının yapısı

Tek çalışma için önerilen sıra:

1. Güçlü kapak görseli
2. Kısa proje özeti
3. Final beauty render'lar
4. Oyun kamerası / Unreal görüntüsü
5. Wireframe ve triangle sayısı
6. High-poly / low-poly karşılaştırması
7. UV ve texture seti
8. PBR kanal örnekleri
9. LOD ve collision
10. Süreç görüntüsü: blockout → final
11. Kullanılan araçlar ve kişisel katkı
12. Öğrenilenler ve sınırlamalar

Her aşamayı göstermek zorunda değilsin. Başvurmak istediğin role göre seçim yap. Environment artist için modüler sistem ve sahne; character artist için anatomy, topology, texture ve deformasyon daha önemlidir.

## Final render hazırlama

Modeli tamamen karanlık veya aşırı efektli sahnede saklama. En az bir nötr ışık görünüşü kullan:

- Ana ışık biçimi tanımlar.
- Dolgu ışığı karanlık yüzleri okunur tutar.
- Rim/back light silueti arka plandan ayırabilir.
- Nötr arka plan materyal renklerini çarpıtmaz.

Kamera lensi biçimi değiştirebilir. Çok geniş açı yakın çekimde oranları abartır. Kahraman açı için estetik lens seçsen bile teknik görsellerde daha nötr perspektif göster. Modeli kadraja sıkıştırma; çevresinde nefes payı bırak.

Renk yönetimi ve ton eşleme sonucu etkiler. Blender render'ı ile Unreal ekran görüntüsü farklı görünüyorsa renk uzayı, exposure ve ton mapper farkını not et. Texture'ı sırf tek render'a uysun diye bozma.

## Teknik sunum

Wireframe görselinde mesh okunmalıdır. Katı modelin üstüne ince, kontrastlı tel görünümü kullan. Yalnız yoğun high-poly wire göstermek yerine oyunda kullanılan low-poly'yi öne çıkar.

Teknik bilgiyi tabloyla sun:

| Özellik | Değer |
|---|---|
| LOD0 triangle | Projeden ölçülen değer |
| LOD1 / LOD2 | Projeden ölçülen değerler |
| Texture | Örn. 2048 BC, N, ORM |
| Materyal slotu | Sayı |
| UV seti | Texture + gerekiyorsa lightmap |
| Skeleton | Kemik/influence bilgisi |
| Motor | Kullanılan Unreal sürümü |

Sayıyı tahmin edip kesinmiş gibi yazma. Blender ve Unreal'ın vertex/triangle sayımlarındaki farkları gerekiyorsa belirt.

## Süreç anlatımı

Uzun günlük yerine karar odaklı yaz:

- Sorun: Modüler köşe birleşiminde boşluk vardı.
- Deneme: Pivot ve grid ölçülerini karşılaştırdım.
- Çözüm: Bütün modülleri 50 cm grid ve alt-köşe pivot standardına aldım.
- Sonuç: Unreal'da snap ile açıklıksız kurulum sağlandı.

Bu biçim, yalnız araç kullanmadığını; sorunu tanımlayıp çözebildiğini gösterir. Başarısız denemeyi göstermekten korkma, fakat neden başarısız olduğunu ve ne öğrendiğini açıkla.

## Katkı ve kaynak şeffaflığı

Ekip projesinde hangi varlığı, texture'ı, rig'i veya ışığı senin yaptığını yaz. Hazır asset, Megascans, eklenti, base mesh veya tutorial kullandıysan belirt. Şeffaflık çalışmanın değerini düşürmez; belirsizlik güveni düşürür.

Konsept başka sanatçıya aitse adı ve izin/kaynak bağlantısını ekle. İnternetten bulunan görseli sahiplik iddiasıyla depoya yükleme. Lisans, portfolyoda gösterme ve yeniden dağıtma hakları aynı şey olmayabilir.

## GitHub depo düzeni

Eğitim veya örnek varlık deposu için:

    README.md
    LICENSE
    Docs/
    Source/
      Blender/
    Exports/
    Textures/
    Unreal/
    Renders/

README içinde:

- Projenin amacı
- Görsel önizleme
- Kullanılan yazılım sürümleri
- Dosyaların nasıl açılacağı
- Export/import notları
- İçerik listesi
- Lisans ve üçüncü taraf kaynaklar
- Bilinen sorunlar

Büyük .blend, .fbx, .uasset ve yüksek çözünürlüklü texture dosyaları Git geçmişini büyütür. Git LFS veya ayrı indirilebilir sürüm değerlendir. .gitignore ile Saved, Intermediate, DerivedDataCache gibi yeniden üretilebilir Unreal klasörlerini depoya ekleme. Bir Unreal projesinin hangi klasörlerinin sürümleneceğini resmî doküman ve ekip standardına göre belirle.

## Görsel dosya düzeni

Dosya adlarını tutarlı kullan:

- ProjeAdi_Hero_01.png
- ProjeAdi_Wireframe_01.png
- ProjeAdi_UV_01.png
- ProjeAdi_LOD_Chart.png
- ProjeAdi_Process_01.png

Web görsellerini gereksiz dev boyutta bırakma. Metin okunacak kadar yüksek, sayfanın hızlı açılacağı kadar sıkıştırılmış çözünürlük seç. Renk profili ve JPEG/PNG kullanımını içerik türüne göre belirle.

## Örnek uygulama: takım çantası proje sayfası

1. Unreal içinde üç çeyrek açıdan ana render al.
2. Nötr ışıkta ön, arka ve alt görünüş ekle.
3. Low-poly wireframe ile high-poly karşılaştırma görseli hazırla.
4. UV layout ve Base Color/Normal/ORM küçük önizlemelerini tek sayfada düzenle.
5. LOD0–LOD2'yi aynı uzaklık ve kadrajda karşılaştır.
6. Collision görünümünün ekran görüntüsünü ekle.
7. Beş cümlede amaç, hedef platform, kullandığın yöntem ve en önemli öğrendiğin şeyi yaz.
8. Kaynak .blend ve export dosyasını açıklayan README hazırla.
9. Depoyu temiz bir klasöre klonlayıp bağlantıların ve yönergelerin gerçekten çalıştığını test et.

## Portfolyo kalite kontrolü

- İlk görsel üç saniyede konuyu anlatıyor mu?
- Aynı açıdan gereksiz beş render var mı?
- En zayıf çalışma genel kaliteyi düşürüyor mu?
- Teknik veriler okunaklı mı?
- Unreal içinde çalıştığı gösteriliyor mu?
- Hazır içerik ve kişisel katkı açık mı?
- İmla ve bağlantılar kontrol edildi mi?
- İletişim bilgisi güncel mi?
- Mobil ekranda görseller okunuyor mu?

Az sayıda güçlü ve tamamlanmış çalışma, çok sayıda yarım egzersizden daha iyi bir portfolyo oluşturur.

## Sık yapılan hatalar

- **Modeli yalnız dramatik karanlıkta göstermek:** Topoloji ve materyal kalitesi değerlendirilemez.
- **Sadece beauty render koymak:** Oyun varlığı olduğuna dair teknik kanıt eksik kalır.
- **Her denemeyi portfolyoya eklemek:** En zayıf parça kalite algısını belirler.
- **Kullanılan hazır kaynakları saklamak:** Güven sorunu oluşturur.
- **Dosyaları açıklamasız yüklemek:** Başkası projeyi açamaz veya doğru sürümü bilemez.
- **Dev ikili dosyaları normal Git'e eklemek:** Depo yavaşlar ve geçmiş gereksiz büyür.
- **Bağlantıları test etmemek:** Klonlanan projede texture veya Unreal içerikleri kayıp çıkar.
- **İstatistikleri uydurmak:** Teknik görüşmede kolayca anlaşılır.

## Alıştırmalar

1. Aynı model için kötü ve iyi kapak görseli tasarla; farkı beş maddede açıkla.
2. Projeni teknik olmayan birine üç cümlede, teknik sanatçıya on cümlede anlat.
3. Wireframe, UV ve texture kanallarını tek okunaklı sunum sayfasında düzenle.
4. Depoyu yeni klasöre klonlayarak README talimatlarını baştan uygula.
5. Bir çalışmanı çıkarınca portfolyonun güçlenip güçlenmediğini dürüstçe değerlendir.

## Teslim çıktısı

- GitHub'a hazır README
- En az üç final render
- Wireframe, UV, texture, LOD ve collision teknik sayfaları
- Blockout–final süreç karşılaştırması
- Ölçülmüş teknik özellik tablosu
- Üçüncü taraf kaynak ve katkı listesi
- Lisans kararı ve kullanım açıklaması
- Temiz klon/açılış testi sonucu

## Resmî kaynaklar

- [Blender kamera ayarları](https://docs.blender.org/manual/en/latest/render/cameras.html)
- [Blender render çıktısı](https://docs.blender.org/manual/en/latest/render/output/index.html)
- [Unreal Engine High Resolution Screenshot](https://dev.epicgames.com/documentation/en-us/unreal-engine/taking-screenshots-in-unreal-engine)
- [Unreal Engine Movie Render Pipeline](https://dev.epicgames.com/documentation/en-us/unreal-engine/movie-render-pipeline-in-unreal-engine)
- [Unreal Engine kaynak kontrolü](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-source-control-in-the-unreal-editor)
- [GitHub Large File Storage](https://docs.github.com/en/repositories/working-with-files/managing-large-files/about-git-large-file-storage)
