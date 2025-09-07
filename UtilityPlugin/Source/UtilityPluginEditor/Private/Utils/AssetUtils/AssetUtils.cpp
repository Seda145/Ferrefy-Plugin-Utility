/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#include "AssetUtils.h"
#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "PropertyEditorDelegates.h"
#include "Settings/ProjectPackagingSettings.h"
#include "Engine/AssetManagerSettings.h"


void UAssetUtils::AddDirectoryToScanAndCook(const FString& InDirectory, const FName& InAssetType, const TSoftClassPtr<UObject> InAssetBaseClass) {
	UProjectPackagingSettings* PackagingSettings = GetMutableDefault<UProjectPackagingSettings>();
	check(IsValid(PackagingSettings));

	// For whatever reason the datatype required is a poorly implemented directory one, containing just a string path.
	const FDirectoryPath* PathX = PackagingSettings->DirectoriesToAlwaysCook.FindByPredicate([&InDirectory](const FDirectoryPath& PathX) { return PathX.Path == InDirectory; });
	if (PathX == nullptr) {
		FDirectoryPath NewPath = FDirectoryPath();
		NewPath.Path = InDirectory;
		PackagingSettings->DirectoriesToAlwaysCook.Add(NewPath);
	}

	UAssetManagerSettings* AssetManagerSettings = GetMutableDefault<UAssetManagerSettings>();
	check(IsValid(AssetManagerSettings));
	check(!InAssetBaseClass.IsNull());

	/*
	* The following error appears when managing assets in the asset manager which don't implement GetPrimaryAssetID, which is oddly.... the datatable and string table.
	* [UE5.1.1] LogAssetManager: Error: Registered PrimaryAssetId DataTable:DT_XXXX for asset /SomePlugin/DT_XXXX.XXXX does not match object’s real id of ! This will not load properly at runtime!
	* Setting the bShouldManagerDetermineTypeAndName to true works around this.
	*/
	AssetManagerSettings->bShouldManagerDetermineTypeAndName = true;

	/**
	* Note that there can only be one entry in the array per type, so merge the rules into an existing one:
	* LogAssetManager: Error: Found multiple "StringTable" Primary Asset Type entries in "Primary Asset Types To Scan" config. Only a single entry per type is supported.
	*/

	FPrimaryAssetTypeInfo* ExistingInfo = AssetManagerSettings->PrimaryAssetTypesToScan.FindByPredicate([&InAssetType](const FPrimaryAssetTypeInfo& InfoX) { return InfoX.PrimaryAssetType == InAssetType; });
	if (ExistingInfo == nullptr) {
		FPrimaryAssetTypeInfo NewInfo = FPrimaryAssetTypeInfo();
		NewInfo.PrimaryAssetType = InAssetType;
		NewInfo.SetAssetBaseClass(InAssetBaseClass);
		FDirectoryPath NewDir = FDirectoryPath();
		NewDir.Path = InDirectory;
		NewInfo.GetDirectories().Add(NewDir);
		NewInfo.Rules.CookRule = EPrimaryAssetCookRule::AlwaysCook;
		AssetManagerSettings->PrimaryAssetTypesToScan.Add(NewInfo);
	}
	else {
		// See if the directory exists already and return if so.
		if (ExistingInfo->GetDirectories().ContainsByPredicate([&InDirectory](const FDirectoryPath& PathX) { return PathX.Path == InDirectory; })) {
			return;
		}

		// Let's not assume there is an existing entry with valid data, just because we can. Set the properties we need.
		//ExistingInfo->PrimaryAssetType = InAssetType; // We already know this is set.
		ExistingInfo->SetAssetBaseClass(InAssetBaseClass);
		FDirectoryPath NewDir = FDirectoryPath();
		NewDir.Path = InDirectory;
		ExistingInfo->GetDirectories().Add(NewDir);
		ExistingInfo->Rules.CookRule = EPrimaryAssetCookRule::AlwaysCook;
	}
}
