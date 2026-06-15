// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/JTPawn.h"
#include "JTChatX/JTChatX.h"



void AJTPawn::BeginPlay()
{
	Super::BeginPlay();

	FString NetRoleString = JTChatXFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("JTPawn::BeginPlay() %s [%s]"), *JTChatXFunctionLibrary::GetNetModeString(this), *NetRoleString);
	JTChatXFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}

void AJTPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	FString NetRoleString = JTChatXFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("JTPawn::PossessedBy() %s [%s]"), *JTChatXFunctionLibrary::GetNetModeString(this), *NetRoleString);
	JTChatXFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}


