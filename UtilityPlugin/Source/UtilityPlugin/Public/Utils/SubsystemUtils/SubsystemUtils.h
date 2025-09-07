/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystems/EngineSubsystem.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "Subsystems/AudioEngineSubsystem.h"
#include "Subsystems/WorldSubsystem.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Engine/GameInstance.h"
#include "AudioDevice.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"

#include "SubsystemUtils.generated.h"


/*
* Based on USubsystemBlueprintLibrary, which has no c++ templated version.
*/
UCLASS()
class UTILITYPLUGIN_API USubsystemUtils : public UBlueprintFunctionLibrary {
	GENERATED_BODY()

private:

protected:

public:

	/** Get a Game Instance Subsystem from the Game Instance associated with the provided context */
	template<class T>
	static T* GetEngineSubsystem() {
		return GEngine != nullptr ? GEngine->GetEngineSubsystem<T>() : nullptr;
	}

	/** Get a Game Instance Subsystem from the Game Instance associated with the provided context */
	template<class T>
	static T* GetGameInstanceSubsystem(const UObject* InContextObject) {
		const UWorld* World = InContextObject != nullptr ? InContextObject->GetWorld() : nullptr;
		const UGameInstance* GameInstance = World != nullptr ? World->GetGameInstance() : nullptr;
		return GameInstance != nullptr ? GameInstance->GetSubsystem<T>() : nullptr;
	}

	/** Get a World Subsystem from the World associated with the provided context */
	template<class T>
	static T* GetWorldSubsystem(const UObject* InContextObject) {
		const UWorld* World = InContextObject != nullptr ? InContextObject->GetWorld() : nullptr;
		return World != nullptr ? World->GetSubsystem<T>() : nullptr;
	}

	/** Get an AudioEngine Subsystem from the AudioDevice associated with the provided context */
	template<class T>
	static T* GetAudioEngineSubsystem(const UObject* InContextObject) {
		if (const UWorld* World = InContextObject->GetWorld()) {
			FAudioDeviceHandle AudioDeviceHandle = World->GetAudioDevice();
			if (AudioDeviceHandle.IsValid()) {
				return AudioDeviceHandle->GetSubsystem<T>();
			}
		}
		return nullptr;
	}

	/** 
	 * Get a Local Player Subsystem from the LocalPlayer associated with the provided context
	 * If the player controller isn't associated to a LocalPlayer nullptr is returned
	 */
	template<class T>
	static T* GetLocalPlayerSubSystemFromPlayerController(const APlayerController* PlayerController) {
		if (PlayerController != nullptr) {
			if (const ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(PlayerController->Player)) {
				return LocalPlayer->GetSubsystem<T>();
			}
		}
		return nullptr;
	}


};