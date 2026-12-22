#include "stdafx.h"
#include "AutoCtrl.h"
#include "offset.h"
#include "Util.h" 

bool Ctrl;

void CtrlOn()
{
	Ctrl = !Ctrl;

	SetByte(0x0054239A + 2, 0x00);
	SetByte(0x005426C5 + 2, 0x00);
	SetByte(0x00542854 + 2, 0x00);

	((void* (*)(char*, char*, int))0x0053EC70)("", "[PK MODE] - AUTO CTRL ON", 1);
}

void CtrlOff()
{
	Ctrl = !Ctrl;

	SetByte(0x0054239A + 2, 0x80);
	SetByte(0x005426C5 + 2, 0x80);
	SetByte(0x00542854 + 2, 0x80);

	((void* (*)(char*, char*, int))0x0053EC70)("", "[PK MODE] - AUTO CTRL OFF", 2);

}

void CtrlToggle()
{

	if (!Ctrl)
	{
		CtrlOn();

	}
	else
	{
		CtrlOff();
	}
}
