# 02 — Nesne Modları ve Transformlar

Bir modelin doğru yerde, doğru yönde ve doğru ölçekte olması oyun motoru için geometrinin kendisi kadar önemlidir. Bu derste Object Mode ile Edit Mode farkını, konum-dönüş-ölçek üçlüsünü ve transform uygulamanın ne anlama geldiğini öğreneceksin.

## Object Mode ve Edit Mode

**Object Mode**, nesnenin tamamını taşımak, çoğaltmak, adlandırmak veya başka nesnelerle ilişkilendirmek içindir. **Edit Mode**, seçili mesh'in vertex, edge ve face bileşenlerini düzenler. Tab tuşu çoğu durumda iki mod arasında geçiş yapar.

Object Mode'da bir küpü iki kat büyütürsen nesnenin Scale değeri 2, 2, 2 olur; mesh'in temel verisi değişmeden nesneye bir dönüşüm uygulanır. Edit Mode'da aynı küpü iki kat büyütürsen mesh verisi değişir ama Object Scale 1, 1, 1 kalır. Görüntü aynı olabilir, fakat modifier, bevel, rig, fizik ve export sonucu farklı davranabilir.

Blender'da başka modlar da vardır:

- **Sculpt Mode:** Fırçalarla yüzeyi şekillendirir.
- **Weight Paint:** İskelet kemiklerinin mesh üzerindeki etkisini boyar.
- **Vertex Paint:** Vertex düzeyinde renk verisi yazar.
- **Texture Paint:** Modelin dokusu üzerinde boyama yapar.
- **Pose Mode:** Armature kemiklerini pozlandırır ve anahtarlar.

## Transform bileşenleri

- **Location:** Nesnenin koordinat sistemindeki konumu.
- **Rotation:** X, Y ve Z eksenlerindeki yönelimi.
- **Scale:** Her eksendeki büyüklük çarpanı.
- **Origin:** Nesnenin dönüş, ölçek ve yerleştirme merkezidir.
- **Pivot Point:** O anki transform işleminin referans aldığı merkez.
- **Local axis:** Nesneyle birlikte dönen yerel eksen.
- **Global axis:** Dünya koordinat sisteminin sabit ekseni.

G, R ve S sırasıyla taşıma, döndürme ve ölçekleme komutlarıdır. Ardından X, Y veya Z basmak işlemi eksene kilitler. Örneğin G, Z, 2 nesneyi Z ekseninde iki Blender birimi taşır. R, Z, 90 nesneyi Z çevresinde 90 derece döndürür. S, X, 0.5 X boyutunu yarıya indirir. Sağ tık veya Esc işlemi iptal eder.

## Transform uygulamak

Ctrl + A menüsündeki Apply komutları, nesnenin mevcut görünüşünü koruyup seçilen transform değerini yeni başlangıç kabul eder. Örneğin Scale 2, 1, 0.5 iken Apply Scale yapıldığında nesne ekranda değişmez, Scale 1, 1, 1 olur ve mesh verisi bu ölçüyü üstlenir.

Neden önemlidir? Bevel modifier genişliği uygulanmamış ölçek yüzünden eksenlere göre farklı görünebilir. Collision ve fizik hesapları beklenmedik sonuç verebilir. Skeletal Mesh üzerinde negatif veya tutarsız ölçek rig sorunları çıkarabilir. Exporter dönüşümü farklı yorumlayabilir.

Her durumda körlemesine bütün transformları uygulama. Animasyonlu bir rig, bağlı child nesneler veya kurulmuş constraint sistemi üzerinde Apply yapmak ilişkileri değiştirebilir. Uygulama, üretim hattının erken aşamasında ve bilinçli yapılmalıdır.

## Origin ve 3D Cursor

Bir kapının origin'i menteşe hattında olursa kapı doğal biçimde döner. Ortada olursa kendi merkezinde pervane gibi döner. Bir masa lambasının pivot noktaları eklemlerinde olmalıdır. Object > Set Origin menüsüyle origin'i geometriye veya 3D Cursor konumuna taşıyabilirsin.

3D Cursor hem nesne ekleme noktası hem de geçici pivot olabilir. Shift + S açılır menüsü cursor ve seçimi hassas biçimde birbirine taşır. İş bitince cursor'ı dünya merkezine döndürmek düzen sağlar.

## Örnek uygulama: açılır kapı

1. Bir küp ekle ve Dimensions değerini yaklaşık 100 × 10 × 210 cm kapı oranına getir.
2. Object Scale 1, 1, 1 değilse Ctrl + A > Scale uygula.
3. Edit Mode'a geç, bütün geometriyi X yönünde kaydırarak kapının bir kenarını origin üzerine getir. Alternatif olarak 3D Cursor'ı menteşe kenarına yerleştirip Set Origin > Origin to 3D Cursor kullan.
4. Object Mode'a dön ve R, Z ile kapıyı döndür. Doğruysa menteşe kenarından açılır.
5. Küçük üç silindirle menteşe parçaları ekle.
6. Kapı gövdesini Door_Geo, menteşeleri Door_Hinge_01 gibi adlandır.
7. Kapalı konumu Rotation Z = 0 olacak şekilde bırak.

Bu basit örnek, Unreal içinde bir kapıyı Blueprint veya C++ ile döndürürken neden origin kararının modelleme sırasında verilmesi gerektiğini gösterir.

## Snapping ve hassas çalışma

Mıknatıs simgesi snapping'i açar. Vertex, edge, face, increment veya grid gibi hedefler seçilebilir. Modüler oyun parçalarında Increment snapping ve sabit grid aralığı önemlidir. Bir duvar parçası 200 cm genişliğindeyse bağlantı noktalarının 200 cm katlarında olması yerleşimi kolaylaştırır.

N panelindeki Item bölümünden sayısal Location, Rotation, Scale ve Dimensions değerlerini girebilirsin. Göz kararı organik heykelde işe yarasa da kapı, koridor, merdiven ve ekipman gibi üretimlerde sayısal doğruluk gerekir.

## Sık yapılan hatalar

- **Object Scale'i kontrol etmeden bevel eklemek:** Kenar genişlikleri eşitsiz çıkar.
- **Origin'i modelin uzağında bırakmak:** Unreal'da yerleştirme ve dönüş zorlaşır.
- **Negatif scale ile aynalama bırakmak:** Normaller, rig veya export sorunları doğurabilir.
- **Object Mode ve Edit Mode farkını unutmak:** Görünüş aynı olsa da veri yapısı farklı olur.
- **Yanlış pivot seçiliyken döndürmek:** Nesne beklenmedik merkez çevresinde döner.
- **Birimi sadece gözle tahmin etmek:** Karakter ve çevre ölçeği uyuşmaz.
- **Her şeyi tek mesh'e birleştirmek:** Ayrı hareket edecek kapak, tekerlek veya tetik parçaları kontrol edilemez.

## Alıştırmalar

1. Object Mode ve Edit Mode'da iki küpü aynı görünüşe getir; transform değerlerini karşılaştır.
2. Origin'i merkezde, köşede ve nesne dışında olan üç kutu oluşturup dönüşlerini gözle.
3. 50 cm grid kullanan 200 × 300 cm bir duvar parçası yap.
4. Scale değerleri 2, 0.5, 1 olan nesneye Bevel modifier ekle; Apply Scale öncesi ve sonrası sonucu karşılaştır.
5. Global ve local X ekseninde taşımanın, döndürülmüş bir nesnede farkını göster.

## Teslim çıktısı

- Mentese_Kapi_v001.blend
- Transform uygulanmadan önce ve sonra N paneli ekran görüntüsü
- Origin'i farklı üç nesnenin dönüşünü gösteren kısa ekran kaydı veya üç görsel
- Kendi cümlelerinle Object Mode–Edit Mode farkını açıklayan beş satırlık not

## Resmî kaynaklar

- [Object Mode](https://docs.blender.org/manual/en/latest/scene_layout/object/index.html)
- [Transform işlemleri](https://docs.blender.org/manual/en/latest/scene_layout/object/editing/transform/introduction.html)
- [Transform uygulama](https://docs.blender.org/manual/en/latest/scene_layout/object/editing/apply.html)
- [Snapping](https://docs.blender.org/manual/en/latest/editors/3dview/controls/snapping.html)
