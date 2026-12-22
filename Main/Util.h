#pragma once

void SetByte(DWORD offset, BYTE value);
void SetWord(DWORD offset, WORD value);
void SetDword(DWORD offset, DWORD value);
void SetFloat(DWORD offset, float value);
void SetDouble(DWORD offset, double value);
void SetCompleteHook(BYTE head, DWORD offset, ...);
void MemoryCpy(DWORD offset, void* value, DWORD size);
void MemorySet(DWORD offset, DWORD value, DWORD size);
void VirtualizeOffset(DWORD offset, DWORD size);
void PacketArgumentEncrypt(char* out_buff, char* in_buff, int size);
char* ConvertModuleFileName(char* name);
void ErrorMessageBox(char* message, ...);
char* GetHardwareId();
int GetRegInt(char* SubKey);
char* GetRegChar(char* SubKey);
void SetExperienceTable(int MaxLevel, int ConstA, int ConstB, int DeleteLevel);
void Console(int color, char* text, ...);
bool CheckMouse(int a1, int a2, int a3, int a4);
void ChangeAddress(DWORD Addr, DWORD AddrNew);
void SetCursorFocus(int state);
bool CheckMouseIn(int PosX, int PosY, int Width, int Height);
bool CheckButtonPressed(int x, int y, int w, int h);
void DrawItemIMG(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse);
float getX(float x);
float getY(float y);
bool IsCursorInZone(short x, short y, short x2, short y2);
void SetFontType(int type);
float ImgCenterScreenPosX(float Size);
float ImgCenterScreenPosY(float Size);
DWORD WriteMemory(const LPVOID lpAddress, const LPVOID lpBuf, const UINT uSize);
DWORD SetRange(const LPVOID dwAddress, const USHORT wCount, const BYTE btValue);

template<typename FuncType>
DWORD FuncToDWORD(FuncType Func)
{
	union FunctionPointerConverter
	{
		FuncType Func;
		DWORD functionAddress;
	};

	FunctionPointerConverter converter;
	converter.Func = Func;
	return converter.functionAddress;
};