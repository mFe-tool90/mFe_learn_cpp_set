# Türkçe C++ • Unreal Engine • 3B Modelleme Akademisi

Sıfırdan başlayanların C++ öğrenmesi, oyun geliştirme temellerini kavraması, Unreal Engine ile proje üretmesi ve Blender/3B modelleme iş akışını öğrenmesi için hazırlanmış açık bir Türkçe eğitim deposudur.

> Bu depo “her şeyi ezberleten tek kaynak” iddiasında değildir. Amacı sağlam bir öğrenme sırası, anlaşılır Türkçe açıklamalar, çalışan örnekler, proje görevleri ve güvenilir resmî kaynaklara geçiş noktaları sunmaktır.

## Üç ana eğitim alanı

| Bölüm | İçerik | Başlangıç |
|---|---|---|
| [C++ Dersleri](<./C++ Dersleri/README.md>) | Sıfırdan ileri C++, STL, bellek, modern C++, test, CMake, eşzamanlılık ve sistem programlama | Hiç kod bilmeyenler |
| [Unreal Öğretme](<./Unreal Öğretme/README.md>) | Editor, Blueprint, C++, Gameplay Framework, input, animation, AI, UI, multiplayer ve paketleme | C++ temeli olanlar |
| [Modelleme](<./Modelleme/README.md>) | Blender, topology, UV, PBR, baking, rig, animation, LOD, collision ve Unreal aktarımı | 3B sanata yeni başlayanlar |

## Hızlı başlangıç

### Programlamayı hiç bilmiyorsan

1. [Sıfırdan Başlayanlar](<./Sıfırdan Başlayanlar/00_BURADAN_BASLA.md>)
2. [C++ Dersleri](<./C++ Dersleri/README.md>)
3. [Açıklamalı CPP](<./Açıklamalı CPP/00_NASIL_DERLENIR.md>)
4. [Karma Konu Dersleri](<./Karma Konu Dersleri/01_OGRENCI_SISTEMI.md>)
5. [Projeler](./Projeler/)

### Oyun yapmak istiyorsan

1. C++ temel derslerini ve en az iki konsol projesini tamamla.
2. [Oyun Geliştirme Yol Haritası](<./Oyun Geliştirme/00_OYUN_GELISTIRME_YOL_HARITASI.md>) ile motor bağımsız temeli öğren.
3. [Unreal Öğretme](<./Unreal Öğretme/README.md>) bölümüne geç.
4. [Modelleme](<./Modelleme/README.md>) içinden asset üretim yolunu paralel çalış.
5. [Oyun Projeleri](<./Oyun Projeleri/00_PROJE_SECIMI.md>) içinden küçük bir proje bitir.

## Depodaki diğer kaynaklar

- [Terimler Sözlüğü](<./Terimler Sözlüğü/00_SOZLUK_NASIL_KULLANILIR.md>): C++, oyun, Unreal ve modelleme terimleri
- [Unreal C++ Örnekleri](<./Unreal C++ Örnekleri/README.md>): component, collectible, GameState ve Enhanced Input karakteri
- [Ayrıntılı Eski Ders Arşivi](./Dersler/): ilk hazırlanan 00–24 C++ konu dizisi
- [Unreal Hızlı Notları](<./Unreal Engine/00_KURULUM_EDITOR_ILK_PROJE.md>): ana kursa ek kısa başvuru dersleri
- [3B Modelleme Hızlı Notları](<./3B Modelleme/00_BLENDER_VE_MODELLEME_BASLANGIC.md>): ana modelleme kursuna ek özetler
- [İlerleme Takibi](./ILERLEME_TAKIP.md): tamamlanan konuları işaretleme listesi
- [Hızlı Referans](./HIZLI_REFERANS.md): güvenli C++ varsayılanları
- [Akademi Rehberi](./AKADEMI_REHBERI.md): farklı öğrenme yolları
- [Kaynaklar](./KAYNAKLAR.md): Microsoft, Epic Games, ISO C++ ve Blender bağlantıları
- [Ders Anlatma Şablonu](./DERS_ANLATMA_SABLONU.md): başkalarına öğretmek isteyenler için
- [Proje Değerlendirme Formu](./PROJE_DEGERLENDIRME_FORMU.md): portföy öncesi kontrol

## Araç sürümleri

- Bağımsız örnekler C++20 ile hazırlanmıştır.
- Bu bilgisayarda Unreal Engine 5.6.1 kuruludur.
- Çevrimiçi Epic belgeleri hazırlanma tarihinde Unreal Engine 5.8'i göstermektedir.
- Dersler ortak Unreal 5.x kavramlarına odaklanır; sürüme özel menü/API ayrıntısını resmî belgede doğrula.

## Örnekleri derleme

Visual Studio Developer PowerShell:

    cl /std:c++20 /EHsc /W4 /utf-8 program.cpp

GCC/MinGW:

    g++ -std=c++20 -Wall -Wextra -Wpedantic program.cpp -o program.exe

CMake projesi:

    cmake -S . -B build
    cmake --build build --config Debug

## Öğrenme yöntemi

Her derste şu sırayı uygula:

1. Kavramı kendi cümlenle açıkla.
2. Örneğin çıktısını çalıştırmadan tahmin et.
3. Kodu kendin yeniden yaz.
4. Bilerek hata üret ve debugger ile düzelt.
5. Kolay–orta–zor ödevlerden en az ikisini yap.
6. Konuyu başka bir dersle birleştiren mini özellik ekle.

## Katkıda bulunma

Yazım hatası düzeltmek, yeni örnek eklemek veya ders geliştirmek için [CONTRIBUTING.md](./CONTRIBUTING.md) dosyasını oku. Yeni konu talepleri ve hata bildirimleri için GitHub issue şablonları bulunmaktadır.

## GitHub'da yayınlama

- [Adım adım GitHub'a yayınlama](./GITHUBA_YAYINLAMA.md)
- [Git LFS ve büyük Unreal/Blender dosyaları](./GIT_LFS_REHBERI.md)
- [Telif, kaynak ve asset kuralları](./TELIF_VE_ASSET_REHBERI.md)
- [Üçüncü taraf bildirimleri](./THIRD_PARTY_NOTICES.md)
- [Sürüm yol haritası](./ROADMAP.md)

## Lisans

Depoyu herkese açık yayımlamadan önce bir lisans seçmelisin. Lisans olmadan başkaları içeriği okuyabilir ancak yeniden kullanım hakları açık olmaz. Seçenekler için [LISANS_SECIMI.md](./LISANS_SECIMI.md) dosyasını oku.

## Kaynak ve telif yaklaşımı

Dersler özgün Türkçe anlatımdır. Resmî belgelerin uzun bölümleri kopyalanmaz; kavramlar açıklanır ve asıl kaynağa bağlantı verilir. Üçüncü taraf kod, görsel, model ve ses eklerken lisansını kontrol et.
