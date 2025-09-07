/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#include "DebugUtils.h"
#include "Engine/Engine.h"


DEFINE_LOG_CATEGORY(LogXBlueprint);


void UDebugUtils::Log(FText InText, FText InContext, const UObject* InCaller, ELogVerbosity::Type InVerbosity) {
#if !(UE_BUILD_SHIPPING || UE_BUILD_TEST) 
	// Do not Print in Shipping or Test.

	// Build the log message

	FStringFormatOrderedArguments LogArguments;
	// Context
	if (!InContext.IsEmptyOrWhitespace()) {
		LogArguments.Add(TEXT("Context: " + InContext.ToString() + " | "));
	}
	else {
		LogArguments.Add(TEXT("Context: None | "));
	}
	// Caller
	if (IsValid(InCaller)) {
		LogArguments.Add(InCaller->GetName() + TEXT( " | "));
	}
	else {
		LogArguments.Add(TEXT("Unknown Caller | "));
	}
	// Log message
	LogArguments.Add(InText.ToString());
	// Combine
	const FString LogString = FString::Format(TEXT("{0}{1}{2}"), LogArguments);

	// Log the message

	switch (InVerbosity) {
	case (ELogVerbosity::VeryVerbose):
		UE_LOG(LogXBlueprint, VeryVerbose, TEXT("%s"), *LogString);
		break;
	case (ELogVerbosity::Verbose):
		UE_LOG(LogXBlueprint, Verbose, TEXT("%s"), *LogString);
		break;
	case (ELogVerbosity::Log):
		UE_LOG(LogXBlueprint, Log, TEXT("%s"), *LogString);
		break;
	case (ELogVerbosity::Display):
		UE_LOG(LogXBlueprint, Display, TEXT("%s"), *LogString);
		break;
	case (ELogVerbosity::Warning):
		UE_LOG(LogXBlueprint, Warning, TEXT("%s"), *LogString);
		break;
	case (ELogVerbosity::Error):
		UE_LOG(LogXBlueprint, Error, TEXT("%s"), *LogString);
		break;
	case (ELogVerbosity::Fatal):
		UE_LOG(LogXBlueprint, Fatal, TEXT("%s"), *LogString);
		break;
	}
#endif
}

void UDebugUtils::LogVeryVerbose(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::VeryVerbose);
	}
}

void UDebugUtils::LogVerbose(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::Verbose);
	}
}

void UDebugUtils::Log(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::Log);
	}
}

void UDebugUtils::LogDisplay(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::Display);
	}
}

void UDebugUtils::LogWarning(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::Warning);
	}
}

void UDebugUtils::LogError(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::Error);
	}
}

void UDebugUtils::LogFatal(FText InText, FText InContext, const UObject* InCaller, bool bInIsEnabled) {
	if (bInIsEnabled) {
		Log(InText, InContext, InCaller, ELogVerbosity::Fatal);
	}
}
