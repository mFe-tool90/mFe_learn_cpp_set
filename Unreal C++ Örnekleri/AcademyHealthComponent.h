#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AcademyHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnAcademyHealthChanged,
    float, NewHealth,
    float, Delta);

UCLASS(ClassGroup=(Academy), meta=(BlueprintSpawnableComponent))
class YOURPROJECT_API UAcademyHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAcademyHealthComponent();

    UFUNCTION(BlueprintCallable, Category="Health")
    void ApplyDamage(float Amount);

    UFUNCTION(BlueprintPure, Category="Health")
    float GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category="Health")
    float GetMaxHealth() const { return MaxHealth; }

    UFUNCTION(BlueprintPure, Category="Health")
    bool IsDead() const { return Health <= 0.0f; }

    UPROPERTY(BlueprintAssignable, Category="Health")
    FOnAcademyHealthChanged OnHealthChanged;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health", meta=(ClampMin="1.0"))
    float MaxHealth{100.0f};

    UPROPERTY(ReplicatedUsing=OnRep_Health, VisibleInstanceOnly, BlueprintReadOnly, Category="Health")
    float Health{100.0f};

    UFUNCTION()
    void OnRep_Health(float OldHealth);

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

