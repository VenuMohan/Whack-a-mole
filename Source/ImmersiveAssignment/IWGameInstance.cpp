// Fill out your copyright notice in the Description page of Project Settings.


#include "IWGameInstance.h"
#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

void UIWGameInstance::Init()
{
	Super::Init();
	LoadGameSettings();

}

void UIWGameInstance::LoadGameSettings()
{
	// set path of json file
	FString Path;
#if WITH_EDITOR
	Path = FPaths::ProjectDir() + "GameSettings.json";
#else
	Path = FPaths::LaunchDir() + "GameSettings.json";
#endif

	FString JsonString;

	if (!FFileHelper::LoadFileToString(JsonString, *Path))
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Failed to load GameSettings.json"));
		return;
	}

	if (FJsonObjectConverter::JsonObjectStringToUStruct(JsonString,&GameSettings,0,0))
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Settings loaded"));
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Loading from: %s"), *Path);
	UE_LOG(LogTemp, Warning, TEXT("JSON Content: %s"), *JsonString);
	UE_LOG(LogTemp, Warning, TEXT("Loaded Score: %d"), GameSettings.BaseScoreValue);
}
