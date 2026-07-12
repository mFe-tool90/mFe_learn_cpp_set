# 01 — Blender Arayüzü ve Proje Düzeni

Bu derste amaç hemen güzel bir model yapmak değil, Blender içinde kaybolmadan çalışabilmektir. Profesyonel üretimde hızın önemli bir bölümü kısayollardan değil, sahnenin ve dosyaların anlaşılır olmasından gelir.

## Temel terimler

- **Scene (Sahne):** Nesneler, ışıklar, kameralar ve dünya ayarlarının birlikte bulunduğu çalışma alanı.
- **Object (Nesne):** Mesh, kamera, ışık, iskelet veya boş yardımcı gibi sahne öğesi.
- **Mesh (Örgü):** Vertex, edge ve face bileşenlerinden oluşan geometrik nesne.
- **Vertex:** Uzayda tek bir nokta.
- **Edge:** İki vertex arasındaki kenar.
- **Face:** En az üç kenarın çevrelediği yüzey.
- **Viewport:** Sahneyi gördüğün ve düzenlediğin ana pencere.
- **Outliner:** Sahnedeki nesnelerin liste ve hiyerarşi görünümü.
- **Collection:** Nesneleri mantıksal gruplara ayıran klasör benzeri yapı.
- **Properties Editor:** Render, malzeme, modifier, fizik ve benzeri ayar panelleri.

Blender açıldığında orta alanda 3D Viewport, sağ üstte Outliner, sağ altta Properties bulunur. Alt kısım çoğu çalışma alanında Timeline'dır. Her alanın sol üstündeki editor simgesiyle o alan başka bir editöre dönüştürülebilir. Yanlışlıkla pencere düzenini bozarsan en hızlı çözüm yeni bir Workspace sekmesi açmak veya başlangıç dosyasını yeniden yüklemektir.

## Seçim ve görünüm

Bir nesneyi sol tıklamayla seçersin. Seçili nesnenin çevresi turuncu görünür; aktif nesnenin tonu biraz daha belirgindir. Orta fare tuşu görünümü döndürür, Shift + orta fare görünümü kaydırır, tekerlek yakınlaştırır. Numpad 1 ön, Numpad 3 sağ, Numpad 7 üst görünüşe geçer. Numpad 5 perspektif ve ortografik görünüm arasında geçiş yapar.

Home tuşu sahnedeki bütün nesneleri kadraja alır. Numpad nokta, seçili nesneye odaklanır. Numpad'i olmayan dizüstünde Preferences > Input içinden Emulate Numpad seçeneği kullanılabilir; fakat oyun modellemede gerçek veya harici numpad üretkenliği artırır.

## Sahne düzeni kurma

Yeni bir oyun varlığı dosyasında şu Collection yapısını kur:

    REF
    HIGH
    LOW
    COLLISION
    EXPORT

REF içine referans görselleri ve ölçü yardımcılarını, HIGH içine high-poly modeli, LOW içine oyunda kullanılacak modeli koy. COLLISION motor için basit çarpışma şekillerini içerir. EXPORT ise dışa aktarılacak son nesneleri toplar. Collection'ları Outliner'daki göz simgesiyle görünmez, kamera simgesiyle render dışı yapabilirsin.

Nesne adlarını Cube.001 olarak bırakma. Örneğin ahşap sandığın gövdesi SM_Sandik_Govde, metal köşeleri SM_Sandik_Metal olabilir. Sağlam adlandırma; bake, export ve ekip çalışmasında yanlış nesne seçme riskini azaltır.

## Örnek uygulama: çalışma dosyası şablonu

1. Blender'ı aç ve varsayılan küpü silme; adını SM_TestCube yap.
2. Outliner'da beş Collection oluştur: REF, HIGH, LOW, COLLISION, EXPORT.
3. Test küpünü LOW içine taşı.
4. Sahne birimini Properties > Scene > Units bölümünde Metric yap. Unit Scale değerini proje standardına göre belirle. Unreal ile çalışırken en önemli şey, seçtiğin standardı proje boyunca tutarlı kullanmaktır.
5. World Origin'i görünür tut ve bir insan ölçek referansı ekle. Yaklaşık 180 cm yüksekliğinde basit bir kutu bile yeterlidir.
6. Dosyayı ProjeAdi/01_Blender/ProjeAdi_v001.blend adıyla kaydet.
7. File > Defaults > Save Startup File komutunu yalnızca bu düzeni bütün yeni dosyalarda istiyorsan kullan. Var olan kişisel ayarlarının üzerine yazabileceğini unutma.

## Kaydetme ve kurtarma

Ctrl + Shift + S ile yeni sürüm kaydet. Save Versions ayarı, aynı dosyanın önceki sürümlerini .blend1 uzantısıyla tutabilir. Blender ayrıca geçici otomatik kayıt oluşturabilir. File > Recover altında Last Session ve Auto Save seçenekleri bulunur. Yine de otomatik kurtarmayı sürümleme yerine kullanma.

Harici texture kullanıyorsan File > External Data > Find Missing Files ile kopan yolları düzeltirsin. Pack Resources, küçük eğitim projelerinde dosyaları .blend içine gömebilir; büyük üretimde dosya boyutunu artırdığı için ekip standardına göre kullanılmalıdır. Relative Paths, proje klasörü taşındığında bağlantıların korunmasına yardım eder.

## Sık yapılan hatalar

- **Her şeyi tek Collection'da bırakmak:** Export sırasında referans veya high-poly nesnesi yanlışlıkla seçilebilir.
- **İsimsiz nesne kullanmak:** Cube.023 adının ne olduğunu birkaç gün sonra anlayamazsın.
- **Tek dosyada sonsuza kadar çalışmak:** Bozulan dosyada geri dönüş noktası kalmaz.
- **Ölçek referansı kullanmamak:** Teknik olarak temiz ama oyun dünyasında dev veya minik varlık çıkar.
- **Arayüz kaybolunca rastgele tıklamak:** Önce hangi editor alanında olduğunu kontrol et; menüler imlecin bulunduğu alana göre çalışır.
- **Kaynak dosya ile export dosyasını karıştırmak:** .blend çalışma dosyasıdır; .fbx veya başka format motora teslim edilen çıktıdır.

## Alıştırmalar

1. Üç Collection oluştur ve beş farklı primitive nesneyi anlamlı biçimde grupla.
2. Küp, küre ve silindiri yeniden adlandır; Outliner aramasını kullanarak yalnızca silindiri bul.
3. Ön, sağ, üst ve perspektif görünüşlerde aynı nesnenin ekran görüntüsünü al.
4. v001 dosyasını kaydet, bir değişiklik yap ve v002 olarak kaydet.
5. Bir texture görselini proje dışından bağla, sonra proje klasörüne taşı ve Find Missing Files ile yolu onar.

## Teslim çıktısı

- Modelleme_Sablonu_v001.blend
- Collection yapısını gösteren bir Outliner ekran görüntüsü
- En az beş nesne için anlamlı ad listesi
- Kullandığın birim ve dosya adlandırma standardını açıklayan kısa bir METIN.md

## Resmî kaynaklar

- [Blender arayüzü](https://docs.blender.org/manual/en/latest/interface/index.html)
- [3D Viewport tanıtımı](https://docs.blender.org/manual/en/latest/editors/3dview/introduction.html)
- [Outliner](https://docs.blender.org/manual/en/latest/editors/outliner/index.html)
- [Dosya ve dış veri yönetimi](https://docs.blender.org/manual/en/latest/files/index.html)
