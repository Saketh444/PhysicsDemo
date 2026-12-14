// Fill out your copyright notice in the Description page of Project Settings.


#include "DCPCharacterPhysicsComponent.h"

#include "PhysicsControlComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values for this component's properties
UDCPCharacterPhysicsComponent::UDCPCharacterPhysicsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	PrimaryComponentTick.bCanEverTick = false;
}


// Called when the game starts
void UDCPCharacterPhysicsComponent::BeginPlay()
{
	Super::BeginPlay();

	if (const ACharacter* Character = Cast<ACharacter>(GetOwner()))
		CharacterMesh = Character->GetMesh();
	
	if (!CharacterMesh || !CharacterMesh->GetPhysicsAsset())
	{
		UE_LOG(LogTemp, Warning, TEXT("DCP: Invalid mesh or physics asset."));
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("DCP: Character physics initialised"));
	
	PhysicsControl = NewObject<UPhysicsControlComponent>(GetOwner());
	
	GetOwner()->AddInstanceComponent(PhysicsControl);
	PhysicsControl->RegisterComponent();
	
	UE_LOG(LogTemp, Warning, TEXT("DCP: Physics Control initialised"));
	
	CreateMuscleControls();
}

void UDCPCharacterPhysicsComponent::CreateMuscleControls()
{
	if (!PhysicsControl || !CharacterMesh)
		return;
	
	FPhysicsControlData ControlData;
	
	ControlData.LinearStrength = 0.f;
	ControlData.AngularStrength = MuscleStrength;
	ControlData.AngularDampingRatio = MuscleDampingRatio;
	ControlData.bUseSkeletalAnimation = true;
	ControlData.bEnabled = false;
	
	const TArray<FName> Controls = PhysicsControl->CreateControlsFromSkeletalMeshBelow(
		CharacterMesh, 
		PhysicsRootBone, 
		false, 
		EPhysicsControlType::ParentSpace, 
		ControlData, 
		TEXT("DCP_Muscles"));
	
	UE_LOG(LogTemp, Warning, TEXT("DCP: Created %d muscle controls."), Controls.Num());
}

void UDCPCharacterPhysicsComponent::ActivateRagdoll() const
{
	const ACharacter* Character = Cast<ACharacter>(GetOwner());
	
	if (!Character || !CharacterMesh || !CharacterMesh->GetPhysicsAsset())
		return;
	
	if (CharacterMesh->IsSimulatingPhysics())
		return;
	
	Character->GetCharacterMovement()->DisableMovement();
	Character->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	CharacterMesh->SetCollisionProfileName("Ragdoll");
	CharacterMesh->SetSimulatePhysics(true);
	CharacterMesh->WakeAllRigidBodies();
}

void UDCPCharacterPhysicsComponent::ActivateActiveRagdoll()
{
	if (!PhysicsControl || !CharacterMesh)
		return;
	
	ActivateRagdoll();
	
	if (CharacterMesh->IsSimulatingPhysics())
	{
		PhysicsControl->SetControlsInSetEnabled("DCP_Muscles", true);
	}
}

void UDCPCharacterPhysicsComponent::SetMuscleStrength(float Strength)
{
	if (!PhysicsControl)
		return;
	
	PhysicsControl->SetControlAngularData(
		TEXT("DCP_Muscles"),
		FMath::Max(0.f, Strength),
		MuscleDampingRatio,
		0.f,
		0.f,
		false,
		false,
		true);
}

