# 07 — C++ ve Blueprint'i Birlikte Kullanmak

## Hedef

C++'ı “profesyonel”, Blueprint'i “amatör” diye ayırmadan; kararlı omurga ile hızlı içerik üretimini birleştirmek.

## Sorumluluk paylaşımı

C++ için iyi adaylar: tekrar kullanılan kurallar, karmaşık veri işlemi, performans hassas döngü, API sınırı, ağ otoritesi ve test edilebilir çekirdek. Blueprint için iyi adaylar: asset atama, görsel ayar, hızlı prototip, seviye olayları, animasyon/UI akışı ve tasarımcı iterasyonu.

Yaygın desen: C++ temel sınıf davranışı ve güvenli API'yi tanımlar; Blueprint child sınıf mesh, efekt, ses, sayı ayarlarını seçer. Böylece C++ her içerik değişiminde derlenmez.

## C++ API örneği

```cpp
UCLASS(Abstract, Blueprintable)
class KURSPROJESI_API APickupBase : public AActor
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Pickup")
    bool TryCollect(AActor* Collector);

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Pickup")
    int32 ScoreValue = 1;

    UFUNCTION(BlueprintImplementableEvent, Category="Pickup")
    void PlayCollectedFeedback();

    UFUNCTION(BlueprintNativeEvent, Category="Pickup")
    bool CanBeCollectedBy(AActor* Collector) const;
};
```

`BlueprintImplementableEvent`: C++ varsayılan gövde sağlamaz; Blueprint görsel/işitsel tepkiyi uygular. `BlueprintNativeEvent`: C++ `_Implementation` ile varsayılan davranış verir, Blueprint isterse override eder.

`TryCollect` içinde kuralları doğrulayın, puanı tek yerde verin, sonra görsel olayı çağırın. Blueprint'e “Score değerini istediğin gibi Set et” yetkisi vermek yerine niyet odaklı API açın.

## Mini uygulama: Toplanabilir nesne ailesi

1. C++ `APickupBase` oluşturun; Sphere Collision ve mesh root hiyerarşisini constructor'da kurun.
2. Overlap'ta `TryCollect` çağırın, geçersiz Collector'ı reddedin.
3. `BP_Coin`, `BP_HealthPickup`, `BP_KeyPickup` Blueprint çocukları oluşturun.
4. Her child'da mesh, material, ses ve Niagara sistemini atayın.
5. `PlayCollectedFeedback` Blueprint event'inde efekti oynatın; puan/sağlık kararını C++ API üzerinden uygulayın.
6. Child Blueprint silinse bile C++ sınıfının derlenip çalışabildiğini doğrulayın.

## Veri odaklı tasarım

On farklı pickup için on child sınıf gerekmez. Değerler ve asset referansları `PrimaryDataAsset`/Data Table satırında tutulabilir. Davranış gerçekten farklıysa sınıf; yalnız veri farklıysa data asset düşünün.

Blueprint'e açılan her property bir sözleşmedir. Kategori, tooltip, ClampMin/ClampMax ve AllowPrivateAccess metadata'sını anlaşılır kullanın. Editor'de isim “x” ise ekip neyi ayarladığını bilemez.

## Sık hatalar

- Blueprint'in C++ private durumunu dolaylı biçimde bozmasına izin vermek.
- Her function'ı gerekmeden `BlueprintCallable` yapmak.
- `BlueprintImplementableEvent` içinde kritik sunucu kuralını bırakmak.
- C++ asset yollarını `ConstructorHelpers` ile her yere gömmek.
- Blueprint child'ın eski serialize edilmiş varsayılanının C++ değişikliğini gölgelemesi.
- C++ sınıfını yeniden adlandırıp Core Redirect eklemeden asset referanslarını kırmak.

## Alıştırmalar

1. Pickup türlerini enum yerine Data Asset ile tanımlayın; iki yaklaşımı karşılaştırın.
2. `CanBeCollectedBy_Implementation` varsayılanını C++'ta yazıp anahtar pickup Blueprint'inde override edin.
3. Bir property'ye tooltip ve 1–100 clamp ekleyin.
4. Kritik puan verme işini Blueprint'ten C++ API'ye taşıyıp kötüye kullanım yolunu kapatın.

## Resmî kaynaklar

- [C++ ve Blueprint'i birlikte kullanma](https://dev.epicgames.com/documentation/en-us/unreal-engine/coding-in-unreal-engine-blueprint-vs-cplusplus)
- [Blueprint'e C++ sınıf/fonksiyon açma](https://dev.epicgames.com/documentation/en-us/unreal-engine/exposing-gameplay-elements-to-blueprints-visual-scripting-in-unreal-engine)
- [Data Driven Gameplay Elements](https://dev.epicgames.com/documentation/en-us/unreal-engine/data-driven-gameplay-elements-in-unreal-engine)

