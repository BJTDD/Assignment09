// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/JTPlayerController.h"
#include "UI/JTChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "JTChatX/JTChatX.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Game/JTGameModeBase.h"
#include "Player/JTPlayerState.h"
#include "Net/UnrealNetwork.h"

AJTPlayerController::AJTPlayerController()
{
	bReplicates = true;
}

void AJTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return;
	}

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UJTChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}

	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void AJTPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	if (IsLocalController() == true)
	{
		ServerRPCPrintChatMessageString(InChatMessageString);
		//AJTPlayerState* JTPS = GetPlayerState<AJTPlayerState>();
		//if (IsValid(JTPS) == true)
		//{
		//	//FString CombinedMessageString = JTPS->PlayerNameString + TEXT(": ") + InChatMessageString;
		//	//FString CombinedMessageString = JTPS->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;

		//	ServerRPCPrintChatMessageString(InChatMessageString);
		//}
	}
}

void AJTPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	//UKismetSystemLibrary::PrintString(this, ChatMessageString, true, true, FLinearColor::Red, 5.0f);

	//FString NetModeString = JTChatXFunctionLibrary::GetNetModeString(this);
	//FString CombinedMessageString = FString::Printf(TEXT("%s: %s"), *NetModeString, *InChatMessageString);
	//JTChatXFunctionLibrary::MyPrintString(this, CombinedMessageString, 10.f);
	// 문제 상황이 생기면, 위와 같은 로깅 함수로 다양한 변수의 값들과 함수이름을 확인해서 
	// 문제의 원인을 적극적으로 찾아보세요!

	JTChatXFunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}

void AJTPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void AJTPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	/*for (TActorIterator<AJTPlayerController> It(GetWorld()); It; ++It)
	{
		AJTPlayerController* JTPlayerController = *It;
		if (IsValid(JTPlayerController) == true)
		{
			JTPlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
		}
	}*/

	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		AJTGameModeBase* JTGM = Cast<AJTGameModeBase>(GM);
		if (IsValid(JTGM) == true)
		{
			JTGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}

void AJTPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}