# 09 — Profiling ve Packaging

## Önce paketli build

Editor ek maliyet ve farklı davranış taşır. Performansı Development/Test packaged build ve hedef donanımda ölç. Shipping build debug araçlarının bir kısmını kapatır.

## CPU/GPU ayrımı

- stat unit: game, draw, GPU frame süreleri
- stat game: gameplay scope'ları
- stat gpu / GPU profiler: GPU maliyetleri
- Unreal Insights: thread, task, CPU, memory ve diğer trace verileri
- Memory Insights ve asset araçları: bellek/bağımlılık analizi

Komutlar ve araç ekranları sürüme göre değişebilir; güncel resmî profiling sayfasına bak.

## Sık darboğazlar

- Çok sayıda Tick
- GetAllActorsOfClass gibi sık dünya taraması
- Ağır Blueprint per-frame döngüsü
- Fazla skeletal mesh/bone/animation update
- Yüksek draw call ve material slot
- Pahalı translucent overdraw
- Büyük texture ve hard-reference zinciri
- Sık spawn/destroy ve allocation
- AI çevre sorguları

## Packaging akışı

Build kodu derler, Cook asset'leri hedef runtime biçimine hazırlar, Stage çıktıları geçici alana toplar, Package dağıtılabilir dosyaları oluşturur. Game Default Map ayarlanmalıdır.

## Build configuration

Debug/DebugGame geliştirme, Development günlük test, Test optimize ama test araçlı, Shipping dağıtım içindir. Projeye ve platforma göre resmi tanımları kontrol et.

## Paket kontrol listesi

- Default map
- Input ve config
- Kullanılan map/asset'lerin cook'a girmesi
- Save yolu ve izinler
- Redistributable gereksinimi
- Temiz makinede açılış
- Çözünürlük ve grafik ayarları
- Crash log konumu
- Lisans ve üçüncü taraf bildirimleri

## Kaynak

https://dev.epicgames.com/documentation/unreal-engine/packaging-your-project

