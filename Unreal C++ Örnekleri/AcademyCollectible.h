#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AcademyCollectible.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class YOURPROJECT_API AAcademyCollectible : public AActor
{
    GENERATED_BODY()

public:
    AAcademyCollectible();

    UFUNCTION(BlueprintPure, Category="Collectible")
    int32 GetScoreValue() const { return ScoreValue; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<USphereComponent> Trigger;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Collectible", meta=(ClampMin="1"))
    int32 ScoreValue{10};

    UFUNCTION()
    void HandleBeginOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComponent,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION(BlueprintImplementableEvent, Category="Collectible")
    void BeforeCollected(AActor* Collector);
};
