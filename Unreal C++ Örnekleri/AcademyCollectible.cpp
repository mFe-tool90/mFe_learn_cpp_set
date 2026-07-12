#include "AcademyCollectible.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"

AAcademyCollectible::AAcademyCollectible()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->SetSphereRadius(75.0f);
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->OnComponentBeginOverlap.AddDynamic(
        this, &AAcademyCollectible::HandleBeginOverlap);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(Trigger);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AAcademyCollectible::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComponent,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    // Skor ve yok etme yalnız yetkili server tarafından yapılır.
    if (!HasAuthority() || !IsValid(OtherActor) || !OtherActor->IsA<APawn>())
    {
        return;
    }

    BeforeCollected(OtherActor);

    // Gerçek projede GameState/PlayerState skor API'si burada çağrılır.
    Destroy();
}

