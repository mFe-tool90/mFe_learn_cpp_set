# 06 — Unreal C++ Temelleri

## Hedef

Standart C++ ile Unreal'ın reflection, garbage collection ve build sistemini birlikte kullanmak; güvenli bir Actor Component yazmak.

## Unreal C++ neden farklı görünür?

Kod hâlâ C++'tır; ancak UnrealHeaderTool, `UCLASS`, `USTRUCT`, `UFUNCTION`, `UPROPERTY` gibi makrolardan metadata üretir. Editor görünürlüğü, serialization, Blueprint erişimi, replication ve garbage collector takibi bu sistemle bağlanır.

- `UObject`: reflection ve GC destekli temel nesne; kendi başına dünyada konumu yoktur.
- `AActor`: dünyaya spawn/yerleştirilebilen nesne.
- `UActorComponent`: Actor'a davranış ekler.
- `USceneComponent`: Transform hiyerarşisine katılır.

Unreal 5'te UObject referans üyelerinde `TObjectPtr<T>` yaygındır. Sahiplik dışı/geçici referansın yaşam süresini düşünün. Ham pointer görmek otomatik olarak hata değildir; fakat GC'nin alanı tanıması gereken durumda `UPROPERTY`/desteklenen wrapper gerekir.

## Header örneği: Sağlık component'i

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnHealthChanged, float, NewHealth, float, MaxHealth);

UCLASS(ClassGroup=(Course), meta=(BlueprintSpawnableComponent))
class KURSPROJESI_API UHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UHealthComponent();

    UFUNCTION(BlueprintCallable, Category="Health")
    void ApplyDamage(float Amount);

    UFUNCTION(BlueprintPure, Category="Health")
    float GetHealth() const { return Health; }

    UPROPERTY(BlueprintAssignable, Category="Health")
    FOnHealthChanged OnHealthChanged;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health",
              meta=(ClampMin="1.0"))
    float MaxHealth = 100.0f;

private:
    UPROPERTY(VisibleInstanceOnly, Category="Health")
    float Health = 0.0f;
};
```

## CPP örneği

```cpp
#include "HealthComponent.h"

UHealthComponent::UHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    OnHealthChanged.Broadcast(Health, MaxHealth);
}

void UHealthComponent::ApplyDamage(float Amount)
{
    if (Amount <= 0.0f || Health <= 0.0f) return;
    Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(Health, MaxHealth);
}
```

`EditDefaultsOnly`, sınıf varsayılanında ayarlanır; her level instance'ında rastgele değişmesini önler. `BlueprintReadOnly`, Blueprint'in okumasına izin verir fakat doğrudan Set etmesini engeller. Değişim `ApplyDamage` üzerinden geçer; invariant korunur.

## Derleme iş akışı

Header/makro, constructor imzası veya sınıf hiyerarşisi değişikliklerinde Editor'ü kapatıp IDE'den tam derleme en güvenli yoldur. Live Coding, function gövdesindeki küçük değişikliklerde hızlıdır; her yapısal değişiklik için güvenilmez bir sihir değildir.

`Build.cs`, modülün bağımlılıklarını tanımlar. Kullandığınız API'nin modülünü eklemezseniz include bulunsa bile link hatası alabilirsiniz. Public header'ınız başka modülün tipini açığa çıkarıyorsa public/private bağımlılık kararını bilinçli verin.

## Sık hatalar

- `.generated.h` include'unu header include listesinin sonuna koymamak.
- `Super::BeginPlay()` çağırmamak.
- Constructor'da dünyaya veya GameMode'a erişmeye çalışmak.
- Her component'te gereksiz Tick açmak.
- UObject'u `new`/`delete` ile yönetmek; uygun `NewObject`/`CreateDefaultSubobject` akışını kullanmamak.
- Editor'de değişmiş Blueprint varsayılanının C++ yeni değerini gölgelemesini anlamamak.
- Log yerine yalnız breakpoint kullanıp yaşam döngüsünü kaçırmak.

## Alıştırmalar

1. `Heal` fonksiyonu ve `OnDeath` delegate'i ekleyin.
2. `GetHealthNormalized()` ile 0–1 değer döndürün; sıfıra bölmeyi engelleyin.
3. Component'i Character ve kırılabilir kutuya ekleyip Blueprint'te dinleyin.
4. `UE_LOG` için kendi log kategorinizi tanımlayın.
5. Editor açık/kapalı derleme senaryolarını deneyip hangi değişiklikte tam derleme gerektiğini not edin.

## Resmî kaynaklar

- [Unreal C++ ile programlama](https://dev.epicgames.com/documentation/en-us/unreal-engine/programming-with-cplusplus-in-unreal-engine)
- [UObjects](https://dev.epicgames.com/documentation/en-us/unreal-engine/objects-in-unreal-engine)
- [Properties](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-uproperties)
- [Gameplay sınıfları oluşturma](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-your-production-pipeline-in-unreal-engine)

