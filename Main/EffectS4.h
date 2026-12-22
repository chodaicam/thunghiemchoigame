#pragma once

#define ITEM_INTER					649
#define ITEM(x, y)					((x * 512) + y)
#define ITEM2(x, y)					((x * 512) + y + ITEM_INTER)
#define Naked(Function)				void __declspec(naked) Function()
#define RenderMesh					((void(__thiscall*)(int This, int a2, int a3, GLfloat alpha, int a5, float a6, float a7, float a8, int a9)) 0x00502F50)//516430

//Efectos Estaticos - Dinamicos
#define RenderLinkObject			((void(__cdecl*)(float a1, float a2, float a3, int a4, int a5, signed int a6, int a7, int a8, char a9, char a10, int a11)) 0x0051CBC4)//53013E
#define Joint(x)					((0x30 * x) + 0x694982C)//69C416C
#define _TransformPosition         	((int(__thiscall*)(int This, int a2, vec3_t WorldPos, vec3_t Bone1, bool a5)) 0x005020D9)//5155B9
#define CreateSprite              	((int(__cdecl*)(int a1, vec3_t Bone1, float size, vec3_t color, int ObjPos, float, int)) 0x006EE878)//592E28


#define CreateParticle				((int(__cdecl*)(int a1, vec3_t Bone1, int a3, vec3_t color, int a5, float size, int a7)) 0x006DA9C1)//57EB91
#define CreateEffect				((int(__cdecl*)(int a4, vec3_t Bone1, int a6, vec3_t color, int a8, int a9, __int16 a10, __int16 a11, __int16 a12, __int16 a13, float a14, __int16 a1)) 0x006A7FB0)//547780
#define CreateJoint					((void(__cdecl*)(signed int a1, vec3_t a2, vec3_t a3, int a4, int a5, int a6, float a7, __int16 a8, char a9, char a10, int a11, int a12)) 0x006C4750)//6B74A4
#define RLoadImagesJPG				((char(__cdecl*)(int a1, int a2, int a3, int a4, int a5, int a6)) 0x006F9D4F)//6D42FB
#define LoadBitmapJPG				((int(__cdecl*)(char * Folder, int Code, int Arg3, int Arg4, int Arg5, int Arg6)) 0x006F9D4F)//6D42FB
#define absf						((double(__cdecl*)(float a1)) 0x00644101)//6B8704

//WIZARD
#define Flameberge					ITEM2(0,26)
#define Breaker						ITEM2(0,27)
#define Blast					    ITEM2(0,37)
#define RuneBastard					ITEM2(0,28)
#define Frost						ITEM2(2,16)
#define Absolute					ITEM2(2,17)
#define MaceKing					ITEM2(2,19)
#define Thunder					    ITEM2(2,21)
#define Deadly						ITEM2(5,30)
#define Inberial					ITEM2(5,31)
#define CrimsonGlory				ITEM2(6,17)
#define Salamander					ITEM2(6,18)
#define FrostBarrier				ITEM2(6,19)
#define Guardian					ITEM2(6,20)
#define Cross						ITEM2(6,21)

class CEffect
{
public:
	void Load();

private:

};

extern CEffect gCEffect;