// Fill out your copyright notice in the Description page of Project Settings.


#include "ForceSlider.h"
#include "Components/Slider.h"
#include "IWGameInstance.h"

void UForceSlider::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// if not running, return
	if (!ForceSliderWidget || !bSliderRunning) { return; }

	SliderValue += Direction * GI->GameSettings.ForceSliderMoveSpeed * InDeltaTime;
    // clamp b/w 1 and 0
	SliderValue = FMath::Abs(FMath::Sin(GetWorld()->GetTimeSeconds() * GI->GameSettings.ForceSliderMoveSpeed));

    ForceSliderWidget->SetValue(SliderValue);
}

void UForceSlider::NativeConstruct()
{
	Super::NativeConstruct();

	if (ForceSliderWidget)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Black, TEXT("Slider bound to widget"));
	}

	// get game instance
	GI = Cast<UIWGameInstance>(GetWorld()->GetGameInstance());
}

