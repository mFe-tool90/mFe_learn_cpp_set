# 01 — Mesh, Topology ve Normal

## Vertex, edge, face

Vertex noktadır, edge iki noktayı bağlar, face yüzey oluşturur. GPU sonunda üçgen çizer; quad ve n-gon modelleme araçlarıdır ve export/engine sırasında triangulate edilir.

## Topology amacı

- Silüeti yeterli ayrıntıyla temsil etmek
- Deformasyonda düzgün bükülmek
- UV ve shading sorunlarını azaltmak
- Gereksiz vertex maliyetini sınırlamak
- Düzenlemeyi kolaylaştırmak

## Hard-surface

Keskin 90 derece kenar gerçek hayatta çoğunlukla küçük bevel taşır. Bevel ışık yakalar ve şekli okunur kılar. Bevel segment sayısını kamera mesafesine göre seç.

## Organik model

Dirsek, diz, ağız ve göz çevresinde edge loop'lar deformasyonu izlemelidir. Yalnız heykel görünümüne göre değil animation sırasında sıkışma/gerilime göre topology kur.

## Normal ve smoothing

Ters normal yüzeyi görünmez veya yanlış ışıklı gösterebilir. Face orientation overlay ile kontrol et. Shade Smooth tek başına geometriyi düzeltmez; keskin kenar, split normal ve smoothing ayarlarını birlikte değerlendir.

## N-gon

Düz ve deforme olmayan yüzeyde kullanılabilir, fakat triangulation kontrolsüzse shading veya animation sorunu çıkarabilir. Engine'e göndermeden önce kritik bölgelerin triangulation sonucunu gör.

## Non-manifold temizlik

Açık kenar, iç yüzey, üst üste vertex ve sıfır alanlı face collision, bake ve shading sorunları doğurur. Merge by Distance, normals recalculate ve non-manifold selection araçlarıyla kontrol et.

## Polycount

Tek “doğru üçgen sayısı” yoktur. Platform, kamera uzaklığı, ekrandaki nesne sayısı, deformation ve GPU bütçesi belirler. Silüete katkısı olmayan ayrıntıyı normal map'e bake etmeyi düşün.

## Alıştırma

Aynı kasa modelinin low, medium ve high sürümünü yap; her birinin kullanım mesafesini ve üçgen sayısını yaz.

