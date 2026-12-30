#include "OfflineArenaGameMode.h"
#include "OfflineArenaCharacter.h"
#include "EnemyAIController.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

AOfflineArenaGameMode::AOfflineArenaGameMode()
{
    DefaultPawnClass = AOfflineArenaCharacter::StaticClass();
}

void AOfflineArenaGameMode::BeginPlay()
{
    Super::BeginPlay();
    LoadManifestConfig();
    SpawnEnemyWave(InitialEnemyCount);
}

void AOfflineArenaGameMode::LoadManifestConfig()
{
    const FString Path = FPaths::ProjectConfigDir() / TEXT("game_manifest.json");
    FString JsonStr;
    if (!FFileHelper::LoadFileToString(JsonStr, *Path))
    {
        return;
    }

    TSharedPtr<FJsonObject> Root;
    const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonStr);
    if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
    {
        return;
    }

    if (Root->HasField(TEXT("initial_enemy_count")))
    {
        InitialEnemyCount = Root->GetIntegerField(TEXT("initial_enemy_count"));
    }

    const TArray<TSharedPtr<FJsonValue>>* Points;
    if (Root->TryGetArrayField(TEXT("enemy_spawn_points"), Points))
    {
        EnemySpawnPoints.Empty();
        for (const auto& Val : *Points)
        {
            const TSharedPtr<FJsonObject>* Obj;
            if (Val->TryGetObject(Obj))
            {
                const float X = (*Obj)->GetNumberField(TEXT("x"));
                const float Y = (*Obj)->GetNumberField(TEXT("y"));
                const float Z = (*Obj)->GetNumberField(TEXT("z"));
                EnemySpawnPoints.Add(FVector(X, Y, Z));
            }
        }
    }
}

void AOfflineArenaGameMode::SpawnEnemyWave(int32 Count)
{
    if (EnemySpawnPoints.Num() == 0)
    {
        for (int32 i = 0; i < Count; ++i)
        {
            const float Angle = (2.0f * PI * i) / FMath::Max(1, Count);
            EnemySpawnPoints.Add(FVector(FMath::Cos(Angle) * 1200.0f, FMath::Sin(Angle) * 1200.0f, 150.0f));
        }
    }

    for (int32 i = 0; i < Count; ++i)
    {
        const FVector Loc = EnemySpawnPoints[i % EnemySpawnPoints.Num()];
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        AOfflineArenaCharacter* Enemy = GetWorld()->SpawnActor<AOfflineArenaCharacter>(
            AOfflineArenaCharacter::StaticClass(), Loc, FRotator::ZeroRotator, Params);
        if (Enemy)
        {
            Enemy->bIsEnemy = true;
            Enemy->AIControllerClass = AEnemyAIController::StaticClass();
            Enemy->SpawnDefaultController();
        }
    }
}
