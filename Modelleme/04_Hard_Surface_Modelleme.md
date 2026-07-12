# 04 — Hard-Surface Modelleme

**Hard-surface**, makine, silah, araç, mobilya, yapı parçası ve elektronik cihaz gibi üretilmiş veya sert yüzeyli nesnelerin modellenmesidir. Amaç yalnızca keskin kutular yapmak değildir; parçanın nasıl üretildiğini, birleştiğini ve ışığı nasıl yakaladığını gösterecek kontrollü yüzeyler kurmaktır.

## Temel araçlar ve kavramlar

- **Extrude:** Seçili yüz veya kenardan yeni geometri uzatır.
- **Inset:** Bir yüzün içinde sınırı takip eden daha küçük yüz oluşturur.
- **Bevel:** Kenarı kırarak yuvarlak veya düz geçiş ekler.
- **Loop Cut:** Mesh çevresinde devam eden yeni kenar halkası açar.
- **Boolean:** İki hacmi birleştirir, çıkarır veya kesişimini alır.
- **Modifier:** Geometriyi tahribatsız biçimde işleyen işlem katmanı.
- **Weighted Normal:** Büyük düz yüzlerin gölgelemesini iyileştirmek için vertex normal ağırlıklarını düzenler.
- **Non-destructive workflow:** Kaynak şekli mümkün olduğunca korunarak modifier'larla değiştirilen üretim yöntemi.
- **Manifold:** Kapalı, hacmi anlaşılır ve sorunlu açık kenarı olmayan mesh yapısı.

## Kenarlar neden bevel ister?

Gerçek dünyada neredeyse hiçbir kenar matematiksel olarak sıfır yarıçaplı değildir. Çok küçük de olsa yuvarlanmış kenar ışık yakalar ve nesnenin biçimini okunur kılar. Bevel genişliği varlığın ölçeğine ve malzemesine uymalıdır. Plastik kasa daha geniş, kesilmiş ince metal daha dar bir geçiş gösterebilir.

Her kenara aynı bevel eklemek mekanik inandırıcılığı azaltabilir. Ana gövde, tutma alanı ve keskin bıçak kenarı aynı yarıçapa sahip değildir. Önce gerçek üretim yöntemini düşün.

## Modifier sırası

Modifier'lar yukarıdan aşağı işlenir ve sıraları sonucu değiştirir. Örnek bir hard-surface yığını:

1. Mirror: simetrik parçayı üretir.
2. Boolean: delik ve kesikleri oluşturur.
3. Bevel: oluşan kenarları yumuşatır.
4. Weighted Normal veya normal düzeni: gölgelendirmeyi temizler.

Boolean'dan önce bevel koyarsan kesimle oluşan yeni kenarlar bevel almayabilir. Mirror'dan önce asimetrik ayrıntı koyarsan istemeden karşı tarafa kopyalanabilir. Her modifier'ın görevini ve sırasını isimlendirerek kontrol et.

## Topoloji ve gölgelendirme

Oyun low-poly modelinde her yüzün dörtgen olması zorunlu değildir. Doğru triangulation ile üçgenler kullanılabilir. Asıl ölçütler:

- Siluet bozulmuyor mu?
- Normaller temiz mi?
- UV açılabiliyor mu?
- Deformasyon olacaksa edge akışı uygun mu?
- Bake sırasında projection hatası çıkarıyor mu?
- Gereksiz küçük yüzler performans ve düzeni zorlaştırıyor mu?

N-gon, düz ve deformasyonsuz bir panelde geçici veya son çözüm olabilir; eğimli yüzeyde rastgele triangulation gölgeleme izi oluşturabilir. Modeli motora gitmeden önce triangulate ederek sonucun değişmediğini kontrol etmek faydalıdır.

## Örnek uygulama: mekanik takım çantası

1. 50 × 25 × 22 cm ana kutu blockout'u oluştur ve scale uygula.
2. Gövdenin yarısını modelleyip Mirror modifier kullan.
3. Kapağı ayrı nesne yap; açılacağı için origin'i arka menteşe hattına yerleştir.
4. Gövdeye Bevel modifier ekle. Segment sayısını hedef kamera ve bütçeye göre seç.
5. Kilit yuvası için basit bir kesici kutuyla Boolean Difference kullan.
6. Boolean kesicileri CUTTERS Collection'ında tut ve viewport'ta wire veya bounds görünümüne al.
7. Büyük düz yüzlerde gölgelendirmeyi kontrol et. Shade Smooth by Angle veya proje sürümünün sunduğu normal araçlarını bilinçli kullan.
8. Tutma kolunu basit curve veya bevel'lı mesh ile yap; el için yeterli boşluk bırak.
9. Vida gibi tekrar eden ayrıntıları ayrı instanced parçalarla kur. Uzakta görünmeyecekse bunları geometri yerine normal bake'e bırak.
10. Alt, arka ve kapak içini de kontrol et; sadece kahraman açıya çalışmış olma.

## High-poly ve low-poly kararı

High-poly model görsel ayrıntıyı taşır; low-poly oyun motorunda render edilen veridir. Büyük siluet değişikliği low-poly geometride bulunmalıdır. Küçük oluk, vida, kaynak ve yumuşak kenar gibi ayrıntılar normal map'e bake edilebilir. Kamerada birkaç pikselden küçük kalan ayrıntıyı geometriyle modellemek çoğu zaman gereksizdir.

Nanite gibi sistemler geometri bütçesini değiştirse de temiz ölçü, materyal, UV, collision ve anlaşılır kaynak dosya ihtiyacını ortadan kaldırmaz. Ayrıca her platform, her deformasyonlu mesh ve her proje aynı sistemi kullanmaz.

## Sık yapılan hatalar

- **Apply Scale yapmadan bevel kullanmak:** Aynı genişlik eksenlerde farklı görünür.
- **Boolean kesicilerini silmek:** Revizyon gerektiğinde tahribatsız düzen bozulur.
- **Aşırı küçük bevel:** Render'da ışık yakalamaz; hiç yokmuş gibi görünür.
- **Aşırı geniş bevel:** Parçanın ölçüsü ve üretim dili erir.
- **Her ayrıntıyı geometri yapmak:** Dosya ağırlaşır ve siluete katkı vermeyen yüzler oluşur.
- **Sadece dörtgen takıntısı:** İşlevsiz edge loop'lar eklenir; asıl gölgeleme ve bake sorunları gözden kaçar.
- **Gizli yüzleri unutmak:** Üst üste kapalı parçaların içinde gereksiz yüzler kalır.
- **Gerçek mekanizmayı araştırmamak:** Menteşe, vida ve panel birleşimleri dekor gibi görünür.

## Alıştırmalar

1. Aynı kutuda üç farklı bevel genişliği kullan ve ölçek algısını karşılaştır.
2. Boolean ile dairesel delik aç; modifier sırasını değiştirerek sonucu gözle.
3. Tek parçalık blockout'u kapak, gövde, kilit ve kol şeklinde üretim parçalarına ayır.
4. On metre, iki metre ve yakın plan kamera için üç farklı ayrıntı bütçesi yaz.
5. Modelini triangulate kopyasıyla karşılaştır; gölgelendirme değişen bölgeleri düzelt.

## Teslim çıktısı

- Takim_Cantasi_Blockout.blend
- Takim_Cantasi_High_v001.blend
- Takim_Cantasi_Low_v001.blend
- Modifier yığınını gösteren ekran görüntüsü
- Bevel, boolean ve normal kararlarını açıklayan kısa teknik not
- Ön, arka, alt ve üç çeyrek açıdan en az dört görüntü

## Resmî kaynaklar

- [Mesh düzenleme araçları](https://docs.blender.org/manual/en/latest/modeling/meshes/editing/index.html)
- [Bevel modifier](https://docs.blender.org/manual/en/latest/modeling/modifiers/generate/bevel.html)
- [Boolean modifier](https://docs.blender.org/manual/en/latest/modeling/modifiers/generate/booleans.html)
- [Normal düzenleme](https://docs.blender.org/manual/en/latest/modeling/meshes/editing/mesh/normals.html)
- [Unreal Engine Static Mesh içe aktarma](https://dev.epicgames.com/documentation/en-us/unreal-engine/importing-static-meshes-using-fbx-in-unreal-engine)
