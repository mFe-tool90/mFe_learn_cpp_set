# 07 — UV Açma ve Texel Density

Bir 3B modelin yüzeyini 2B bir resme yerleştirme işlemine **UV unwrap** denir. X, Y ve Z uzay eksenleri kullanıldığı için doku koordinatlarına U ve V harfleri verilmiştir. UV haritası, modelin hangi yüzünün texture içindeki hangi pikselleri okuyacağını belirler.

## Temel terimler

- **UV island:** Kesiklerle ayrılmış, 2B alanda tek parça duran yüz grubu.
- **Seam:** Model üzerinde UV'nin kesileceğini belirleyen işaretli kenar.
- **Packing:** UV adalarını 0–1 doku karesine yerleştirme.
- **Padding / Margin:** Adalar arasında bırakılan güvenli piksel boşluğu.
- **Overlap:** İki yüzün aynı UV alanını paylaşması.
- **Distortion:** 3B yüzey ile 2B UV şekli arasındaki gerilme veya sıkışma.
- **Texel density:** Model yüzeyinin dünya ölçüsüne düşen doku piksel yoğunluğu.
- **UDIM:** Tek modelde birden fazla numaralı UV karesi kullanan doku düzeni.
- **Lightmap UV:** Unreal'ın önceden hesaplanan aydınlatma iş akışlarında ışık verisi için kullandığı, çakışmasız ikinci UV kanalı.

## Seam nereye konur?

Bir karton kutuyu düz açarken nereden kesmen gerektiğini düşün. Görünmeyen alt, iç veya arka bölgeler seam için iyi adaydır. Silindir gövdesi boyunca bir dikey kesik ve kapak çevresinde halka gerekir. Küre, portakal kabuğu gibi tek parça açılırsa çok gerilir; kutuplardan veya daha az görünür alandan bölmek gerekir.

Seam sayısını sıfıra indirmek hedef değildir. Çok az seam aşırı distortion, çok fazla seam ise daha çok ada, padding kaybı ve boyama süreksizliği doğurur. Amaç görünürlük, biçim ve doku yönüne göre dengedir.

Hard-surface varlıklarda keskin normal sınırları ile UV seam'lerini uyumlu tutmak bake kalitesini kolaylaştırabilir. Bu kesin bir tek kural değil, kullanılan tangent ve normal iş akışına bağlı teknik karardır.

## Unwrap süreci

1. Modelin scale değerini uygula.
2. Çift yüz, açık kenar ve ters normal kontrolü yap.
3. Görünmeyen bölgeleri ve doğal parça sınırlarını belirle.
4. Seam'leri işaretle.
5. Unwrap komutunu çalıştır.
6. Checker texture uygula.
7. Gerilmiş kareleri düzelt, adaların yönünü düzenle.
8. Benzer yüzeylerde texel density eşitle.
9. Adaları yeterli margin ile pack et.
10. Hedef doku çözünürlüğünde piksel taşmasını test et.

Checker kareleri eşit görünüyorsa yoğunluk tutarlıdır. Kareler dikdörtgene dönüşmüşse distortion vardır. Çok büyük kare düşük, çok küçük kare yüksek texel density gösterir.

## Texel density hesabını anlamak

Örnek olarak proje standardın 10.24 piksel/cm olsun. Bir metre uzunluğundaki yüzey yaklaşık 1024 piksel doku alanı ister. Bu sayı evrensel doğru değildir; kamera mesafesi, platform ve varlık sınıfına göre belirlenir.

Kahraman silah, karakter yüzü ve uzaktaki dekor aynı yoğunluğu kullanmak zorunda değildir. Ancak yan yana duran aynı tür duvar parçalarının yoğunluğu farklı olursa biri keskin, diğeri bulanık görünür. Proje standardını README veya teknik sanat belgesinde yazılı tut.

## Overlap ne zaman kullanılabilir?

Simetrik ve tamamen aynı görünmesi gereken parçalar aynı UV alanını paylaşabilir. Vida, sandık köşesi veya görünmeyen tekrar parçalarında overlap bellek kazandırır. Fakat:

- Asimetrik kir, yazı veya hasar gerekiyorsa paylaşım sınırlayıcıdır.
- Normal bake sırasında yanlış yüzlerin birbirine veri aktarmaması için parçalar geçici olarak ayrılabilir.
- Lightmap UV kanalında istenmeyen overlap sorun çıkarır.
- Mirror edilmiş normal map adalarında tangent yönü kontrol edilmelidir.

## Örnek uygulama: mekanik takım çantası UV'si

1. Low-poly modeli kopyala ve UV öncesi yedekle.
2. Alt ve arka yüzlerde doğal seam sınırları belirle.
3. Silindirik tutma kolunu boyuna bir seam ve uç halkalarıyla aç.
4. Metal kilit parçalarını ayrı adalar olarak ayır.
5. Unwrap sonrası checker uygula; kapağın üstü ile gövde önü aynı dünya ölçüsünde benzer checker büyüklüğü göstermeli.
6. En çok görülen kapak üstüne biraz daha fazla alan vermenin kamera açısından anlamlı olup olmadığını değerlendir.
7. Adaları doku yönüne göre döndür. Ahşap damar gibi yönlü dokularda ada yönü özellikle önemlidir.
8. Hedefin 2048 × 2048 ise margin değerini yalnızca UV yüzdesi olarak değil, mip seviyelerinde yeterli piksel boşluğu sağlayacak şekilde düşün.
9. İkinci UV kanalını gerekiyorsa lightmap için çakışmasız düzenle.

## UV ve mipmap ilişkisi

Oyun motoru nesne uzaklaştıkça texture'ın daha küçük kopyalarını, yani mipmap'leri kullanır. Adalar arasında yetersiz padding varsa komşu adanın rengi kenara sızabilir. Buna texture bleeding denir. Yüksek çözünürlükte görünmeyen sorun uzak mesafede ortaya çıkabilir. Bu nedenle modeli yalnızca Blender yakın planında değil, Unreal'da farklı uzaklıklarda kontrol et.

## Sık yapılan hatalar

- **Scale uygulamadan unwrap yapmak:** Adalar beklenmedik oranda açılır.
- **Checker kullanmamak:** Distortion boyama bitene kadar fark edilmez.
- **Her adayı 0–1 alanına zorla büyütmek:** Göreli texel density bozulur.
- **Padding'i ihmal etmek:** Mip seviyelerinde renk sızması oluşur.
- **Yönlü dokuyu unutmak:** Ahşap damar veya fırçalanmış metal farklı yönlere bakar.
- **Görünmeyen yüzlere fazla alan vermek:** Önemli bölgeler gereksiz yere düşük çözünürlükte kalır.
- **Lightmap ve texture UV'sini aynı gereksinim sanmak:** İki kanalın overlap ve padding ihtiyaçları farklı olabilir.
- **Otomatik unwrap'i kontrol etmeden kabul etmek:** Çok sayıda küçük ada ve verimsiz packing oluşabilir.

## Alıştırmalar

1. Küpü farklı seam düzenleriyle üç kez aç; distortion ve ada sayısını karşılaştır.
2. Silindir, küre ve torus için mantıklı seam yerleri belirle.
3. Aynı ölçüde iki duvarın checker yoğunluğunu eşitle.
4. Simetrik bir modelde overlap kullanan ve kullanmayan iki UV varyantı yap.
5. 512, 1024 ve 2048 texture hedeflerinde padding etkisini mip görünümünde karşılaştır.

## Teslim çıktısı

- Takim_Cantasi_UV_v001.blend
- Checker uygulanmış modelin dört açıdan görüntüsü
- 0–1 UV düzeninin ekran görüntüsü
- Seçtiğin texel density ve hedef texture çözünürlüğü notu
- Overlap kullanılan bölgelerin listesi ve gerekçesi
- Varsa ikinci lightmap UV kanalının görüntüsü

## Resmî kaynaklar

- [Blender UV araçları](https://docs.blender.org/manual/en/latest/modeling/meshes/uv/index.html)
- [Seam ile unwrap](https://docs.blender.org/manual/en/latest/modeling/meshes/uv/unwrapping/seams.html)
- [UV düzenleme](https://docs.blender.org/manual/en/latest/editors/uv/index.html)
- [Unreal Engine UV kanalları](https://dev.epicgames.com/documentation/en-us/unreal-engine/using-uv-channels-with-static-meshes-in-unreal-engine)
- [Unreal Engine lightmap UV hazırlama](https://dev.epicgames.com/documentation/en-us/unreal-engine/understanding-lightmapping-in-unreal-engine)
