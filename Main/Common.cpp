#include "stdafx.h"
#include "Common.h"
#include "Attack.h"
#include "ItemMove.h"
#include "Notice.h"
#include "Offset.h"
#include "Protect.h"
#include "Protocol.h"
#include "Util.h"

char WindowName[128];

BYTE Joints[12920000]; // struct size to 5000 joints.

DWORD dwBuffValues[] =
{
	// 168
	0x4, // Greater Damage
	0x8, // Greater Defense
	0x10, // Greater Life
	0x100, // Mana
	0x200, // Brand (Position 18 of Skill2.ozj)
	0x800, // Critical Damage (Position 7 of Skill2.ozj)
	0x1000, // Stern (Position 10 of Skill2.ozj) -> Blocks the movement
	0x2000, // Swell Mana (Position 12 of Skill2.ozj) -> Increase max mana
	0x4000, // Invisibility (Position 13 of Skill2.ozj) -> GM Hide mode
	0x8000, // Bless Potion (Position 0 of statusicon.ozj)
	0x10000, // Soul Potion (Position 1 of statusicon.ozj)
	// 172
	0x1, // Blessing of Jack o Lantern (Position 2 of statusicon.ozj)
	0x2, // Rage of Jack o Lantern (Position 3 of statusicon.ozj)
	0x4, // Scream of Jack o Lantern (Position 4 of statusicon.ozj)
	0x8, // Food of Jack o Lantern (Position 5 of statusicon.ozj)
	0x10, // Drink of Jack o Lantern (Position 6 of statusicon.ozj)
	0x20, // Seal of Ascension (Position 8 of statusicon.ozj)
	0x40, // Seal of Wealth (Position 9 of statusicon.ozj)
	0x80, // Seal of Sustenance (Position 10 of statusicon.ozj)
	0x40000, // Spell of Protection (Position 11 of statusicon.ozj)
	0x80000, // Spell of Restriction (Position 12 of statusicon.ozj)
};

BYTE btBuffIndexs[] =
{
	// 168
	0x1C, // Greater Damage
	0x1B, // Greater Defense
	0x30, // Greater Life
	0x10, // Mana
	0x4B, // Brand (Position 18 of Skill2.ozj)
	0x40, // Critical Damage (Position 7 of Skill2.ozj)
	0x43, // Stern (Position 10 of Skill2.ozj) -> Blocks the movement
	0x45, // Swell Mana (Position 12 of Skill2.ozj) -> Increase max mana
	0x46, // Invisibility (Position 13 of Skill2.ozj) -> GM Hide mode
	0x0CB, // Bless Potion (Position 0 of statusicon.ozj)
	0x0CC, // Soul Potion (Position 1 of statusicon.ozj)
	// 172
	0x0CD, // Blessing of Jack o Lantern (Position 2 of statusicon.ozj)
	0x0CE, // Rage of Jack o Lantern (Position 3 of statusicon.ozj)
	0x0CF, // Scream of Jack o Lantern (Position 4 of statusicon.ozj)
	0x0D0, // Food of Jack o Lantern (Position 5 of statusicon.ozj)
	0x0D1, // Drink of Jack o Lantern (Position 6 of statusicon.ozj)
	0x0D2, // Seal of Ascension (Position 8 of statusicon.ozj)
	0x0D3, // Seal of Wealth (Position 9 of statusicon.ozj)
	0x0D4, // Seal of Sustenance (Position 10 of statusicon.ozj)
	0x0D5, // Spell of Protection (Position 11 of statusicon.ozj)
	0x0D6, // Spell of Restriction (Position 12 of statusicon.ozj)
};

void InitCommon() // OK
{
	if(gProtect.m_MainInfo.IncreaseFPSSwitch != 0)
	{
		SetByte(0x00662716+6, 0x1E);
	}

	SetCompleteHook(0xE8,0x00661A9C,&CalcFPS);

	SetCompleteHook(0xE9,0x00403262,&CharacterCreationLevel);
	
	SetCompleteHook(0xE9,0x005430D2,&FixChasingAttackMovement);

	SetCompleteHook(0xE9,0x0066271F,&CheckTickCount);

	SetCompleteHook(0xE8,0x0069FE9D,&GCPeriodicEffectRecv);

	SetCompleteHook(0xE8,0x0059F3FC,&HideDragonRight);

	SetByte(0x004C987A + 3, (BYTE)(sizeof(dwBuffValues) / sizeof(int))); // Change for size
	SetByte(0x004C9884 + 3, 11);										 // Change compare value for character struct
	SetDword(0x004C98AA + 3, (DWORD)&dwBuffValues);						 // Redirect the array reference
	SetDword(0x004C98B4 + 3, (DWORD)&dwBuffValues);						 // Redirect the array reference
	SetDword(0x004C98EF + 2, (DWORD)&btBuffIndexs);						 // Redirect the array reference
	SetDword(0x004C9933 + 2, (DWORD)&btBuffIndexs);						 // Redirect the array reference
	
	if (gProtect.m_MainInfo.EnableGuildLogo != 0)
	{
		SetCompleteHook(0xE8, 0x0059F307, &cGuild);
	}

	//==============================================
	// ENABLE SUPORTE +15
	//==============================================	
	//================================
	// fumaça dos sets fixada em + 15
	//================================
	SetByte(0x00518D4F, 0x0D);
	SetByte(0x00518D85, 0x0D);
	//================================
	// extensão até + 16
	//================================
	SetByte(0x00627BDE, 0x10);
	//=================================
	// extensão ate + 15 defesa, danos, 
	// etc..., alteração da variavel até + 11
	//=================================
	SetByte(0x005357DE + 3, 0x0B);
	SetByte(0x005357E4 + 3, 0x0B);
	SetByte(0x0053580D + 2, 0x0B);

	SetByte(0x00535909 + 3, 0x0B);
	SetByte(0x0053590F + 3, 0x0B);
	SetByte(0x00535938 + 2, 0x0B);

	SetByte(0x00535A2B + 3, 0x0B);
	SetByte(0x00535A31 + 3, 0x0B);
	SetByte(0x00535A57 + 2, 0x0B);

	SetByte(0x00535B3C + 3, 0x0B);
	SetByte(0x00535B42 + 3, 0x0B);
	SetByte(0x00535B68 + 2, 0x0B);

	SetByte(0x00535CE5 + 3, 0x0B);
	SetByte(0x00535CEB + 3, 0x0B);

	SetByte(0x00535D23 + 3, 0x0B);
	SetByte(0x00535D29 + 3, 0x0B);

	SetByte(0x00535D6B + 3, 0x0B);
	SetByte(0x00535D71 + 3, 0x0B);

	SetByte(0x00535D99 + 3, 0x0B);
	SetByte(0x00535D9F + 3, 0x0B);
	SetByte(0x00535DE4 + 2, 0x0B);
	SetByte(0x00535E50 + 2, 0x0B);

	SetByte(0x00535EC7 + 3, 0x0B);
	SetByte(0x00535ECD + 3, 0x0B);
	SetByte(0x00535EF6 + 2, 0x0B);

	if (gProtect.m_MainInfo.EnableSkillSiege != 0)
	{
		//==============================================
		// Skill Siege
		//==============================================
		SetByte(0x00599736, 0x00);
		SetByte(0x0059973B, 0x00);
		SetByte(0x00599740, 0x00);
		SetByte(0x00599745, 0x00);
		SetByte(0x0059974A, 0x00);
		SetByte(0x0059974F, 0x00);

		SetByte(0x00599C31, 0x00);
		SetByte(0x00599C36, 0x00);
		SetByte(0x00599C3B, 0x00);
		SetByte(0x00599C40, 0x00);
		SetByte(0x00599C45, 0x00);
		SetByte(0x00599C4A, 0x00);
	}
	//==============================================
	// Fix Asas 1 FULL
	//==============================================
	SetByte(0x005363BF + 1, 0x00);
	SetByte(0x005B8443 + 3, 0x00);

	//==============================================
	// Change Folder Log Error
	//==============================================
	_mkdir(ErrorDir);
	char cTempLog[40] = ErrorLog;
	DWORD* offsetLog = (DWORD*)(0x0078029C);
	memset(&offsetLog[0], 0, 40);
	memcpy(&offsetLog[0], cTempLog, strlen(cTempLog));

	char cTempDump[40] = DumpLog;
	DWORD* offsetDump = (DWORD*)(0x0077E96C);
	memset(&offsetDump[0], 0, 40);
	memcpy(&offsetDump[0], cTempDump, strlen(cTempDump));

	//==============================================
	// Evo Skin Fix
	//==============================================
	SetDword(0x0052BEDD + 3, 624);
	SetDword(0x0052BF20 + 3, 656);
	SetDword(0x0052BF62 + 3, 688);
	SetDword(0x0052BFA4 + 3, 720);

	//==============================================
	// Chat Whisper Color Change
	//==============================================
	SetByte(0x0647496 + 1, 0x04);

	//==============================================
	// Item Obtain Color Change
	//==============================================
	SetByte(0x0684133 + 1, 0x02);

	//==============================================
	// Quest Itens
	//==============================================
	SetByte(0x5E5E23, 0xEB);
	SetByte(0x5E5E2F, 0xEB);

	//==============================================
	// Fix Bug Visual no Halloween Ring
	//==============================================
	MemorySet(0x00621EC9, 0x90, 0x5);

	//==============================================
	// Global Message Expanded
	//==============================================
	SetWord(0x0053E26C + 2, 0x4B0);

	if (gProtect.m_MainInfo.EnableHPPosition != 0)
	{
		//==============================================
		// Posición de los números de Vida y Mana
		//==============================================
		SetFloat(0x005A0967 + 1, 120); // Life X 
		SetFloat(0x005A0962 + 1, 452); // Life Y 
		SetFloat(0x005A098E + 1, 545); // Mana X 
		SetFloat(0x005A0987 + 1, 452); // Mana Y 
	}

	SetByte(0x0040AB28 + 3, 9);					// Fix Warewolf Quarter Window

	MemorySet(0x005A17AC, 0x90, 6);				// [#] Correção posição nome summon (elf)Change summon name position (elf)
	SetCompleteHook(0xE9, 0x005A1789, &Summon);	// [#] Correção de cor do nome do summon (elf) ao equipar pet

	SetCompleteHook(0xE9, 0x0052C101, &LevelConvert);

	ChangeAddress(0x00618FBB + 2, (int)&Joints);
	ChangeAddress(0x006C4781 + 2, (int)&Joints);
	ChangeAddress(0x006CBA58 + 2, (int)&Joints);
	ChangeAddress(0x006CBB01 + 2, (int)&Joints);
	ChangeAddress(0x006D959D + 2, (int)&Joints);
	ChangeAddress(0x006D95F8 + 2, (int)&Joints);
	SetDword(0x00618FA9 + 3, 5000);
	SetDword(0x006C476B + 3, 5000);
	SetDword(0x006CBA42 + 3, 5000);
	SetDword(0x006CBAEF + 3, 5000);
	SetDword(0x006D958B + 3, 5000);
	SetDword(0x006D95E2 + 3, 5000);

	// [#] Correção de personagem usar skill sem arma
	SetWord(0x0052CC12 + 2, 0xFFF);
	SetWord(0x0052CC83 + 2, 0xFFF);
	SetWord(0x005BC872 + 2, 0xFFF);
	SetWord(0x005BCE86 + 2, 0xFFF);

	// - Halloween Ring
	MemorySet(0x621EC9, 0x90, 0x5);

	// - Non-PvP
	MemorySet(0x76B8A0, 0x90, 0x9);
	MemorySet(0x76B8B8, 0x90, 0x9);

	
	if (gProtect.m_MainInfo.EnableRecuo != 0)
	{
		SetByte(0x0050CFB8, 0xC3); // Fix Recuo
	}
}

void CalcFPS() // OK
{
	if(gProtect.m_MainInfo.IncreaseFPSSwitch != 0)
	{
		*(int*)0x0077ECE8 += 9;
	}

	((void(*)())0x004FFC66)();

	if(*(DWORD*)(MAIN_SCREEN_STATE) == 5)
	{
		ScrollNotice();

		RightClickMove();

		if(WindowName[0] == 0)
		{
			SetWindowText(*(HWND*)(MAIN_WINDOW),gProtect.m_MainInfo.WindowName);
		}
		else
		{
			SetWindowText(*(HWND*)(MAIN_WINDOW),WindowName);
		}

		if(CustomAttack != 0)
		{
			if((Attacking != -1 || MouseRButton || MouseRButtonPush) && !MouseOnWindow)
			{
				CustomAttack = 0;

				PBMSG_HEAD pMsg;

				pMsg.set(0x04,sizeof(pMsg));

				DataSend((BYTE*)&pMsg,pMsg.size);
			}
		}
	}
	else
	{
		ClearNotice();
		CustomAttack = 0;
		WindowName[0] = 0;
		SetWindowText(*(HWND*)(MAIN_WINDOW),gProtect.m_MainInfo.WindowName);
	}
}

__declspec(naked) void CharacterCreationLevel() // OK
{
	static DWORD CheckCreateClassAddress1 = 0x004032D3;
	static DWORD CheckCreateClassAddress2 = 0x00404090;
	
	_asm
	{
		Push 0x01
		Mov Eax,[Ebp-0x0C]
		Lea Ecx,[Eax+0xE0*0+0x270]
		Call[CheckCreateClassAddress2]
		Push 0x01
		Mov Eax,[Ebp-0x0C]
		Lea Ecx,[Eax+0xE0*1+0x270]
		Call[CheckCreateClassAddress2]
		Push 0x01
		Mov Eax,[Ebp-0x0C]
		Lea Ecx,[Eax+0xE0*2+0x270]
		Call[CheckCreateClassAddress2]
		Movzx Edx,Byte Ptr Ds:[0x07B0274C]
		And Edx,0x04
		Sar Edx,0x02
		Push Edx
		Mov Eax,[Ebp-0x0C]
		Lea Ecx,[Eax+0xE0*3+0x270]
		Call[CheckCreateClassAddress2]
		Movzx Edx,Byte Ptr Ds:[0x07B0274C]
		And Edx,0x02
		Sar Edx,0x01
		Push Edx
		Mov Eax,[Ebp-0x0C]
		Lea Ecx,[Eax+0xE0*4+0x270]
		Call[CheckCreateClassAddress2]
		Jmp[CheckCreateClassAddress1]
	}
}

void __declspec(naked) FixChasingAttackMovement()
{
	static DWORD FixChasingAttackMovementAddress1 = 0x005430D9;
	static DWORD FixChasingAttackMovementAddress2 = 0x005567B0;

	_asm
	{
		Mov Byte Ptr[Edi+0x3B1],5
		Push Edi
		Push Edi
		Call[FixChasingAttackMovementAddress2]
		Add Esp,0x08
		Jmp[FixChasingAttackMovementAddress1]
	}
}

void __declspec(naked) CheckTickCount() // OK
{
	static DWORD CheckTickCountAddress1 = 0x00662725;

	_asm
	{
		Push 1
		Call Dword Ptr Ds:[Sleep]
		Call Dword Ptr Ds:[GetTickCount]
		Jmp[CheckTickCountAddress1]
	}
}

void HideDragonRight(DWORD Img, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, int a9, int a10, GLfloat a11)
{
	if (CheckWindow(WINDOWS_INVENTORY) || CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_QUEST) || CheckWindow(WINDOWS_COMMAND) || CheckWindow(WINDOWS_GUILD) || CheckWindow(WINDOWS_PARTY))
	{
		return;
	}

	pDrawImage(Img, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

void cGuild(int a1, int a2, char* a3)
{
	int Result = *(DWORD*)(a3 + 628);

	int Guild = 1;

	if (*(BYTE*)(Result + 928) == 255)
	{
		Guild = 0;
	}

	if (Guild != 0)
	{
		CreateGuildMark(*(WORD*)(Result + 554), 1);

		RenderBitmap(0x22, a1 - 18, a2 + 2, 16.0, 16.0, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
	}

	RenderBoolean(a1, a2, a3);
}

void __declspec(naked) Summon() // OK
{
	static DWORD Back = 0x5A178E;
	static DWORD Function = 0x5BC030;

	__asm
	{
		PUSHAD;
	}

	glColor3f(1.0f, 1.0f, 1.0f);

	__asm
	{
		POPAD;
		CALL Function;
		JMP Back;
	}
}

int LevelConvert(BYTE Level)
{
	switch (Level)
	{
		case 0:return 0; break;
		case 1:return 3; break;
		case 2:return 5; break;
		case 3:return 7; break;
		case 4:return 9; break;
		case 5:return 11; break;
		case 6:return 13; break;
		case 7:return 15; break;
	}

	return 0;
}