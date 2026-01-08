// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicAttributeSet.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "UmbralAbilityTypes.h"
#include "UmbralBriarPlayerController.h"
#include "UmbralEnemyUdemy.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "UmbralGameplayTags.h"
#include "UmbralLogChannels.h"
#include "Character/UdemyUmbralEnemy.h"
#include "GameplayAbilitySystem/UmbralAbilitySystemLibrary.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "Interaction/CombatInterface.h"
#include "Interaction/PlayerInterface.h"

UBasicAttributeSet::UBasicAttributeSet()
{
	const FUmbralGameplayTags& GameplayTags = FUmbralGameplayTags::Get();

	//Primary Attributes
	
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Strength, GetStrengthAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Vitality, GetVitalityAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Agility, GetAgilityAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Intelligence, GetIntelligenceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Essence, GetEssenceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Tenacity, GetTenacityAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Primary_Fortitude, GetFortitudeAttribute);
	
	//Secondary Attributes
	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_Armor, GetArmorAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_MagicResistance, GetMagicResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_Block, GetBlockAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_CritResistance, GetCritResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_Dodge, GetDodgeAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_HealthRegen, GetHealthRegenAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_ManaRegen, GetManaRegenAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_Crit, GetCriticalStrikeAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_CritDmg, GetCritDamageAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_HitChance, GetHitChanceAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_ArmorPen, GetArmorPenetrationAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_MagicPen, GetMagicPenetrationAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_MaxHealth, GetMaxHealthAttribute);	
	TagsToAttributes.Add(GameplayTags.Attributes_Secondary_MaxMana, GetMaxEnergyAttribute);

	//Resistance Attributes
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Magic_Fire,GetFireResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Magic_Frost,GetFrostResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Magic_Holy,GetHolyResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Magic_Shadow,GetShadowResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Magic_Nature,GetNatureResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Magic_Ether,GetEtherResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Physical_Blunt,GetBluntResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Physical_Pierce,GetPierceResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Physical_Slash,GetSlashResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Physical_Bleed,GetBleedResistanceAttribute);
	TagsToAttributes.Add(GameplayTags.Attributes_Resistance_Physical_Poison,GetPoisonResistanceAttribute);
}

void UBasicAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	//Vital Attributes
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Health, COND_None, REPNOTIFY_Always);	
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Energy, COND_None, REPNOTIFY_Always);
	
	//Primary Attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Agility, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Vitality, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Essence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Tenacity, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Fortitude, COND_None, REPNOTIFY_Always);

	//Secondary Attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Armor, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, ArmorPenetration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, MagicPenetration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Block, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, Dodge, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, CriticalStrike, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, CritDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, CritResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, HealthRegen, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, ManaRegen, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, MagicResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, HitChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, MaxEnergy, COND_None, REPNOTIFY_Always);

	//Resistances
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, FireResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, FrostResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, HolyResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, ShadowResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, NatureResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, EtherResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, BluntResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, PierceResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, SlashResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, BleedResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBasicAttributeSet, PoisonResistance, COND_None, REPNOTIFY_Always);
	
}

void UBasicAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}else if (Attribute == GetEnergyAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxEnergy());
	}
}

void UBasicAttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& Data,FEffectProperties& Props) const
{
	//Source = Causer of the Effect, Target = Target of the effect (Owner of this AttributeSet)
	Props.EffectContextHandle = Data.EffectSpec.GetContext();
	Props.SourceASC = Props.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	
	if (IsValid(Props.SourceASC) && Props.SourceASC->AbilityActorInfo.IsValid() && Props.SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.SourceAvatarActor = Props.SourceASC->AbilityActorInfo->AvatarActor.Get();
		Props.SourceController = Props.SourceASC->AbilityActorInfo->PlayerController.Get();
		if (Props.SourceController == nullptr && Props.SourceAvatarActor != nullptr)
		{
			if (const APawn* Pawn = Cast<APawn>(Props.SourceAvatarActor))
			{
				Props.SourceController=Pawn->GetController();			
			}			
		}
		if (Props.SourceController != nullptr)
		{
			Props.SourceCharacter = Cast<ACharacter>(Props.SourceController->GetPawn());
			 			
		}
	}
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		Props.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		Props.TargetCharacter = Cast<ACharacter>(Props.TargetAvatarActor);
		Props.TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Props.TargetAvatarActor);		
	}
}

void UBasicAttributeSet::HandleIncomingDamage(const FEffectProperties& Props)
{
	const float LocalIncomingDamage = GetIncomingDamage();
	SetIncomingDamage(0);
	if (LocalIncomingDamage > 0)
	{
		const float NewHealth = GetHealth() - LocalIncomingDamage;
		SetHealth(FMath::Clamp(NewHealth, 0.0f, GetMaxHealth()));
			
		const bool bFatal = NewHealth <= 0.f;
		if (bFatal)
		{				
			FGameplayTagContainer DeathTagContainer;
			DeathTagContainer.AddTag(FUmbralGameplayTags::Get().Effects_Death);
			Props.TargetASC->TryActivateAbilitiesByTag(DeathTagContainer);

			ICombatInterface*CombatInterface = Cast<ICombatInterface>(Props.TargetAvatarActor);
			if (CombatInterface)
			{
				//CombatInterface->Die();
			}
			SendXPEvent(Props);
				
		}
		else
		{
			if (AUdemyUmbralEnemy* EnemyCharacter = Cast<AUdemyUmbralEnemy>(Props.TargetAvatarActor))
			{
				if (!EnemyCharacter->bBoss)
				{
					FGameplayTagContainer TagContainer;
					TagContainer.AddTag(FUmbralGameplayTags::Get().Effects_HitReact);
					Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);
				}
				else
				{						
					FGameplayTagContainer TagContainer;
					TagContainer.AddTag(FUmbralGameplayTags::Get().Effects_TakeDamage);
					Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);						
				}
			}				
			else
			{
				FGameplayTagContainer TagContainer;
				TagContainer.AddTag(FUmbralGameplayTags::Get().Effects_HitReact);
				Props.TargetASC->TryActivateAbilitiesByTag(TagContainer);
			}
								
		}

			
		const bool bBlock = UUmbralAbilitySystemLibrary::IsBlockedHit(Props.EffectContextHandle);
		const bool bCrit = UUmbralAbilitySystemLibrary::IsCriticalHit(Props.EffectContextHandle);
			
		ShowFloatingText(Props,LocalIncomingDamage,bBlock,bCrit);
		if (UUmbralAbilitySystemLibrary::IsSuccessfulDebuff(Props.EffectContextHandle))
		{
				Debuff(Props);
		}
	}

	
}

void UBasicAttributeSet::Debuff(const FEffectProperties& Props)
{
	const FUmbralGameplayTags GameplayTags = FUmbralGameplayTags::Get();
	FGameplayEffectContextHandle EffectContext = Props.SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(Props.SourceAvatarActor);
	const FGameplayTag DamageType = UUmbralAbilitySystemLibrary::GetDamageType(Props.EffectContextHandle);
	const float DebuffDamage = UUmbralAbilitySystemLibrary::GetDebuffDamage(Props.EffectContextHandle);
	const float DebuffDuration = UUmbralAbilitySystemLibrary::GetDebuffDuration(Props.EffectContextHandle);
	const float DebuffFrequency = UUmbralAbilitySystemLibrary::GetDebuffFrequency(Props.EffectContextHandle);
	//Create a Gameplay Effect dynamically
	FString DebuffName = FString::Printf(TEXT("DynamicDebuff_%s"),*DamageType.ToString());
	UGameplayEffect* Effect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(DebuffName));

	Effect->DurationPolicy = EGameplayEffectDurationType::HasDuration;
	Effect->DurationMagnitude = FScalableFloat(DebuffDuration);
	Effect->Period = DebuffFrequency;

	//Effect->InheritableOwnedTagsContainer.AddTag(GameplayTags.DamageTypesToDebuffs[DamageType]);
	FInheritedTagContainer TagContainer = FInheritedTagContainer();
	UTargetTagsGameplayEffectComponent& Component = Effect->FindOrAddComponent<UTargetTagsGameplayEffectComponent>();
	TagContainer.Added.AddTag(GameplayTags.DamageTypesToDebuffs[DamageType]);
	Component.SetAndApplyTargetTagChanges(TagContainer);
	
	Effect->StackingType = EGameplayEffectStackingType::AggregateBySource;
	Effect->StackLimitCount = 1;

	const int32 Index = Effect->Modifiers.Num();
	Effect->Modifiers.Add(FGameplayModifierInfo());
	FGameplayModifierInfo& ModifierInfo = Effect->Modifiers[Index];
	ModifierInfo.ModifierMagnitude = FScalableFloat(DebuffDamage);
	ModifierInfo.ModifierOp = EGameplayModOp::Additive;
	ModifierInfo.Attribute = UBasicAttributeSet::GetIncomingDamageAttribute();

	
	if (FGameplayEffectSpec* MutableSpec = new FGameplayEffectSpec(Effect, EffectContext, 1.f))
	{
		FUmbralGameplayEffectContext* UmbralContext = static_cast<FUmbralGameplayEffectContext*>(MutableSpec->GetContext().Get());
		TSharedPtr<FGameplayTag> DebuffDamageType = MakeShareable(new FGameplayTag(DamageType));
		UmbralContext->SetDamageType(DebuffDamageType);

		Props.TargetASC->ApplyGameplayEffectSpecToSelf(*MutableSpec);
	}
	
	
}

void UBasicAttributeSet::HandleIncomingXP(const FEffectProperties& Props)
{
	const float LocalIncomingXP = GetIncomingXP();
	SetIncomingXP(0.f);
	//TODO:: Check if we should level up
	//Source Character is the owner, since GA_ListenForEvents applies GE_EventBasedEffect, adding to Incoming XP
	if (Props.SourceCharacter->Implements<UPlayerInterface>() && Props.SourceCharacter->Implements<UCombatInterface>())
	{
		int32 CurrentLevel = ICombatInterface::Execute_GetPlayerLevel(Props.SourceCharacter);
		const int32 CurrentXP = IPlayerInterface::Execute_GetXP(Props.SourceCharacter);
		const int32 NewLevel = IPlayerInterface::Execute_FindLevelForXP(Props.SourceCharacter, CurrentXP+LocalIncomingXP);
		const int32 NumLevelUps = NewLevel - CurrentLevel;
		if (NumLevelUps > 0)
		{
			int32 AttributePointsAward = 0;
			int32 SpellPointsAward = 0;
			for (int32 i = 0; i < NumLevelUps; i++)
			{	CurrentLevel++;
				AttributePointsAward += IPlayerInterface::Execute_GetAttributePointsAward(Props.SourceCharacter, CurrentLevel);
				SpellPointsAward += IPlayerInterface::Execute_GetSpellPointsAward(Props.SourceCharacter, CurrentLevel);					
			}			
			//const int32 AttributePointsAward = IPlayerInterface::Execute_GetAttributePointsAward(Props.SourceCharacter, NewLevel);
			//const int32 SpellPointsAward = IPlayerInterface::Execute_GetSpellPointsAward(Props.SourceCharacter, NewLevel);
			IPlayerInterface::Execute_AddToPlayerLevel(Props.SourceCharacter,NumLevelUps);
			IPlayerInterface::Execute_AddToAttributePoints(Props.SourceCharacter, AttributePointsAward);
			IPlayerInterface::Execute_AddToSpellPoints(Props.SourceCharacter, SpellPointsAward);
			bTopOffHealth=true;
			bTopOffEnergy=true;							
				
			IPlayerInterface::Execute_LevelUp(Props.SourceCharacter);
		}
		IPlayerInterface::Execute_AddToXP(Props.SourceCharacter, LocalIncomingXP);
	}

	
}



void UBasicAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	FEffectProperties Props;
	SetEffectProperties(Data, Props);


	if (Props.TargetAvatarActor->Implements<UCombatInterface>() && ICombatInterface::Execute_IsDead(Props.TargetAvatarActor)) return;
	
	//Clamp Attributes
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{		
		//Clamp Health
		SetHealth(GetHealth());
		
	}
	if (Data.EvaluatedData.Attribute == GetEnergyAttribute())
	{
		//Clamp Energy
		SetEnergy(GetEnergy());
	}
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		HandleIncomingDamage(Props);	
	}
	if (Data.EvaluatedData.Attribute == GetIncomingXPAttribute())
	{
		HandleIncomingXP(Props);
	}
	
}

void UBasicAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (Attribute == GetMaxHealthAttribute() && bTopOffHealth)
	{
		SetHealth(GetMaxHealth());
		bTopOffHealth=false;
	}
	if (Attribute == GetMaxEnergyAttribute() && bTopOffEnergy)
	{
		SetEnergy(GetMaxEnergy());
		bTopOffEnergy=false;
	}
	
}



void UBasicAttributeSet::SendXPEvent(const FEffectProperties& Props)
{
	if (Props.TargetCharacter->Implements<UCombatInterface>())
	{
		const int32 TargetLevel = ICombatInterface::Execute_GetPlayerLevel(Props.TargetCharacter);
		const ECharacterClass TargetClass = ICombatInterface::Execute_GetCharacterClass(Props.TargetCharacter);
		const int32 XPReward = UUmbralAbilitySystemLibrary::GetXPRewardForClassAndLevel(Props.TargetCharacter,TargetClass,TargetLevel);

		const FUmbralGameplayTags& GameplayTags = FUmbralGameplayTags::Get();
		FGameplayEventData Payload;
		Payload.EventTag = GameplayTags.Attributes_Meta_IncomingXP;
		Payload.EventMagnitude = XPReward;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Props.SourceCharacter,GameplayTags.Attributes_Meta_IncomingXP, Payload);	
	}
}

void UBasicAttributeSet::ShowFloatingText(const FEffectProperties& Props, float Damage,bool bBlockedHit, bool bCriticalHit) const
{
	if (Props.SourceCharacter != Props.TargetCharacter)
	{
		if (AUmbralBriarPlayerController* PC = Cast<AUmbralBriarPlayerController>(Props.SourceCharacter->Controller))
		{
			PC->ShowDamageNumber(Damage, Props.TargetCharacter, bBlockedHit,bCriticalHit);
			return;
		}
		if (AUmbralBriarPlayerController* PC = Cast<AUmbralBriarPlayerController>(Props.TargetCharacter->Controller))
		{
			PC->ShowDamageNumber(Damage, Props.TargetCharacter, bBlockedHit,bCriticalHit);				
		}
		
	}
}





