// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ForceSlider.generated.h"

/**
 * 
 */
class USlider;

UCLASS()
class IMMERSIVEASSIGNMENT_API UForceSlider : public UUserWidget
{
	GENERATED_BODY()

public:
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    float GetCurrentSliderValue() { return SliderValue; }

    void StopSlider() { bSliderRunning = false; }
    void StartSlider() { bSliderRunning = true; }


protected:
    virtual void NativeConstruct() override;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<USlider> ForceSliderWidget;

    TObjectPtr<class UIWGameInstance> GI;

    // Speed (units per second)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slider")
    float MoveSpeed = 0.5f;

private:
    float SliderValue = 0.f;
    float Direction = 1.f;
    bool bSliderRunning = false;

	
};
