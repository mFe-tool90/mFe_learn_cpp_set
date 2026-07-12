# 15 — Blender'dan Unreal Engine'e Aktarım

Modelin Blender'da iyi görünmesi teslimin yarısıdır. Unreal Engine'e doğru ölçek, yön, pivot, normal, materyal, collision, skeleton ve animasyonla ulaşması gerekir. Bu ders export–import sürecini ezber ayar listesi olarak değil, doğrulanabilir bir veri hattı olarak ele alır.

## Aktarım öncesi kontrol

Static Mesh için:

- Nesne adı açık ve benzersiz mi?
- Ölçek ve yön doğru mu?
- Scale uygulanmış mı?
- Origin oynanış için doğru yerde mi?
- Normaller dışa bakıyor mu?
- İstenmeyen çift veya açık yüz var mı?
- UV0 texture için hazır mı?
- Gerekliyse UV1 lightmap için hazır mı?
- Materyal slotları doğru ve az mı?
- LOD ve collision adları eşleşiyor mu?
- Sadece teslim edilecek nesneler seçili mi?

Skeletal Mesh için bunlara ek olarak:

- Mesh ve armature rest pose uyumlu mu?
- Tek ve beklenen root hiyerarşisi var mı?
- Vertex weight normalize ve influence sayısı uygun mu?
- Kontrol kemikleri export dışında mı veya proje standardına uygun mu?
- Action/animasyon frame aralığı doğru mu?
- Root motion kararı belli mi?

## Eksen ve birim problemi

Blender ve Unreal farklı koordinat ve dosya formatı yorumlarına sahip olabilir. FBX exporter eksen dönüşümü uygular. Ezberlenen tek ayarın her Blender/Unreal sürümünde aynı sonucu vereceğini varsaymak yerine küçük bir doğrulama nesnesi kullan:

1. Dünya merkezinde 100 cm ölçülü küp
2. İleri yönü gösteren ok biçimi
3. Üst yönü gösteren ikinci işaret
4. Pivotu köşede bir kapı

Bu test dosyasını içe aktar. Ölçü, forward/up ve origin doğruysa proje preset'ini belgele. Ana varlıklarda aynı ayarı kullan.

## FBX ve alternatifler

Unreal'ın FBX Static/Skeletal Mesh hattı yaygın ve belgelenmiş yöntemdir. Bazı projeler glTF, USD veya Interchange altyapısını kullanabilir. Hangi formatın seçileceği; rig, animasyon, material, sahne hiyerarşisi ve ekip araçlarına bağlıdır. Bu derste temel ortak payda olarak FBX doğrulaması kullanılır.

Exporter'da Selection Only yaklaşımı, sahnedeki kamera ve referansların yanlışlıkla gitmesini önler. Transform, geometry smoothing/normal, armature ve animation seçeneklerini varlık türüne göre ayır. Static Mesh için gereksiz animasyon verisi gönderme; Skeletal Mesh için gerekli kemikleri kaybetme.

## Örnek uygulama 1: Static Mesh

1. SM_TakimCantasi_LOD0 ve collision nesnelerini dünya merkezinde hazırla.
2. Pivot'u oynanış kararına göre alt merkez veya menteşe gibi anlamlı noktaya yerleştir.
3. Face Orientation, scale, UV ve materyal slotlarını kontrol et.
4. Seçili nesneleri FBX olarak 05_Export klasörüne çıkar.
5. Unreal Content Browser'da Props/TakimCantasi klasörü oluştur.
6. Import penceresinde normal, LOD, collision ve lightmap seçeneklerini proje standardına göre seç.
7. Static Mesh Editor'da UV kanalları, collision, material slot, bounds, LOD ve vertex normal sonucunu incele.
8. Sahneye bir metre referans küpü ve mannequin ile yerleştir; ölçeği doğrula.
9. Roughness/metallic/normal texture'larını doğru compression ve sRGB ayarıyla içe aktar.
10. Material Instance oluşturup mesh'e ata; farklı ışıkta test et.

## Örnek uygulama 2: Skeletal Mesh ve animasyon

1. Mesh ve armature'ı rest pose'da seç.
2. Deform kemiklerinin ad ve hiyerarşisini kontrol et.
3. Skeletal Mesh FBX'ini animasyonsuz veya gereken bind pose verisiyle dışa aktar.
4. Unreal'a yeni Skeleton ile içe aktar.
5. Skeleton Tree'de root, pelvis ve uzuv sırasını incele.
6. Idle veya Walk Action'ını ayrı FBX olarak aynı skeleton'a aktar.
7. Animation Sequence içinde frame range, loop, root motion ve curve davranışını test et.
8. Retarget gerekecekse IK Rig / IK Retargeter düzenini hedef iskelete göre kur.

## Materyal aktarım beklentisi

Blender node ağının tamamı Unreal materyaline birebir çevrilmez. Temel texture'ları ve materyal slot adlarını aktar, fakat engine materyalini Unreal içinde kurmayı planla. Procedural Blender noise, özel node group veya Cycles'a özel shader doğrudan oyun materyali olmaz; gerekirse texture'a bake edilir.

Texture adlandırma örneği:

- T_TakimCantasi_BC
- T_TakimCantasi_N
- T_TakimCantasi_ORM
- M_TakimCantasi_Master
- MI_TakimCantasi_Kirmizi

ORM paketinde kanalların hangi sırada olduğu proje dokümanında açık olmalıdır.

## Yeniden içe aktarma ve kaynak kontrolü

İlk importtan sonra pivot, UV veya mesh değişebilir. Unreal Reimport, kaynak dosya yolu ve import seçeneklerini yeniden kullanır. Export dosyasını aynı yerde ve adla tutmak süreci kolaylaştırır. Ancak topolojiyi kökten değiştirirken collision, socket, paint veya bağlı Blueprint davranışlarının etkilenebileceğini test et.

Content Browser klasörlerini gelişi güzel büyütme. Örnek:

    Content/
      Art/
        Props/
          TakimCantasi/
            Meshes/
            Materials/
            Textures/

## Sık yapılan hatalar

- **Ölçeği yalnız gözle kontrol etmek:** Varlık sahnede makul görünse bile fizik ve animasyon standardı bozulur.
- **Blender materyalinin birebir geleceğini sanmak:** Karmaşık node'lar aktarılmaz.
- **Normal map'i renk texture'ı gibi içe almak:** sRGB/compression sonucu bozar.
- **Pivot'u exporttan sonra düşünmek:** Yerleştirme ve animasyon zorlaşır.
- **Skeleton hiyerarşisini klipler arasında değiştirmek:** Animasyon aynı skeleton'a bağlanmaz.
- **Import uyarılarını okumadan kapatmak:** Eksik smoothing, weight veya kemik problemi saklanır.
- **Her testte farklı export ayarı kullanmak:** Hatanın kaynağı izlenemez.
- **Kaynak FBX'i rastgele klasöre koymak:** Reimport yolu kırılır.

## Alıştırmalar

1. 100 cm test küpünü ve yön okunu Blender'dan Unreal'a aktar; sonuç ölçülerini yaz.
2. Pivot'u merkezde ve köşede iki kapı aktararak Blueprint dönüşünü karşılaştır.
3. Normal map'i yanlış ve doğru compression/sRGB ayarıyla incele.
4. Tek Static Mesh'i değiştirip Reimport ile güncelle; collision ve materyal atamalarını kontrol et.
5. Basit rig ve tek animasyonu aynı Skeleton'a içe aktar.

## Teslim çıktısı

- Projede doğrulanmış export preset ayarlarının ekran görüntüsü
- Static Mesh FBX ve ilgili texture dosyaları
- Skeletal Mesh ve en az bir animasyon FBX'i
- Unreal klasör yapısı ekran görüntüsü
- Static Mesh Editor ve Skeleton Tree doğrulama görüntüleri
- Ölçek, eksen, pivot, normal ve texture ayarlarını içeren aktarım kontrol listesi
- Import uyarıları ve çözümleri kaydı

## Resmî kaynaklar

- [Unreal Engine FBX içerik hattı](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-content-pipeline)
- [FBX Static Mesh Pipeline](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-static-mesh-pipeline-in-unreal-engine)
- [FBX Skeletal Mesh Pipeline](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-skeletal-mesh-pipeline-in-unreal-engine)
- [FBX Animation Pipeline](https://dev.epicgames.com/documentation/en-us/unreal-engine/fbx-animation-pipeline-in-unreal-engine)
- [Blender FBX dışa aktarıcı](https://docs.blender.org/manual/en/latest/addons/import_export/scene_fbx.html)
- [Unreal Engine asset'leri taşıma ve yeniden içe aktarma](https://dev.epicgames.com/documentation/en-us/unreal-engine/importing-assets-directly-into-unreal-engine)
