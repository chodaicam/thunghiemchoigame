#pragma once

void InitCommon();
void CalcFPS();
void CharacterCreationLevel();
void FixChasingAttackMovement();
void CheckTickCount();
void Summon();
int LevelConvert(BYTE Level);
void cGuild(int a1, int a2, char* a3);
void HideDragonRight(DWORD Img, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, int a9, int a10, GLfloat a11);

#define ErrorDir			"Data/Logs"
#define DumpLog				"Data/Logs/Error.dmp"
#define ErrorLog			"Data/Logs/Error.log"
extern char WindowName[128];