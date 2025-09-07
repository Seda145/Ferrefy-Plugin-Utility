/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "SortingUtils.generated.h"


UCLASS()
class UTILITYPLUGIN_API USortingUtils : public UBlueprintFunctionLibrary {
	GENERATED_BODY()

public:

	template<typename T>
	static void BubbleSortTrackIndex(TArray<T>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending);

	UFUNCTION(BlueprintCallable, Category = "BPFL|SortingUtils", meta = (CallableWithoutWorldContext))
		static void BubbleSortTrackIndex_Int(UPARAM(ref) TArray<int32>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending);

	UFUNCTION(BlueprintCallable, Category = "BPFL|SortingUtils", meta = (CallableWithoutWorldContext))
		static void BubbleSortTrackIndex_Float(UPARAM(ref) TArray<float>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending);

	UFUNCTION(BlueprintCallable, Category = "BPFL|SortingUtils", meta = (CallableWithoutWorldContext))
		static void BubbleSortTrackIndex_DateTime(UPARAM(ref) TArray<FDateTime>& InElements, TArray<int32>& OutOriginalIndexes, bool bInAscending);
};