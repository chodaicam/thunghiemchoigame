#include "stdafx.h"
#include "Util.h"
#include "Offset.h"

DWORD gLevelExperience[1001];

void SetByte(DWORD offset,BYTE value) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,1,PAGE_EXECUTE_READWRITE,&OldProtect);

	*(BYTE*)(offset)=value;

	VirtualProtect((void*)offset,1,OldProtect,&OldProtect);
}

void SetWord(DWORD offset,WORD value) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,2,PAGE_EXECUTE_READWRITE,&OldProtect);

	*(WORD*)(offset)=value;

	VirtualProtect((void*)offset,2,OldProtect,&OldProtect);
}

void SetDword(DWORD offset,DWORD value) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,4,PAGE_EXECUTE_READWRITE,&OldProtect);

	*(DWORD*)(offset)=value;

	VirtualProtect((void*)offset,4,OldProtect,&OldProtect);
}

void SetFloat(DWORD offset,float value) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,4,PAGE_EXECUTE_READWRITE,&OldProtect);

	*(float*)(offset)=value;

	VirtualProtect((void*)offset,4,OldProtect,&OldProtect);
}

void SetDouble(DWORD offset,double value) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,8,PAGE_EXECUTE_READWRITE,&OldProtect);

	*(double*)(offset)=value;

	VirtualProtect((void*)offset,8,OldProtect,&OldProtect);
}

void SetCompleteHook(BYTE head,DWORD offset,...) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,5,PAGE_EXECUTE_READWRITE,&OldProtect);

	if(head != 0xFF)
	{
		*(BYTE*)(offset)=head;
	}

	DWORD* function=&offset+1;

	*(DWORD*)(offset+1) =(*function)-(offset+5);

	VirtualProtect((void*)offset,5,OldProtect,&OldProtect);
}

void MemoryCpy(DWORD offset,void* value,DWORD size) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,size,PAGE_EXECUTE_READWRITE,&OldProtect);

	memcpy((void*)offset,value,size);

	VirtualProtect((void*)offset,size,OldProtect,&OldProtect);
}

void MemorySet(DWORD offset,DWORD value,DWORD size) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,size,PAGE_EXECUTE_READWRITE,&OldProtect);

	memset((void*)offset,value,size);

	VirtualProtect((void*)offset,size,OldProtect,&OldProtect);
}

void VirtualizeOffset(DWORD offset,DWORD size) // OK
{
	DWORD OldProtect;

	VirtualProtect((void*)offset,size,PAGE_EXECUTE_READWRITE,&OldProtect);

	DWORD HookAddr =(DWORD)malloc(size+5);

	memcpy((void*)HookAddr,(void*)offset,size);

	*(BYTE*)(HookAddr+size)=0xE9;

	*(DWORD*)(HookAddr+size+1) =(offset+size)-((HookAddr+size)+5);

	*(BYTE*)(offset)=0xE9;

	*(DWORD*)(offset+1)=HookAddr-(offset+5);

	memset((void*)(offset+5),0x90,(size-5));

	VirtualProtect((void*)offset,size,OldProtect,&OldProtect);
}

void PacketArgumentEncrypt(char* out_buff,char* in_buff,int size) // OK
{
	BYTE XorTable[3]={0xFC,0xCF,0xAB};

	for(int n=0;n<size;n++)
	{
		out_buff[n]=in_buff[n]^XorTable[n%3];
	}
}

char* ConvertModuleFileName(char* name) // OK
{
	static char buff[MAX_PATH]={0};

	for(int n=strlen(name);n > 0;n--)
	{
		if(name[n] == '\\')
		{
			strcpy_s(buff,sizeof(buff),&name[(n+1)]);
			break;
		}
	}

	return buff;
}

void ErrorMessageBox(char* message,...) // OK
{
	char buff[256];

	memset(buff,0,sizeof(buff));

	va_list arg;
	va_start(arg,message);
	vsprintf_s(buff,message,arg);
	va_end(arg);

	MessageBox(0,buff,"Error",MB_OK | MB_ICONERROR);
}

char* GetHardwareId() //OK
{
	char WinDir[MAX_PATH];

	if(GetSystemDirectory(WinDir,sizeof(WinDir)) == 0)
	{
		return 0;
	}

	WinDir[3]=0;

	DWORD VolumeSerialNumber;

	if(GetVolumeInformation(WinDir,0,0,&VolumeSerialNumber,0,0,0,0) == 0)
	{
		return 0;
	}

	SYSTEM_INFO SystemInfo;

	GetSystemInfo(&SystemInfo);

	DWORD ComputerHardwareId1 =(VolumeSerialNumber ^ VolumeSerialNumber)+0x12BA1074;
	
	DWORD ComputerHardwareId2 =(VolumeSerialNumber * VolumeSerialNumber)-0x13B06451;
	
	DWORD ComputerHardwareId3 =(VolumeSerialNumber | SystemInfo.dwNumberOfProcessors << 16) * 0x14CE1989;
	
	DWORD ComputerHardwareId4 =(VolumeSerialNumber | SystemInfo.wProcessorArchitecture << 16) / 4;
	
	DWORD ComputerHardwareId5 =((SystemInfo.wProcessorLevel & 0xF5FB) |(SystemInfo.wProcessorRevision << 16)) ^ 0x15CA2020;

	static char HardwareId[45];

	wsprintf(HardwareId,"%08X-%08X-%08X-%08X-%08X",ComputerHardwareId1,ComputerHardwareId2,ComputerHardwareId3,ComputerHardwareId4,ComputerHardwareId5);

	return HardwareId;
}

int GetRegInt(char* Section)
{
	HKEY Key;

	int Value = 0;

	if(RegOpenKey(HKEY_CURRENT_USER,"Software\\Webzen\\MU\\Config",&Key) == ERROR_SUCCESS)
	{
		DWORD Size = sizeof(int);

		RegQueryValueEx(Key,Section,0,0,(BYTE*)(&Value),&Size);

		RegCloseKey(Key);
	}

	return Value;
}

char * GetRegChar(char* Section)
{
	HKEY Key;

	char *Value = "";

	if(RegOpenKey(HKEY_CURRENT_USER,"Software\\Webzen\\MU\\Config",&Key) == ERROR_SUCCESS)
	{
		DWORD Size = 0;

		if(RegQueryValueEx(Key,Section,0,0,(BYTE*)Value,&Size) == ERROR_MORE_DATA)
		{
			Value = new char[Size];
			RegQueryValueEx(Key,Section,0,0,(BYTE*)Value,&Size);
		}

		RegCloseKey(Key);
	}

	return Value;
}

void SetExperienceTable(int MaxLevel,int ConstA,int ConstB,int DeleteLevel) // OK
{
	SetWord(0x004056D2,DeleteLevel); // Delete Level
	SetWord(0x0040C404,DeleteLevel); // Delete Level Msg

	gLevelExperience[0] = 0;

	DWORD over = 1;

	for(int n=1;n<=MaxLevel;n++)
	{
		gLevelExperience[n] = (((n+9)*n)*n)*ConstA;

		if(n > 255)
		{
			gLevelExperience[n] += (((over+9)*over)*over)*ConstB;
			over++;
		}
	}
}

void Console(int color,char* text,...) // OK
{
	#if(DEBUG_CONSOLE==1)

	char buff[1024];

	va_list arg;
	va_start(arg,text);
	vsprintf_s(buff,text,arg);
	va_end(arg);

	wsprintf(buff,"%s\n",buff);

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	switch(color)
	{
		case 0:
			SetConsoleTextAttribute(hConsole,7);
			break;
		case 1:
			SetConsoleTextAttribute(hConsole,FOREGROUND_RED);
			break;
		case 2:
			SetConsoleTextAttribute(hConsole,FOREGROUND_GREEN);
			break;
		case 3:
			SetConsoleTextAttribute(hConsole,FOREGROUND_BLUE);
			break;
	}

	WriteConsole(hConsole,buff,strlen(buff),0,0);

	SetConsoleTextAttribute(hConsole,7);

	#endif
}

bool CheckMouse(int a1, int a2, int a3, int a4)  // OK
{
	return pCursorX >= a1 && pCursorX <= a3 && pCursorY >= a2 && pCursorY <= a4;
}

void SetCursorFocus(int state)
{
	if (state != 1)
	{
		//Primeira Verificação (Button OK)
		SetDword(0x00654CB2 + 1, 40);      //40
		SetDword(0x00654CB7 + 1, 323);     //323
		SetDword(0x00654CA6 + 1, 70);      //70
		SetDword(0x00654CAB + 1, 234);     //234
		//Segunda Verificação (Button Cancel)
		SetDword(0x00656B13 + 1, 40); //40
		SetDword(0x00656B18 + 1, 373); //373
		SetDword(0x00656B07 + 1, 70); //70
		SetDword(0x00656B0C + 1, 334); //334

		SetCompleteHook(0xE8, 0x0065D4A9, 0x00658280);  //DISABLE PSETCURSORFOCUS INTERFACE
		SetCompleteHook(0xE8, 0x0065F112, 0x00658280);  //DISABLE PSETCURSORFOCUS INTERFACE
		SetCompleteHook(0xE8, 0x0065FDBE, 0x00658280);  //DISABLE PSETCURSORFOCUS INTERFACE
		SetCompleteHook(0xE8, 0x006619BB, 0x00658280);  //DISABLE PSETCURSORFOCUS INTERFACE

		pSetCursorFocus = 0;
	}
	else
	{
		pSetCursorFocus = 125;
		MemorySet(0x0065D4A9, 0x90, 0x5);  //DISABLE PSETCURSORFOCUS INTERFACE
		MemorySet(0x0065F112, 0x90, 0x5);  //DISABLE PSETCURSORFOCUS INTERFACE
		MemorySet(0x0065FDBE, 0x90, 0x5);  //DISABLE PSETCURSORFOCUS INTERFACE
		MemorySet(0x006619BB, 0x90, 0x5);  //DISABLE PSETCURSORFOCUS INTERFACE
		//Primeira Verificação (Button OK)
		SetDword(0x00654CB2 + 1, 0); //40
		SetDword(0x00654CB7 + 1, 0); //323
		SetDword(0x00654CA6 + 1, 0); //70
		SetDword(0x00654CAB + 1, 0); //234
		//Segunda Verificação (Button Cancel)
		SetDword(0x00656B13 + 1, 0); //40
		SetDword(0x00656B18 + 1, 0); //373
		SetDword(0x00656B07 + 1, 0); //70
		SetDword(0x00656B0C + 1, 0); //334
	}
}

void ChangeAddress(DWORD Addr, DWORD AddrNew)
{
	DWORD OldProtect;
	VirtualProtect((LPVOID)Addr, 4, PAGE_EXECUTE_READWRITE, &OldProtect);

	__asm {
		MOV EAX, Addr;
		MOV EDX, AddrNew;
		MOV DWORD PTR DS : [EAX] , EDX;
	}
	VirtualProtect((LPVOID)Addr, 4, OldProtect, &OldProtect);
}

bool CheckMouseIn(int PosX, int PosY, int Width, int Height)
{
	return pIsWorkZone(PosX, PosY, Width, Height, 1);
}

bool CheckButtonPressed(int x, int y, int w, int h)
{
	return pCheckMouseOver(x, y, w, h, 1) && IsRelease;
}

void DrawItemIMG(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse)
{
	glPopMatrix();
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();

	pglViewport2(0, 0, *(DWORD*)MAIN_RESOLUTION_X, *(DWORD*)MAIN_RESOLUTION_Y);
	pgluPerspective2(1.f, (float)(*(float*)MAIN_RESOLUTION_X / *(float*)MAIN_RESOLUTION_Y), 20.f, 2000.f);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	pGetOpenGLMatrix(pCameraMatrix);
	pEnableDepthTest();
	pEnableDepthMask();

	pRenderItem3D(PosX, PosY, Width, Height, ItemID, Level << 3, Excl, Anc, OnMouse);

	pUpdateMousePosition();

	glPopMatrix();
	glPopMatrix();

	pBeginBitmap();

	glColor3f(1, 1, 1);

	EnableAlphaTest(true);
}

float getX(float x)
{
	return x / g_fScreenRate_x;
}

float getY(float y)
{
	float fixResu = ((float)pWinWidth) / (((float)pWinHeight) * (640.0f / 480.0f)); //fix custom res
	return y / g_fScreenRate_x * fixResu;
}

bool IsCursorInZone(short x, short y, short x2, short y2)
{
	return pCursorX >= x && pCursorX <= x + x2 && pCursorY >= y && pCursorY <= y + y2;
}


void SetFontType(int type) // OK
{
	switch (type)
	{
	case 0:
		SelectObject(pGetFontDC(pTextThis()), pFontNormal);
		break;
	case 1:
		SelectObject(pGetFontDC(pTextThis()), pFontBold);
		break;
	case 2:
		SelectObject(pGetFontDC(pTextThis()), pFontBig);
		break;
	case 3:
		SelectObject(pGetFontDC(pTextThis()), pFontFixed);
		break;
	}
}

float ImgCenterScreenPosX(float Size)
{
	return (320.0f - (Size / 2.0f));
}

float ImgCenterScreenPosY(float Size)
{
	return (216.0f - (Size / 2.0f));
}

DWORD WriteMemory(const LPVOID lpAddress, const LPVOID lpBuf, const UINT uSize)
{
	DWORD dwErrorCode = 0;
	DWORD dwOldProtect = 0;
	// ----
	int iRes = VirtualProtect(lpAddress, uSize, PAGE_EXECUTE_READWRITE, &dwOldProtect);
	// ----
	if (iRes == 0)
	{
		dwErrorCode = GetLastError();
		return dwErrorCode;
	}
	// ----
	memcpy(lpAddress, lpBuf, uSize);
	// ----
	DWORD dwBytes = 0;
	// ----
	iRes = VirtualProtect(lpAddress, uSize, dwOldProtect, &dwBytes);
	// ----
	if (iRes == 0)
	{
		dwErrorCode = GetLastError();
		return dwErrorCode;
	}
	// ----
	return 0x00;
}

DWORD SetRange(const LPVOID dwAddress, const USHORT wCount, const BYTE btValue)
{
	BYTE* lpBuf = new BYTE[wCount];
	// ---
	memset(lpBuf, btValue, wCount);
	// ---
	return WriteMemory(dwAddress, (LPVOID)lpBuf, wCount);
}