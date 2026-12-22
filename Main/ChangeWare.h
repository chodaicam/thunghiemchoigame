#pragma once

#include "Protocol.h"

struct PMSG_WAREHOUSE_CHANGE_SEND
{
	PSBMSG_HEAD header;
	int BauID;
};

class cSelectBau
{
public:
	void Load();
	void Left();
	void Right();
	int ConverTimeSeconds(int milliseconds) { return milliseconds / 1000; }
	static void __thiscall BauTittle(LPVOID This, int X, int Y, char* Text, int Size, int Tab, int* Pos, int Init);
	void ReceiveAmountWarehouse(PMSG_WAREHOUSE_STATE_RECV* lpMsg);
	DWORD	EventTick;

};
extern cSelectBau gSelectBau;
