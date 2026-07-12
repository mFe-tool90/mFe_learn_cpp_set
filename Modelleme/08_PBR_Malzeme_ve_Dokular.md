# 08 — PBR Malzeme ve Dokular

**Physically Based Rendering (PBR)**, malzemelerin ışığa fiziksel olarak tutarlı parametrelerle tepki vermesini amaçlayan render yaklaşımıdır. PBR, tek bir düğmeye basınca gerçekçilik üretmez; sanatçının yüzeyin rengini, mikro pürüzlülüğünü, metal davranışını ve geometrik ayrıntısını doğru kanallara ayırmasını sağlar.

## Ana PBR kanalları

- **Base Color / Albedo:** Doğrudan ışık ve gölge içermeyen temel yüzey rengi.
- **Roughness:** Yansımanın ne kadar geniş ve dağınık olduğunu belirler. Düşük değer daha parlak/düzgün, yüksek değer daha mat/pürüzlüdür.
- **Metallic:** Yüzeyin metal olup olmadığını tanımlar. Çoğu iş akışında saf malzemeler için 0 veya 1'e yakın değerler kullanılır; kir, boya geçişi veya karışım alanlarında ara değer olabilir.
- **Normal:** Yüzey normal yönünü değiştirerek küçük ayrıntı yanılsaması verir; silueti değiştirmez.
- **Ambient Occlusion (AO):** Küçük girinti ve temas bölgelerindeki çevresel kapanmayı temsil eder. Ana ışığı texture içine kalıcı gölge olarak boyamakla karıştırılmamalıdır.
- **Height / Displacement:** Yüzey yüksekliği bilgisidir. Parallax, displacement veya başka tekniklerde kullanılabilir.
- **Emissive:** Yüzeyin kendi ışık yayma rengini tanımlar; sahneyi ne kadar aydınlattığı motor ayarına bağlıdır.
- **Opacity / Mask:** Saydamlık veya kesilmiş alan bilgisidir.

## Roughness malzemenin hikâyesidir

Yeni boyanmış plastik, yağlı parmak izi, çizilmiş metal ve kuru toz aynı base color'a yakın görünse bile roughness farkıyla ayrılır. Başlangıç öğrencileri çoğu zaman base color'a çok ayrıntı, roughness'a ise düz gri verir. Oysa gerçekçilik algısının önemli bölümü yansıma dağılımından gelir.

Roughness haritasını siyah-beyaz bir resim gibi değil, yüzeyin mikro yapısını açıklayan ölçü olarak düşün. Kenar aşınması, kullanım yönü, yağlanma ve nem gibi olayların nedenini belirle. Her yere rastgele noise eklemek malzeme tanımı üretmez.

## Metal ve metal olmayan yüzey

Metal olmayan malzemeler; ahşap, plastik, taş, kumaş ve boyadır. Metal yüzeylerde yansımanın rengi base color'dan etkilenir. Boyalı metalin üstündeki sağlam boya metal değildir; metallic yaklaşık 0 davranır. Boya çizilip alttaki çıplak metal görünürse yalnızca o bölge metallic 1'e yaklaşır.

Pas genellikle metal oksit tabakasıdır ve motorun metallic iş akışında çoğunlukla metal olmayan davranış gösterir. Bu nedenle tüm paslı yüzeyi metallic 1 yapmak yaygın hatadır.

## Renk uzayı

Renk bilgisi taşıyan Base Color ve Emissive gibi dokular genellikle sRGB yorumlanır. Roughness, Metallic, Normal, AO ve Height gibi veri dokuları renk değil sayısal ölçüm taşır; Non-Color/Data olarak işlenmelidir. Yanlış renk uzayı, özellikle roughness ve normal değerlerini değiştirerek materyali beklenmedik gösterir.

Normal map için Blender ve Unreal'ın beklediği tangent uzayı ve yeşil kanal yönü kontrol edilmelidir. Bir platform DirectX, diğeri OpenGL yönü kullanıyorsa yeşil kanal ters çevrilebilir. Sorun, çukurun kabarık görünmesiyle anlaşılır.

## Örnek uygulama: kullanılmış metal takım çantası

1. Principled BSDF ile ana malzemeyi kur.
2. Boyalı gövde için Base Color'da orta doygunlukta renk seç; doğrudan siyah gölge boyama.
3. Metallic'i sağlam boya alanında 0, boyanın kalkıp çıplak metal gösterdiği sınırlı bölgelerde 1 yap.
4. Roughness'ta boya, çıplak metal, parmak teması ve kuru kir bölgelerini ayrı düşün.
5. Bake edilen normal map'i Normal Map düğümü üzerinden bağla; Color Space'i Non-Color yap.
6. AO'yu gerekiyorsa materyal tasarımına kontrollü kat; gerçek zamanlı ışığın yerine geçecek ağır gölge olarak base color'a gömme.
7. Küçük seri numarası veya uyarı etiketi için maske kullan. Yazının UV yönünü ve okunabilir çözünürlüğünü kontrol et.
8. Materyali yalnızca stüdyo HDRI'da değil, yumuşak, sert ve renkli üç ışık ortamında test et.

## Doku çözünürlüğü ve kanal paketleme

Her varlığın 4K texture kullanması kalite değildir. Ekrandaki piksel kaplama alanına göre çözünürlük seç. Küçük dekor için 512 veya 1024, önemli varlık için 2048 veya daha üst değer proje bütçesine göre düşünülebilir.

Unreal projelerinde AO, Roughness ve Metallic gibi gri kanallar bazen tek RGB texture içine paketlenir. Örneğin R = AO, G = Roughness, B = Metallic. Bu düzen proje standardıdır; dosya adında açıkça belirt ve materyalde doğru kanalı bağla. Kanal paketleme texture örnekleme ve bellek düzenini iyileştirebilir, ancak bütün kanallar aynı çözünürlüğü ve sıkıştırma davranışını paylaşır.

## Materyal varyasyonu üretmek

İnandırıcı yüzey için üç ölçek düşün:

- **Büyük ölçek:** Genel renk değişimi, güneşte solma, su izi.
- **Orta ölçek:** Kullanım lekesi, panel farkı, geniş çizik.
- **Küçük ölçek:** Mikro pürüz, ince çizik, gözenek.

Bu ölçekler birbirini desteklemelidir. Her alana eşit noise vermek yerine anlatı kur: Kulp daha çok tutulduğu için parlaklaşmış olabilir, alt köşe zemine sürtüldüğü için boya kaybetmiş olabilir, kapak üstü toz tutabilir.

## Sık yapılan hatalar

- **Base Color'a ışık ve gölge boyamak:** Dinamik ışık altında iki kez gölgelenme hissi oluşur.
- **Roughness'ı düz değer bırakmak:** Malzeme plastik oyuncak gibi görünebilir.
- **Her yüzeye rastgele çizik koymak:** Kullanım yönü ve hikâye kaybolur.
- **Boyalı metali tamamen metallic yapmak:** PBR davranışı yanlış olur.
- **Normal map'i sRGB okumak:** Normal yönleri bozulur.
- **Çözünürlüğü kalite sanmak:** UV, texel density ve malzeme gözlemi zayıfsa 4K doku çözmez.
- **Tek ışıkta değerlendirmek:** Malzeme yalnızca o HDRI altında iyi görünür.
- **Saf siyah ve saf beyazı sık kullanmak:** Fiziksel ve ton eşleme davranışında ayrıntı kaybı yaşanabilir.

## Alıştırmalar

1. Aynı gri küreyi plastik, boyalı metal, ham metal ve taş olarak yalnızca PBR değerleriyle ayır.
2. Bir roughness haritasında büyük, orta ve küçük ölçek varyasyonu üret.
3. Boyalı metal üzerinde üç mantıklı aşınma bölgesi belirle ve nedenini yaz.
4. Normal map renk uzayını sRGB ve Non-Color arasında değiştirip farkı incele.
5. AO, Roughness ve Metallic kanallarını tek texture'da paketle; materyalde ayır.

## Teslim çıktısı

- Takim_Cantasi_Material.blend
- Base Color, Roughness, Metallic, Normal ve varsa AO texture dosyaları
- Kanal paketleme kullanıldıysa kanal şeması
- Üç farklı ışık ortamında aynı varlığın ekran görüntüsü
- Malzeme hikâyesini anlatan kısa not: neresi neden aşındı, kirlendi veya parladı?
- Texture çözünürlüğü ve seçme gerekçesi

## Resmî kaynaklar

- [Blender materyal girişi](https://docs.blender.org/manual/en/latest/render/materials/introduction.html)
- [Principled BSDF](https://docs.blender.org/manual/en/latest/render/shader_nodes/shader/principled.html)
- [Blender renk yönetimi](https://docs.blender.org/manual/en/latest/render/color_management.html)
- [Unreal Engine fizik tabanlı malzemeler](https://dev.epicgames.com/documentation/en-us/unreal-engine/physically-based-materials-in-unreal-engine)
- [Unreal Engine texture içe aktarma](https://dev.epicgames.com/documentation/en-us/unreal-engine/importing-textures-in-unreal-engine)
