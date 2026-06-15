// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/JTGameModeBase.h"
#include "Game/JTGameStateBase.h"
#include "Player/JTPlayerController.h"
#include "EngineUtils.h"
#include "Player/JTPlayerState.h"

void AJTGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	AJTPlayerController* JTPlayerController = Cast<AJTPlayerController>(NewPlayer);
	if (IsValid(JTPlayerController) == true)
	{
		JTPlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));

		AllPlayerControllers.Add(JTPlayerController);

		AJTPlayerState* JTPS = JTPlayerController->GetPlayerState<AJTPlayerState>();
		if (IsValid(JTPS) == true)
		{
			JTPS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}

		AJTGameStateBase* JTGameStateBase = GetGameState<AJTGameStateBase>();
		if (IsValid(JTGameStateBase) == true)
		{
			JTGameStateBase->MulticastRPCBroadcastLoginMessage(JTPS->PlayerNameString);
		}
	}
}

FString AJTGameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });

	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool AJTGameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;

	do {

		if (InNumberString.Len() != 3)
		{
			break;
		}

		bool bIsUnique = true;
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}

			if (UniqueDigits.Contains(C) == true)
			{
				bIsUnique = false;
				break;
			}

			UniqueDigits.Add(C);
		}

		if (bIsUnique == false)
		{
			break;
		}

		bCanPlay = true;

	} while (false);

	return bCanPlay;
}

FString AJTGameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void AJTGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = GenerateSecretNumber();

	UE_LOG(LogTemp, Error, TEXT("Game Start. Secret Number: %s"), *SecretNumberString);

}

void AJTGameModeBase::PrintChatMessageString(AJTPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	if (IsValid(InChattingPlayerController) == false)
	{
		return;
	}

	AJTPlayerState* JTPS = InChattingPlayerController->GetPlayerState<AJTPlayerState>();
	if (IsValid(JTPS) == false)
	{
		return;
	}

	const FString GuessNumberString = InChatMessageString.TrimStartAndEnd();

	if (JTPS->CurrentGuessCount >= JTPS->MaxGuessCount)
	{
		InChattingPlayerController->ClientRPCPrintChatMessageString(TEXT("기회를 모두 사용했습니다."));
		return;
	}

	if (IsGuessNumberString(GuessNumberString) == false)
	{
		InChattingPlayerController->ClientRPCPrintChatMessageString(TEXT("다시 입력하세요. 1~9 사이의 중복 없는 3자리 숫자를 입력하세요."));
		return;
	}

	const FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);

	IncreaseGuessCount(InChattingPlayerController);

	const FString CombinedMessageString =
		JTPS->GetPlayerInfoString() + TEXT(": ") + GuessNumberString + TEXT(" -> ") + JudgeResultString;

	for (TActorIterator<AJTPlayerController> It(GetWorld()); It; ++It)
	{
		AJTPlayerController* JTPlayerController = *It;
		if (IsValid(JTPlayerController) == true)
		{
			JTPlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
		}
	}

	const int32 StrikeCount = JudgeResultString == TEXT("OUT")
		? 0
		: FCString::Atoi(*JudgeResultString.Left(1));

	JudgeGame(InChattingPlayerController, StrikeCount);
}

void AJTGameModeBase::IncreaseGuessCount(AJTPlayerController* InChattingPlayerController)
{
	AJTPlayerState* JTPS = InChattingPlayerController->GetPlayerState<AJTPlayerState>();
	if (IsValid(JTPS) == true)
	{
		JTPS->CurrentGuessCount++;
	}
}

void AJTGameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	UE_LOG(LogTemp, Error, TEXT("Game Reset. New Secret Number: %s"), *SecretNumberString);

	for (const auto& JTPlayerController : AllPlayerControllers)
	{
		if (IsValid(JTPlayerController) == false)
		{
			continue;
		}

		AJTPlayerState* JTPS = JTPlayerController->GetPlayerState<AJTPlayerState>();
		if (IsValid(JTPS) == true)
		{
			JTPS->CurrentGuessCount = 0;
		}

		JTPlayerController->ClientRPCPrintChatMessageString(TEXT("게임이 리셋되었습니다. 새로운 정답이 생성되었습니다."));
	}
}

void AJTGameModeBase::JudgeGame(AJTPlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (InStrikeCount == 3)
	{
		AJTPlayerState* JTPS = InChattingPlayerController->GetPlayerState<AJTPlayerState>();
		if (IsValid(JTPS) == false)
		{
			return;
		}

		const FString CombinedMessageString = JTPS->PlayerNameString + TEXT(" has won the game.");

		for (const auto& JTPlayerController : AllPlayerControllers)
		{
			if (IsValid(JTPlayerController) == true)
			{
				JTPlayerController->NotificationText = FText::FromString(CombinedMessageString);
			}
		}

		ResetGame();
		return;
	}

	bool bIsDraw = true;
	for (const auto& JTPlayerController : AllPlayerControllers)
	{
		if (IsValid(JTPlayerController) == false)
		{
			continue;
		}

		AJTPlayerState* JTPS = JTPlayerController->GetPlayerState<AJTPlayerState>();
		if (IsValid(JTPS) == true && JTPS->CurrentGuessCount < JTPS->MaxGuessCount)
		{
			bIsDraw = false;
			break;
		}
	}

	if (bIsDraw == true)
	{
		for (const auto& JTPlayerController : AllPlayerControllers)
		{
			if (IsValid(JTPlayerController) == true)
			{
				JTPlayerController->NotificationText = FText::FromString(TEXT("Draw..."));
			}
		}

		ResetGame();
	}
}