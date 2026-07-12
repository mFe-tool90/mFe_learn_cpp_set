# 09 — High-Poly / Low-Poly Baking

**Baking**, high-poly modeldeki yüzey bilgisini low-poly modelin UV'sine texture olarak aktarma işlemidir. Böylece oyun motoru milyonlarca poligonu çizmeden yumuşak bevel, oyuk, vida ve sculpt ayrıntısı gösterebilir. Normal map en bilinen çıktı olsa da ambient occlusion, curvature, position, thickness ve material ID gibi haritalar da bake edilebilir.

## Bake için gerekli üç unsur

1. Ayrıntıyı taşıyan high-poly model
2. Oyunda kullanılacak, UV'si açılmış low-poly model
3. Işınların high yüzeyi arayacağı projection alanı

Low-poly, high-poly'nin genel siluetini takip etmelidir. Normal map yalnızca yüzey ışık tepkisini değiştirir; dış hattı, gerçek gölgeyi veya collision'ı değiştirmez. Büyük çentik, boynuz, profil veya derin boşluk low-poly geometride kalmalıdır.

## Tangent space normal mantığı

Tangent space normal map, low-poly yüzeyinin yerel koordinatlarına göre sapmayı kodlar. Mor ağırlıklı görünür; RGB kanalları yön bilgisidir. Modelin vertex normal'leri, UV sınırları, triangulation biçimi ve motorun tangent hesaplama yöntemi sonucu etkiler.

Bake sonrası mesh başka şekilde triangulate edilirse bazı yüzlerde tangent değişebilir. Bu nedenle düşük modeli bake öncesi triangulate etmek veya exporter ile motorun aynı sonucu ürettiğini doğrulamak güvenlidir. Blender ve Unreal'ın normal/tangent ayarlarını proje boyunca tutarlı kullan.

## Cage nedir?

**Cage**, low-poly'nin dışa genişletilmiş projection kabuğudur. Bake ışınları cage ile low arasındaki alanda high-poly'yi arar. Cage çok dar olursa high ayrıntının bir bölümü yakalanmaz. Çok geniş olursa komşu parçadan istenmeyen bilgi alınır.

Basit varlıklarda ray distance yeterli olabilir; yakın parçalı mekanik modellerde elle kontrol edilen cage daha temiz sonuç verir. Cage'in kendi UV'si gerekmez; vertex sırası low-poly ile uyumlu kalmalıdır.

## Parça isimleri ve eşleştirme

Birbirine yakın parçalarda patlama veya isimle eşleştirme yaklaşımı kullanılır:

- SandikKapak_low ile SandikKapak_high
- SandikGövde_low ile SandikGövde_high
- Kilit_low ile Kilit_high

**Exploded bake**, parçaları geçici olarak uzakta konumlandırarak komşu projection'ı önler. **Match by name**, bake aracının yalnızca eş ad grubunu eşleştirmesidir. Blender'ın temel bake düzeninde collection ve görünürlük yönetimiyle aynı amaç kurulabilir.

## Örnek uygulama: mekanik takım çantası bake

1. High ve low nesnelerin dünya konumlarının eşleştiğini doğrula.
2. Low modelde UV, scale, normal ve triangulation kontrolü yap.
3. Low model için 2048 × 2048 boş bir image oluştur.
4. Normal hedefinde veri texture'ı kullan; renk uzayını Non-Color olarak ayarla.
5. Cycles render motorunda high nesneleri ve son olarak aktif low nesneyi seç.
6. Selected to Active bake düzenini aç. Extrusion veya cage değerini önce küçük test alanında dene.
7. Sadece normal map bake et; sorunları çözdükten sonra AO gibi ek haritalara geç.
8. Haritayı mutlaka dış dosya olarak kaydet. Blender içindeki kaydedilmemiş image, dosya kapatılırken kaybolabilir.
9. Low modele normal map'i bağla, high modelini gizle ve farklı ışık yönlerinde karşılaştır.
10. Haritayı Unreal'da içe aktararak yeşil kanal, compression ve tangent sonucunu kontrol et.

## Bake hatalarını okuma

- **Siyah lekeler:** Ters normal, cage'in yüzey içine girmesi, çakışan geometri veya yanlış seçili nesne.
- **Dalgalı düz panel:** Low topology/gölgelendirme, aşırı büyük n-gon, yanlış vertex normal veya cage sapması.
- **Komşu parça izi:** Cage diğer parçaya ulaşıyor; parça eşleştirme veya exploded bake gerekir.
- **Dikiş:** UV seam, tangent farkı, yetersiz padding veya farklı triangulation.
- **Kabarık olması gereken yer çukur:** Normal map Y kanalı yönü uyumsuz.
- **Ayrıntı kaybolması:** Cage/ray mesafesi yetersiz, texture çözünürlüğü düşük veya ayrıntı pikselden küçük.
- **Kenar boyunca eğik iz:** High ve low siluetleri fazla farklı.

Hata gördüğünde rastgele ayar değiştirme. Önce tek bir parçada, düşük çözünürlüklü hızlı bake ile değişkenleri azalt.

## Hard edge ve UV seam

Low-poly'de keskin gölgelendirme sınırı vertex normal'i ayırır. UV seam de texture örneklemesini ayırır. Hard edge olan yerde UV seam kullanmak bake padding ve tangent sürekliliğini yönetmeyi kolaylaştırır. Buna karşılık her UV seam hard edge olmak zorunda değildir. Projenin normal iş akışıyla motor sonucunu test ederek standardı yazılı hale getir.

## Padding ve dilation

Bake çıktısı UV adasının sınırından dışarı birkaç piksel genişletilmelidir. Bu genişlemeye dilation veya edge padding denir. Mipmap'lerde ada küçüldüğünde kenardaki boş rengin içeri sızmasını önler. Gereken piksel miktarı hedef çözünürlük, mip seviyesi ve engine filtrelemesine bağlıdır.

## Sık yapılan hatalar

- **UV bitmeden bake yapmak:** Sonraki UV değişimi bütün haritayı geçersiz kılar.
- **High ve low konumunu bozmak:** Projection yanlış yüzeyi bulur.
- **Normal map'i kaydetmeyi unutmak:** Blender kapandığında çıktı kaybolabilir.
- **Cage'i kontrol etmemek:** Özellikle parmak, kayış ve mekanik aralıklar birbirini kirletir.
- **Bake sonrası triangulation değiştirmek:** Tangent ve gölgelendirme değişebilir.
- **Siluet farkını normal map ile çözmeye çalışmak:** Dış hat yine low-poly olarak görünür.
- **Yalnızca Blender'da bakmak:** Engine normal yönü ve tangent ayarı farklı olabilir.
- **Bütün haritaları aynı anda üretmek:** Sorunun hangi kanaldan geldiği anlaşılmaz.

## Alıştırmalar

1. High-poly bevel'lı küpü sade low-poly küpe normal bake et.
2. Cage değerini yetersiz, uygun ve aşırı büyük seçerek üç sonucu karşılaştır.
3. Bir parçayı komşusuna yakın ve exploded konumda bake edip sızıntıyı incele.
4. Normal map yeşil kanalını ters çevirerek ışık davranışını gözle.
5. Bake öncesi ve sonrası triangulation değiştirilmiş iki modeli Unreal'da karşılaştır.

## Teslim çıktısı

- High, low ve varsa cage içeren kaynak .blend
- Normal ve AO bake dosyaları
- Hatalı bake ve düzeltilmiş bake karşılaştırması
- Texture çözünürlüğü, margin ve cage ayarlarının notu
- Blender ile Unreal sonucunun yan yana ekran görüntüsü
- Low-poly triangle sayısı ve high-poly yaklaşık polygon sayısı

## Resmî kaynaklar

- [Blender Cycles baking](https://docs.blender.org/manual/en/latest/render/cycles/baking.html)
- [Normal Map düğümü](https://docs.blender.org/manual/en/latest/render/shader_nodes/vector/normal_map.html)
- [Unreal Engine normal map oluşturma](https://dev.epicgames.com/documentation/en-us/unreal-engine/creating-normal-maps-for-unreal-engine)
- [Unreal Engine texture belgeleri](https://dev.epicgames.com/documentation/en-us/unreal-engine/textures-in-unreal-engine)
