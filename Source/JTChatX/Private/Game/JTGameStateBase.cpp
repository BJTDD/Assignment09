// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/JTGameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Player/JTPlayerController.h"

void AJTGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			AJTPlayerController* JTPC = Cast<AJTPlayerController>(PC);
			if (IsValid(JTPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				JTPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}