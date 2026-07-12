# Bu Bilgisayardaki Unreal Sürümü

11 Temmuz 2026 tarihinde yapılan yerel kontrolde şu kurulum bulundu:

    C:\Program Files\Epic Games\UE_5.6
    Sürüm: 5.6.1

Enhanced Input plugin'i ve örneklerin ihtiyaç duyduğu temel Character, EnhancedInputComponent ve UnrealNetwork header'ları kurulumda bulunuyor.

## Derslerle uyumluluk

Actor/Component, UObject reflection, Gameplay Framework, Enhanced Input, Blueprint/C++, static/skeletal mesh, Behavior Tree, replication ve packaging kavramları Unreal 5.6'da kullanılabilir. Resmî çevrimiçi belgeler şu anda 5.8 gösterebilir; sayfadaki sürüm seçicisinden 5.6'yı seçerek menü ve API ayrıntısını karşılaştır.

## Sürüm yükseltme

Öğrenmeye başlamak için hemen yükseltmek zorunda değilsin. Bir kurs/proje 5.6 kullanıyorsa aynı sürümde kalmak daha az uyumluluk sorunu çıkarır. Yükseltmeden önce:

1. Projeyi kaynak kontrolüne commit et.
2. Tam klasör yedeği al.
3. Plugin uyumluluğunu kontrol et.
4. Projeyi kopya olarak yeni sürüme aç.
5. C++ build, Blueprint compile, map, animation, material ve packaged build testleri yap.

