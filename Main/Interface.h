#pragma once

#include "Offset.h"

#define MAX_OBJECT			500

namespace INTERFACE_IMG
{
	enum PATENTE
	{
		PATENT_00 = 3000,
		PATENT_02 = 3002,
		PATENT_03 = 3003,
		PATENT_04 = 3004,
		PATENT_05 = 3005,
		PATENT_06 = 3006,
		PATENT_07 = 3007,
		PATENT_08 = 3008,
		PATENT_09 = 3009,
		PATENT_10 = 3010,
		PATENT_11 = 3011,
		PATENT_12 = 3012,
		PATENT_13 = 3013,
		PATENT_14 = 3014,
		PATENT_15 = 3015,
		PATENT_16 = 3016,
		PATENT_17 = 3017,
		PATENT_18 = 3018,
		PATENT_19 = 3019,
		PATENT_20 = 3020
	};

	enum RECONNECT
	{
		RECONNECT_BAR_1 = 3030,
		RECONNECT_BAR_2 = 3031
	};

	enum CHANGEWARE
	{
		LEFT_1 = 3041,
		LEFT_2 = 3042,
		RIGHT_1 = 3043,
		RIGHT_2 = 3044,
	};

	enum CLEARINV
	{
		CLEAR_1 = 3051,
		CLEAR_2 = 3052
	};

	enum FPS
	{
		FPS_BOX = 3060
	};

	enum ADVANCEDSTATUS
	{
		BUTTON01 = 3080,
		BUTTON02 = 3081,

	};

	enum LUCKY
	{
		LEFT = 3090,
		RIGHT = 3091,

	};

	enum AUTOHP
	{
		PRESSED = 3100,
		SHOW = 3101
	};

	enum REWARD
	{
		CLOSED = 3110,
		OPENED = 3111,
	};

	enum EFFECT {

		EFFECT1 = 3211,
		EFFECT2 = 3212,
		EFFECT3 = 3213,
		EFFECT4 = 3214,
		EFFECT5 = 3215,
		EFFECT6 = 3216,
		EFFECT7 = 3217,
		EFFECT8 = 3218,
		EFFECT9 = 3219,
		EFFECT10 = 3220,
		EFFECT11 = 3221,
		EFFECT12 = 3222,
		EFFECT13 = 3223,

	};
};

enum ObjectID
{
	eRewardDay,
	eLuckyWheelMain,
};

struct InterfaceElement
{
	DWORD	ModelID;
	float	Width;
	float	Height;
	float	X;
	float	Y;
	float	MaxX;
	float	MaxY;
	DWORD	EventTick;
	bool	OnClick;
	bool	OnShow;
	DWORD	Attribute;
	long	OpenedValue;
	BYTE	Speed;
	char	StatValue[20];
	bool	ByClose;
	bool	FirstLoad;

	void Open()
	{
		this->OnShow = true; pSetCursorFocus = true;
		this->ByClose = false;
		this->FirstLoad = true;
	};

	void Open(int Value, int Speed)
	{
		this->OnShow = true; pSetCursorFocus = true;
		this->OpenedValue = Value;
		this->Speed = Speed;
		this->ByClose = false;
		this->FirstLoad = true;
	};

	void Close()
	{
		this->OnShow = false;
		pSetCursorFocus = false;
		this->ByClose = false;
		this->FirstLoad = false;
	};

	void Close(int Value, int Speed)
	{
		this->OnShow = false; pSetCursorFocus = false;
		this->OpenedValue = Value;
		this->Speed = Speed;
		this->ByClose = false;
	}

	void CloseAnimated(int Speed)
	{
		pSetCursorFocus = false;
		this->Speed = Speed;
		this->ByClose = true;
	}

	bool Check()
	{
		return this->OnShow;
	}
};

class Interface
{
public:
	void Load();
	static void Work();
	void LoadImage(int Type, char* Folder, int ImageID);
	int ConverTimeSeconds(int milliseconds) { return milliseconds / 1000; }
	void ViewFPS();
	InterfaceElement Data[MAX_OBJECT];
};

extern Interface gInterface;

int CLoadImagesTGA(int a1, int a2, int a3, int a4, int a5, int a6);
int CLoadImagesJPG(int a1, int a2, int a3, int a4, int a5, int a6);
void DrawInterfaceToobar(double a1, double a2, double a3, double a4);
void DrawItemToolTipText(void* item, int x, int y);