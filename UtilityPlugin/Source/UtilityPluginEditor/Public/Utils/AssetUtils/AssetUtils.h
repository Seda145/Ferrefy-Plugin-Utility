/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Engine/EngineTypes.h"

#include "AssetUtils.generated.h"


UCLASS()
class UTILITYPLUGINEDITOR_API UAssetUtils : public UBlueprintFunctionLibrary {
	GENERATED_BODY()

public:

	/**
	* Quick and basic utility to add directories to the project settings (asset manager, packaging) in the most basic way.
	* Adding these entries is required for unreferenced assets to be loaded and packaged.
	* Entries are only added if a match is not found based on the parameters.
	* These are often datatables and string tables.
	*/
	static void AddDirectoryToScanAndCook(const FString& InDirectory, const FName& InAssetType, const TSoftClassPtr<UObject> InAssetBaseClass);

};

