
#include "GameplayEffectTypes.h"
#include "UmbralAbilityTypes.generated.h"


USTRUCT(BlueprintType)
struct FUmbralGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:

    /** Returns the actual struct used for serialization, subclasses must override this! */
	virtual UScriptStruct* GetScriptStruct() const
	{
		return FGameplayEffectContext::StaticStruct();
	}
	
	/** Custom serialization, subclasses must override this */
    UE_API virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);
	

protected:

	
	
};


