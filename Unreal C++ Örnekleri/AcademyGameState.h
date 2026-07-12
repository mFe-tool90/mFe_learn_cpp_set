#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "AcademyGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnAcademyScoreChanged,
    int32, NewScore);

UCLASS()
class YOURPROJECT_API AAcademyGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Score")
    void AddScore(int32 Amount);

    UFUNCTION(BlueprintPure, Category="Score")
    int32 GetScore() const { return Score; }

    UPROPERTY(BlueprintAssignable, Category="Score")
    FOnAcademyScoreChanged OnScoreChanged;

protected:
    UPROPERTY(ReplicatedUsing=OnRep_Score, BlueprintReadOnly, Category="Score")
    int32 Score{};

    UFUNCTION()
    void OnRep_Score();

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

