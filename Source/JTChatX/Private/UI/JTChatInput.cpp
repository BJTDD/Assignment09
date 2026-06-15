// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/JTChatInput.h"
#include "Components/EditableTextBox.h"
#include "Player/JTPlayerController.h"

void UJTChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(EditableTextBox_ChatInput) == true)
	{
		EditableTextBox_ChatInput->SetClearKeyboardFocusOnCommit(false);
		EditableTextBox_ChatInput->SetKeyboardFocus();
	}

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UJTChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UJTChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			AJTPlayerController* OwningJTPlayerController = Cast<AJTPlayerController>(OwningPlayerController);
			if (IsValid(OwningJTPlayerController) == true)
			{
				OwningJTPlayerController->SetChatMessageString(Text.ToString());

				EditableTextBox_ChatInput->SetText(FText::GetEmpty());
				EditableTextBox_ChatInput->SetUserFocus(GetOwningPlayer());
				EditableTextBox_ChatInput->SetKeyboardFocus();
			}
		}
	}
}