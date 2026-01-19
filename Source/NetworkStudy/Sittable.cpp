// Fill out your copyright notice in the Description page of Project Settings.


#include "Sittable.h"
#include "Components/SphereComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/WidgetComponent.h"
#include "BaseCharacter.h"

// Sets default values
ASittable::ASittable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	Sphere->SetSphereRadius(48.f);
	RootComponent = Sphere;

	Arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	Arrow->SetupAttachment(Sphere);

	Widget = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	Widget->SetRelativeLocation(FVector(0,0,25.f));
	Widget->SetVisibility(false);
	Widget->SetupAttachment(Sphere);
}

// Called when the game starts or when spawned
void ASittable::BeginPlay()
{
	Super::BeginPlay();
	
	OnActorBeginOverlap.AddDynamic(this, &ASittable::ProcessBeginOverlap);
	OnActorEndOverlap.AddDynamic(this, &ASittable::ProcessEndOverlap);
}

// Called every frame
void ASittable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASittable::ProcessBeginOverlap(AActor* OverlapedActor, AActor* OtherActor)
{
	ABaseCharacter* Character = Cast<ABaseCharacter>(OtherActor);
	if (Character && !Character->OverlappingActor)
	{
		Character->SetOverlappingActor(this);
	}
	
}

void ASittable::ProcessEndOverlap(AActor* OverlapedActor, AActor* OtherActor)
{
	ABaseCharacter* Character = Cast<ABaseCharacter>(OtherActor);
	if (Character && Character->OverlappingActor == this)
	{
		Character->RemoveOverlappingActor(this);
	}
}

void ASittable::ShowPressWidget(bool bShowWidget)
{
	if (Widget)
	{
		Widget->SetVisibility(bShowWidget);
	}
}

