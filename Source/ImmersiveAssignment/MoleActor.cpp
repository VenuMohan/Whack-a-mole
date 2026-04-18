// Fill out your copyright notice in the Description page of Project Settings.


#include "MoleActor.h"
#include "Components/BoxComponent.h"
#include "IWGameInstance.h"

// Sets default values
AMoleActor::AMoleActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	BoxCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(BoxCollider);

	MoleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mole Mesh"));
	MoleMesh->AttachToComponent(BoxCollider, FAttachmentTransformRules::KeepRelativeTransform);

	bIsKilled = false;

}

// Called when the game starts or when spawned
void AMoleActor::BeginPlay()
{
	Super::BeginPlay();

	GI = Cast<UIWGameInstance>(GetWorld()->GetGameInstance());
	HideMoleActor();

	//GI = Cast<UIWGameInstance>(GetWorld()->GetGameInstance());
}

//void AMoleActor::AlterVisibility(bool bIsVisible)
//{
//	if (bIsKilled) { return; }
//
//	SetActorHiddenInGame(!bIsVisible);
//}

void AMoleActor::KillMoleActor()
{
	// set hidden permanantly
	bIsKilled = true;
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	GetWorldTimerManager().ClearTimer(ToggleTimerHandle);

}

void AMoleActor::ShowMoleActor()
{
	if (bIsKilled) return;

	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);

	float VisibleTime;
	if (MoleType == EMoleType::REG)
	{
		VisibleTime = GI->GameSettings.RegMoleVisibleTime;
	}
	else if (MoleType == EMoleType::ADVANCED)
	{
		VisibleTime = GI->GameSettings.AdvMoleVisibleTime;
	}

	GetWorldTimerManager().SetTimer
	(
		ToggleTimerHandle,
		this,
		&AMoleActor::HideMoleActor,
		VisibleTime,
		false
	);
}

void AMoleActor::HideMoleActor()
{
	if (bIsKilled) { return;}

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	float HiddenTime;
	if (MoleType == EMoleType::REG)
	{
		HiddenTime = GI->GameSettings.RegMoleHiddenTime;
	}
	else if (MoleType == EMoleType::ADVANCED)
	{
		HiddenTime = GI->GameSettings.AdvMoleHiddenTime;
	}

	GetWorldTimerManager().SetTimer
	(
		ToggleTimerHandle,
		this,
		&AMoleActor::ShowMoleActor,
		HiddenTime,
		false
	);
}

