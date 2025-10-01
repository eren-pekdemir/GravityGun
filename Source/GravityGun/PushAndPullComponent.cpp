	// Fill out your copyright notice in the Description page of Project Settings.


#include "PushAndPullComponent.h"
#include "GravityGunCharacter.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UPushAndPullComponent::UPushAndPullComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	PushScale = 2000.0f;

	// ...
}


// Called when the game starts
void UPushAndPullComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<AGravityGunCharacter>(GetOwner());
	
}


// Called every frame
void UPushAndPullComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);	

	if (OwnerCharacter->GetPhysicsHandle() || OwnerCharacter->GetPhysicsHandle()->GrabbedComponent)
	{
	
		FVector CameraLocation;
		FRotator CameraRotation;
		OwnerCharacter->GetActorEyesViewPoint(CameraLocation, CameraRotation);

		FVector TargetLocation = CameraLocation + (CameraRotation.Vector() * 500.f);

		
		OwnerCharacter->GetPhysicsHandle()->SetTargetLocationAndRotation(TargetLocation, CameraRotation);
	}
}

void UPushAndPullComponent::PushObject()
{
	if (HeldComponent)
	{
		if (OwnerCharacter && OwnerCharacter->GetPhysicsHandle())
		{
			UPrimitiveComponent* PrimitiveComp = Cast<UPrimitiveComponent>(HeldComponent->GetRootComponent());
			if (PrimitiveComp)
			{
				
				UGameplayStatics::PlaySoundAtLocation(this, PushSound, HeldComponent->GetActorLocation());
				PrimitiveComp->AddImpulseAtLocation(
					OwnerCharacter->GetFirstPersonCameraComponent()->GetForwardVector() * PushScale,
					HeldComponent->GetActorLocation()
				);
				ReleaseObject();
			}
			ReleaseObject();
		}
	}
}

void UPushAndPullComponent::ReleaseObject()
{
	if (OwnerCharacter)
	{

		if (OwnerCharacter->GetPhysicsHandle() && OwnerCharacter->GetPhysicsHandle()->GrabbedComponent)
		{
			UPrimitiveComponent* ReleasedComponent = OwnerCharacter->GetPhysicsHandle()->GrabbedComponent;

			
			OwnerCharacter->GetPhysicsHandle()->ReleaseComponent();


			
			OwnerCharacter->GetPhysicsHandle()->GrabbedComponent = nullptr;
			HeldComponent = nullptr;
			bIsHoldingObject = false;
		}
	}
}

void UPushAndPullComponent::PullObject()
{
	if (OwnerCharacter)
	{
		FHitResult HitResult;
		FVector Start = OwnerCharacter->GetFirstPersonCameraComponent()->GetComponentLocation();
		FVector End = Start + (OwnerCharacter->GetFirstPersonCameraComponent()->GetForwardVector() * 500.0f);
		GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility);
		if (HitResult.GetActor())
		{
			if (OwnerCharacter->GetPhysicsHandle()->GrabbedComponent)
			{
				ReleaseObject();
			}
			if (OwnerCharacter->GetPhysicsHandle())
			{
				UGameplayStatics::PlaySoundAtLocation(this, PullSound, HitResult.GetActor()->GetActorLocation());
				OwnerCharacter->GetPhysicsHandle()->GrabComponentAtLocationWithRotation(HitResult.GetComponent(), NAME_None, HitResult.GetActor()->GetActorLocation(), HitResult.GetActor()->GetActorRotation());
				HeldComponent = HitResult.GetActor();
				bIsHoldingObject = true;
			}
		}
	}
}

