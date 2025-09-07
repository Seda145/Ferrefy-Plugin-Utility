/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#include "GeneralProjectSettingUtils.h"
#include "GeneralProjectSettings.h" 


FString UGeneralProjectSettingUtils::GetCompanyName() {
	return *GetDefault<UGeneralProjectSettings>()->CompanyName;
}

FString UGeneralProjectSettingUtils::GetCompanyDistinguishedName() {
	return *GetDefault<UGeneralProjectSettings>()->CompanyDistinguishedName;
}

FString UGeneralProjectSettingUtils::GetCopyrightNotice() {
	return *GetDefault<UGeneralProjectSettings>()->CopyrightNotice;
}

FString UGeneralProjectSettingUtils::GetHomepageURL() {
	return *GetDefault<UGeneralProjectSettings>()->Homepage;
}

FString UGeneralProjectSettingUtils::GetLicensingTerms() {
	return *GetDefault<UGeneralProjectSettings>()->LicensingTerms;
}

FString UGeneralProjectSettingUtils::GetPrivacyPolicy() {
	return *GetDefault<UGeneralProjectSettings>()->PrivacyPolicy;
}

FString UGeneralProjectSettingUtils::GetProjectName() {
	return *GetDefault<UGeneralProjectSettings>()->ProjectName;
}

FString UGeneralProjectSettingUtils::GetProjectVersion() {
	return *GetDefault<UGeneralProjectSettings>()->ProjectVersion;
}

FString UGeneralProjectSettingUtils::GetSupportContact() {
	return *GetDefault<UGeneralProjectSettings>()->SupportContact;
}