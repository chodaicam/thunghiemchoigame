#include "stdafx.h"
#include "SmokeEffect.h"
#include "Item.h"
#include "Protect.h"
#include "Offset.h"
#include "Util.h"


cSmokeEffect gSmokeEffect;

cSmokeEffect::cSmokeEffect()
{
	this->Init();
}

cSmokeEffect::~cSmokeEffect()
{

}

void cSmokeEffect::Init()
{

	for (int i = 0; i < MAX_SMOKE_EFFECT; i++)
	{
		this->m_CustomSmokeEffect[i].Index = -1;
	}
}

void cSmokeEffect::Load(CUSTOM_SMOKE_EFFECT* info)
{
	for (int i = 0; i < MAX_SMOKE_EFFECT; i++)
	{
		this->SetInfo(info[i]);
	}
}

void cSmokeEffect::SetInfo(CUSTOM_SMOKE_EFFECT info)
{
	if (info.Index < 0 || info.Index >= MAX_SMOKE_EFFECT)
	{
		return;
	}
	this->m_CustomSmokeEffect[info.Index] = info;
}

CUSTOM_SMOKE_EFFECT* cSmokeEffect::GetEffect(int ItemID)
{
	for (int n = 0; n < MAX_SMOKE_EFFECT; n++)
	{
		CUSTOM_SMOKE_EFFECT* lpInfo = this->GetEffectByIndex(n);

		if (lpInfo == 0)
		{
			continue;
		}

		if (GET_ITEM_MODEL(11, lpInfo->ItemIndex) == ItemID)
		{
			return lpInfo;
		}
	}

	return 0;
}

CUSTOM_SMOKE_EFFECT* cSmokeEffect::GetEffectByIndex(int index)
{
	if (index < 0 || index >= MAX_SMOKE_EFFECT)
	{
		return 0;
	}

	if (this->m_CustomSmokeEffect[index].Index != index)
	{
		return 0;
	}

	return &this->m_CustomSmokeEffect[index];
}

int cSmokeEffect::GetItemID(int ItemID)
{
	for (int n = 0; n < MAX_SMOKE_EFFECT; n++)
	{
		CUSTOM_SMOKE_EFFECT* lpInfo = this->GetEffectByIndex(n);

		if (lpInfo == 0)
		{
			continue;
		}

		if (GET_ITEM_MODEL(11, lpInfo->ItemIndex) == ItemID)
		{
			return GET_ITEM_MODEL(11, lpInfo->ItemIndex);
		}
	}

	return -1;
}

float cSmokeEffect::GetRedColor(int ItemID)
{
	for (int n = 0; n < MAX_SMOKE_EFFECT; n++)
	{
		CUSTOM_SMOKE_EFFECT* lpInfo = this->GetEffectByIndex(n);

		if (lpInfo == 0)
		{
			continue;
		}

		if (GET_ITEM_MODEL(11, lpInfo->ItemIndex) == ItemID)
		{
			return lpInfo->Red;
		}
	}

	return -1;
}

float cSmokeEffect::GetGreenColor(int ItemID)
{
	for (int n = 0; n < MAX_SMOKE_EFFECT; n++)
	{
		CUSTOM_SMOKE_EFFECT* lpInfo = this->GetEffectByIndex(n);

		if (lpInfo == 0)
		{
			continue;
		}

		if (GET_ITEM_MODEL(11, lpInfo->ItemIndex) == ItemID)
		{
			return lpInfo->Green;
		}
	}

	return -1;
}

float cSmokeEffect::GetBlueColor(int ItemID)
{
	for (int n = 0; n < MAX_SMOKE_EFFECT; n++)
	{
		CUSTOM_SMOKE_EFFECT* lpInfo = this->GetEffectByIndex(n);

		if (lpInfo == 0)
		{
			continue;
		}

		if (GET_ITEM_MODEL(11, lpInfo->ItemIndex) == ItemID)
		{
			return lpInfo->Blue;
		}
	}

	return -1;
}

DWORD pItemType = 0;
DWORD Item = 0;

float RedColor = 255.0;
float GreenColor = 255.0;
float BlueColor = 255.0;

__declspec(naked) void SetItemEffect()
{
	__asm
	{
		Mov pItemType, Ecx
	}

	Item = gSmokeEffect.GetItemID(pItemType);

	/*	if (pItemType == GET_ITEM_MODEL(11, 43))
		{
			__asm
			{
				Mov Esi, HDK_ITEM_EFFECT_ALLOW
				JMP Esi
			}
		}
		else */if (Item != -1)
		{
			__asm
			{
				Mov Esi, HDK_ITEM_EFFECT_ALLOW
				JMP Esi
			}
		}

		__asm
		{
			Mov Esi, HDK_ITEM_EFFECT_NOT_ALLOW
			JMP Esi
		}
}

__declspec(naked) void SetColorEffect()
{
	__asm
	{
		Mov pItemType, EDx
	}

	Item = gSmokeEffect.GetItemID(pItemType);

	RedColor = gSmokeEffect.GetRedColor(pItemType);
	GreenColor = gSmokeEffect.GetGreenColor(pItemType);
	BlueColor = gSmokeEffect.GetBlueColor(pItemType);

	/*	if (pItemType == GET_ITEM_MODEL(11, 43))
		{
			__asm
			{
				MOV ECX, DWORD PTR SS : [EBP + 0xC]
				MOV DWORD PTR DS : [ECX + 0x128] , 0x3e3aacda
				MOV EDX, DWORD PTR SS : [EBP + 0xC]
				MOV DWORD PTR DS : [EDX + 0x12c] , 0x3ddfa440
				MOV EAX, DWORD PTR SS : [EBP + 0xC]
				MOV DWORD PTR DS : [EAX + 0x130] , 0x3f570a3d
			}
		}
		else */if (pItemType == Item)
		{
			__asm
			{
				MOV ECX, DWORD PTR SS : [EBP + 0xC]
				MOV EDX, [RedColor]
					MOV DWORD PTR DS : [ECX + 0x128] , EDX
						MOV EDX, DWORD PTR SS : [EBP + 0xC]
						MOV EAX, [GreenColor]
						MOV DWORD PTR DS : [EDX + 0x12c] , EAX
							MOV EAX, DWORD PTR SS : [EBP + 0xC]
							MOV ECX, [BlueColor]
							MOV DWORD PTR DS : [EAX + 0x130] , ECX

			}
		}

		__asm
		{
			Mov Esi, HDK_NEXT_ITEM_COLOR
			JMP Esi
		}
}

void SmokeeffectHook()
{
	SetCompleteHook(0xE9, HDK_SET_ITEM_EFFECT, &SetItemEffect);

	SetCompleteHook(0xE9, HDK_SET_COLOR_EFFECT, &SetColorEffect);

}