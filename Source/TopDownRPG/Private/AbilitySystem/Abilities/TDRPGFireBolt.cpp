// Copyright K.Taukach

#include "AbilitySystem/Abilities/TDRPGFireBolt.h"
#include "Kismet/KismetSystemLibrary.h"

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
    const FVector LeftOfSpread = Forward.RotateAngleAxis(-ProjectileSpread / 2.0f, FVector::UpVector);
    const FVector RightOfSpread = Forward.RotateAngleAxis(ProjectileSpread / 2.0f, FVector::UpVector);

    // NumProjectiles = FMath::Min(MaxNumberOfProjectiles, GetAbilityLevel());

    if (NumProjectiles > 1)
    {
        const float DeltaSpread = ProjectileSpread / (NumProjectiles - 1);
        for (int32 i = 0; i < NumProjectiles; ++i)
        {
            const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, FVector::UpVector);
            const FVector Start = SocketLocation + FVector(0.0, 0.0, 5.0);

            UKismetSystemLibrary::DrawDebugArrow(
                GetAvatarActorFromActorInfo(), Start, Start + Direction * 100.0f, 3.0f, FLinearColor::White, 100.0f, 5.0f);
        }
    }
    else
    {
        const FVector Start = SocketLocation + FVector(0.0, 0.0, 5.0);

        UKismetSystemLibrary::DrawDebugArrow(GetAvatarActorFromActorInfo(), Start, Start + Forward * 100.0f, 3.0f, FLinearColor::White, 100.0f, 5.0f);
    }

    UKismetSystemLibrary::DrawDebugArrow(
        GetAvatarActorFromActorInfo(), SocketLocation, SocketLocation + Forward * 100.0f, 3.0f, FLinearColor::Red, 100.0f, 5.0f);

    UKismetSystemLibrary::DrawDebugArrow(
        GetAvatarActorFromActorInfo(), SocketLocation, SocketLocation + LeftOfSpread * 100.0f, 3.0f, FLinearColor::Green, 100.0f, 5.0f);
    UKismetSystemLibrary::DrawDebugArrow(
        GetAvatarActorFromActorInfo(), SocketLocation, SocketLocation + RightOfSpread * 100.0f, 3.0f, FLinearColor::Gray, 100.0f, 5.0f);
}