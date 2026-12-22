#include "stdafx.h"
#include "MakePreview.h"
#include "Offset.h"
#include "Map.h"
#include "Util.h"

#define PATS_CHARSET 16 
#define WING_CHARSET 17

void WingsCharSet(int aIndex, BYTE* CharSet, int Struct, int Mode) //OK
{
	DWORD WingsPreview = 0;

	BYTE CustomWings = CharSet[WING_CHARSET - 1] >> 2;

	WingsPreview = pViewportAddress + (aIndex * pPreviewStructSize) + 0x330;//390

	if (CustomWings > 0)
	{
		*(WORD*)(WingsPreview) = GET_ITEM_MODEL(12, 35) + (CustomWings - 1);
	}

}

void PetsCharSet(int aIndex, BYTE* CharSet, int Struct, int Mode)
{
	DWORD PetPreview = 0;

	BYTE CustomPets = CharSet[PATS_CHARSET - 1] >> 1;

	PetPreview = pViewportAddress + (aIndex * pPreviewStructSize);

	if (CustomPets > 0)
	{
		DWORD PetModel = GET_ITEM_MODEL(13, 69) + (CustomPets - 1);		// Model Pet 

		*((WORD*)PetPreview + 424) = PetModel;							// Memory Slot 

		pCheckPetStatus(PetPreview);									// Life Pet 

		pCreateObjectPetGuardianType(PetModel, PetPreview + 16, PetPreview, NULL, NULL);
	}

}

void MakePreviewCharSet(int aIndex, BYTE* CharSet, int Struct, int Mode) // OK
{
	pMakePreviewCharSet(aIndex, CharSet, Struct, Mode);

	DWORD PetPreview = 0;

	PetPreview = pViewportAddress + (aIndex * pPreviewStructSize);


	if (CC_MAP_RANGE(*(DWORD*)MAIN_CURRENT_MAP) != 1)
	{
		WingsCharSet(aIndex, CharSet, Struct, Mode);

		if (*((WORD*)PetPreview + 424) == GET_ITEM_MODEL(13, 37))
		{
			return;
		}

		PetsCharSet(aIndex, CharSet, Struct, Mode);
	}
}


void InitMakePreview() // OK
{
	SetByte(0x0052CDAF + 2, 50); // Remove Wings Level 3 

	SetCompleteHook(0xFF, 0x00472B44, &MakePreviewCharSet);
	SetCompleteHook(0xFF, 0x00673627, &MakePreviewCharSet);
	SetCompleteHook(0xFF, 0x00679745, &MakePreviewCharSet);
	SetCompleteHook(0xFF, 0x0067A90F, &MakePreviewCharSet);
	SetCompleteHook(0xFF, 0x0067B241, &MakePreviewCharSet);
	SetCompleteHook(0xFF, 0x0069A0E8, &MakePreviewCharSet);
	SetCompleteHook(0xFF, 0x0069CB5F, &MakePreviewCharSet);
}