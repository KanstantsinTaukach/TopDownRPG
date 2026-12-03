// Copyright K.Taukach

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystem/Data/CharacterClassInfo.h"
#include "Interaction/TDRPGCombatInterface.h"
#include "GameFramework/Character.h"
#include "TDRPGCharacterBase.generated.h"

class UDebuffNiagaraComponent;
class UNiagaraSystem;
class UGameplayAbility;
class UGameplayEffect;
class UAbilitySystemComponent;
class UAttributeSet;
class UAnimMontage;

UCLASS()
class TOPDOWNRPG_API ATDRPGCharacterBase : public ACharacter, public IAbilitySystemInterface, public ITDRPGCombatInterface
{
    GENERATED_BODY()

public:
    ATDRPGCharacterBase();

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return AbilitySystemComponent; };
    UAttributeSet* GetAttributeSet() const { return AttributeSet; };

    /** Combat Interface */

    virtual UAnimMontage* GetHitReactMontage_Implementation() const override { return HitReactMontage; };
    virtual TArray<FTaggedMontage> GetAttackMontages_Implementation() const override { return AttackMontages; };

    virtual UNiagaraSystem* GetBloodEffect_Implementation() override { return BloodEffect; };

    virtual int32 GetMinionCount_Implementation() const override { return MinionCount; };
    virtual void AddMinionCount_Implementation(int32 Amount) override { MinionCount += Amount; };

    virtual ECharacterClass GetCharacterClass_Implementation() { return CharacterClass; };

    virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& SocketTag) const override;

    virtual void Die(const FVector& DeathImpulse) override;
    virtual bool IsDead_Implementation() const override;

    virtual AActor* GetAvatar_Implementation() override;

    virtual FTaggedMontage GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag) override;

    virtual FOnASCRegistered& GetOnASCRegisteredDelegate() override;

    virtual FOnDeath& GetOnDeathDelegate() override;
    /** end Combat Interface */

    FOnASCRegistered OnASCRegistered;
    FOnDeath OnDeath;

    UFUNCTION(NetMulticast, Reliable) virtual void MulticastHandleDeath(const FVector& DeathImpulse);

protected:
    virtual void BeginPlay() override;

    virtual void InitAbilityActorInfo();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CharacterClassDefaults")
    ECharacterClass CharacterClass = ECharacterClass::Warrior;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    TObjectPtr<USkeletalMeshComponent> WeaponSkeletalMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UDebuffNiagaraComponent> BurnDebuffComponent;

    UPROPERTY(EditAnywhere, Category = "Combat")
    FName WeaponTipSocketName;

    UPROPERTY(EditAnywhere, Category = "Combat")
    FName LeftHandSocketName;

    UPROPERTY(EditAnywhere, Category = "Combat")
    FName RightHandSocketName;

    UPROPERTY(EditAnywhere, Category = "Combat")
    FName TailSocketName;

    UPROPERTY(EditAnywhere, Category = "Combat")
    TArray<FTaggedMontage> AttackMontages;

    UPROPERTY()
    TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

    UPROPERTY()
    TObjectPtr<UAttributeSet> AttributeSet;

    UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
    TSubclassOf<UGameplayEffect> DefaultPrimaryAttributes;

    UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
    TSubclassOf<UGameplayEffect> DefaultSecondaryAttributes;

    UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Attributes")
    TSubclassOf<UGameplayEffect> DefaultVitalAttributes;

    void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const;

    virtual void InitializeDefaultAttributes() const;

    void AddCharacterAbilities();

    /* Dissolve Effects */

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TObjectPtr<UMaterialInstance> MeshDissolveMaterialInstance;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TObjectPtr<UMaterialInstance> WeaponDissolveMaterialInstance;

    void Dissolve();

    UFUNCTION(BlueprintImplementableEvent)
    void StartMeshDissolveTimeline(UMaterialInstanceDynamic* MaterialInstanceDynamic);

    UFUNCTION(BlueprintImplementableEvent)
    void StartWeaponDissolveTimeline(UMaterialInstanceDynamic* MaterialInstanceDynamic);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    TObjectPtr<UNiagaraSystem> BloodEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    USoundBase* DeathSound;

    /* Minions */

    int32 MinionCount = 0;

private:
    UPROPERTY(EditAnywhere, Category = "Abilities") TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

    UPROPERTY(EditAnywhere, Category = "Abilities")
    TArray<TSubclassOf<UGameplayAbility>> StartupPassiveAbilities;

    UPROPERTY(EditAnywhere, Category = "Combat")
    TObjectPtr<UAnimMontage> HitReactMontage;

    bool bDead = false;
};
