#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

UCLASS()
class OFFLINEARENA_API AEnemyAIController : public AAIController
{
    GENERATED_BODY()

public:
    AEnemyAIController();

protected:
    virtual void OnPossess(APawn* InPawn) override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "AI")
    float SightRange = 2500.0f;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    float AttackRange = 220.0f;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    float AttackCooldown = 1.25f;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    float PatrolRadius = 1200.0f;

    float TimeSinceLastAttack = 0.0f;
    float PatrolTimer = 0.0f;

    void MoveToRandomPatrolPoint();
};
