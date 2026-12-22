#include "stdafx.h"
#include "EFfectS4.h"
#include "Offset.h"
#include "Util.h"
#include "zzzMathLib.h"

// ---------------------------------------------------------------------------------------------
CEffect gCEffect;
// ---------------------------------------------------------------------------------------------
// ----
DWORD dwItemId;
DWORD dwWingThis;
DWORD dwWingStyle;
DWORD dwWingEff;
// ----
DWORD dwCustomItemGlowJmp00 = 0x0061D3CB;
DWORD dwCustomItemGlowJmp01 = 0x0061D3BF;
// ----
Naked(CustomItemGlow)
{
	_asm
	{
		// ----
		MOV EAX, DWORD PTR SS : [EBP + 0x10]
		MOV dwItemId, EAX
		// ----
		MOV EDX, DWORD PTR SS : [EBP + 0x8]
		MOV dwWingThis, EDX
		// ----
		MOV EAX, DWORD PTR SS : [EBP + 0xC]
		MOV dwWingStyle, EAX
		// ----
	}

	if (dwItemId == Flameberge)
	{
		// ----
		glColor3fv((GLfloat*)(dwWingThis + 72));
		// ----
		RenderMesh(dwWingThis,
			0,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			2,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			2,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		*(float*)(dwWingThis + 72) = 1.0;
		*(float*)(dwWingThis + 76) = 0.0;
		*(float*)(dwWingThis + 80) = 0.2;
		RenderMesh(dwWingThis,
			1,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			1,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		*(float*)(dwWingThis + 72) = 1.0;
		*(float*)(dwWingThis + 76) = 1.0;
		*(float*)(dwWingThis + 80) = 1.0;
		RenderMesh(dwWingThis,
			1,
			70,
			*(GLfloat*)(dwWingStyle + 424),
			1,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			3,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			3,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			4,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			4,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		float v407 = ((int)(timeGetTime() * 0.05) % 16 / 4) * 0.25;
		RenderMesh(dwWingThis,
			5,
			66,
			1.0,
			5,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			v407,
			-1);

		_asm
		{
			//---
			JMP dwCustomItemGlowJmp01
		}
	}
	if (dwItemId == Breaker)
	{
		// ----
		glColor3fv((GLfloat*)(dwWingThis + 72));
		// ----
		RenderMesh(dwWingThis,
			0,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			1,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			1,
			70,
			*(GLfloat*)(dwWingStyle + 424),
			1,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);

		_asm
		{
			//---
			JMP dwCustomItemGlowJmp01
		}
	}
	if (dwItemId == Inberial)
	{
		// ----
		glColor3fv((GLfloat*)(dwWingThis + 72));
		// ----
		RenderMesh(dwWingThis,
			0,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			1,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			1,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		float v40 = sinf(timeGetTime() * 0.001000000047497451);
		float v41 = fabs(v40);
		RenderMesh(dwWingThis,
			0,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			0,
			v41,
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			319);
		_asm
		{
			//---
			JMP dwCustomItemGlowJmp01
		}
	}
	if (dwItemId == CrimsonGlory)
	{
		// ----
		glColor3fv((GLfloat*)(dwWingThis + 72));
		// ----
		RenderMesh(dwWingThis,
			0,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			1,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			1,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			2,
			70,
			*(GLfloat*)(dwWingStyle + 424),
			2,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);

		_asm
		{
			//---
			JMP dwCustomItemGlowJmp01
		}
	}
	if (dwItemId == FrostBarrier)
	{
		// ----
		glColor3fv((GLfloat*)(dwWingThis + 72));
		// ----
		RenderMesh(dwWingThis,
			0,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		RenderMesh(dwWingThis,
			1,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			1,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		float v40 = sinf(timeGetTime() * 0.001000000047497451);
		float v41 = absf(v40);
		RenderMesh(dwWingThis,
			2,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			2,
			v41,
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);

		_asm
		{
			//---
			JMP dwCustomItemGlowJmp01
		}
	}
	if (dwItemId == Cross)
	{
		// ----
		glColor3fv((GLfloat*)(dwWingThis + 72));
		// ----
		RenderMesh(dwWingThis,
			0,
			2,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);
		float v407 = ((int)timeGetTime() % 2000) * 0.25;
		RenderMesh(dwWingThis,
			1,
			70,
			*(GLfloat*)(dwWingStyle + 424),
			*(DWORD*)(dwWingStyle + 148),
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			v407,
			-1);
		RenderMesh(dwWingThis,
			2,
			66,
			*(GLfloat*)(dwWingStyle + 424),
			2,
			*(float*)(dwWingStyle + 152),
			*(float*)(dwWingStyle + 156),
			*(float*)(dwWingStyle + 160),
			-1);

		_asm
		{
			//---
			JMP dwCustomItemGlowJmp01
		}
	}
	// ----
	_asm
	{
		//---
		CMP DWORD PTR SS : [EBP + 0x10] , 0x1AAD
		JMP dwCustomItemGlowJmp00
	}
}

void __declspec (naked) NOGlow1()
{
	static DWORD Return = 0x0062356D;
	static DWORD CALL = 0x005059D2;
	static DWORD JMP = 0x00623674;
	// ----
	_asm
	{
		CMP DWORD PTR SS : [EBP + 0x10] , 0x29E
		JNZ NOGlow1Prop_Label1
		MOV EDX, DWORD PTR SS : [EBP + 0x20]
		PUSH EDX
		PUSH 0
		MOV EAX, DWORD PTR SS : [EBP + 0xC]
		MOV ECX, DWORD PTR DS : [EAX + 0xA0]
		PUSH ECX
		MOV EDX, DWORD PTR SS : [EBP + 0xC]
		MOV EAX, DWORD PTR DS : [EDX + 0x9C]
		PUSH EAX
		MOV ECX, DWORD PTR SS : [EBP + 0xC]
		MOV EDX, DWORD PTR DS : [ECX + 0x98]
		PUSH EDX
		MOV EAX, DWORD PTR SS : [EBP + 0xC]
		MOV ECX, DWORD PTR DS : [EAX + 0x94]
		PUSH ECX
		MOV EDX, DWORD PTR SS : [EBP + 0x14]
		PUSH EDX
		MOV EAX, DWORD PTR SS : [EBP + 0x18]
		PUSH EAX
		MOV ECX, DWORD PTR SS : [EBP + 0x8]
		CALL CALL
		JMP JMP
		// ----
		NOGlow1Prop_Label1 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Flameberge
			JNZ NOGlow1Prop_Label2
			MOV EDX, DWORD PTR SS : [EBP + 0x20]
			PUSH EDX
			PUSH 5 //<<Grupo de la Textura
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0xA0]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x9C]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x98]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x94]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0x14]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x18]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow1Prop_Label2 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Breaker
			JNZ NOGlow1Prop_Label3
			MOV EDX, DWORD PTR SS : [EBP + 0x20]
			PUSH EDX
			PUSH 1 //<<Grupo de la Textura
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0xA0]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x9C]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x98]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x94]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0x14]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x18]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow1Prop_Label3 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Blast
			JNZ NOGlow1Prop_Label4
			MOV EDX, DWORD PTR SS : [EBP + 0x20]
			PUSH EDX
			PUSH 1 //<<Grupo de la Textura
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0xA0]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x9C]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x98]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x94]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0x14]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x18]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow1Prop_Label4 :
		// ----
		// ---
		CMP DWORD PTR SS : [EBP + 0x10] , FrostBarrier
			JNZ NOGlow1Prop_Label5
			MOV EDX, DWORD PTR SS : [EBP + 0x20]
			PUSH EDX
			PUSH 2 //<<Grupo de la Textura
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0xA0]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x9C]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x98]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x94]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0x14]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x18]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow1Prop_Label5 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Cross
			JNZ NOGlow1Prop_Label6
			MOV EDX, DWORD PTR SS : [EBP + 0x20]
			PUSH EDX
			PUSH 1 //<<Grupo de la Textura
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0xA0]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x9C]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x98]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x94]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0x14]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x18]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow1Prop_Label6 :
		// ----
	NOGlow1Prop_LabelReturn:
		// ----
		JMP Return
	}
}

void __declspec (naked) NOGlow2()
{
	static DWORD Return = 0x0062356D;
	static DWORD CALL = 0x005059D2;
	static DWORD JMP = 0x0062392D;
	// ----
	_asm
	{
		CMP DWORD PTR SS : [EBP + 0x10] , 0x29E
		JNZ NOGlow2Prop_Label1
		MOV EAX, DWORD PTR SS : [EBP + 0x20]
		PUSH EAX
		PUSH 0
		MOV ECX, DWORD PTR SS : [EBP + 0xC]
		MOV EDX, DWORD PTR DS : [ECX + 0xA0]
		PUSH EDX
		MOV EAX, DWORD PTR SS : [EBP + 0xC]
		MOV ECX, DWORD PTR DS : [EAX + 0x9C]
		PUSH ECX
		MOV EDX, DWORD PTR SS : [EBP + 0xC]
		MOV EAX, DWORD PTR DS : [EDX + 0x98]
		PUSH EAX
		MOV ECX, DWORD PTR SS : [EBP + 0xC]
		MOV EDX, DWORD PTR DS : [ECX + 0x94]
		PUSH EDX
		MOV EAX, DWORD PTR SS : [EBP + 0x14]
		PUSH EAX
		MOV ECX, DWORD PTR SS : [EBP + 0x18]
		PUSH ECX
		MOV ECX, DWORD PTR SS : [EBP + 0x8]
		CALL CALL
		JMP JMP
		// ----
		NOGlow2Prop_Label1 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Flameberge
			JNZ NOGlow2Prop_Label2
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 5 //<<Grupo de la Textura
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label2 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Breaker
			JNZ NOGlow2Prop_Label3
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 1 //<<Grupo de la Textura
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label3 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Blast
			JNZ NOGlow2Prop_Label4
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 1 //<<Grupo de la Textura
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label4 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , FrostBarrier
			JNZ NOGlow2Prop_Label5
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 2 //<<Grupo de la Textura
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label5 :
		// ----
		CMP DWORD PTR SS : [EBP + 0x10] , Cross
			JNZ NOGlow2Prop_Label6
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 1 //<<Grupo de la Textura
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label6 :
		CMP DWORD PTR SS : [EBP + 0x10] , Thunder
			JNZ NOGlow2Prop_Label7
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 1 //<<Grupo de la Textura :1
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label7 :

		CMP DWORD PTR SS : [EBP + 0x10] , ITEM2(00, 035)
			JNZ NOGlow2Prop_Label8
			MOV EAX, DWORD PTR SS : [EBP + 0x20]
			PUSH EAX
			PUSH 2 //<<Grupo de la Textura
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0xA0]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0xC]
			MOV ECX, DWORD PTR DS : [EAX + 0x9C]
			PUSH ECX
			MOV EDX, DWORD PTR SS : [EBP + 0xC]
			MOV EAX, DWORD PTR DS : [EDX + 0x98]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0xC]
			MOV EDX, DWORD PTR DS : [ECX + 0x94]
			PUSH EDX
			MOV EAX, DWORD PTR SS : [EBP + 0x14]
			PUSH EAX
			MOV ECX, DWORD PTR SS : [EBP + 0x18]
			PUSH ECX
			MOV ECX, DWORD PTR SS : [EBP + 0x8]
			CALL CALL
			JMP JMP
			// ----
			NOGlow2Prop_Label8 :
		// ----
	NOGlow2Prop_LabelReturn:
		// ----
		JMP Return
	}
}

void CRenderLinkObject(float a1, float a2, float a3, int a4, int a5, signed int a6, int a7, int a8, char a9, char a10, int a11)
{
	RenderLinkObject(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
	vec3_t Bone;
	vec3_t Color;
	vec3_t WorldPos;
	int Model = 240 * a6 + *(int*)0x5801AE8;
	Vector(0.0, 0.0, 0.0, WorldPos);
	//
	if (a6 == Flameberge)
	{
		Vector(0.8, 0.6, 0.2, Color);
		_TransformPosition(Model, Joint(11), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.6, Color, a4, 0.0, 0);//1957
		CreateSprite(1707, Bone, 0.6, Color, a4, 0.0, 0);//1957
		Vector(0.3, 0.8, 0.7, Color);
		_TransformPosition(Model, Joint(12), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.5, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(13), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.5, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(12), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.3, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(13), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.3, Color, a4, 0.0, 0);//1957
		Vector(0.9, 0.1, 0.1, Color);
		_TransformPosition(Model, Joint(1), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.8, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.7, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.7, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.7, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(5), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.6, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(6), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(7), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
	}
	if (a6 == Breaker)
	{
		Vector(0.1, 0.9, 0.1, Color);
		_TransformPosition(Model, Joint(0), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.6, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(1), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.6, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(5), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(6), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(7), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.5, Color, a4, 0.0, 0);//201
		for (int i = 1; i < 7; i++)
		{
			if (!(rand() % 4))
			{
				_TransformPosition(Model, Joint(i), WorldPos, Bone, 1);
				CreateParticle(2024, Bone, a4 + 28, Color, 12, 0.5, a4); //2304
			}
		}
	}
	//
	if (a6 == Blast)
	{
		Vector(0.5, 0.73, 1.0, Color);
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(5), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(6), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(7), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(8), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(9), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(10), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		_TransformPosition(Model, Joint(11), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.54, Color, a4, 0.0, 0);//1957
		Vector(0.5, 0.73, 1.0, Color);
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(332, Bone, 0.96, Color, a4, 0.0, 0);
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(332, Bone, 0.45, Color, a4, 0.0, 0);

	}
	if (a6 == RuneBastard)//Rune Bastard Sword
	{
		float v314 = ((double)(rand() % 15) / 30.0) + 0.5;
		Vector(0.1, 0.4, 0.9, Color);
		_TransformPosition(Model, Joint(8), WorldPos, Bone, 1);
		CreateSprite(1834, Bone, 0.4, Color, a4, 0.0, 0);//2084
		CreateSprite(321, Bone, v314, Color, a4, 0.0, 0);//202
		*(float*)(a4 + 64) = Bone[0];
		*(float*)(a4 + 68) = Bone[1];
		*(float*)(a4 + 72) = Bone[2];
		CreateJoint(1815, Bone, Bone, a4 + 28, 17, a4, 25.0, -1, 0, 0, -1, 0);
		_TransformPosition(Model, Joint(9), WorldPos, Bone, 1);
		CreateSprite(1834, Bone, 0.4, Color, a4, 0.0, 0);//2084
		CreateSprite(321, Bone, v314, Color, a4, 0.0, 0);//202
		v314 = ((double)(rand() % 15) / 30.0) + 0.2;
		_TransformPosition(Model, Joint(10), WorldPos, Bone, 1);
		CreateSprite(1834, Bone, 0.15, Color, a4, 0.0, 0);//2084
		CreateSprite(321, Bone, v314, Color, a4, 0.0, 0);//202
		_TransformPosition(Model, Joint(11), WorldPos, Bone, 1);
		CreateSprite(1834, Bone, 0.15, Color, a4, 0.0, 0);//2084
		CreateSprite(321, Bone, v314, Color, a4, 0.0, 0);//202
		Vector(0.0, 0.3, 0.7, Color);
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 1.0, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.8, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.6, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(5), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.4, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(6), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.2, Color, a4, 0.0, 0);//201
		_TransformPosition(Model, Joint(7), WorldPos, Bone, 1);
		CreateSprite(320, Bone, 0.1, Color, a4, 0.0, 0);//201
	}
	if (a6 == Frost)//Frost Mace
	{
		Vector(0.5, 0.8, 0.5, Color);
		_TransformPosition(Model, Joint(11), WorldPos, Bone, 1);
		CreateSprite(321, Bone, 0.2, Color, a4, 0.0, 0);//202
		_TransformPosition(Model, Joint(10), WorldPos, Bone, 1);
		CreateSprite(321, Bone, 0.2, Color, a4, 0.0, 0);//202
		Vector(0.9, 0.1, 0.3, Color);
		_TransformPosition(Model, Joint(9), WorldPos, Bone, 1);
		CreateSprite(321, Bone, 0.2, Color, a4, 0.0, 0);//202
		_TransformPosition(Model, Joint(8), WorldPos, Bone, 1);
		CreateSprite(321, Bone, 0.2, Color, a4, 0.0, 0);//202
		_TransformPosition(Model, Joint(1), WorldPos, Bone, 1);
		CreateSprite(321, Bone, 0.2, Color, a4, 0.0, 0);
		CreateSprite(1707, Bone, 0.8, Color, a4, 0.0, 0);//1759
		Vector(0.5, 0.8, 0.6, Color);
		_TransformPosition(Model, Joint(24), WorldPos, Bone, 1);
		CreateSprite(321, Bone, 0.3, Color, a4, 0.0, 0);//202
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		CreateSprite(323, Bone, 0.5, Color, a4, (double)((signed int)(timeGetTime() * 0.03999999910593033) % 360), 0);//204
		CreateSprite(323, Bone, 0.7, Color, a4, (double)-((signed int)(timeGetTime() * 0.02999999932944775) % 360), 0);//204
		CreateSprite(323, Bone, 0.9, Color, a4, (double)((signed int)(timeGetTime() * 0.01999999955296516) % 360), 0);//204
		if (rand() % 3)
		{
			Vector(0.5, 0.8, 0.8, Color);
			CreateParticle(1917, Bone, a4 + 28, Color, 9, 0.40000001, 0);//2197
		}
		Vector(0.5, 0.8, 0.6, Color);
		for (int i01 = 12; i01 < 15; i01++)
		{
			_TransformPosition(Model, Joint(i01), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 0.2, Color, a4, 0.0, 0);//1759
		}
		for (int i02 = 16; i02 < 20; i02++)
		{
			_TransformPosition(Model, Joint(i02), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 0.3, Color, a4, 0.0, 0);//1759
		}
		for (int i03 = 21; i03 < 23; i03++)
		{
			_TransformPosition(Model, Joint(i03), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 0.4, Color, a4, 0.0, 0);//1759
		}
	}
	if (a6 == Absolute)//Absolute Scepter
	{
		Vector(0.6, 0.5, 0.8, Color);
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		float v294 = (double)(rand() % 10) / 10.0 + 1.0;
		CreateSprite(1707, Bone, v294, Color, a4, 0.0, 0);//1759
		float v86 = timeGetTime() * 0.0007999999797903001;
		float v299 = absf(sinf(v86)) * 0.8 + 0.2000000029802322;
		Vector(v299 * 0.6000000238418579, v299 * 0.5, v299 * 0.800000011920929, Color);
		CreateSprite(1788, Bone, 0.5, Color, a4, 0.0, 0);//2038
		Vector(0.8, 0.8, 0.8, Color);
		float v295 = rand() % 100 / 10 % 3;
		CreateSprite(v295 + 324, Bone, (double)(rand() % 11 - 20) / 100.0 + 0.5, Color, a4, (double)(rand() % 380), 0);//205
		CreateSprite(v295 + 325, Bone, (double)(rand() % 11 - 20) / 100.0 + 0.5, Color, a4, (double)(rand() % 380), 0);//206
		CreateSprite(v295 + 326, Bone, (double)(rand() % 11 - 20) / 100.0 + 0.5, Color, a4, (double)(rand() % 380), 0);//207
		Vector(0.6, 0.5, 0.8, Color);
		v294 = ((double)(rand() % 10) / 5.0) + 1.5;
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, v294, Color, a4, 0.0, 0);//1759
		CreateSprite(1788, Bone, 1.0, Color, a4, 0.0, 0);//2038
		CreateSprite(v295 + 324, Bone, (double)(rand() % 11 - 20) / 50.0 + 0.800000011920929, Color, a4, (double)(rand() % 380), 0);//205
		CreateSprite(v295 + 325, Bone, (double)(rand() % 11 - 20) / 50.0 + 0.800000011920929, Color, a4, (double)(rand() % 380), 0);//206
		CreateSprite(v295 + 326, Bone, (double)(rand() % 11 - 20) / 50.0 + 0.800000011920929, Color, a4, (double)(rand() % 380), 0);//207
	}
	if (a6 == Thunder)//Thunder Bolt
	{
		Vector(0.2, 0.46, 0.9, Color);
		_TransformPosition(Model, Joint(7), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 1.0, Color, a4, 0.0, 0);//1759

		Vector(0.2, 0.46, 0.9, Color);
		CreateSprite(321, Bone, -0.5, Color, a4, 1.0, 0);//202
		CreateSprite(321, Bone, 0.0, Color, a4, 4.0, 0);//202
		CreateSprite(321, Bone, (double)(rand() % 15) / 20.0 + 1.0, Color, a4, 0.0, 0);//202
		CreateSprite(321, Bone, -(double)(rand() % 15) / 20.0 + 1.0, Color, a4, 90.0, 0);//202
		CreateParticle(1733, Bone, a4 + 28, Color, 11, 2.0, 0);//1983

		_TransformPosition(Model, Joint(8), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.3, Color, a4, 0.0, 0);//1759

		Vector(0.2, 0.46, 0.9, Color);
		float v295 = rand() % 100 / 10 % 3;
		CreateSprite(v295 + 324, Bone, (double)(rand() % 11 - 20) / 100.0 + 0.5, Color, a4, (double)(rand() % 380), 0);//205
		CreateSprite(v295 + 325, Bone, (double)(rand() % 11 - 20) / 100.0 + 0.5, Color, a4, (double)(rand() % 380), 0);//206
		CreateSprite(v295 + 326, Bone, (double)(rand() % 11 - 20) / 100.0 + 0.5, Color, a4, (double)(rand() % 380), 0);//207

	}
	if (a6 == Deadly)//Deadly Staff
	{
		Vector(0.8, 0.3, 0.1, Color);
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.8, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(5), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.4, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(6), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.8, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(7), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.8, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(8), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(9), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 0.8, Color, a4, 0.0, 0);//1759
		float v278 = absf(sinf(timeGetTime() * 0.001000000047497451)) * 0.800000011920929 + 0.2000000029802322;
		Vector(v278 * 0.8, v278 * 0.1, v278 * 0.3, Color);
		float v282 = (double)(rand() % 10) / 20.0 + 0.800000011920929;
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		CreateSprite(321, Bone, v282, Color, a4, 0.0, 0);//202
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		CreateSprite(321, Bone, v282, Color, a4, 0.0, 0);//202
		*(float*)(a4 + 64) = Bone[0];
		*(float*)(a4 + 68) = Bone[1];
		*(float*)(a4 + 72) = Bone[2];
		CreateJoint(1815, Bone, Bone, a4 + 28, 17, a4, /*gruesor*/25.0, -1, 0, 0, -1, 0);//luz //2065
	}
	if (a6 == Inberial)//Inberial Staff
	{
		Vector(0.3, 0.3, 0.9, Color);
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.5, Color, a4, 0.0, 0);//1759
		CreateSprite(1707, Bone, 2.5, Color, a4, 0.0, 0);//1759
		_TransformPosition(Model, Joint(4), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 3.0, Color, a4, 0.0, 0);//1759
		Vector(0.7, 0.1, 0.2, Color);
		_TransformPosition(Model, Joint(5), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		Vector(0.9, 0.3, 0.5, Color);
		CreateSprite(321, Bone, 0.8, Color, a4, 0.0, 0);//202
		CreateSprite(1788, Bone, (double)(rand() % 15) / 20.0 + 1.0, Color, a4, 0.0, 0);//2038
		CreateSprite(1788, Bone, -(double)(rand() % 15) / 20.0 + 1.0, Color, a4, 90.0, 0);//2038
		CreateParticle(1733, Bone, a4 + 28, Color, 11, 2.0, 0);
		*(float*)(a4 + 64) = Bone[0];
		*(float*)(a4 + 68) = Bone[1];
		*(float*)(a4 + 72) = Bone[2];
		CreateJoint(1815, Bone, Bone, a4 + 28, 17, a4, 30.0, -1, 0, 0, -1, 0);//2065
		Vector(0.7, 0.7, 0.7, Color);
		CreateSprite(1789, Bone, 2.0, Color, a4, 0.0, 0);//2039
	}
	if (a6 == CrimsonGlory)//Crimson Glory
	{
		Vector(0.8, 0.6, 0.2, Color);
		for (int i = 4; i < 10; i++)
		{
			_TransformPosition(Model, Joint(i), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 1.5, Color, a4, 0.0, 0);//1759
		}
		float v117 = sinf(timeGetTime() * 0.0005000000237487257);
		float v263 = absf(v117);
		Vector(v263 * 1.0, v263 * 1.0, v263 * 1.0, Color);
		_TransformPosition(Model, Joint(1), WorldPos, Bone, 1);
		CreateSprite(1836, Bone, 0.5, Color, a4, 0.0, 0);//2086
		_TransformPosition(Model, Joint(2), WorldPos, Bone, 1);
		CreateSprite(1836, Bone, 0.3, Color, a4, 0.0, 0);//2086
		_TransformPosition(Model, Joint(3), WorldPos, Bone, 1);
		CreateSprite(1836, Bone, 0.3, Color, a4, 0.0, 0);//2086
	}
	if (a6 == Salamander)//Salamander Shield
	{
		Vector(0.9, 0.0, 0.2, Color);
		_TransformPosition(Model, Joint(1), WorldPos, Bone, 1);
		CreateSprite(1707, Bone, 2.0, Color, a4, 0.0, 0);//1759
		Vector(-15.0, 15.0, 0.0, WorldPos);
		_TransformPosition(Model, Joint(1), WorldPos, Bone, 1);
		Vector(1.0, 1.0, 1.0, Color);
		int v130 = rand() % 3;
		if (v130)
		{
			if (v130 == 1)
			{
				CreateParticle(2017, Bone, a4 + 28, Color, 3, 0.69999999, 0);//2297
			}
			else if (v130 == 2)
			{
				CreateParticle(2017, Bone, a4 + 28, Color, 0, 0.69999999, 0);//2297
			}
		}
		else
		{
			CreateParticle(2017, Bone, a4 + 28, Color, 0, 0.69999999, 0);//2297
		}
	}
	if (a6 == Guardian)//Guardian Shield
	{
		float v259 = fabs(sinf(timeGetTime() * 0.001000000047497451)) + 0.1000000014901161;
		Vector(v259 * 0.800000011920929, v259 * 0.300000011920929, v259 * 0.800000011920929, Color);
		for (int i = 1; i < 9; i++)
		{
			_TransformPosition(Model, Joint(i), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 1.5, Color, a4, 0.0, 0);//1759
		}
	}
	if (a6 == Cross)//Cross Shield
	{
		float v255 = fabs(sinf(timeGetTime() * 0.001000000047497451)) + 0.1000000014901161;
		Vector(v255 * 0.2000000029802322, v255 * 0.2000000029802322, v255 * 0.800000011920929, Color);
		for (int i01 = 4; i01 < 7; i01++)
		{
			_TransformPosition(Model, Joint(i01), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 1.2, Color, a4, 0.0, 0);//1759
		}
		Vector(v255 * 0.2000000029802322, v255 * 0.6000000238418579, v255 * 0.6000000238418579, Color);
		for (int i02 = 8; i02 < 13; i02++)
		{
			_TransformPosition(Model, Joint(i02), WorldPos, Bone, 1);
			CreateSprite(1707, Bone, 1.4, Color, a4, 0.0, 0);//1759
		}
	}
}

void __declspec (naked) CWeaponAnimation()
{
	static DWORD Return = 0x0052687C;//00539714
	static DWORD CALL = 0x005268F2;//0053978A
	static float Anim = 1.0;
	// ----
	_asm
	{
		MOV EDX, DWORD PTR SS : [EBP - 0x234]//200
		MOVSX EAX, WORD PTR DS : [EDX]
			CMP EAX, 0x0C8F
				JNZ CWeaponAnimationProp_Label1
				MOV ECX, DWORD PTR SS : [EBP - 0x234]//200
				MOV BYTE PTR DS : [ECX + 0x6] , 0x0
				MOV EDX, DWORD PTR DS : [0x5801AE8]//587C428
				MOV EAX, DWORD PTR DS : [EDX + 0x25920]//24B10
				FLD DWORD PTR DS : [EAX + 0x14]
				FMUL DWORD PTR DS : [0x757918]//7B1840
				MOV ECX, DWORD PTR SS : [EBP - 0x234]//200
				FSTP DWORD PTR DS : [ECX + 0x10]
				JMP CALL
				// ----
				CWeaponAnimationProp_Label1 :
			// ----
			MOV EDX, DWORD PTR SS : [EBP - 0x234]
				MOVSX EAX, WORD PTR DS : [EDX]
				CMP EAX, Frost
					JNZ CWeaponAnimationProp_Label2
					MOV ECX, DWORD PTR SS : [EBP - 0x234]
					MOV BYTE PTR DS : [ECX + 0x6] , 0x0
					MOV EDX, DWORD PTR DS : [0x5801AE8]
					MOV EAX, DWORD PTR DS : [EDX + 0x25920]
					FLD DWORD PTR DS : [EAX + 0x14]
					FMUL DWORD PTR DS : [Anim]
					MOV ECX, DWORD PTR SS : [EBP - 0x234]
						FSTP DWORD PTR DS : [ECX + 0x10]
						JMP CALL
						// ----
						CWeaponAnimationProp_Label2 :
					// ----
					MOV EDX, DWORD PTR SS : [EBP - 0x234]
						MOVSX EAX, WORD PTR DS : [EDX]
						CMP EAX, Absolute
							JNZ CWeaponAnimationProp_Label3
							MOV ECX, DWORD PTR SS : [EBP - 0x234]
							MOV BYTE PTR DS : [ECX + 0x6] , 0x0
							MOV EDX, DWORD PTR DS : [0x5801AE8]
							MOV EAX, DWORD PTR DS : [EDX + 0x25920]
							FLD DWORD PTR DS : [EAX + 0x14]
							FMUL DWORD PTR DS : [Anim]
							MOV ECX, DWORD PTR SS : [EBP - 0x234]
								FSTP DWORD PTR DS : [ECX + 0x10]
								JMP CALL
								// ----
								CWeaponAnimationProp_Label3 :
							// ----
						CWeaponAnimationProp_LabelReturn:
							// ----
							JMP Return
	}
}

void CEffect::Load()
{
	SetCompleteHook(0xE9, 0x0061D3C4, &CustomItemGlow);
	SetCompleteHook(0xE9, 0x00623521, &NOGlow1);
	SetCompleteHook(0xE9, 0x006237B9, &NOGlow2);
	SetCompleteHook(0xE8, 0x00522AAC, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x00522B60, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x00522CB2, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x00525EF9, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x00525F39, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x00526077, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x005261BE, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x0052620B, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x0052629A, &CRenderLinkObject);
	SetCompleteHook(0xE8, 0x0052692D, &CRenderLinkObject);
	SetCompleteHook(0xE9, 0x00526842, &CWeaponAnimation);
}