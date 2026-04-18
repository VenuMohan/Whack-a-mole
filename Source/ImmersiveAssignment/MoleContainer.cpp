// Fill out your copyright notice in the Description page of Project Settings.


#include "MoleContainer.h"
#include "Kismet/GameplayStatics.h"
#include "MoleActor.h"

// Sets default values
AMoleContainer::AMoleContainer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	MoleContainerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mole Container"));
	SetRootComponent(MoleContainerMesh);

}

// Called when the game starts or when spawned
void AMoleContainer::BeginPlay()
{
	Super::BeginPlay();

	// array of mesh positions
	TArray<TObjectPtr<USceneComponent>> MeshPosArray;
	GetComponents<USceneComponent>(MeshPosArray);

	for (TObjectPtr<USceneComponent> Comp : MeshPosArray)
	{
		if (Comp && Comp->ComponentHasTag(TagName))
		{
			// add to scene comp array
			MoleMeshArray.Add(Comp);
		}
	}

	// spawn mole actors in positions

	for (TObjectPtr<USceneComponent> Comp : MoleMeshArray)
	{
		// get random mole type
		int32 randomIndex = FMath::RandRange(0, MoleTypes.Num() - 1);
		TSubclassOf<AMoleActor> MoleClass = MoleTypes[randomIndex];

		if (MoleClass)
		{
			AMoleActor* Mole = GetWorld()->SpawnActor<AMoleActor>
			(
				MoleClass,
				Comp->GetComponentLocation(),
				FRotator::ZeroRotator
			);

			if (Mole)
			{
				MoleActorArray.Add(Mole);
			}
		} 
	}

}

// Called every frame
void AMoleContainer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//void AMoleContainer::ToggleMoleActors()
//{
//	// alter visibility
//	for (TPair<TObjectPtr<AMoleActor>, bool> MolePair : MoleMap)
//	{
//		// alter visibility
//		AMoleActor* Mole = MolePair.Key;
//		if (Mole->bIsKilled) { return; }
//
//		bool bVisible = !Mole->IsHidden();
//		Mole->SetActorHiddenInGame(bVisible);
//	}
//}

