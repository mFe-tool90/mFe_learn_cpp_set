#include "AcademyGameState.h"

#include "Net/UnrealNetwork.h"

void AAcademyGameState::AddScore(int32 Amount)
{
    if (!HasAuthority() || Amount <= 0)
    {
        return;
    }

    Score += Amount;
    OnScoreChanged.Broadcast(Score);
}

void AAcademyGameState::OnRep_Score()
{
    OnScoreChanged.Broadcast(Score);
}

void AAcademyGameState::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AAcademyGameState, Score);
}

