# 10 — Plugin, Version Control ve Ekip Çalışması

## Module ve plugin

Module derleme/bağımlılık birimidir. Plugin bir veya daha fazla module, content ve config içerebilir. Oyuna özel küçük her sınıfı plugin yapma; yeniden kullanım, ayrık etkinleştirme veya araç dağıtımı gerekiyorsa değerlendir.

## Runtime ve editor module

Editor API'lerini runtime module'a bağlarsan Shipping build bozulabilir veya gereksiz bağımlılık taşır. Editor araçlarını ayrı editor module'a koy.

## Build.cs

PublicDependencyModuleNames, public header'ın tüketicilerine geçen bağımlılıklar; PrivateDependencyModuleNames yalnız module uygulaması için bağımlılıklardır. Gereksiz public bağımlılık build zincirini büyütür.

## Git ve binary asset

Source, Config, Content, Plugins ve uproject takip edilir. Binaries, Intermediate, Saved ve DerivedDataCache çoğunlukla takip edilmez. Büyük binary asset için Git LFS veya Perforce gibi ekip çözümü gerekir.

## Asset çakışması

Uasset binary olduğundan normal metin merge'i mümkün değildir. Dosya sahipliği, kilitleme, küçük map/asset sınırları ve sık iletişim kullan. Blueprint diff aracı yardımcı olabilir ama her çakışmayı otomatik çözmez.

## Branch ve build

Küçük değişiklik branch'i, code review, otomatik C++ build, asset validation ve düzenli packaged smoke test kur. Engine upgrade'i normal özellik branch'i gibi ele alma; plugin uyumluluğu, asset dönüşümü ve geri dönüş planı gerekir.

## Öğretim projesini paylaşma

Engine kurulumunu veya Marketplace lisanslı asset'leri repoya koyma. README'de gerekli UE sürümü, plugin'ler, project generation/build adımı ve ücretsiz örnek asset bağlantılarını yaz.

## C++ API kaynağı

https://dev.epicgames.com/documentation/unreal-engine/API

