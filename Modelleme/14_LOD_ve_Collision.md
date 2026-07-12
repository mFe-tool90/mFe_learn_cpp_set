# 14 — LOD ve Collision

Oyuncu bir nesneden uzaklaştığında ayrıntılı siluet ve küçük geometri ekranda daha az piksel kaplar. **Level of Detail (LOD)**, mesafeye veya ekran boyutuna göre daha sade mesh varyantına geçerek render maliyetini düşürür. **Collision**, oyuncu, mermi, araç veya fizik nesnesinin varlıkla nasıl çarpışacağını belirleyen görünmez geometridir.

Görsel mesh ile collision aynı görevi taşımaz. Görsel model güzel görünür; collision oynanışı doğru, kararlı ve hesaplanabilir kılmalıdır.

## LOD seviyeleri

Yaygın adlandırma:

- LOD0: En yüksek ayrıntı, yakın mesafe
- LOD1: Orta mesafe sadeleştirme
- LOD2: Uzak mesafe
- LOD3: Çok uzak veya küçük ekran boyutu

Her varlığın dört seviyeye ihtiyacı yoktur. Küçük prop iki seviye, önemli büyük yapı daha fazla seviye kullanabilir. Nanite kullanılan uygun static mesh'lerde klasik LOD üretimi farklılaşabilir; yine de proje platformu, materyal, deformasyon ve özellik desteği doğrulanmalıdır.

## LOD sadeleştirme sırası

Poligon sayısını rastgele yüzdeyle azaltmak yerine görsel öncelik kullan:

1. Siluete katkı vermeyen arka/iç yüzleri azalt.
2. Küçük bevel segmentlerini düşür.
3. Vida, kablo, küçük çıkıntı gibi ayrıntıları kaldır veya bake'e bırak.
4. Düz yüzlerde edge loop azalt.
5. Silueti değiştiren büyük kıvrım ve köşeleri koru.
6. Gerekirse uzaktan birleşebilen parçaları birleştir.
7. Materyal slotu ve UV davranışını kontrol et.

LOD geçişini yalnız wireframe ile değil, hedef oyun kamerasında hareket ederken izle. En iyi LOD, oyuncunun geçişi fark etmediği veya kabul edilebilir bulduğu LOD'dur.

## Triangle oranından fazlası

LOD yalnız üçgen azaltmak değildir. Materyal sayısı, section sayısı, shader maliyeti, kemik sayısı, overdraw ve gölge davranışı da önemlidir. Üçgeni yarıya indirip aynı pahalı saydam materyali korursan beklenen kazanç oluşmayabilir.

Skeletal Mesh LOD'da küçük kemikler ve influence'lar da azaltılabilir. Fakat animasyon silueti ve gameplay socket'leri korunmalıdır.

## Collision türleri

- **Simple collision:** Kutu, küre, kapsül veya convex hull birleşimlerinden oluşur.
- **Complex collision:** Görsel mesh'in üçgenlerini kullanır; doğruluk artabilir ama her kullanım için uygun değildir.
- **Physics Asset:** Skeletal Mesh kemikleri için primitive gövdeler ve constraint'ler.
- **Blocking volume:** Seviye içinde genel oynanış sınırı için kullanılan hacim.

Simple collision çoğu hareketli veya fizik nesnesi için daha kararlı ve ucuzdur. Karmaşık bir sandalye, oturma ve ayak davranışı için birkaç kutu/convex parçayla temsil edilebilir.

## Unreal adlandırma kuralı

FBX hattında özel collision mesh'leri, görsel mesh adına bağlı öneklerle tanınabilir:

- UBX_NesneAdi_00: Kutu collision
- USP_NesneAdi_00: Küre collision
- UCP_NesneAdi_00: Kapsül collision
- UCX_NesneAdi_00: Convex collision

Nesne adının görsel mesh ile tam eşleşmesi gerekir. Kesin davranış için kullandığın Unreal sürümünün FBX Static Mesh Pipeline belgesini kontrol et.

## Örnek uygulama: takım çantası LOD ve collision

1. LOD0 kaynak modelini koru; kopyalar üzerinde çalış.
2. LOD1'de küçük vida geometrilerini kaldır, bevel segmentlerini düşür, iç görünmeyen ayrıntıları azalt.
3. LOD2'de kilit ve menteşe biçimini daha basit hacimlerle temsil et; ana sandık siluetini koru.
4. Modelleri aynı origin, ölçü ve pivot ile hizalı tut.
5. Kapalı sandık için birkaç UCX convex gövde kur. Kapak gerçekten açılıyorsa gövde ve kapağın collision ihtiyacını oynanışa göre ayrı düşün.
6. Unreal'a aktar, Static Mesh Editor'da collision görünümünü aç.
7. Oyuncu kapsülünün sandığın üstüne, yanına ve açık kapağa temasını test et.
8. LOD ekran boyutu eşiklerini kamera hareketiyle ayarla; pop etkisini kaydet.
9. Collision Complexity ve fizik davranışını hedef kullanım için doğrula.

## Collision tasarımı oynanış kararıdır

Bir ağacın küçük dallarına collision vermek oyuncunun takılmasına neden olabilir. Bir merdivenin her basamağını collision yapmak kamera sarsıntısı yaratabilir; rampaya benzer basit collision daha iyi oynanış sunabilir. Bir pencereden mermi geçmesi gerekiyorsa collision boşluğu gerçekten açık olmalıdır.

Bu nedenle teknik sanatçı, level designer ve gameplay programcısı collision beklentisini paylaşmalıdır.

## Sık yapılan hatalar

- **LOD'u otomatik azaltıp kontrol etmemek:** Siluet, UV veya gölgelendirme bozulur.
- **Her LOD'da farklı pivot bırakmak:** Geçişte model sıçrar.
- **Sadece triangle sayısına bakmak:** Materyal ve shader maliyeti gözden kaçar.
- **Collision'ı görsel mesh kadar ayrıntılı yapmak:** Fizik hesapları ve oynanış takılması artar.
- **Concave biçimi tek convex hull sanmak:** Boşluk kapanır; örneğin kemerin içinden geçilemez.
- **Collision adını yanlış yazmak:** Unreal özel mesh'i tanımaz.
- **LOD geçişini sabit kamerada test etmek:** Hareket sırasında pop fark edilmez.
- **Açılır parçayı tek collision gövdesine kilitlemek:** Animasyon ile çarpışma uyuşmaz.

## Alıştırmalar

1. Bir prop için LOD0, LOD1 ve LOD2 üret; triangle ve materyal sayılarını tabloya yaz.
2. Aynı sandalye için aşırı ayrıntılı ve sade collision kur; oynanış farkını test et.
3. İçinden geçilen kemer için birden çok convex parça tasarla.
4. Unreal'ın otomatik LOD sonucu ile elle hazırladığın LOD'u karşılaştır.
5. Küçük bir ağacın hangi dallarına collision verilmemesi gerektiğini gerekçelendir.

## Teslim çıktısı

- LOD0, LOD1 ve LOD2 içeren .blend
- Her seviyenin triangle, vertex, materyal slotu tablosu
- Özel collision mesh'leri
- Unreal Static Mesh Editor collision görüntüsü
- Kamera hareketinde LOD geçiş videosu
- Collision test senaryoları: oyuncu, mermi ve fizik nesnesi için beklenen sonuç

## Resmî kaynaklar

- [Blender Decimate modifier](https://docs.blender.org/manual/en/latest/modeling/modifiers/generate/decimate.html)
- [Unreal Engine Static Mesh LOD](https://dev.epicgames.com/documentation/en-us/unreal-engine/static-mesh-automatic-lod-generation-in-unreal-engine)
- [Unreal Engine FBX Static Mesh Pipeline ve collision adları](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-static-mesh-pipeline-in-unreal-engine)
- [Unreal Engine simple ve complex collision](https://dev.epicgames.com/documentation/en-us/unreal-engine/simple-versus-complex-collision-in-unreal-engine)
- [Unreal Engine Physics Asset Editor](https://dev.epicgames.com/documentation/en-us/unreal-engine/physics-asset-editor-in-unreal-engine)
