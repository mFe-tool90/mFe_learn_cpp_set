# 10 — Trim Sheet, Texture Atlas ve Modüler Kit

Büyük oyun çevrelerinde her duvarı benzersiz texture ile kaplamak pahalı ve yavaştır. **Trim sheet**, uzun kenar, pervaz, panel, şerit ve yüzey parçalarını tek texture üzerinde düzenleyip birçok modelde tekrar kullanma yöntemidir. **Texture atlas**, birden fazla küçük farklı yüzeyi tek texture dosyasında toplar. **Modüler kit** ise ortak grid ve tasarım kurallarıyla birleşebilen duvar, zemin, köşe, kapı ve süs parçalarıdır.

Bu üç sistem birlikte kullanıldığında az sayıda texture ve mesh ile geniş, tutarlı çevreler üretilebilir.

## Aralarındaki fark

- Trim sheet'te UV adaları şeritlerin üzerinde kaydırılabilir ve çoğu zaman yatay/dikey tekrar eder.
- Atlas'ta her parça texture içindeki belirli hücreyi kullanır; ada sınır dışına çıkmaz.
- Modüler kit geometrik bir tasarım sistemidir; trim veya atlas kullanmak zorunda değildir ama çoğunlukla fayda sağlar.

**Tiling texture**, UV'nin 0–1 dışına çıkarak tekrar ettiği genel yüzey dokusudur. Beton duvarın büyük alanı tiling texture, kenarları trim sheet, işaret ve kirleri decal ile çözülebilir.

## Trim sheet planlama

Texture üretmeden önce ihtiyaç listesi çıkar:

- 20 cm geniş metal kolon şeridi
- 10 cm ince çerçeve
- 5 cm kablo kanalı
- 30 cm panel yüzeyi
- Vida/perçin sırası
- Düz dolgu alanı

Her şeridin dünya ölçüsünü ve texture içindeki piksel yüksekliğini belirle. Aynı texel density standardını koru. Şeritlerin kenarlarını mip bleeding'e karşı padding ile ayır. Normal, roughness ve base color kanallarının aynı şerit düzenini izlemesi gerekir.

Modelde uzun bir kenarın UV adasını trim şeridine hizalarsın. Uzunluk boyunca UV tekrarı veya kaydırması olabilir; enine kalınlık şerit yüksekliğine oturur. Köşelerde yön değişimi görünürse geometriyi bölmek veya uygun köşe parçası tasarlamak gerekir.

## Modüler kit kuralları

İyi bir kitte yalnızca çok parça değil, az parçayla çok kombinasyon vardır. Şunları baştan tanımla:

- Grid aralığı: örneğin 50 cm
- Kat yüksekliği: örneğin 300 cm
- Duvar genişlikleri: 100, 200, 400 cm
- Duvar kalınlığı
- Kapı/pencere boşluk standardı
- Pivot konumu
- İç ve dış köşe çözümü
- Materyal slot sayısı
- Naming ve klasör standardı

Pivot'u duvar parçasının alt köşesine koymak grid üzerinde hızlı snap sağlar. Her parçanın ortasında farklı pivot bırakmak yerleştirmeyi zorlaştırır.

## Örnek uygulama: bilimkurgu koridor kiti

1. 50 cm grid ve 300 cm koridor yüksekliği seç.
2. Bir düz duvar, iç köşe, dış köşe, zemin, tavan, kapı çerçevesi ve kolon blockout'u yap.
3. Unreal mannequin ölçeğiyle koridor genişliğini test et.
4. Tek 2048 trim sheet üzerinde geniş panel, ince metal kenar, ışıklı şerit ve düz dolgu bölgesi planla.
5. High-poly küçük trim örneklerini modelle ve düz bir plane üzerine normal/roughness bake et.
6. Modüler parçaların UV'lerini ilgili şeritlere yerleştir; geniş yüzeylerde tiling materyal kullan.
7. Sadece üç modül ile kısa bir koridor oluştur, tekrar hissini gözle.
8. Duvar varyantı, decal noktası ve küçük prop ile tekrarı kır; bütün duvarı benzersiz yapma.
9. Parçaları Unreal'a aktar, grid snapping ile bir oda kur ve ışık sızıntısı veya açıklık kontrolü yap.

## Atlas kullanımı

Atlas; havalandırma kapağı, düğme paneli, küçük tabela ve cihaz ekranı gibi farklı küçük yüzeyleri tek texture'da toplayabilir. Bu, materyal değişimlerini azaltabilir. Ancak adalar atlas hücresinden taşmamalı ve mip padding yeterli olmalıdır.

Atlas içinde sık güncellenecek içerik ile sabit içeriği aynı dosyaya koymak revizyon maliyetini artırabilir. Farklı sıkıştırma veya çözünürlük isteyen yüzeyleri de zorla birleştirme. Emissive ekran ile çok düşük frekanslı beton aynı atlasın en iyi üyeleri olmayabilir.

## Kit doğrulama sahnesi

Modüler seti tek tek güzel render etmek yeterli değildir. Bir **kit test map** kur:

- Düz uzun koridor
- İç/dış köşe
- T kavşak
- Kapı geçişi
- Farklı yükseklik
- İçeriden ve dışarıdan görünüş
- Yakın/uzak kamera
- Işık sızıntısı testi

Bir parça yalnızca tek yönde birleşiyorsa veya köşede boşluk bırakıyorsa set tamamlanmış değildir.

## Sık yapılan hatalar

- **Grid standardını modelleme ortasında değiştirmek:** Bütün parçalar birbirinden kopar.
- **Her parçaya benzersiz texture vermek:** Bellek ve üretim süresi büyür.
- **Trim'i plansız doldurmak:** Sık kullanılan şerit az, gereksiz alan çok olur.
- **Pivotları tutarsız bırakmak:** Unreal'da snap ile kurulum yavaşlar.
- **Sadece düz duvar yapmak:** Köşe, kapı ve bitiş parçaları olmadan gerçek mekan kurulamaz.
- **Padding'i ihmal etmek:** Atlas hücreleri mip seviyelerinde birbirine sızar.
- **Çok fazla materyal slotu:** Draw call ve düzen maliyeti artabilir.
- **Tekrarı çözmek için seti şişirmek:** Decal, vertex paint ve prop varyasyonu değerlendirilmez.

## Alıştırmalar

1. 1024 texture için üç farklı trim sheet yerleşimi çiz.
2. Yalnızca dört duvar modülüyle en az üç farklı oda planı kur.
3. Aynı trim şeridini kolon, kapı çerçevesi ve masa kenarında kullan.
4. Pivot'u merkezde ve köşede olan iki modülü Unreal grid'inde yerleştirme hızını karşılaştır.
5. Tekrar hissini decal, vertex color ve küçük prop ile üç farklı biçimde azalt.

## Teslim çıktısı

- Moduler_Koridor_Kit.blend
- Trim sheet kanal dosyaları ve şerit ölçü şeması
- Modül ölçüleri, pivot standardı ve adlandırma belgesi
- En az yedi parçalık kit
- Unreal içinde kurulmuş test koridorunun ekran görüntüleri
- Kullanılan materyal slotu ve texture sayısı
- Tekrarı kırmak için uygulanan üç yöntem

## Resmî kaynaklar

- [Blender UV düzenleme](https://docs.blender.org/manual/en/latest/editors/uv/index.html)
- [Blender snapping](https://docs.blender.org/manual/en/latest/editors/3dview/controls/snapping.html)
- [Unreal Engine modüler karakterler ve parçalı içerik yaklaşımı](https://dev.epicgames.com/documentation/en-us/unreal-engine/working-with-modular-characters-in-unreal-engine)
- [Unreal Engine materyal örnekleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/materials-content-examples-in-unreal-engine)
- [Unreal Engine decal materyalleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/decal-materials-in-unreal-engine)
