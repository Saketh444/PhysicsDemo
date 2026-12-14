// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DCPCharacterPhysicsComponent.generated.h"

class UPhysicsControlComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DYNAMICCHARACTERPHYSICS_API UDCPCharacterPhysicsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDCPCharacterPhysicsComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(Transient)
	USkeletalMeshComponent* CharacterMesh = nullptr;
	
	UPROPERTY(Transient)
	UPhysicsControlComponent* PhysicsControl = nullptr;
	
#pragma region Muscle Settings
	
	UPROPERTY(EditDefaultsOnly)
	FName PhysicsRootBone = TEXT("pelvis");
	
	UPROPERTY(EditDefaultsOnly)
	float MuscleStrength = 5.f;
	
	UPROPERTY(EditDefaultsOnly)
	float MuscleDampingRatio = 1.f;
	
	void CreateMuscleControls();
	
#pragma endregion
public:
	UFUNCTION(BlueprintCallable)
	void ActivateRagdoll() const;
	
	UFUNCTION(BlueprintCallable)
	void ActivateActiveRagdoll();
	
	UFUNCTION(BlueprintCallable)
	void SetMuscleStrength(float Strength);
};
