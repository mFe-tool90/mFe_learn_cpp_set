# 06 — Material, Işık ve Model Import

## Static mesh import kontrolü

- Ölçek: Unreal'da 1 Unreal Unit = 1 cm.
- Pivot doğru yerde mi?
- Transform Blender/DCC tarafında uygulandı mı?
- Normal ve smoothing doğru mu?
- UV0 görünüm, UV1 lightmap için uygun mu?
- Collision var mı?
- LOD veya Nanite kararı yapıldı mı?
- Material slot sayısı gereksiz yüksek mi?

Epic'in resmî static mesh belgesi FBX'i önerilen format olarak anlatır. Yeni Interchange seçenekleri sürüme göre gelişebilir; proje pipeline'ını sabitle ve ekipçe aynı ayarları kullan.

## Material instance

Ana material'a Scalar/Vector/Texture parameter ekle. Her varyasyon için yeni shader material kopyası yerine Material Instance oluştur. Böylece renk, roughness ve texture değişirken temel shader yapısı paylaşılır.

## Texture ayarları

Base color genellikle sRGB, normal/roughness/metallic veri texture'ları farklı color space ve compression ayarı ister. Packed mask kullanıyorsan kanal anlamlarını belgeleyin: örneğin R=AO, G=Roughness, B=Metallic.

## Işık

Directional Light, Sky Light, Sky Atmosphere ve post-process ile temel dış mekân oluştur. Lumen, baked light veya başka çözüm seçimi hedef platform, sahne ve performansa göre yapılır.

## Exposure

Otomatik exposure ışık değerlendirmesini yanıltabilir. Lighting çalışırken exposure aralığını bilinçli ayarla ve hedef görüntü cihazında test et.

## Import sonrası

Asset'i aç; bounds, collision, UV, normals, material slot, LOD/Nanite ve size bilgilerini kontrol et. Content Browser'da Save All yap.

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/importing-static-meshes-in-unreal-engine

