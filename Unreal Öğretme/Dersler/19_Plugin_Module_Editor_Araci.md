# 19 — Plugin, Module ve Basit Editor Aracı

## Hedef

Projeden projeye taşınabilen bir Runtime plugin'in yapısını anlamak; modül bağımlılıklarını ve Editor/Runtime sınırını korumak.

## Plugin ne zaman gerekir?

Plugin, etkinleştirilebilir kod ve/veya içerik paketidir. Bir projedeki tek kapı Blueprint'i için plugin gerekmez. Birden çok projede kullanılacak sağlık sistemi, şirket içi import aracı, özel asset editor veya entegrasyon için anlamlıdır.

**Module**, Unreal yazılım mimarisinin derleme/yükleme birimidir. Bir plugin birden çok modül içerebilir:

- `Runtime`: paketlenmiş oyunda gereken kod.
- `Editor`: yalnız Unreal Editor araçları.
- `Developer`: geliştirme odaklı, dağıtım koşulları dikkat ister.

Runtime modülünün UnrealEd gibi Editor-only modüle bağımlı olması Shipping build'i kırar. Ortak veri tiplerini Runtime'a, menü/asset işlemlerini Editor modülüne ayırın.

## Mini uygulama: InteractionTools plugin

Editor'de `Edit > Plugins > Add/New Plugin` akışı sürüme göre küçük farklılık gösterebilir. Blank plugin oluşturup proje altındaki yapıyı inceleyin:

```text
Plugins/InteractionTools/
  InteractionTools.uplugin
  Source/
    InteractionTools/
      InteractionTools.Build.cs
      Public/
      Private/
```

`.uplugin` descriptor örneğinin ana fikri:

```json
{
  "FileVersion": 3,
  "Version": 1,
  "VersionName": "1.0.0",
  "FriendlyName": "Interaction Tools",
  "CanContainContent": false,
  "Modules": [
    { "Name": "InteractionTools", "Type": "Runtime", "LoadingPhase": "Default" }
  ]
}
```

Plugin'e `UInteractableComponent` ve `IInteractableInterface` taşıyın. Public API header'ları `Public`, implementation `Private` altında olsun. `Build.cs` içinde yalnız gereken modülleri ekleyin:

```csharp
PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
```

Projede plugin'i etkinleştirip yeniden derleyin. Plugin kapalıyken projedeki asset'lerin sınıf bağımlılıklarının ne olacağını düşünün; kullanıcıya açık kurulum adımı yazın.

## Editor aracı uzantısı

İkinci bir `InteractionToolsEditor` modülü ekleyerek yalnız Editor'de çalışan bir doğrulama komutu tasarlayın: seçili Actor'larda interaction collision channel ve prompt text eksik mi kontrol etsin. Runtime sınıfı Editor modülünü bilmez; Editor modülü Runtime API'yi kullanabilir.

Editor Utility Widget hızlı iç araç için uygundur; dağıtılabilir C++ editor entegrasyonu toolbar/menu komutu ve module startup/shutdown yaşam döngüsü gerektirir. Delegate kayıtlarını ShutdownModule'da temizleyin.

## Sürüm ve dağıtım

UE minor sürümleri arasında binary plugin uyumluluğunu varsaymayın; kaynakla derleme veya her sürüm için binary gerekebilir. UE 5.6.1'de geliştirdiğiniz plugin'i 5.8 belgesiyle karşılaştırırken deprecated API ve Build.cs bağımlılıklarını kontrol edin. SemVer benzeri sürüm, changelog, lisans ve desteklenen Engine sürümlerini README'de belirtin.

`Binaries` dağıtımı hedefinize bağlıdır. Açık kaynak GitHub eklentisinde genellikle Source paylaşılır ve kullanıcı derler; sadece Blueprint projesi kullanıcıları için prebuilt binary farklı paketleme akışı gerektirir.

## Sık hatalar

- Tek projeye özel her kodu plugin'e taşımak.
- Runtime modülüne `UnrealEd` bağımlılığı eklemek.
- Public header'da private module tipini göstermek.
- Startup'ta delegate kaydedip shutdown'da kaldırmamak.
- Plugin Content kullanıp `CanContainContent` false bırakmak.
- Engine sürüm uyumluluğunu belgelememek.
- Marketplace/Fab plugin kodunu izinsiz GitHub'a yüklemek.

## Alıştırmalar

1. Sağlık component'ini ayrı Runtime plugin'e taşıyın.
2. Runtime ve Editor modüllerini ayırıp Shipping build alın.
3. Editor doğrulama komutuna seçili Actor raporu ekleyin.
4. Plugin README'sine kurulum, API örneği, desteklenen UE sürümü, lisans ve changelog ekleyin.
5. Boş ikinci projede plugin'i kurup bağımsızlığını test edin.

## Resmî kaynaklar

- [Plugins](https://dev.epicgames.com/documentation/en-us/unreal-engine/plugins-in-unreal-engine)
- [Modules](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-modules)
- [Module properties](https://dev.epicgames.com/documentation/en-us/unreal-engine/module-properties-in-unreal-engine)
- [Editor Utility Widgets](https://dev.epicgames.com/documentation/en-us/unreal-engine/editor-utility-widgets-in-unreal-engine)

