#pragma once

#include "Protocol.h"

struct CG_SENDPACKAGE_SEND
{
	PSBMSG_HEAD Head;
	int Type;
};


#define INVENTORY_WEAR_SIZE 12
#define GetChangeUp(x) (((x>>4)&0x01)?3:(((x>>3)&0x01)?2:1))
#define PointerDeleteItem ((void(__cdecl*)(int,WORD*,int))0x005BE1B0)
#define SendRequestEquipmentItem ((bool(_cdecl*)(int,int,int,int))0x004F28E0)
#define DeleteEquippingEffect ((void(*)(DWORD))0x0052B8BF)
#define DeleteBugOrPet ((void(*)(DWORD))0x004E54E0)
#define DeletePetRaven ((void(*)(DWORD))0x004AA62A)
#define DeleteWingEffect ((void(_cdecl*)(DWORD,DWORD,int))0x0051249A)
#define GetItemEquiped(x) (*(DWORD*)(MAIN_STRUCT_SERIAL)+(2932+(68*x)))
#define GetItemEquipedIndex(x) (*(WORD*)(GetItemEquiped(x)))
#define InventoryMap (&*(WORD*)0x07671100)
#define InventoryBackup *(DWORD*)(0x07672DC0)
#define EquipmentItem *(bool*)(0x007672F41)
#define PointerSlot *(DWORD*)(0x0766DF8C)
#define ItemTarget *(DWORD*)(0x07672EB0)
#define PickedItem *(DWORD*)(0x07641800)
#define SlotType *(DWORD*)(0x07672F30)
#define InventorySlot *(DWORD*)(0x07672F34)
#define ItemSelect *(WORD*)(0x07641D90)

void InitItemMove();
void RightClickMove();
bool AutoMoveItem(int x,int y,DWORD inventory,int width,int height);
BYTE InventoryRectCheck(int x,int y,int width,int height);
BYTE GetInventoryEmptySlot(int ItemIndex);
BYTE GetInventoryWearSlot(int ItemIndex);
void SendPackage(int Type);