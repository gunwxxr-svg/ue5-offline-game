#include "EnemyAIController.h"
#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Engine/DamageEvents.h"

AEnemyAIController::AEnemyAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    MoveToRandomPatrolPoint();
}

void AEnemyAIController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APawn* ControlledPawn = GetPawn();
    if (!ControlledPawn)
    {
        return;
    }

    TimeSinceLastAttack += DeltaSeconds;
    PatrolTimer += DeltaSeconds;

    ACharacter* PlayerChar = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (PlayerChar)
    {
        const float Dist = FVector::Dist(ControlledPawn->GetActorLocation(), PlayerChar->GetActorLocation());
        if (Dist <= SightRange)
        {
            MoveToActor(PlayerChar, AttackRange * 0.7f);
            if (Dist <= AttackRange && TimeSinceLastAttack >= AttackCooldown)
            {
                TimeSinceLastAttack = 0.0f;
                FDamageEvent DamageEvent;
                PlayerChar->TakeDamage(10.0f, DamageEvent, this, ControlledPawn);
            }
            return;
        }
    }

    if (PatrolTimer >= 4.0f)
    {
        PatrolTimer = 0.0f;
        MoveToRandomPatrolPoint();
    }
}

void AEnemyAIController::MoveToRandomPatrolPoint()
{
    APawn* ControlledPawn = GetPawn();
    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
    if (!ControlledPawn || !NavSys)
    {
        return;
    }

    FNavLocation RandomPt;
    if (NavSys->GetRandomReachablePointInRadius(ControlledPawn->GetActorLocation(), PatrolRadius, RandomPt))
    {
        MoveToLocation(RandomPt.Location);
    }
}
