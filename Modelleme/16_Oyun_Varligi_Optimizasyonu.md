# 16 — Oyun Varlığı Optimizasyonu

Optimizasyon, modeli mümkün olan en düşük kaliteye indirmek değildir. Hedef görüntü ve oynanışı, hedef donanım bütçesi içinde üretmektir. Bir varlığın pahalı olup olmadığını yalnız poligon sayısından anlayamazsın; ekran kaplama alanı, materyal, texture belleği, draw call, shader karmaşıklığı, gölge, collision, animasyon ve sahnedeki tekrar sayısı birlikte değerlendirilir.

## Önce bütçe ve ölçüm

Şu sorular cevaplanmadan optimizasyon yapılamaz:

- Hedef platform nedir?
- Hedef çözünürlük ve kare hızı nedir?
- Varlık aynı anda kaç kez görülecek?
- Kamera ne kadar yaklaşacak?
- Static mi, skeletal mı?
- Nanite veya virtual texture gibi sistemler kullanılacak mı?
- Materyal saydam mı, masked mi, opaque mi?
- Dinamik gölge gerekiyor mu?

Bir kahraman araç tek kez görünürken küçük çöp kutusu yüzlerce kez kullanılabilir. Tek varlık ucuz olsa bile çoğaltma maliyeti toplamı büyütür.

## Geometri maliyeti

Triangle sayısı yararlı bir ölçüdür ama tek başına yeterli değildir. Çok küçük ve ince üçgenler raster verimliliğini düşürebilir. UV seam ve hard normal sınırı vertex'leri engine tarafında bölebilir; Blender'da görülen vertex sayısı GPU vertex sayısıyla aynı olmayabilir.

Geometriyi azaltırken şu sırayı izle:

- Hedef kamera mesafesini sabitle.
- Siluete katkı vermeyen edge'leri belirle.
- Küçük, tekrarlı ayrıntıyı normal map/trim/decal'e taşı.
- Görünmeyen iç yüzleri kaldır.
- Bevel segmentlerini mesafeye göre azalt.
- LOD veya Nanite yaklaşımını proje standardına göre doğrula.

Bir edge'i silmeden önce kamerada farkı ölç. Wireframe'de yoğun görünen ama ekranda yalnızca 20 piksel kaplayan nesne farklı değerlendirilir.

## Materyal ve draw call

Bir mesh'teki her material slot ayrı section ve çoğu durumda ayrı draw çağrısı doğurabilir. On küçük materyali tek mesh üzerinde kullanmak, üçgen sayısından daha büyük darboğaz yaratabilir. Atlas, trim sheet, material instance ve kanal paketleme ile slot sayısı azaltılabilir.

Ancak her şeyi tek dev atlas ve tek materyale zorlamak da streaming, güncelleme ve kalite sorunları doğurabilir. Aynı shader davranışı ve benzer çözünürlük ihtiyacı olan yüzeyleri birleştir.

Material Instance, aynı ana shader'ı farklı renk ve roughness parametreleriyle tekrar kullanır. Her varyant için farklı shader ağı derlenmesini önlemeye yardımcı olur.

## Texture belleği

Texture maliyetinde çözünürlük, kanal sayısı, sıkıştırma, mipmap ve kullanım sayısı önemlidir. 4K texture, 2K'nın her eksende iki katı ama piksel sayısında dört katıdır. Base Color, normal ve mask setleri birlikte düşünüldüğünde bellek hızla büyür.

Kontrol et:

- Ekranda gerçekten bu çözünürlük okunuyor mu?
- Normal map doğru compression türünde mi?
- Mask texture sRGB kapalı mı?
- Alpha kanalı gerçekten kullanılıyor mu?
- AO/Roughness/Metallic paketlenebilir mi?
- Mip seviyeleri açık mı?
- Aynı texture birden çok materyalde yeniden kullanılabilir mi?

## Overdraw ve saydamlık

Opacity kullanan yaprak, saç kartı, duman ve parçacıklar aynı pikseli tekrar tekrar işletebilir. Buna overdraw denir. Kartın büyük bölümü saydamsa görünmez piksel alanı yine maliyet doğurabilir. Kart biçimini içeriğe yakın kesmek, katman sayısını azaltmak ve uygun masked/opaque çözüm seçmek gerekir.

Saydam materyali sırf kenar yumuşak görünsün diye her yerde kullanma. Masked materyal bazı durumlarda daha kararlı olabilir; görsel gereksinim ve platform testi belirleyicidir.

## Skeletal Mesh maliyeti

Skeletal Mesh için:

- Kemik sayısı
- Vertex başına influence
- Deforme vertex sayısı
- Morph target sayısı
- Cloth simülasyonu
- Animasyon güncelleme sıklığı
- Skin cache ve gölge

gibi maliyetler bulunur. Uzak LOD'da küçük parmak/aksesuar kemiklerini azaltmak veya animasyon güncellemesini düşürmek proje için yararlı olabilir.

## Örnek uygulama: prop karşılaştırma testi

1. Takım çantasını bir Unreal test sahnesine tek örnek olarak koy.
2. Stat komutları, View Modes ve Unreal Insights/GPU profiler gibi proje araçlarıyla temel ölçüm al.
3. Aynı varlıktan 100 adet grid üzerine yerleştir; kamera ve ışığı sabitle.
4. Önce material slotlarını azaltan varyantı test et.
5. Sonra LOD'lu varyantı test et.
6. Texture çözünürlüğünü hedef ekranda görünür fark bırakmayacak şekilde karşılaştır.
7. Collision'ı sadeleştir ve fizik/oynanış davranışını doğrula.
8. Her değişiklikte görsel kalite ve süre/bellek sonucunu tabloya yaz.

Tek değişkenli test yap. Aynı anda mesh, texture, ışık ve kamera değişirse hangi optimizasyonun işe yaradığını anlayamazsın.

## Profil araçlarını kullanma

Unreal içinde Optimization Viewmodes, Shader Complexity, Quad Overdraw, Light Complexity ve benzeri görünümler sorunun türünü gösterir. Stat GPU, ProfileGPU ve Unreal Insights sürüme/projeye göre ayrıntı sunar. Ölçümü hedef donanım veya ona yakın ortamda yap; editör performansı paketlenmiş build ile aynı olmayabilir.

## Sık yapılan hatalar

- **Sadece triangle azaltmak:** Shader, texture veya draw call darboğazı değişmez.
- **Ölçmeden optimize etmek:** Zaman, görünmeyen probleme harcanır.
- **Tek varlık test etmek:** Sahnedeki tekrar maliyeti görülmez.
- **Her texture'ı 4K yapmak:** Ekran katkısı olmadan bellek artar.
- **Materyal slotlarını önemsememek:** Section/draw call sayısı büyür.
- **Saydam kartlarda boş alan bırakmak:** Overdraw artar.
- **Editör FPS'ini tek gerçek sanmak:** Paketlenmiş oyun ve hedef donanım farklı davranabilir.
- **Görsel kaliteyi kayıt altına almamak:** Optimizasyonun kabul edilebilir olup olmadığı kıyaslanamaz.

## Alıştırmalar

1. Aynı prop'u 1, 10, 100 ve 500 kez yerleştir; performans değerlerini kaydet.
2. Üç materyal slotunu atlas veya trim ile teke düşür; görsel ve teknik farkı ölç.
3. 4K, 2K ve 1K texture'ı hedef kamera mesafesinde kör karşılaştır.
4. Saydam yaprak kartının boş alanını azalt; shader complexity/overdraw görünümünü karşılaştır.
5. LOD0–LOD2 geçişlerinin triangle ve ekran boyutu tablosunu çıkar.

## Teslim çıktısı

- Optimizasyon öncesi/sonrası varlık sürümleri
- Triangle, material slot, texture bellek tahmini, collision ve LOD tablosu
- Sabit test sahnesi ve kamera konumu
- Unreal profil ekran görüntüleri
- Yakın plan ve oyun kamerası kalite karşılaştırması
- Hangi değişikliğin neden kabul edildiğini anlatan kısa teknik rapor

## Resmî kaynaklar

- [Unreal Engine performans ve profil genel bakışı](https://dev.epicgames.com/documentation/en-us/unreal-engine/testing-and-optimizing-your-content)
- [Unreal Engine profil araçları](https://dev.epicgames.com/documentation/en-us/unreal-engine/introduction-to-performance-profiling-and-configuration-in-unreal-engine)
- [Unreal Insights](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-insights-in-unreal-engine)
- [Unreal Engine View Modes](https://dev.epicgames.com/documentation/en-us/unreal-engine/view-modes)
- [Unreal Engine texture formatları ve ayarları](https://dev.epicgames.com/documentation/en-us/unreal-engine/texture-format-support-and-settings-in-unreal-engine)
