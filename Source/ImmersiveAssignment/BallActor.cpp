// Fill out your copyright notice in the Description page of Project Settings.


#include "BallActor.h"
#include "Components/SphereComponent.h"
#include "MoleActor.h"
#include "EventHandler.h"
#include "IWGameInstance.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
ABallActor::ABallActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Collider"));
	SetRootComponent(SphereCollider);

	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ball Mesh"));
	BallMesh->AttachToComponent(SphereCollider, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement"));
	ProjectileMovementComponent->UpdatedComponent = SphereCollider;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->bAutoActivate = false;

	SphereCollider->SetNotifyRigidBodyCollision(true);
	SphereCollider->SetGenerateOverlapEvents(true);

}

void ABallActor::Launch(const FVector& Dir, float Speed)
{
	// set projectile to visible and set its speed and dir
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	ProjectileMovementComponent->SetUpdatedComponent(SphereCollider);

	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, TEXT("LAUNCHED"));
	ProjectileMovementComponent->Velocity = Dir * Speed;
	ProjectileMovementComponent->UpdateComponentVelocity();
	ProjectileMovementComponent->Activate(true);
	//BallMesh->SetSimulatePhysics(true);
}

void ABallActor::ResetProjectile()
{
	// set actor to be invisible and hide it
	ProjectileMovementComponent->StopMovementImmediately();
	ProjectileMovementComponent->Deactivate();

	SetActorHiddenInGame(true);
	SetActorEnableCollision(true);

	SetActorLocation(FVector::ZeroVector);
	//SphereCollider->OnComponentHit.RemoveDynamic(this, &ABallActor::OnHit);

}

void ABallActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this) { return; }

	// ball actor hits something
	GEngine->AddOnScreenDebugMessage(-2, 2.0f, FColor::Black, OtherActor->GetName());
	// if it hits target
	AMoleActor* MoleActor = Cast<AMoleActor>(OtherActor);
	if (MoleActor)
	{
		// increase score and kill the mole actor
		MoleActor->KillMoleActor();
		EventHandler::SetScoreValue.Broadcast(GI->GameSettings.BaseScoreValue * MultiplierValue);
	}

	// else
	// Stop projectile and Return to pool
	ResetProjectile();

}

// Called when the game starts or when spawned
void ABallActor::BeginPlay()
{
	Super::BeginPlay();

	SphereCollider->OnComponentHit.AddDynamic(this, &ABallActor::OnHit);

	// set game instance
	GI = Cast<UIWGameInstance>(GetWorld()->GetGameInstance());
}

// Called every frame
void ABallActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

