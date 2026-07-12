# 00 — Unreal Engine Kurulum, Editor ve İlk Proje

## Sürüm

Bu ders Temmuz 2026'da Unreal Engine 5.8 resmî belgeleri esas alınarak yazıldı. Bu bilgisayarda Unreal Engine 5.6.1 kurulu ve temel dersler bu sürümde uygulanabilir. Launcher'daki güncel kararlı sürüm ve eklenti uyumluluğunu kurulum gününde kontrol et. Eski bir kursu izliyorsan aynı major/minor sürümü kullanmak menü farklarını azaltır.

## Kurulum

1. Epic Games Launcher'ı kur ve Unreal Engine bölümünü aç.
2. Library içinden desteklenen UE sürümünü kur.
3. C++ proje için Visual Studio Installer'da C++ oyun geliştirme/masaüstü C++ araçlarını ve uygun Windows SDK'yı kur.
4. Diskte engine, proje, Derived Data Cache ve paketler için geniş alan bırak.

## İlk proje

Games kategorisinde Third Person veya Blank template seç. İlk öğrenmede Blueprint projesi hızlıdır; C++ mimarisini öğreneceksen C++ seç. Starter Content öğrenme için yararlı olabilir.

İsimlerde boşluk ve Türkçe karakter yerine ASCII proje adı kullan:

    OyunAkademisi

## Editor bölümleri

- Viewport: level'ı görür ve düzenlersin.
- Outliner: level içindeki Actor listesi.
- Details: seçili Actor/asset özellikleri.
- Content Drawer/Browser: asset klasörleri.
- Toolbar: play, build ve platform araçları.
- Output Log: log ve hata mesajları.
- Message Log: build/import uyarıları.

## Viewport hareketi

Sağ fare + WASD ile gezinme, F ile seçili nesneye odaklanma, W/E/R ile move/rotate/scale yaygındır. Kısayollar sürüme ve editor tercihlerine göre değişebilir.

## Play modları

- Selected Viewport
- New Editor Window
- Standalone Game
- Simulate
- Multiplayer PIE seçenekleri

Editor içinde çalışması packaged build'de çalışacağı anlamına gelmez. Düzenli paket testi yap.

## İlk görev

Third Person template aç. Bir platform ekle, collision kontrol et, karakterin zıplamasını ve düşmesini test et. Yeni map oluştur, Game Default Map ayarını yap ve kaydet.

## Resmî kaynak

https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-8-documentation
