#include "stdafx.h"
#include "AntiLag.h"
#include "Offset.h"
#include "Util.h"

bool Antilag = true;

void AntilagToggle()
{
	if (!Antilag)
	{
		AntiLagOff();

	}
	else
	{
		AntiLagOn();
	}
}

void AntiLagOn()
{
	Antilag = !Antilag;

	SetByte(0x006DA9C1, 0xC3); // Disamble Dynamic Effects
	SetByte(0x006EE878, 0xC3); // Disamble Static Effects
	SetByte(0x006233B7, 0xC3); // Disamble Glow
	SetByte(0x00634724, 0xC3); // Disamble Skill Effects 1
	SetByte(0x006F0A40, 0xC3); // Disamble Skill Effects 2
	SetByte(0x00642E61, 0xC3); // Disamble some Effects and Skills
	SetByte(0x0051CBC4, 0xC3); // Disamble Wings and Weapons 
	SetByte(0x004F6C78, 0xC3); // Disamble Cloak 
	SetByte(0x005066FE, 0xC3); // Disamble Shadows 
	//SetByte(0x00614DBA, 0xC3); // Disamble Map Objects  

	pDrawMessage("[ANTILAG] - EFFECTS ON", 1);
}

void AntiLagOff()
{
	Antilag = !Antilag;

	SetByte(0x006DA9C1, 0x55); // Enable Dynamic Effects 
	SetByte(0x006EE878, 0x55); // Enable Static Effects 
	SetByte(0x006233B7, 0x55); // Enable Glow 
	SetByte(0x00634724, 0x55); // Enable Skill Effects 1 
	SetByte(0x006F0A40, 0x55); // Enable Skill Effects 2 
	SetByte(0x00642E61, 0x55); // Enable some Effects and Skills 
	SetByte(0x0051CBC4, 0x55); // Enable Wings and Weapons 
	SetByte(0x004F6C78, 0x55); // Enable Cloak 
	SetByte(0x005066FE, 0x55); // Enable Shadows 
	//SetByte(0x00614DBA, 0x55); // Enable Map Objects  


	pDrawMessage("[ANTILAG] - EFFECTS OFF", 1);
}