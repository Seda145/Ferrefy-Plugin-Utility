/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "DebugUtils.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(LogXBlueprint, VeryVerbose, All);


/* Debug usage:
* Macro CUR_LOG logs a message using UE_LOG and automatically adds the caller's class name, function name and line number.
* Strings can be build with parameters using:
*
* FString	%s
* int 		%d
* float 	%f
*
*
* To declare a log category:
* The second parameter is the default (and minimum) verbosity level. Anything more verbose will not be logged.
* The third parameter is the maximum verbosity level to compile in the code.
* The "fatal" verbositiy level stops the application.
* DECLARE_LOG_CATEGORY_EXTERN(LogSomePlugin, Log, All);
* 
* To define a log category:
* DEFINE_LOG_CATEGORY(LogSomePlugin);
*
* The UFUNCTIONS are used with blueprints to provide compact logging nodes. Blueprints can not use CUR_LOG.
*
*/


UCLASS()
class UTILITYPLUGIN_API UDebugUtils : public UBlueprintFunctionLibrary {
	GENERATED_BODY()

private:

	// Compact simple print/log meant to be used with BP only. for C++ always use the CUR_LOG macro.
	static void Log(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, ELogVerbosity::Type InVerbosity = ELogVerbosity::Log);

public:

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void LogVeryVerbose(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void LogVerbose(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void Log(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void LogDisplay(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void LogWarning(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void LogError(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

	UFUNCTION(BlueprintCallable, Category = "BPFL|DebugUtils", meta = (HidePin = "Caller", DefaultToSelf = "Caller", CallableWithoutWorldContext, DevelopmentOnly, AdvancedDisplay = "InContext,InCaller,bInIsEnabled"))
		static void LogFatal(FText InText = INVTEXT("--"), FText InContext = INVTEXT("--"), const UObject* InCaller = nullptr, bool bInIsEnabled = true);

};


// Gets the class name + function name + line number as string.
#define CUR_LOG_CONTEXT (FString(__FUNCTION__) + " (" + FString::FromInt(__LINE__) + ")")
// Gets the function signature.
#define CUR_LOG_FUNCSIG (FString(__FUNCSIG__))
// Logs the message including additional context information.
#define CUR_LOG(InLogCat, InLogLevel, InFormatString , ...) UE_LOG(InLogCat, InLogLevel, TEXT("%s: %s"), *CUR_LOG_CONTEXT, *FString::Printf(TEXT(InFormatString), ##__VA_ARGS__ ) )




/**
* You can run a regex to switch between CUR_LOG and UE_LOG when desired. 
* If you run a regex over all files, make sure not to run it on this file, DebugUtils.h, for that would destroy the macro.
* 

Notepad++ regex replace a "CUR_LOG" line with a "UE_LOG":
Find:		CUR_LOG(.*?)(\".*?\")
Replace:	UE_LOG$1TEXT\($2\)

Notepad++ Regex replace a "UE_LOG" line with a "CUR_LOG":
Find:		UE_LOG(.*?)TEXT\((\".*?\")\)
Replace:	CUR_LOG$1$2


Visual Studio regex replace a "CUR_LOG" line with a "UE_LOG":
Find:		CUR_LOG(.*?)(\".*?\")
Replace:	UE_LOG$1TEXT($2)

Visual Studio Regex replace a "UE_LOG" line with a "CUR_LOG":
Find:		UE_LOG(.*?)TEXT\((\".*?\")\)
Replace:	CUR_LOG$1$2

* 
*/