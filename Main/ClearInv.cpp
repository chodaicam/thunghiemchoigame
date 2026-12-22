#include "stdafx.h"
#include "ClearInv.h"
#include "Interface.h"
#include "Offset.h"
#include "Protect.h"
#include "Util.h"

#include <windows.h>

bool ClearRun = false;

cClearInv gClearInv;

cClearInv::cClearInv()
{

}

cClearInv::~cClearInv()
{

}

void cClearInv::Render()
{

	if (ClearRun != true)
	{
		return;
	}

	if (!CheckWindow(WINDOWS_INVENTORY) || CheckWindow(WINDOWS_SHOP) || CheckWindow(WINDOWS_STORE_OTHER) || CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_STORE) || CheckWindow(WINDOWS_WAREHOUSE) || CheckWindow(WINDOWS_CHAOS_MIX) || GetKeyState(VK_ESCAPE) & 0x8000)
	{
		keybd_event(VK_ESCAPE, 0, KEYEVENTF_KEYUP, 0);
		SetCursorFocus(false);
		ClearRun = false;
		return;
	}

	float StartX = (MIN_WIN_WIDTH / 2.0f) - (160.0f / 2.0f);
	float StartY = 100.0f;

	// ============================================================================================
	// FUNDO
	// ============================================================================================

	RenderBitmap(240, StartX, StartY + 40.0f, 150.0, 70.0, 0, 0, 0.83203125, 1.0, 1, 1, 0.0);

	// ============================================================================================
	// OK
	// ============================================================================================
	if (CheckButtonPressed(StartX + 15.0f, StartY + 80.0f, 52, 16))
	{
		pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

		RenderBitmap(241, StartX + 15.0f, StartY + 80.0f, 52.0, 16.0, 0, 0, 0.546875, 0.65625, 1, 1, 0);
		char info[10];
		sprintf_s(info, "/%s", gProtect.m_MainInfo.StringClearInv);
		ChatSend(info);
		ClearRun = false;
		IsRelease = false;
		SetCursorFocus(false);

	}
	else
	{
		RenderBitmap(242, StartX + 15.0f, StartY + 80.0f, 52.0, 16.0, 0, 0, 0.546875, 0.65625, 1, 1, 0);
	}

	// ============================================================================================
	// Cancel
	// ============================================================================================
	if (CheckButtonPressed(StartX + 85.0f, StartY + 80.0f, 52, 16))
	{
		pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

		RenderBitmap(243, StartX + 85.0f, StartY + 80.0f, 52.0, 16.0, 0, 0, 0.546875, 0.65625, 1, 1, 0);
		ClearRun = false;
		IsRelease = false;
		SetCursorFocus(false);
	}
	else
	{
		RenderBitmap(244, StartX + 85.0f, StartY + 80.0f, 52.0, 16.0, 0, 0, 0.546875, 0.65625, 1, 1, 0);
	}

	// ===========================================================================================
	// Menssagem
	// ===========================================================================================
	pDrawLegend(0, 0, "");
	pSetTextColor(pTextThis(), 255, 0, 0, 255);
	pDrawTextOut(pTextThis(), StartX - 15.0f, StartY + 55.0f, gCustomMessage.GetMessage(61), 190, 0, (LPINT)3, 0);
	pDrawLegend(0, 0, "");

}

