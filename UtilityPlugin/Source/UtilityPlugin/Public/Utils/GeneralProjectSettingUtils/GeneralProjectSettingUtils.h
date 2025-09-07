/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "GeneralProjectSettingUtils.generated.h"


/**
* Utility to retrieve general project information from the project settings, which can otherwise not be accessed by blueprints.
*/
UCLASS()
class UTILITYPLUGIN_API UGeneralProjectSettingUtils : public UBlueprintFunctionLibrary {
	GENERATED_BODY()

private:

protected:

public:

private:

protected:

public:

	// GeneralProjectSettings

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetCompanyName();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetCompanyDistinguishedName();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetCopyrightNotice();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetHomepageURL();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetLicensingTerms();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetPrivacyPolicy();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetProjectName();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetProjectVersion();

	UFUNCTION(BlueprintCallable, Category = "BPFL|GeneralProjectSettingsUtils")
		static FString GetSupportContact();
	
};