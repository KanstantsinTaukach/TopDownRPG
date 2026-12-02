#pragma once

#include "GameplayEffectTypes.h"
#include "TDRPGAbilityTypes.generated.h"

class UGameplayEffect;

USTRUCT(BlueprintType)
struct FDamageEffectParams
{
    GENERATED_BODY()

    FDamageEffectParams() {};

    UPROPERTY()
    TObjectPtr<UObject> WorldContextObject = nullptr;

    UPROPERTY()
    TSubclassOf<UGameplayEffect> DamageGameplayEffectClass = nullptr;

    UPROPERTY()
    TObjectPtr<UAbilitySystemComponent> SourceAbilitySystemComponent;

    UPROPERTY()
    TObjectPtr<UAbilitySystemComponent> TargetAbilitySystemComponent;

    UPROPERTY()
    float BaseDamage = 0.0f;

    UPROPERTY()
    float AbilityLevel = 1.0f;

    UPROPERTY()
    FGameplayTag DamageType = FGameplayTag();

    UPROPERTY()
    float DebuffChance = 0.0f;

    UPROPERTY()
    float DebuffDamage = 0.0f;

    UPROPERTY()
    float DebuffDuration = 0.0f;

    UPROPERTY()
    float DebuffFrequency = 0.0f;

    UPROPERTY()
    float DeathImpulseMagnitude = 0.0f;

    UPROPERTY()
    FVector DeathImpulse = FVector::ZeroVector;
};

USTRUCT(BlueprintType)
struct FTDRPGGameplayEffectContext : public FGameplayEffectContext
{
    GENERATED_BODY()

public:
    /** Returns the actual struct used for serialization, subclasses must override this! */
    virtual UScriptStruct* GetScriptStruct() const override { return FGameplayEffectContext::StaticStruct(); }

    /** Creates a copy of this context, used to duplicate for later modifications */
    virtual FTDRPGGameplayEffectContext* Duplicate() const
    {
        FTDRPGGameplayEffectContext* NewContext = new FTDRPGGameplayEffectContext();
        *NewContext = *this;
        if (GetHitResult())
        {
            // Does a deep copy of the hit result
            NewContext->AddHitResult(*GetHitResult(), true);
        }
        return NewContext;
    }

    /** Custom serialization, subclasses must override this */
    virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess) override;

    bool IsCriticalHit() const { return bIsCriticalHit; }
    bool IsBlockedHit() const { return bIsBlockedHit; }
    bool IsSuccessfulDebuff() const { return bIsSuccessfulDebuff; }
    float GetDebuffDamage() const { return DebuffDamage; }
    float GetDebuffDuration() const { return DebuffDuration; }
    float GetDebuffFrequency() const { return DebuffFrequency; }
    TSharedPtr<FGameplayTag> GetDamageType() const { return DamageType; }
    FVector GetDeathImpulse() const { return DeathImpulse; }

    void SetIsCriticalHit(bool bInIsCriticalHit) { bIsCriticalHit = bInIsCriticalHit; }
    void SetIsBlockedHit(bool bInIsBlockedHit) { bIsBlockedHit = bInIsBlockedHit; }
    void SetIsSuccessfulDebuff(bool bInIsSuccessfulDebuff) { bIsSuccessfulDebuff = bInIsSuccessfulDebuff; }
    void SetDebuffDamage(float InDamage) { DebuffDamage = InDamage; };
    void SetDebuffDuration(float InDebuffDuration) { DebuffDuration = InDebuffDuration; };
    void SetDebuffFrequency(float InFrequency) { DebuffFrequency = InFrequency; };
    void SetDamageType(TSharedPtr<FGameplayTag> InDamageType) { DamageType = InDamageType; };
    void SetDeathImpulse(const FVector& InImpulse) { DeathImpulse = InImpulse; };

protected:
    UPROPERTY() bool bIsBlockedHit = false;

    UPROPERTY()
    bool bIsCriticalHit = false;

    UPROPERTY()
    bool bIsSuccessfulDebuff = false;

    UPROPERTY()
    float DebuffDamage = 0.0f;

    UPROPERTY()
    float DebuffDuration = 0.0f;

    UPROPERTY()
    float DebuffFrequency = 0.0f;

    TSharedPtr<FGameplayTag> DamageType;

    UPROPERTY()
    FVector DeathImpulse = FVector::ZeroVector;
};

template <> struct TStructOpsTypeTraits<FTDRPGGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FGameplayEffectContext>
{
    enum
    {
        WithNetSerializer = true,
        WithCopy = true
    };
};