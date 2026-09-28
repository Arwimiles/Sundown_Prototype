// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_DescriptionInput.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UInv_DescriptionInput::SetInputDisplay(EInv_InputType InputType)
{
	switch (InputType)
	{
	case EInv_InputType::Drop:
		if (IsValid(RightClickIcon))
		{
			Input_Icon->SetBrushFromTexture(RightClickIcon);
		}
		Input_Text->SetText(DropText);
		break;
		
	case EInv_InputType::Consume:
		if (IsValid(LeftClickIcon))
		{
			Input_Icon->SetBrushFromTexture(LeftClickIcon);
		}
		Input_Text->SetText(ConsumeText);
		break;
		
	case EInv_InputType::Transfer:
		if (IsValid(LeftClickIcon))
		{
			Input_Icon->SetBrushFromTexture(LeftClickIcon);	
		}
		Input_Text->SetText(TransferText);
		break;
	
	case EInv_InputType::AssignQuickslot:
		if (IsValid(HotbarQuickslotIcon))
		{
			Input_Icon->SetBrushFromTexture(HotbarQuickslotIcon);
		}
		Input_Text->SetText(HotbarQuickslotText);
		break;
		
	case EInv_InputType::Unequip:
		if (IsValid(LeftClickIcon))
		{
			Input_Icon->SetBrushFromTexture(LeftClickIcon);	
		}
		Input_Text->SetText(UnequipText);
		break;
		
	case EInv_InputType::Equip:
		if (IsValid(LeftClickIcon))
		{
			Input_Icon->SetBrushFromTexture(LeftClickIcon);
		}
		Input_Text->SetText(EquipText);
		break;
	}
}
