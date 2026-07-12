# 02 — UV, Material ve Texture

## UV benzetmesi

Kartondan yapılmış kutuyu kesip masaya açmak gibi 3B yüzeyi 2B alana açarsın. Kesim kenarları seam, açılan parçalar UV island'dır.

## İş akışı

1. Model büyük ölçüde tamamlanır.
2. Ölçek uygulanır.
3. Görünmeyen/uygun kenarlara seam koyulur.
4. Unwrap yapılır.
5. Checker texture ile distortion incelenir.
6. Island ölçekleri texel density'ye göre eşitlenir.
7. Pack islands ve margin ayarlanır.

## Seam seçimi

Oyuncunun az göreceği kenar, doğal malzeme birleşimi veya keskin normal kenarı iyi seam olabilir. Her modeli tek island yapmaya çalışmak distortion üretir.

## PBR texture seti

- Base Color: ışık/gölge boyanmış olmadan temel renk
- Roughness: yüzey mikro pürüzlülüğü
- Metallic: metal maskesi
- Normal: küçük yön ayrıntısı
- AO: temas/oyuk katkısı

## Texel density

Aynı dünyadaki benzer önemdeki nesneler benzer pixel/cm yoğunluğu kullanmalı. Kahraman silahı ile uzaktaki çöp kutusu aynı texture bütçesini gerektirmez.

## Baking

High-poly ayrıntıyı low-poly UV'sine normal/AO olarak bake et. Cage, ray distance, hard edge/seam ve tangent basis uyumsuzlukları artefact üretir. Unreal'da import sonrası normal görünümünü test et.

## Texture boyutu

4K her zaman daha iyi değildir. Ekrandaki kaplama alanı, hedef platform ve mipmap davranışına göre 512/1K/2K/4K seç. Çok büyük texture disk, download, RAM/VRAM ve streaming maliyeti yaratır.

## Kaynak

Blender UV Unwrapping: https://docs.blender.org/manual/en/4.4/modeling/meshes/uv/unwrapping/index.html

