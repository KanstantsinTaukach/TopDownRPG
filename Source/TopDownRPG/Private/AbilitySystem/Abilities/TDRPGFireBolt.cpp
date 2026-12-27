// Copyright K.Taukach

#include "AbilitySystem/Abilities/TDRPGFireBolt.h"
#include "AbilitySystem/TDRPGAbilitySystemLibrary.h"
#include "Actor/TDRPGProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"

FString UTDRPGFireBolt::GetDescription(int32 Level)
{
    const float ManaCost = FMath::Abs(GetManaCost(Level));
    const float Cooldown = GetCooldown(Level);
    const int32 ScaledDamage = static_cast<int32>(Damage.GetValueAtLevel(Level));

    if (Level == 1)
    {
        return FString::Printf(TEXT("<Title>FIRE BOLT</>\n\n"

                                    "<Small>Level: </><Level>%d</>\n"
                                    "<Small>ManaCost: </><ManaCost>%.1f</>\n"
                                    "<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

                                    "<Default>Launches a bolt of fire, exploding on impact and dealing: </>"
                                    "<Damage>%d</><Default> fire damage with a chance to burn</>"),
            Level, ManaCost, Cooldown, ScaledDamage);
    }
    else
    {
        return FString::Printf(TEXT("<Title>FIRE BOLT</>\n\n"

                                    "<Small>Level: </><Level>%d</>\n"
                                    "<Small>ManaCost: </><ManaCost>%.1f</>\n"
                                    "<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

                                    "<Default>Launches %d bolts of fire, exploding on impact and dealing: </>"
                                    "<Damage>%d</><Default> fire damage with a chance to burn</>"),
            Level, ManaCost, Cooldown, FMath::Min(Level, NumProjectiles), ScaledDamage);
    }
}

FString UTDRPGFireBolt::GetNextLevelDescription(int32 Level)
{
    const float ManaCost = FMath::Abs(GetManaCost(Level));
    const float Cooldown = GetCooldown(Level);
    const int32 ScaledDamage = static_cast<int32>(Damage.GetValueAtLevel(Level));

    return FString::Printf(TEXT("<Title>NEXT LEVEL</>\n\n"

                                "<Small>Level: </><Level>%d</>\n"
                                "<Small>ManaCost: </><ManaCost>%.1f</>\n"
                                "<Small>Cooldown: </><Cooldown>%.1f</>\n\n"

                                "<Default>Launches %d bolts of fire, exploding on impact and dealing: </>"
                                "<Damage>%d</><Default> fire damage with a chance to burn</>"),
        Level, ManaCost, Cooldown, FMath::Min(Level, NumProjectiles), ScaledDamage);
}

void UTDRPGFireBolt::SpawnProjectiles(
    const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride, AActor* HomingTarget)
{
    const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
    if (!bIsServer) return;

    const FVector SocketLocation = ITDRPGCombatInterface::Execute_GetCombatSocketLocation(GetAvatarActorFromActorInfo(), SocketTag);
    FRotator Rotation = (ProjectileTargetLocation - SocketLocation).Rotation();
    if (bOverridePitch)
    {
        Rotation.Pitch = PitchOverride;
    }

    const FVector Forward = Rotation.Vector();
    const int32 EffectiveNumProjectiles = FMath::Min(NumProjectiles, GetAbilityLevel(), MaxNumberOfProjectiles);
    TArray<FRotator> Rotations =
        UTDRPGAbilitySystemLibrary::EvenlySpacedRotators(Forward, FVector::UpVector, ProjectileSpread, EffectiveNumProjectiles);

    for (const FRotator& Rot : Rotations)
    {
        FTransform SpawnTransform;
        SpawnTransform.SetLocation(SocketLocation);
        SpawnTransform.SetRotation(Rot.Quaternion());

        AActor* OwningActor = GetOwningActorFromActorInfo();

        ATDRPGProjectile* Projectile = GetWorld()->SpawnActorDeferred<ATDRPGProjectile>(
            ProjectileClass, SpawnTransform, OwningActor, Cast<APawn>(OwningActor), ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

        Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();

        if (HomingTarget->Implements<UTDRPGCombatInterface>())
        {
            Projectile->ProjectileMovementComponent->HomingTargetComponent = HomingTarget->GetRootComponent();
        }
        else
        {
            Projectile->HomingTargetSceneComponent = NewObject<USceneComponent>(USceneComponent::StaticClass());
            Projectile->HomingTargetSceneComponent->SetWorldLocation(ProjectileTargetLocation);
            Projectile->ProjectileMovementComponent->HomingTargetComponent = Projectile->HomingTargetSceneComponent;
        }
        Projectile->ProjectileMovementComponent->HomingAccelerationMagnitude = FMath::FRandRange(HomingAccelerationMin, HomingAccelerationMax);
        Projectile->ProjectileMovementComponent->bIsHomingProjectile = bLaunchHomingProjectiles;

        Projectile->FinishSpawning(SpawnTransform);
    }
}