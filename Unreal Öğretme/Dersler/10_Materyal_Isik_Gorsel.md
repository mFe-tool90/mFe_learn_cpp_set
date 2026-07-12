# 10 — Materyal, Işık ve Görsel Temeller

## Hedef

PBR materyal mantığını, parametreli Material Instance kullanımını ve Lumen/Nanite kararlarını temel performans bilgisiyle uygulamak.

## Materyal ne yapar?

Material bir yüzeyin ışıkla nasıl etkileşeceğini tanımlayan shader grafiğidir. PBR girişlerinin temel anlamı:

- **Base Color:** Yüzeyin ışık rengi; gölge/aydınlatma çizilmiş fotoğraf olmamalı.
- **Metallic:** Çoğunlukla 0 (yalıtkan) veya 1 (metal). Rastgele gri değer gerçekçilik sağlamaz.
- **Roughness:** Yansımanın ne kadar yayılacağı; düşük değer parlak ve keskin.
- **Normal:** Geometri eklemeden küçük yüzey yönü ayrıntısı.
- **Ambient Occlusion:** Küçük oyuklarda dolaylı ışık azalması; aşırı kullanmayın.
- **Emissive:** Yüzeyin kendi ışık yayar gibi görünmesi. Sahneyi ne kadar aydınlatacağı render sistemine bağlıdır.

Texture kanallarını doğru color space ile kullanın. Base Color genellikle sRGB; normal, roughness, metallic gibi veri haritaları sRGB dışı veri olarak değerlendirilir. Normal map compression ayarını kontrol edin.

## Parent material ve instance

Her renk için yeni shader grafiği üretmeyin. `M_MasterSurface` içinde Vector/Scalar parametreler tanımlayın; `MI_RedMetal`, `MI_WetStone` instance'ları ile değerleri değiştirin. Instance değişiklikleri yeni shader yapısı kurmadan hızlı iterasyon sağlar. Static Switch parametreleri ise permutation sayısını büyütebilir; her seçeneği static yapmayın.

## Mini uygulama: Toplanabilir kristal

1. `M_Crystal` materyali oluşturun.
2. `CrystalColor` Vector Parameter'ını Base Color ve Emissive akışına bağlayın.
3. `GlowStrength` Scalar Parameter ile emissive şiddetini çarpın.
4. Fresnel sonucunu emissive'e kontrollü ekleyerek kenar parlaması üretin.
5. `MI_Crystal_Blue`, `MI_Crystal_Red`, `MI_Crystal_Green` oluşturun.
6. Blueprint'te oyuncu yaklaşınca `Create Dynamic Material Instance` ile GlowStrength'i Timeline üzerinden değiştirin. Her Tick yeni dynamic instance üretmeyin; bir kez oluşturup saklayın.

## Işık ve render seçenekleri

Lumen, dinamik global illumination/reflection çözümüdür; hedef platform ve kalite bütçesi kontrol edilmelidir. Nanite, yüksek detaylı uygun mesh'lerde geometri akışını kolaylaştırır; her mesh/özellik kombinasyonu için otomatik doğru cevap değildir. Virtual Shadow Maps, Lumen/Nanite odaklı sahnelerde yaygındır fakat GPU/memory maliyeti ölçülmelidir.

Directional Light + Sky Atmosphere + Skylight + Exponential Height Fog temel dış mekân düzeni olabilir. Post Process Volume'da exposure'ı sabitlemek, materyal karşılaştırması yaparken otomatik pozlamanın sonucu gizlemesini engeller.

## Performans okuması

Material Editor `Stats` ve `Platform Stats`, instruction/sampler maliyeti hakkında ipucu verir. Shader karmaşıklığı görünüm modları overdraw ve pahalı piksel işlemlerini bulmaya yardım eder. Sayı tek başına kalite hükmü değildir; hedef platformda sahne bağlamında ölçün.

## Sık hatalar

- Base Color texture'a gölge bilgisini iki kez yedirmek.
- Roughness'ı her yüzeyde aynı bırakmak.
- Her Actor için ayrı parent material oluşturmak.
- BeginPlay/Tick'te sürekli Dynamic Material Instance yaratmak.
- Masked/Translucent blend modlarının overdraw maliyetini görmezden gelmek.
- Emissive ile gerçek ışığın görevini karıştırmak.
- Nanite açık diye collision, UV, material slot ve LOD düşünmemek.

## Alıştırmalar

1. Tek parent material'dan ahşap, metal ve plastik instance üretin.
2. RGB kanallarına roughness/metallic/AO paketlenmiş texture'ı doğru ayırın.
3. Shader Complexity modunda saydam parçacıkların etkisini karşılaştırın.
4. Lumen açık/kapalı aynı sahnenin görsel ve performans notlarını çıkarın.
5. Kristal proximity efektini Tick yerine timer/overlap ile başlatın.

## Resmî kaynaklar

- [Materials](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-materials)
- [Material Editor](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-material-editor-user-guide)
- [Physically Based Materials](https://dev.epicgames.com/documentation/en-us/unreal-engine/physically-based-materials-in-unreal-engine)
- [Lumen](https://dev.epicgames.com/documentation/en-us/unreal-engine/lumen-global-illumination-and-reflections-in-unreal-engine)
- [Nanite](https://dev.epicgames.com/documentation/en-us/unreal-engine/nanite-virtualized-geometry-in-unreal-engine)

