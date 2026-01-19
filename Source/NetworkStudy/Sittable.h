// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sittable.generated.h"

class USphereComponent;
class UArrowComponent;
class UWidgetComponent;

UCLASS()
class NETWORKSTUDY_API ASittable : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASittable();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component)
	TObjectPtr<USphereComponent> Sphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component)
	TObjectPtr<UArrowComponent> Arrow;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component)
	TObjectPtr<UWidgetComponent> Widget;

	UFUNCTION()
	void ProcessBeginOverlap(AActor* OverlapedActor, AActor* OtherActor);

	UFUNCTION()
	void ProcessEndOverlap(AActor* OverlapedActor, AActor* OtherActor);

	UFUNCTION()
	void ShowPressWidget(bool bShowWidget);
};
