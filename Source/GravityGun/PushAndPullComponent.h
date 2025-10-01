// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GravityGunCharacter.h"
#include "Sound/SoundCue.h"
#include "PushAndPullComponent.generated.h"



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GRAVITYGUN_API UPushAndPullComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPushAndPullComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push and Pull")
	bool bIsHoldingObject = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push and Pull")
	AActor* HeldComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push and Pull")
	float PushScale = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push and Pull")
	USoundCue* PullSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push and Pull")
	USoundCue* PushSound;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Push and Pull")
	void PushObject();

	UFUNCTION(BlueprintCallable, Category = "Push and Pull")
	void ReleaseObject();

	UFUNCTION(BlueprintCallable, Category = "Push and Pull")
	void PullObject();

private:
	TObjectPtr<AGravityGunCharacter> OwnerCharacter = nullptr;

};
