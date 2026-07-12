# 06 — Sculpt ve Retopoloji

Sculpting, dijital kili fırçalarla itip çekerek biçim verme yöntemidir. Retopoloji ise yoğun ve düzensiz sculpt yüzeyinin üzerine, animasyon ve oyun motoru için daha az poligonlu, kontrollü bir mesh kurmaktır. Bu iki aşamayı ayırmak sanatçıya biçim ararken özgürlük, üretim hattında ise teknik kontrol sağlar.

## Sculpt öncesi hazırlık

Sculpt'a başlamadan önce ölçek ve temel oranı blockout ile doğrula. Çok küçük sahne ölçeği bazı fırça, remesh ve modifier davranışlarını zorlaştırabilir. Scale'i uygula, simetri eksenini ve origin'i kontrol et.

Sculpt Mode'daki yaygın fırçalar:

- **Grab:** Büyük kütleyi taşır; siluet düzeltmek için idealdir.
- **Clay Strips / Clay:** Yüzeye hacim ekler.
- **Draw:** Kontrollü yükseltme veya oyma yapar.
- **Smooth:** Gürültüyü ve geçişi yumuşatır; Shift ile geçici kullanılabilir.
- **Crease:** Keskin çukur veya kat izi oluşturur.
- **Inflate:** Hacmi şişirir.
- **Scrape / Flatten:** Düzlemsel yüzeyler üretir.
- **Mask:** Belirli alanı fırça etkisinden korur.

Fırça adını öğrenmekten daha önemli olan, büyükten küçüğe çalışmaktır. Primary form yanlışken kırışıklık eklemek yalnızca hatayı ayrıntılandırır.

## Dyntopo, Voxel Remesh ve Multires

**Dynamic Topology (Dyntopo)**, fırça hareketine göre yerel geometri yoğunluğunu değiştirir. Serbest konsept sculpt için uygundur fakat düzenli topolojiyi bozar.

**Voxel Remesh**, modeli belirli hacim çözünürlüğünde yeniden örnekler. Parçaları kaynaştırmak ve eşit yoğunluk elde etmek için kullanışlıdır. Voxel boyutu küçüldükçe ayrıntı ve poligon sayısı artar. Çok erken yüksek çözünürlük seçmek performansı düşürür.

**Multiresolution**, temel mesh'i alt bölümlere ayırarak farklı çözünürlük seviyelerinde sculpt yapar. Temel topoloji önceden anlamlıysa ve ayrıntıyı katmanlı üretmek istiyorsan yararlıdır. Üretim hattına göre seçim yap; bütün yöntemleri aynı dosyada rastgele karıştırma.

## Sculpt aşamaları

1. **Siluet ve oran:** Grab ile genel dış hat.
2. **Büyük düzlemler:** Göğüs, pelvis, yüz yan düzlemleri, büyük mekanik paneller.
3. **Orta biçimler:** Kas grupları, kemik işaretleri, kıyafet katları.
4. **Küçük biçimler:** Kırışıklık, dikiş, yüzey aşınması.
5. **Mikro detay:** Gözenek ve ince yüzey; yalnızca hedef çözünürlükte gerçekten görünecekse.

Her aşamada ışığı döndür ve modeli farklı matcap'lerle incele. Çok parlak matcap küçük yüzey gürültüsünü abartabilir; düz ışık büyük biçimi daha iyi gösterir.

## Retopoloji ilkeleri

Retopoloji sırasında yoğun sculpt'u görünür, seçilemez referans yap. Yeni low-poly yüzeyi sculpt'a yapıştırmak için snapping ve Shrinkwrap modifier kullanılabilir. Önce büyük edge akışlarını kur, sonra araları doldur.

Öncelik sırası:

- Siluet
- Deformasyon bölgeleri
- UV sınırlarını destekleyen akış
- Bake için yüzeye yakınlık
- Poligon bütçesi

Retopo mesh'i sculpt yüzeyinin içine girip çıkarsa normal bake dalgalanabilir. Çok uzakta olursa siluet ve hacim kaybı oluşur. Her ayrıntıyı low-poly ile takip etmeye çalışma; küçük detayın görevi normal map'tir.

## Örnek uygulama: taş yaratık başı

1. Küre ve çene için ikinci kütleyle basit baş blockout'u oluştur.
2. Voxel Remesh ile parçaları kaynaştır; önce düşük çözünürlükte kal.
3. Grab ile alın, elmacık, çene ve boynuz siluetini kur.
4. Clay ve Scrape ile taş gibi büyük düzlemler ekle.
5. Crease ile yalnızca ana çatlakları aç. Mikro çatlakları texture aşamasına bırak.
6. Sculpt'u HIGH_Bas olarak adlandır.
7. Yeni düşük yoğunluklu bir düzlem ekle; Mirror ve Shrinkwrap kullanarak yüzün yarısında retopoloji yap.
8. Göz ve ağız çevresine gerekli halkaları kur. Boyun bağlantısını kapalı ve animasyona uygun bırak.
9. Silueti korumayan bölgelerde vertex ekle, düz iç bölgelerde azalt.
10. Low-poly'yi geçici düz renk ve wireframe ile döndürerek kopuk yüz, üst üste vertex ve ters normal kontrolü yap.

## Retopoloji kalite kontrolü

Mesh üzerinde Select Non-Manifold ile açık veya sorunlu kenarları ara. Merge by Distance ile yalnızca gerçekten çakışması gereken vertex'leri birleştir; yüksek eşik ince parçaları bozabilir. Face Orientation görünümünde dış yüzlerin doğru yönünü kontrol et.

Karakter animasyon alacaksa rig testini UV'den önce yap. Omuz, göz kapağı veya ağız akışı başarısızsa erken düzeltmek daha ucuzdur. Deforme olmayan taş, sandık veya heykelde topoloji daha çok siluet, bake ve gölgelendirme için düzenlenir.

## Sık yapılan hatalar

- **Çok erken yüksek çözünürlük:** Büyük oranları değiştirmek zorlaşır, yüzey çamurlaşır.
- **Smooth fırçasını aşırı kullanmak:** Formlar erir ve karakter kimliği kaybolur.
- **Referans olmadan mikro detay eklemek:** Rastgele gürültü gerçek ayrıntı gibi görünmez.
- **Retopolojide sculpt'un her çizgisini takip etmek:** Gereksiz poligon ve kötü edge akışı oluşur.
- **Silueti fazla sadeleştirmek:** Normal map dış hattı değiştiremez.
- **Shrinkwrap'a tamamen güvenmek:** İnce bölgelerde mesh karşı yüzeye atlayabilir.
- **Açık kenar ve çift vertex bırakmak:** Bake, rig ve export sorunları çıkar.
- **Deformasyonu sona bırakmak:** UV ve texture sonrası topoloji değiştirmek ek iş yaratır.

## Alıştırmalar

1. Aynı basit başı düşük ve yüksek voxel çözünürlüğünde sculpt ederek farkı ölç.
2. Beş dakikalık yalnızca Grab çalışmasıyla üç farklı yaratık silueti yap.
3. Düzlemden başlayarak küre üzerinde on iki yüzlük retopo yaması kur.
4. Bir eklem bölgesini retopo et ve basit kemikle 90 derece bük.
5. Sculpt'taki üç ayrıntıyı seç; hangisinin geometri, hangisinin bake olması gerektiğini gerekçelendir.

## Teslim çıktısı

- Yaratik_Bas_Sculpt_v001.blend
- Yaratik_Bas_Retopo_v001.blend
- High-poly ve low-poly wireframe karşılaştırması
- Low-poly vertex/triangle sayısı notu
- Face Orientation ve non-manifold kontrol ekran görüntüsü
- Beş farklı açıdan siluet karşılaştırması

## Resmî kaynaklar

- [Blender Sculpt Mode](https://docs.blender.org/manual/en/latest/sculpt_paint/sculpting/introduction/index.html)
- [Voxel Remesh](https://docs.blender.org/manual/en/latest/sculpt_paint/sculpting/tool_settings/remesh.html)
- [Multiresolution modifier](https://docs.blender.org/manual/en/latest/modeling/modifiers/generate/multiresolution.html)
- [Shrinkwrap modifier](https://docs.blender.org/manual/en/latest/modeling/modifiers/deform/shrinkwrap.html)
- [Mesh temizleme araçları](https://docs.blender.org/manual/en/latest/modeling/meshes/editing/mesh/cleanup.html)
