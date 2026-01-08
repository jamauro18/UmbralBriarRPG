// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "BasicAttributeSet.generated.h"


#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)



USTRUCT(BlueprintType)
struct FEffectProperties
{
	GENERATED_BODY()
	FEffectProperties() {}

	FGameplayEffectContextHandle EffectContextHandle;
	
	//Source ASC, Avatar Actor, Controller, Character
	UPROPERTY()
	UAbilitySystemComponent* SourceASC = nullptr;
	
	UPROPERTY()
	AActor* SourceAvatarActor = nullptr;	
	
	UPROPERTY()
	AController* SourceController = nullptr;

	UPROPERTY()
	ACharacter* SourceCharacter = nullptr;	

	//Target ASC, Avatar Actor, Controller, Character
	UPROPERTY()
	UAbilitySystemComponent* TargetASC = nullptr;
	
	UPROPERTY()
	AActor* TargetAvatarActor = nullptr;	

	UPROPERTY()
	AController* TargetController = nullptr;

	UPROPERTY()
	ACharacter* TargetCharacter = nullptr;	
	
};
//typedef is specifc to the FGameplayAttribute() signature but TStaticFuncPtr is generic to any signature chosen.
//typedef TBaseStaticDelegateInstance<FGameplayAttribute(), FDefaultDelegateUserPolicy>::FFuncPtr FAttributeFuncPtr;
template<class T>
using TStaticFuncPtr = typename TBaseStaticDelegateInstance<T, FDefaultDelegateUserPolicy>::FFuncPtr;


/**
 * 
 */
UCLASS()
class UMBRALBRIAR_API UBasicAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UBasicAttributeSet();

	TMap<FGameplayTag, TStaticFuncPtr<FGameplayAttribute()>> TagsToAttributes;
		
	/*
	 *Vital Attributes (Health and Class Energy System)
	 
	 */
	
	//Health Attribute
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Health)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Health);	
	
	//Energy Attribute
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Energy)
	FGameplayAttributeData Energy;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Energy);
	

	/*
	 * Meta Attributes
	 */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(UBasicAttributeSet,IncomingDamage);
	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingXP;
	ATTRIBUTE_ACCESSORS(UBasicAttributeSet,IncomingXP);

	

	/*
		Primary Attributes (Strength, Agility, Intelligence,Vitality(MaxHP), Essence(Spirit), Tenacity(Physical Resist and Block), Fortitude(Magical Resist))
	*/
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Strength)
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Strength);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Agility)
	FGameplayAttributeData Agility;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Agility);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Intelligence)
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Intelligence);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Vitality)
	FGameplayAttributeData Vitality;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Vitality);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Essence)
	FGameplayAttributeData Essence;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Essence);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Tenacity)
	FGameplayAttributeData Tenacity;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Tenacity);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Fortitude)
	FGameplayAttributeData Fortitude;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Fortitude);
	
	/*
		Secondary Attributes (Armor, Armor Penetration, Block, Critical Strike, Critical Strike Damage, Critical Strike Resistance, Health Regen, Mana Regen, Magic Resistance)
	*/

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Armor)
	FGameplayAttributeData Armor;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Armor);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_ArmorPenetration)
	FGameplayAttributeData ArmorPenetration;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, ArmorPenetration);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_MagicPenetration)
	FGameplayAttributeData MagicPenetration;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, MagicPenetration);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Dodge)
	FGameplayAttributeData Block;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Dodge);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_Block)
	FGameplayAttributeData Dodge;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, Block);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_CriticalStrike)
	FGameplayAttributeData CriticalStrike;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, CriticalStrike);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_CritDamage)
	FGameplayAttributeData CritDamage;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, CritDamage);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_CritResistance)
	FGameplayAttributeData CritResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, CritResistance);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_HealthRegen)
	FGameplayAttributeData HealthRegen;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, HealthRegen);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_ManaRegen)
	FGameplayAttributeData ManaRegen;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, ManaRegen);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_MagicResistance)
	FGameplayAttributeData MagicResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, MagicResistance);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_HitChance)
	FGameplayAttributeData HitChance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, HitChance);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_MaxEnergy)
	FGameplayAttributeData MaxEnergy;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, MaxEnergy);
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing=OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, MaxHealth);

	/*
	* Resistances
	*/
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_FireResistance)
	FGameplayAttributeData FireResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, FireResistance);	
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_FrostResistance)
	FGameplayAttributeData FrostResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, FrostResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_HolyResistance)
	FGameplayAttributeData HolyResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, HolyResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_ShadowResistance)
	FGameplayAttributeData ShadowResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, ShadowResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_NatureResistance)
	FGameplayAttributeData NatureResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, NatureResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_EtherResistance)
	FGameplayAttributeData EtherResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, EtherResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_BluntResistance)
	FGameplayAttributeData BluntResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, BluntResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_PierceResistance)
	FGameplayAttributeData PierceResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, PierceResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_SlashResistance)
	FGameplayAttributeData SlashResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, SlashResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_BleedResistance)
	FGameplayAttributeData BleedResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, BleedResistance);
	UPROPERTY(BlueprintReadOnly, Category = "Resistances", ReplicatedUsing=OnRep_PoisonResistance)
	FGameplayAttributeData PoisonResistance;
	ATTRIBUTE_ACCESSORS_BASIC(UBasicAttributeSet, PoisonResistance);


	
public:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Health,OldValue);		
	}
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,MaxHealth,OldValue);		
	}
	UFUNCTION()
	void OnRep_Energy(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Energy,OldValue);		
	}
	UFUNCTION()
	void OnRep_MaxEnergy(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,MaxEnergy,OldValue);		
	}
	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Strength,OldValue);		
	}
	UFUNCTION()
	void OnRep_Agility(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Agility,OldValue);		
	}
	UFUNCTION()
	void OnRep_Intelligence(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Intelligence,OldValue);		
	}
	UFUNCTION()
	void OnRep_Vitality(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Vitality,OldValue);		
	}
	UFUNCTION()
	void OnRep_Essence(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Essence,OldValue);		
	}
	UFUNCTION()
	void OnRep_Tenacity(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Tenacity,OldValue);		
	}
	UFUNCTION()
	void OnRep_Fortitude(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Fortitude,OldValue);		
	}
	UFUNCTION()
	void OnRep_Armor(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Armor,OldValue);		
	}
	UFUNCTION()
	void OnRep_ArmorPenetration(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,ArmorPenetration,OldValue);		
	}
	UFUNCTION()
	void OnRep_MagicPenetration(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,MagicPenetration,OldValue);		
	}
	
	UFUNCTION()
	void OnRep_Block(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Block,OldValue);		
	}
	UFUNCTION()
	void OnRep_Dodge(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,Dodge,OldValue);		
	}
	UFUNCTION()
	void OnRep_CriticalStrike(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,CriticalStrike,OldValue);		
	}
	UFUNCTION()
	void OnRep_CritDamage(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,CritDamage,OldValue);		
	}
	UFUNCTION()
	void OnRep_CritResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,CritResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_HealthRegen(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,HealthRegen,OldValue);		
	}
	UFUNCTION()
	void OnRep_ManaRegen(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,ManaRegen,OldValue);		
	}
	UFUNCTION()
	void OnRep_MagicResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,MagicResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_HitChance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,HitChance,OldValue);		
	}
	/*
	* Resistances
	*/
	
	UFUNCTION()
	void OnRep_FireResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,FireResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_FrostResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,FrostResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_HolyResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,HolyResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_ShadowResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,ShadowResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_NatureResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,NatureResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_EtherResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,EtherResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_BluntResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,BluntResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_PierceResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,PierceResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_SlashResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,SlashResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_BleedResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,BleedResistance,OldValue);		
	}
	UFUNCTION()
	void OnRep_PoisonResistance(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UBasicAttributeSet,PoisonResistance,OldValue);		
	}

	
		
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

private:

	void HandleIncomingDamage(const FEffectProperties& Props);

	void HandleIncomingXP(const FEffectProperties& Props);
	void Debuff(const FEffectProperties& Props);
	
	void SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& OutEffectProperties) const;

	void ShowFloatingText(const FEffectProperties& Props, float Damage, bool bBlockedHit, bool bCriticalHit) const;

	void SendXPEvent(const FEffectProperties& Props);

	bool bTopOffHealth = false;
	bool bTopOffEnergy = false;
};
