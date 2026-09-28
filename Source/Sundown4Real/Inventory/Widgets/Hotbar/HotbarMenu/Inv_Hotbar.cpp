// Fill out your copyright notice in the Description page of Project Settings.


#include "Inv_Hotbar.h"

#include "Components/HorizontalBox.h"
#include "Inventory/Widgets/Hotbar/HotbarSlot/Inv_HotbarSlot.h"

void UInv_Hotbar::AddHotbarSlot(UInv_HotbarSlot* HotbarSlot)
{
	HorizontalBox_Hotbar->AddChild(HotbarSlot);
}
