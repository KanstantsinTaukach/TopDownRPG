// Copyright K.Taukach

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TDRPGAbilitySystemLibrary.generated.h"

class UAbilitySystemComponent;
class UAttributeWidgetController;
class UOverlayWidgetController;
class USpellMenuWidgetController;

struct FGameplayEffectContextHandle;
struct FWidgetControllerParams;
struct FDamageEffectParams;

UCLASS()
class TOPDOWNRPG_API UTDRPGAbilitySystemLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
    static bool MakeWidgetControllerParams(const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, ATDRPGHUD*& OutTDRPGHUD);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
    static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
    static UAttributeWidgetController* GetAttributeWidgetController(const UObject* WorldContextObject);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|WidgetController", meta = (DefaultToSelf = "WorldContextObject"))
    static USpellMenuWidgetController* GetSpellMenuWidgetController(const UObject* WorldContextObject);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|CharacterClassDefaults")
    static void InitializeDefaultAttributes(
        const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|CharacterClassDefaults")
    static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ECharacterClass CharacterClass);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|CharacterClassDefaults")
    static UCharacterClassInfo* GetCharacterClassInfo(const UObject* WorldContextObject);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|AbilityInfo")
    static UAbilityInfo* GetAbilityInfo(const UObject* WorldContextObject);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static bool IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static bool IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static bool IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static float GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static float GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static float GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static FGameplayTag GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static FVector GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static FVector GetKnockbackForce(const FGameplayEffectContextHandle& EffectContextHandle);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetIsSuccessfulDebuff(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsSuccessfulDebuff);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetDebuffDamage(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDamage);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetDebuffDuration(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InDebuffDuration);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetDebuffFrequency(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, float InFrequency);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetDamageType(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FGameplayTag& InDamageType);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetDeathImpulse(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InImpulse);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayEffects")
    static void SetKnockbackForce(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, const FVector& InForce);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|GameplayMechanics")
    static void GetLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors,
        const TArray<AActor*>& ActorsToIgnore, float Radius, const FVector& SphereOrigin);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayMechanics")
    static bool IsNotFriend(AActor* FirstActor, AActor* SecondActor);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|XP")
    static int32 GetXPRewardForClassAndLevel(const UObject* WorldContextObject, ECharacterClass CharacterClass, int32 CharacterLevel);

    UFUNCTION(BlueprintCallable, Category = "TDRPGAbilitySystemLibrary|DamageEffect")
    static FGameplayEffectContextHandle ApplyDamageEffect(const FDamageEffectParams& DamageEffectParams);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayMechanics")
    static TArray<FRotator> EvenlySpacedRotators(const FVector& Forward, const FVector& Axis, float Spread, int32 NumRotators);

    UFUNCTION(BlueprintPure, Category = "TDRPGAbilitySystemLibrary|GameplayMechanics")
    static TArray<FVector> EvenlyRotatedVectors(const FVector& Forward, const FVector& Axis, float Spread, int32 NumVectors);
};
