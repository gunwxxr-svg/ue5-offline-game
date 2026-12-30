#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OfflineArenaGameMode.generated.h"

UCLASS()
class OFFLINEARENA_API AOfflineArenaGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AOfflineArenaGameMode();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Arena")
    void SpawnEnemyWave(int32 Count);

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Arena")
    TArray<FVector> EnemySpawnPoints;

    UPROPERTY(EditDefaultsOnly, Category = "Arena")
    int32 InitialEnemyCount = 8;

private:
    void LoadManifestConfig();
};
