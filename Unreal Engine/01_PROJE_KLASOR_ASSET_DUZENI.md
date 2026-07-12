# 01 — Proje, Klasör ve Asset Düzeni

## Unreal proje dosyaları

- .uproject: proje tanımı ve plugin/module listesi
- Config: ini ayarları
- Content: uasset/umap içerikleri
- Source: C++ module kaynakları
- Plugins: proje plugin'leri
- Binaries/Intermediate/Saved/DerivedDataCache: çoğunlukla üretilen/geçici veriler

Üretilen klasörleri Git'e ekleme; ekip politikasını ve Unreal için güncel ignore şablonunu kullan.

## Content düzeni

    Content/OyunAkademisi/
      Characters/
      Environments/
      Gameplay/
      UI/
      Audio/
      VFX/
      Maps/
      Data/
      Developer/

Tüm proje asset'lerini tek kök klasör altında tutmak migration ve isim çakışmalarını kolaylaştırır.

## İsim önekleri

Ekip kuralına göre tutarlı önek kullan:

- BP_: Blueprint class
- WBP_: Widget Blueprint
- M_: Material
- MI_: Material Instance
- T_: Texture
- SM_: Static Mesh
- SK_: Skeletal Mesh
- A_: Animation
- IA_: Input Action
- IMC_: Input Mapping Context
- DA_: Data Asset

Önekler zorunlu engine kuralı değildir; ekip iletişimini kolaylaştırır.

## Redirector

Asset taşındığında referansların korunması için redirector oluşabilir. Content Browser'dan Fix Up Redirectors kullan. İşlemden önce kaynak kontrolü ve yedek/commit bulunmalı.

## Hard ve soft reference

Hard reference bağımlı asset'in yüklenmesine yol açabilir ve zincir büyütebilir. Soft reference gerektiğinde async yükleme için uygundur. Reference Viewer ve Size Map ile bağımlılıkları incele.

## Map politikası

Persistent level, gameplay maps, test maps ve developer sandbox'larını ayır. Ekip aynı binary map'i aynı anda düzenlerse merge zordur; World Partition/One File Per Actor özelliklerini proje ihtiyacına göre değerlendir.

## İlk görev

Klasör ağacını oluştur, Third Person template asset'lerini proje köküne kopyalamak yerine referans planını düşün, bir test map'i ve bir main map oluştur.

