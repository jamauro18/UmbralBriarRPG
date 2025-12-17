#pragma once

#include "GameplayEffectTypes.h"
#include "Engine/NetSerialization.h"

#include "UmbralAbilityTypes.generated.h"


USTRUCT(BlueprintType)
struct FUmbralGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:

	bool IsBlockedHit() const {return bIsBlockedHit;}
	bool IsCritialHit() const {return bIsCriticalHit;}

	void SetIsCriticalHit(bool bInIsCritialHit) {bIsCriticalHit = bInIsCritialHit;}
	void SetIsBlockedHit(bool bInIsBlockedHit) {bIsBlockedHit = bInIsBlockedHit;}
	

    /** Returns the actual struct used for serialization, subclasses must override this! */
	virtual UScriptStruct* GetScriptStruct() const
	{
		return StaticStruct();
	}

	/** Creates a copy of this context, used to duplicate for later modifications */
	virtual FUmbralGameplayEffectContext* Duplicate() const
	{
		FUmbralGameplayEffectContext* NewContext = new FUmbralGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			// Does a deep copy of the hit result
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}
	
	/** Custom serialization, subclasses must override this */
    virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);
	
	

protected:

	bool bIsBlockedHit = false;
	bool bIsCriticalHit = false;
	
	
	
};

template<>
struct TStructOpsTypeTraits<FUmbralGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FUmbralGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};


