// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCharacter.h"
#include "Net/UnrealNetwork.h"
#include "Sittable.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	bNetLoadOnClient = true;
	bNetUseOwnerRelevancy = true;
}

// Called when the game starts or when spawned
void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABaseCharacter::OnRep_OverlappingActor()
{
	if (OverlappingActor)
	{
		OverlappingActor->ShowPressWidget(true);
	}
	else if (LastActor)
	{
		LastActor->ShowPressWidget(false);
	}
}

void ABaseCharacter::SetOverlappingActor(ASittable* Actor)
{
	if (IsLocallyControlled())
	{
		if (Actor)
		{
			OverlappingActor = Actor;
			UE_LOG(LogTemp, Warning, TEXT("********Overlap %s"), *OverlappingActor->GetName());
		}
		OnRep_OverlappingActor();
	}
}

void ABaseCharacter::RemoveOverlappingActor(ASittable* Actor)
{
	if (IsLocallyControlled())
	{
		if (Actor)
		{
			LastActor = OverlappingActor;
			OverlappingActor = nullptr;
			UE_LOG(LogTemp, Warning, TEXT("********Lost : %s"), *LastActor->GetName());
		}
		OnRep_OverlappingActor();
	}
}

void ABaseCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(ABaseCharacter, OverlappingActor, COND_OwnerOnly);
}

