// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "JTGameModeBase.generated.h"

class AJTPlayerController;

/**
 * 
 */
UCLASS()
class JTCHATX_API AJTGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void OnPostLogin(AController* NewPlayer) override;

	FString GenerateSecretNumber();

	bool IsGuessNumberString(const FString& InNumberString);

	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);

	virtual void BeginPlay() override;

	void PrintChatMessageString(AJTPlayerController* InChattingPlayerController, const FString& InChatMessageString);

	void IncreaseGuessCount(AJTPlayerController* InChattingPlayerController);

	void ResetGame();

	void JudgeGame(AJTPlayerController* InChattingPlayerController, int InStrikeCount);


protected:
	FString SecretNumberString;

	TArray<TObjectPtr<AJTPlayerController>> AllPlayerControllers;

};
