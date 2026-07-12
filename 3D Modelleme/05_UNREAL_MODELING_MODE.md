# 05 — Unreal Modeling Mode

Unreal Modeling Mode, editor içinde mesh oluşturma ve düzenleme araçları sunar. Blockout, boolean, basit UV, collision ve level-specific mesh düzeltmeleri için yararlıdır. Tam karakter sculpt/retopology pipeline'ı yerine DCC aracı daha uygun olabilir.

## Kullanım alanları

- Level blockout'u gerçek mesh'e dönüştürme
- Basit prop oluşturma
- Boolean kesim
- Pivot ve transform düzenleme
- Mesh birleştirme/ayırma
- UV ve normal düzeltme
- Collision üretme
- LOD hazırlığı

## Asset güvenliği

Modeling işlemi orijinal asset'i değiştirebilir. Duplicate/Output Type ve hedef Content klasörünü kontrol et. Level içinde yüzlerce isimsiz asset üretme; isim ve klasör politikası kullan.

## BSP/geometry ve static mesh

Greybox hızlı şekillerle başlar. Oynanış ölçüleri doğru olduğunda performans ve asset pipeline için uygun static mesh'lere dönüştürülür. Her blockout parçasını final asset sanma.

## Nanite

Nanite yüksek geometri işleme seçenekleri sunar fakat her material, deformation, platform ve kullanım türü için aynı uygunlukta değildir. “Nanite var, optimizasyon gereksiz” yanlıştır. Material, overdraw, collision, memory ve scene bütçesi devam eder.

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/working-with-meshes-in-unreal-engine

