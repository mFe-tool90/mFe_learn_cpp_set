# 00 — Blender ve Modellemeye Başlangıç

## Model nasıl yapılır?

Genel üretim hattı:

1. Referans topla.
2. Ölçek ve kullanım amacını belirle.
3. Basit şekillerle blockout yap.
4. Silüet ve oranı düzelt.
5. Gerekli ayrıntıyı modelle.
6. Topology/normal temizliği yap.
7. UV aç.
8. Texture/material üret.
9. Gerekirse rig ve animation yap.
10. Collision/LOD hazırla.
11. FBX ile Unreal'a aktar ve doğrula.

## Blender modları

- Object Mode: nesne düzeyinde transform, ilişki ve organizasyon
- Edit Mode: vertex, edge ve face düzenleme
- Sculpt Mode: fırça tabanlı yüksek ayrıntı şekillendirme
- Pose Mode: iskelet pozlama
- Weight Paint: kemik ağırlığı düzenleme

## İlk kısayollar

G move, R rotate, S scale; Tab mode geçişi; Shift+A ekleme; E extrude; I inset; Ctrl+B bevel; Ctrl+R loop cut. Kısayollar keymap ve sürüme göre değişebilir; ekrandaki tool adıyla birlikte öğren.

## Blockout

Bir sandalyeyi hemen detaylandırma. Küp ve silindirlerle oturma yüzeyi, sırtlık ve ayak oranlarını kur. Oyun kamerasından silüeti kontrol et. Yanlış oran üzerine ayrıntı eklemek zamanı boşa harcar.

## Gerçek ölçek

Unreal 1 birim = 1 cm kullanır. Blender scene unit ve export scale pipeline'ını ekipçe sabitle. Unreal'da karakter yanına modeli koyup ölçüyü test et.

## İlk görev: Kasa modeli

Küp ile başla, boyutlandır, transform uygula, bevel ile kenar yakala, face'lere basit detay ekle, pivot'u tabana koy, UV aç ve Unreal'a aktar.

## Kaynak

Blender Mesh Primitives: https://docs.blender.org/manual/en/latest/modeling/meshes/primitives.html

