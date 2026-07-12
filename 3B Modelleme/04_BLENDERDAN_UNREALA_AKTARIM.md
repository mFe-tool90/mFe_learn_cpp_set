# 04 — Blender'dan Unreal'a Aktarım

## Export öncesi kontrol

- Model gerçek ölçekte
- Location/rotation/scale pipeline'a uygun
- Pivot doğru
- Normal yönleri doğru
- UV ve material slot'ları hazır
- Gereksiz gizli mesh/kamera/ışık seçili değil
- İsimler ASCII ve tutarlı
- LOD/collision isimleri projeye uygun
- Animation için skeleton/root bone hazır

## Static mesh

Selected Objects ile yalnız gerekli mesh'i export et. Unreal'da Content Browser hedef klasörüne import et. Scale, convert scene unit, normals/tangents, material/texture ve collision seçeneklerini bilinçli seç.

## Skeletal mesh

Mesh ve armature seçilir. Bake animation, leaf bone, axes ve unit seçeneklerini proje pipeline'ına göre sabitle. Unreal FBX pipeline'ın resmî belgede belirtilen FBX sürümüyle uyumluluğunu kontrol et.

## Import sonrası doğrulama

1. Model boyutu ve yönü
2. Pivot
3. Normal/shading
4. UV ve material slot
5. Collision
6. LOD/Nanite
7. Skeleton ve bone hierarchy
8. Animation frame/pose
9. Physics Asset

## Reimport

Kaynak Blender dosyasını düzenli sakla. Unreal asset'inde Reimport ile güncelle; Blueprint/level instance değişikliklerinin etkisini test et. Import ayarlarını ekipçe dokümante et.

## Sık sorunlar

- 100 kat büyük/küçük: unit/scale uyuşmazlığı
- Yan yatmış model: axis dönüşümü
- Siyah/bozuk yüzey: normal/tangent/UV
- Uçuşan kemikler: transform ve bone hierarchy
- Animation farklı poz: reference pose/retarget ayarı
- Yanlış pivot: origin uygulanmamış

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/fbx-import-options-reference-in-unreal-engine

