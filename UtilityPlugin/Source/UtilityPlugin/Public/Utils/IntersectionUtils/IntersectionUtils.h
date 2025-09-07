/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "IntersectionUtils.generated.h"


class UWorld;


/**
 * 
 */
UCLASS()
class UTILITYPLUGIN_API UIntersectionUtils : public UBlueprintFunctionLibrary {
	GENERATED_BODY()

public:

	/* Returns true if an intersection was found. */
	UFUNCTION(BlueprintCallable, Category = "BPFL|IntersectionUtils")
	static bool GetIntersectionFromBoxCenterToEdge(const FVector& InPointToTest, const FVector& InBoxExtent3D, const FTransform& InBoxTransform, FVector& OutIntersectionPoint, const UObject* const InDebugWorldContext = nullptr);

	/* Returns true if an intersection was found. */
	UFUNCTION(BlueprintCallable, Category = "BPFL|IntersectionUtils")
	static bool GetIntersectionFrom2DPlaneCenterToEdge(const FVector2D& InPointToTest, const FVector2D& InPlaneLocation, const FVector2D& InPlaneExtent, float InPlaneYaw, FVector2D& OutIntersectionPoint, const UObject* const InDebugWorldContext = nullptr);
	
};
