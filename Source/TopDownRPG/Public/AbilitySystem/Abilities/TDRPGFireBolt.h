// Copyright K.Taukach

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TDRPGProjectileSpell.h"
#include "TDRPGFireBolt.generated.h"

UCLASS()
class TOPDOWNRPG_API UTDRPGFireBolt : public UTDRPGProjectileSpell
{
    GENERATED_BODY()

public:
    virtual FString GetDescription(int32 Level) override;
    virtual FString GetNextLevelDescription(int32 Level) override;

    UFUNCTION(BlueprintCallable, Category = "Projectile")
    void SpawnProjectiles(
        const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride, AActor* HomingTarget);

protected:
    UPROPERTY(EditDefaultsOnly, Category = "FireBolt")
    float ProjectileSpread = 90.0f;

    UPROPERTY(EditDefaultsOnly, Category = "FireBolt")
    int32 MaxNumberOfProjectiles = 5;
};
