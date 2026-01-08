//
#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Data/AbilityInfo.h"
#include "UmbralAbilitySystemComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FEffectAssetTags, const FGameplayTagContainer& /*AssetTags*/);
DECLARE_MULTICAST_DELEGATE(FAbilitiesGiven);
DECLARE_DELEGATE_OneParam(FForEachAbility, const FGameplayAbilitySpec&);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FAbilityStatusChanged, const FGameplayTag&/*Ability Tag*/, const FGameplayTag& /*Status Tag*/, int32 /*Ability Level*/);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpellInfoUpdated,const FUmbralAbilityInfo&, SpellInfo);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnAbilityEquippedNative, const FGameplayTag& /* AbilityTag */, const FGameplayTag& /* OldInputTag */, const FGameplayTag& /* NewInputTag */);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilityUnequippedNative, const FGameplayTag& /* AbilityTag */);


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UMBRALBRIAR_API UUmbralAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UUmbralAbilitySystemComponent();
	
protected:
	
	TArray<FGameplayAbilitySpec> LastActivatableAbililities;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	virtual void OnRep_ActivateAbilities() override;
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;

	UFUNCTION(Client, Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle);
	
	UFUNCTION(Client, Reliable)
	void ClientUpdateAbilityStatus(const FGameplayTag& AbilityTag, const FGameplayTag& StatusTag, int32 AbilityLevel);

	
public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void AbilityActorInfoSet();

	FOnAbilityEquippedNative OnAbilityEquipped;
	FOnAbilityUnequippedNative OnAbilityUnequipped;
	UFUNCTION(Server, Reliable)
	void Server_EquipAbility(const FGameplayTag& AbilityTag, const FGameplayTag& NewInputTag);

	FEffectAssetTags EffectAssetTags;
	FAbilitiesGiven AbilitiesGivenDelegate;
	FAbilityStatusChanged OnAbilityStatusOrLevelChanged;
	
	
	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities);
	void AddCharacterPassiveAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupPassiveAbilities);
	bool bStartupAbilitiesGiven = false;
	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);

	void ForEachAbility(const FForEachAbility& Delegate);

	static FGameplayTag GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetStatusTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	FGameplayAbilitySpec* GetSpecFromAbilityTag(const FGameplayTag& AbilityTag);
	
		
	void UpgradeAttribute(const FGameplayTag& AttributeTag);	
	UFUNCTION(Server, Reliable)
	void ServerUpgradeAttribute(const FGameplayTag& AttributeTag);

	UFUNCTION(BLueprintCallable)
	void UpdateAbilityStatus(int32 Level);
	UFUNCTION(Server, Reliable)
	void ServerSpendSkillPoint(const FGameplayTag& AbilityTag);

	UFUNCTION(BlueprintCallable)
	bool GetAbilityDescriptionsFromTagAndLevel(const FGameplayTag& AbilityTag,const int32 Level, FString& OutDescription, FString& OutNextLevelDescription);

	
private:

	FGameplayAbilitySpec* GetAbilitySpecFromInputTag(const FGameplayTag& InputTag);
   void ClearAbilityInputTag(FGameplayAbilitySpec& AbilitySpec);


 
   UFUNCTION(Client, Reliable)
   void Client_BroadcastOnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& OldInputTag, const FGameplayTag& NewInputTag);
 
   UFUNCTION(Client, Reliable)
   void Client_BroadcastOnAbilityUnequipped(const FGameplayTag& AbilityTag);

	
	

	
};
