#include "AcademyHealthComponent.h"

#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UAcademyHealthComponent::UAcademyHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UAcademyHealthComponent::BeginPlay()
{
    Super::BeginPlay();

    // Yetkili server başlangıç canını belirler.
    if (GetOwner() && GetOwner()->HasAuthority())
    {
        Health = MaxHealth;
    }
}

void UAcademyHealthComponent::ApplyDamage(float Amount)
{
    // Üretimde client bu fonksiyonu doğrudan yetkili sonuç için kullanmamalı.
    // Hasar hesabı server tarafında doğrulanmalıdır.
    if (!GetOwner() || !GetOwner()->HasAuthority() || Amount <= 0.0f || IsDead())
    {
        return;
    }

    const float OldHealth = Health;
    Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(Health, Health - OldHealth);
}

void UAcademyHealthComponent::OnRep_Health(float OldHealth)
{
    OnHealthChanged.Broadcast(Health, Health - OldHealth);
}

void UAcademyHealthComponent::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UAcademyHealthComponent, Health);
}

