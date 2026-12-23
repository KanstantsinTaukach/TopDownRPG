// Copyright K.Taukach

#include "AbilitySystem/TDRPGAbilitySystemLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "TDRPGAbilityTypes.h"
#include "Interaction/TDRPGCombatInterface.h"
#include "Game/TDRPGGameModeBase.h"
#include "UI/HUD/TDRPGHUD.h"
#include "UI/WidgetController/TDRPGWidgetController.h"
#include "UI/WidgetController/AttributeWidgetController.h"
#include "UI/WidgetController/SpellMenuWidgetController.h"
#include "Kismet/GameplayStatics.h"
#include "Player/TDRPGPlayerState.h"

bool UTDRPGAbilitySystemLibrary::MakeWidgetControllerParams(
    const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, ATDRPGHUD*& OutTDRPGHUD)
{
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
    {
        OutTDRPGHUD = Cast<ATDRPGHUD>(PC->GetHUD());
        if (OutTDRPGHUD)
        {
            ATDRPGPlayerState* PS = PC->GetPlayerState<ATDRPGPlayerState>();
            UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
            UAttributeSet* AS = PS->GetAttributeSet();

            OutWCParams.PlayerController = PC;
            OutWCParams.PlayerState = PS;
            OutWCParams.AbilitySystemComponent = ASC;
            OutWCParams.AttributeSet = AS;
            return true;
        }
    }

    return false;
}

UOverlayWidgetController* UTDRPGAbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
    FWidgetControllerParams WCParams;
    ATDRPGHUD* TDRPGHUD = nullptr;
    if (MakeWidgetControllerParams(WorldContextObject, WCParams, TDRPGHUD))
    {
        return TDRPGHUD->GetOverlayWidgetController(WCParams);
    }

    return nullptr;
}

UAttributeWidgetController* UTDRPGAbilitySystemLibrary::GetAttributeWidgetController(const UObject* WorldContextObject)
{
    FWidgetControllerParams WCParams;
    ATDRPGHUD* TDRPGHUD = nullptr;
    if (MakeWidgetControllerParams(WorldContextObject, WCParams, TDRPGHUD))
    {
        return TDRPGHUD->GetAttributeWidgetController(WCParams);
    }

    return nullptr;
}

USpellMenuWidgetController* UTDRPGAbilitySystemLibrary::GetSpellMenuWidgetController(const UObject* WorldContextObject)
{
    FWidgetControllerParams WCParams;
    ATDRPGHUD* TDRPGHUD = nullptr;
    if (MakeWidgetControllerParams(WorldContextObject, WCParams, TDRPGHUD))
    {
        return TDRPGHUD->GetSpellMenuWidgetController(WCParams);
    }

    return nullptr;
}

void UTDRPGAbilitySystemLibrary::InitializeDefaultAttributes(
    const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC)
{
    UCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject);
    if (!CharacterClassInfo) return;

    FCharacterClassDefaultInfo ClassDefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);

    AActor* AvatarActor = ASC->GetAvatarActor();
    FGameplayEffectContextHandle EffectContextHandle = ASC->MakeEffectContext();
    EffectContextHandle.AddSourceObject(AvatarActor);

    const FGameplayEffectSpecHandle PrimaryAttributeSpecHandle =
        ASC->MakeOutgoingSpec(ClassDefaultInfo.PrimaryAttributes, Level, EffectContextHandle);
    ASC->ApplyGameplayEffectSpecToSelf(*PrimaryAttributeSpecHandle.Data.Get());

    const FGameplayEffectSpecHandle SecondaryAttributeSpecHandle =
        ASC->MakeOutgoingSpec(CharacterClassInfo->SecondaryAttributes, Level, EffectContextHandle);
    ASC->ApplyGameplayEffectSpecToSelf(*SecondaryAttributeSpecHandle.Data.Get());

    const FGameplayEffectSpecHandle VitalAttributeSpecHandle = ASC->MakeOutgoingSpec(CharacterClassInfo->VitalAttributes, Level, EffectContextHandle);
    ASC->ApplyGameplayEffectSpecToSelf(*VitalAttributeSpecHandle.Data.Get());
}

void UTDRPGAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ECharacterClass CharacterClass)
{
    UCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject);
    if (CharacterClassInfo == nullptr) return;

    for (TSubclassOf<UGameplayAbility> AbilityClass : CharacterClassInfo->CommonAbilities)
    {
        FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
        ASC->GiveAbility(AbilitySpec);
    }

    const FCharacterClassDefaultInfo& DefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
    for (TSubclassOf<UGameplayAbility> AbilityClass : DefaultInfo.StartupAbilities)
    {
        if (ASC->GetAvatarActor()->Implements<UTDRPGCombatInterface>())
        {
            FGameplayAbilitySpec AbilitySpec =
                FGameplayAbilitySpec(AbilityClass, ITDRPGCombatInterface::Execute_GetPlayerLevel(ASC->GetAvatarActor()));
            ASC->GiveAbility(AbilitySpec);
        }
    }
}

int32 UTDRPGAbilitySystemLibrary::GetXPRewardForClassAndLevel(const UObject* WorldContextObject, ECharacterClass CharacterClass, int32 CharacterLevel)
{
    const UCharacterClassInfo* CharacterClassInfo = UTDRPGAbilitySystemLibrary::GetCharacterClassInfo(WorldContextObject);
    if (CharacterClassInfo == nullptr) return 0;

    const FCharacterClassDefaultInfo& DefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
    const float XPReward = DefaultInfo.XPReward.GetValueAtLevel(CharacterLevel);

    return static_cast<int32>(XPReward);
}

UCharacterClassInfo* UTDRPGAbilitySystemLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
    const ATDRPGGameModeBase* TDRPGGameMode = Cast<ATDRPGGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
    if (TDRPGGameMode == nullptr) return nullptr;
    return TDRPGGameMode->CharacterClassInfo;
}

UAbilityInfo* UTDRPGAbilitySystemLibrary::GetAbilityInfo(const UObject* WorldContextObject)
{
    const ATDRPGGameModeBase* TDRPGGameMode = Cast<ATDRPGGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
    if (TDRPGGameMode == nullptr) return nullptr;
    return TDRPGGameMode->AbilityInfo;
}

bool UTDRPGAbilitySystemLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->IsBlockedHit();
    }
    return false;
}

bool UTDRPGAbilitySystemLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->IsCriticalHit();
    }
    return false;
}

bool UTDRPGAbilitySystemLibrary::IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->IsSuccessfulDebuff();
    }
    return false;
}

float UTDRPGAbilitySystemLibrary::GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->GetDebuffDamage();
    }
    return 0.0f;
}

float UTDRPGAbilitySystemLibrary::GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->GetDebuffDuration();
    }
    return 0.0f;
}

float UTDRPGAbilitySystemLibrary::GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->GetDebuffFrequency();
    }
    return 0.0f;
}

FGameplayTag UTDRPGAbilitySystemLibrary::GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        if (TDRPGEffectContext->GetDamageType().IsValid())
        {
            return *TDRPGEffectContext->GetDamageType();
        }
    }
    return FGameplayTag();
}

FVector UTDRPGAbilitySystemLibrary::GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->GetDeathImpulse();
    }
    return FVector::ZeroVector;
}

FVector UTDRPGAbilitySystemLibrary::GetKnockbackForce(const FGameplayEffectContextHandle& EffectContextHandle)
{
    if (const FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<const FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        return TDRPGEffectContext->GetKnockbackForce();
    }
    return FVector::ZeroVector;
}

void UTDRPGAbilitySystemLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetIsBlockedHit(bInIsBlockedHit);
    }
}

void UTDRPGAbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetIsCriticalHit(bInIsCriticalHit);
    }
}

void UTDRPGAbilitySystemLibrary::SetIsSuccessfulDebuff(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsSuccessfulDebuff)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetIsSuccessfulDebuff(bInIsSuccessfulDebuff);
    }
}

void UTDRPGAbilitySystemLibrary::SetDebuffDamage(FGameplayEffectContextHandle& EffectContextHandle, float InDamage)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetDebuffDamage(InDamage);
    }
}

void UTDRPGAbilitySystemLibrary::SetDebuffDuration(FGameplayEffectContextHandle& EffectContextHandle, float InDebuffDuration)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetDebuffDuration(InDebuffDuration);
    }
}

void UTDRPGAbilitySystemLibrary::SetDebuffFrequency(FGameplayEffectContextHandle& EffectContextHandle, float InFrequency)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetDebuffFrequency(InFrequency);
    }
}

void UTDRPGAbilitySystemLibrary::SetDamageType(FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        const TSharedPtr<FGameplayTag> DamageType = MakeShared<FGameplayTag>(InDamageType);
        TDRPGEffectContext->SetDamageType(DamageType);
    }
}

void UTDRPGAbilitySystemLibrary::SetDeathImpulse(FGameplayEffectContextHandle& EffectContextHandle, const FVector& InImpulse)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetDeathImpulse(InImpulse);
    }
}

void UTDRPGAbilitySystemLibrary::SetKnockbackForce(FGameplayEffectContextHandle& EffectContextHandle, const FVector& InForce)
{
    if (FTDRPGGameplayEffectContext* TDRPGEffectContext = static_cast<FTDRPGGameplayEffectContext*>(EffectContextHandle.Get()))
    {
        TDRPGEffectContext->SetKnockbackForce(InForce);
    }
}

void UTDRPGAbilitySystemLibrary::GetLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors,
    const TArray<AActor*>& ActorsToIgnore, float Radius, const FVector& SphereOrigin)
{
    FCollisionQueryParams SphereParams;
    SphereParams.AddIgnoredActors(ActorsToIgnore);

    if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
    {
        TArray<FOverlapResult> Overlaps;
        World->OverlapMultiByObjectType(Overlaps, SphereOrigin, FQuat::Identity,
            FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects), FCollisionShape::MakeSphere(Radius), SphereParams);

        for (FOverlapResult& Overlap : Overlaps)
        {
            if (Overlap.GetActor()->Implements<UTDRPGCombatInterface>() && !ITDRPGCombatInterface::Execute_IsDead(Overlap.GetActor()))
            {
                OutOverlappingActors.AddUnique(Overlap.GetActor());
            }
        }
    }
}

bool UTDRPGAbilitySystemLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{
    const bool bBothArePlayers = FirstActor->ActorHasTag(FName("Player")) && SecondActor->ActorHasTag(FName("Player"));
    const bool bBothAreEnemies = FirstActor->ActorHasTag(FName("Enemy")) && SecondActor->ActorHasTag(FName("Enemy"));
    const bool bFriends = bBothArePlayers || bBothAreEnemies;
    return !bFriends;
}

FGameplayEffectContextHandle UTDRPGAbilitySystemLibrary::ApplyDamageEffect(const FDamageEffectParams& DamageEffectParams)
{
    const FTDRPGGameplayTags GameplayTags = FTDRPGGameplayTags::Get();
    const AActor* SourceAvatarActor = DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor();

    FGameplayEffectContextHandle EffectContextHandle = DamageEffectParams.SourceAbilitySystemComponent->MakeEffectContext();
    EffectContextHandle.AddSourceObject(SourceAvatarActor);
    SetDeathImpulse(EffectContextHandle, DamageEffectParams.DeathImpulse);
    SetKnockbackForce(EffectContextHandle, DamageEffectParams.KnockbackForce);
    const FGameplayEffectSpecHandle SpecHandle = DamageEffectParams.SourceAbilitySystemComponent->MakeOutgoingSpec(
        DamageEffectParams.DamageGameplayEffectClass, DamageEffectParams.AbilityLevel, EffectContextHandle);

    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageEffectParams.DamageType, DamageEffectParams.BaseDamage);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Info_Chance, DamageEffectParams.DebuffChance);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Info_Damage, DamageEffectParams.DebuffDamage);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Info_Duration, DamageEffectParams.DebuffDuration);
    UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Info_Frequency, DamageEffectParams.DebuffFrequency);

    DamageEffectParams.TargetAbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
    return EffectContextHandle;
}

TArray<FRotator> UTDRPGAbilitySystemLibrary::EvenlySpacedRotators(const FVector& Forward, const FVector& Axis, float Spread, int32 NumRotators)
{
    TArray<FRotator> Rotators;

    const FVector LeftOfSpread = Forward.RotateAngleAxis(-Spread / 2.0f, Axis);
    if (NumRotators > 1)
    {
        const float DeltaSpread = Spread / (NumRotators - 1);
        for (int32 i = 0; i < NumRotators; ++i)
        {
            const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, Axis);
            Rotators.Add(Direction.Rotation());
        }
    }
    else
    {
        Rotators.Add(Forward.Rotation());
    }
    return Rotators;
}

TArray<FVector> UTDRPGAbilitySystemLibrary::EvenlyRotatedVectors(const FVector& Forward, const FVector& Axis, float Spread, int32 NumVectors)
{
    TArray<FVector> Vectors;

    const FVector LeftOfSpread = Forward.RotateAngleAxis(-Spread / 2.0f, Axis);
    if (NumVectors > 1)
    {
        const float DeltaSpread = Spread / (NumVectors - 1);
        for (int32 i = 0; i < NumVectors; ++i)
        {
            const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, Axis);
            Vectors.Add(Direction);
        }
    }
    else
    {
        Vectors.Add(Forward);
    }
    return Vectors;
}