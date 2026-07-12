# 17 — Profiling ve Kanıta Dayalı Optimizasyon

## Hedef

FPS'e bakıp tahmin yürütmek yerine CPU, GPU, memory, asset load ve ağ darboğazını ölçmek.

## Kare bütçesi

60 FPS yaklaşık **16,67 ms**, 30 FPS yaklaşık **33,33 ms** toplam kare süresi ister. FPS doğrusal değildir; 30'dan 40'a geçiş ile 90'dan 100'e geçiş aynı milisaniye kazancı değildir. Bu yüzden ms üzerinden konuşun.

Temel komutlar:

- `stat unit`: Game, Draw, GPU ve frame süreleri.
- `stat fps`: hızlı FPS görünümü.
- `stat game`: gameplay thread grupları.
- `stat gpu`: GPU pass süreleri.
- `stat memory`: genel bellek ipuçları.
- `profilegpu`: GPU görselleştirici (platform/RHI koşullarına bağlı).

Editor overhead içerir. Standalone veya paketlenmiş Development build'de, hedef çözünürlük ve sabit kamera rotasında ölçün. VSync/frame cap'i not edin.

## Ölçüm iş akışı

1. Hedef donanım, çözünürlük, kalite seviyesi ve FPS bütçesini yazın.
2. Tekrarlanabilir test sahnesi/rotası oluşturun.
3. Baseline yakalayın; tarih, build ve ayarları kaydedin.
4. CPU mu GPU mu bekliyor `stat unit` ile ayırın.
5. Unreal Insights trace veya GPU profiler ile pahalı bölgeyi derinleştirin.
6. Tek bir değişiklik yapın.
7. Aynı koşulda tekrar ölçün; görsel/oynış bozulmasını kontrol edin.
8. Kazanç yoksa karmaşıklığı geri alın.

## Unreal Insights mini uygulaması

Kristal Arena'da 100 hareketli pickup koyun. Önce her birinde Tick ve oyuncu mesafe kontrolü kullanın; trace alın. Sonra overlap/timer veya merkezî yönetimle güncellemeyi azaltın. Game Thread track'inde ilgili scope/Actor tick maliyetini karşılaştırın. Sonucu tabloya yazın:

| Sürüm | Game ms | GPU ms | Not |
|---|---:|---:|---|
| Tick tabanlı | ölç | ölç | 100 Actor |
| Olay tabanlı | ölç | ölç | aynı kamera |

Kendi C++ alanınızı `TRACE_CPUPROFILER_EVENT_SCOPE` veya stat macro'larıyla işaretlemek, “Game Thread pahalı” bilgisini function seviyesine indirir.

## Yaygın maliyet kaynakları

- Gereksiz Tick ve Blueprint'te pahalı arama/cast zinciri
- Dev hard-reference ağları ve senkron asset yükleme
- Yüksek translucent overdraw, pahalı material permutation
- Çok sayıda shadow-casting ışık
- Skeletal mesh/animation update yoğunluğu
- UI'da her frame property binding/layout invalidation
- Fazla replicated Actor/property/RPC
- Büyük texture ve yanlış mip/streaming ayarları

## Sık hatalar

- Editor viewport FPS'ini shipping performansı saymak.
- Profiler açık/kapalı farkını ve ısınma süresini not etmemek.
- CPU-bound sahnede texture çözünürlüğünü azaltmak.
- Tek kare spike ile ortalamayı karıştırmak.
- Görsel kaliteyi bozup kazancı ölçmemek.
- “Blueprint yavaş, C++ hızlı” genellemesiyle yanlış sistemi optimize etmek.
- Önce ölçmeden object pool veya karmaşık cache yazmak.

## Alıştırmalar

1. Aynı sahneyi Editor, Standalone ve paketli build'de ölçün.
2. Bir CPU ve bir GPU darboğazını kasıtlı üretip farklı profiler'larda bulun.
3. Size Map/Reference Viewer ile ana Character bağımlılık boyutunu azaltın.
4. UMG property binding'i event update'e çevirip Slate/CPU etkisini ölçün.
5. Multiplayer sahnesinde Network Insights ile en çok veri gönderen Actor'ı bulun.

## Resmî kaynaklar

- [Performance profiling'e giriş](https://dev.epicgames.com/documentation/en-us/unreal-engine/introduction-to-performance-profiling-and-configuration-in-unreal-engine)
- [Unreal Insights](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-insights-in-unreal-engine)
- [Stat commands](https://dev.epicgames.com/documentation/en-us/unreal-engine/stat-commands-in-unreal-engine)
- [Testing and optimizing content](https://dev.epicgames.com/documentation/en-us/unreal-engine/testing-and-optimizing-your-content)

