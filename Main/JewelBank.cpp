#include "StdAfx.h"
#include "JewelBank.h"
#include "PrintPlayer.h"
#include "Interface.h"
#include "Protocol.h"
#include "Offset.h"
#include "Util.h"
#include "CustomMessage.h"

bool JewelOpen = false;

cJewelBank gJewelBank;

cJewelBank::cJewelBank()
{
	this->m_SelectMode = JEWEL_MODE_NOMAL;
	this->m_SelectCount = 1; // Mặc định chọn số lượng 1
	this->m_Data.Chaos = 0;
	this->m_Data.Life = 0;
	this->m_Data.Soul = 0;
	this->m_Data.Bless = 0;
	this->m_Data.Creation = 0;
	this->m_Data.Guardian = 0;
	this->m_Data.Harmony = 0;
	this->m_Data.GemStone = 0;
	this->m_Data.LowStone = 0;
	this->m_Data.HighStone = 0;
}


void cJewelBank::GCCustomJewelBankInfoRecv(PSBMSG_JEWELBANK_RECV* lpMsg) // OK
{
	this->m_Data.Chaos = lpMsg->Chaos;
	this->m_Data.Life = lpMsg->Life;
	this->m_Data.Soul = lpMsg->Soul;
	this->m_Data.Bless = lpMsg->Bless;
	this->m_Data.Creation = lpMsg->Creation;
	this->m_Data.Guardian = lpMsg->Guardian;
	this->m_Data.Harmony = lpMsg->Harmony;
	this->m_Data.GemStone = lpMsg->GemStone;
	this->m_Data.LowStone = lpMsg->LowStone;
	this->m_Data.HighStone = lpMsg->HighStone;
}

void cJewelBank::JewelBankSend(int slot, int count, int mode)
{
	static DWORD StatusTick = 0;

	if ((GetTickCount() - StatusTick) < 400)
	{
		return;
	}

	if (slot < 0 || count <= 0)
	{
		return;
	}

	StatusTick = GetTickCount();

	PSBMSG_JEWELBANK_SEND pMsg;
	pMsg.slot = slot;
	pMsg.count = count;
	pMsg.mode = mode;
	pMsg.header.set(0xF3, 0xF5, sizeof(pMsg));
	DataSend((BYTE*)&pMsg, pMsg.header.size);
}

void cJewelBank::JewelBankWithDrawSend(int type, int count, int mode)
{
	static DWORD StatusTick = 0;

	if ((GetTickCount() - StatusTick) < 400)
	{
		return;
	}

	if (type < 0 || count < 0)
	{
		return;
	}

	StatusTick = GetTickCount();

	PSBMSG_JEWELBANKWITHDRAW_SEND pMsg;
	pMsg.type = type;
	pMsg.count = count;
	pMsg.mode = mode;
	pMsg.header.set(0xF3, 0xF6, sizeof(pMsg));
	DataSend((BYTE*)&pMsg, pMsg.header.size);
}

void DrawQuickCheckBox(float x, float y, bool checked, int mode, int value)
{
	float w = 25.0f / g_fScreenRate_x;
	float h = 20.0f / g_fScreenRate_y;

	if (IsCursorInZone((int)x, (int)y, 25, 20))
	{
		if (PressKey(VK_LBUTTON))
		{
			pRenderBitmap(151, x, y, w, h, 0.01f, 0.02999999747f, 0.5799999952f, 0.3700000346f, 1, 1, 0);
			gJewelBank.m_SelectMode = mode;
			gJewelBank.m_SelectCount = value;
			pPlayBuffer(25, 0, 0);
		}
	}

	if (checked)
	{
		pRenderBitmap(151, x, y, w, h, 0.01f, 0.02999999747f, 0.8799999952f, 0.3700000346f, 1, 1, 0);
	}
	else
	{
		pRenderBitmap(151, x, y, w, h, 0.01f, 0.49999999747f, 0.8799999952f, 0.3700000346f, 1, 1, 0);
	}
}

void cJewelBank::Render()
{
	if (JewelOpen == false)
	{
		return;
	}

	if (!CheckWindow(WINDOWS_INVENTORY) || CheckWindow(WINDOWS_SHOP) || CheckWindow(WINDOWS_STORE_OTHER) || CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_STORE) || CheckWindow(WINDOWS_WAREHOUSE) || CheckWindow(WINDOWS_CHAOS_MIX) || GetKeyState(VK_ESCAPE) & 0x8000)
	{
		keybd_event(VK_ESCAPE, 0, KEYEVENTF_KEYUP, 0);
		SetCursorFocus(false);
		JewelOpen = false;
		return;
	}

	char* JewelName[] = { "Jewel of Chaos", "Jewel of Life" ,"Jewel of Soul","Jewel of Bless", "Jewel of Creation","Jewel of Guardian", "Jewel of Harmony", "Gemstone", "Lower refining stone", "Higher refining stone" };
	char Amount[10][11];
	DWORD JewelCount[] = { this->m_Data.Chaos, this->m_Data.Life, this->m_Data.Soul, this->m_Data.Bless, this->m_Data.Creation,this->m_Data.Guardian, this->m_Data.Harmony, this->m_Data.GemStone, this->m_Data.LowStone, this->m_Data.HighStone };
	DWORD JewelIndex[] = { 6159, 7184, 7182, 7181, 7190, 7199, 7210, 7209, 7211, 7212 };

	// Khung nền chính (mở rộng chiều cao thêm 42px để chứa 2 dòng trên cùng)
	RenderBitmap(260, 260.0, 0.0, 190.0, 256.0, 0, 0, 0.7421875, 1.0, 1, 1, 0);
	RenderBitmap(261, 260.0, 256.0, 190.0, 219.0, 0, 0, 0.7421875, 0.85546875, 1, 1, 0);

	pSetTextColor(pTextThis(), 255, 255, 255, 255);
	pDrawTextOut(pTextThis(), 260, 12, gCustomMessage.GetMessage(64), 190, 0, (LPINT)3, 0);

	// DÒNG 1: Nomal: 1, 10 và All (64)
	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	pSetTextColor(pTextThis(), 214, 185, 25, 255);
	pDrawTextOut(pTextThis(), 288, 47, "Nomal:", 50, 0, (LPINT)1, 0);

	int NomalValues[3] = { 1, 10, 64 };
	char* NomalLabels[3] = { "1", "10", "All" };
	float NomalX[3] = { 322.0f, 362.0f, 405.0f };
	float NomalY = 43.0f;

	for (int k = 0; k < 3; k++)
	{
		bool checked = (this->m_SelectMode == JEWEL_MODE_NOMAL && this->m_SelectCount == NomalValues[k]);
		DrawQuickCheckBox(NomalX[k], NomalY, checked, JEWEL_MODE_NOMAL, NomalValues[k]);

		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawTextOut(pTextThis(), (int)(NomalX[k] + 15), (int)(NomalY + 2), NomalLabels[k], 24, 0, (LPINT)1, 0);
	}

	// DÒNG 2: Bundle: x10, x20 và x30
	pSetTextColor(pTextThis(), 214, 185, 25, 255);
	pDrawTextOut(pTextThis(), 288, 62, "Bundle:", 50, 0, (LPINT)1, 0);

	int BundleValues[3] = { 10, 20, 30 };
	char* BundleLabels[3] = { "x10", "x20", "x30" };
	float BundleX[3] = { 322.0f, 362.0f, 405.0f };
	float BundleY = 60.0f;

	for (int k = 0; k < 3; k++)
	{
		bool checked = (this->m_SelectMode == JEWEL_MODE_BUNDLE && this->m_SelectCount == BundleValues[k]);
		DrawQuickCheckBox(BundleX[k], BundleY, checked, JEWEL_MODE_BUNDLE, BundleValues[k]);

		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawTextOut(pTextThis(), (int)(BundleX[k] + 15), (int)(BundleY + 2), BundleLabels[k], 24, 0, (LPINT)1, 0);
	}

	// =========================================================================
	// DANH SÁCH 10 LOẠI NGỌC (ĐẨY XUỐNG DƯỚI 2 DÒNG CHỌN: baseY = 75)
	// =========================================================================
	static float Fix;
	int baseY = 75;

	for (int i = 0; i < 10; i++)
	{
		int rowY = baseY + (i * 35);

		RenderBitmap(278, 280, (float)rowY, 32, 32, 0, 0, 0.7421875, 0.69140625, 1, 1, 0);

		if (i == 0) { Fix = -2; }
		else if (i == 1) { Fix = -1.5; }
		else if (i == 2) { Fix = -4; }
		else if (i == 3) { Fix = -4; }
		else if (i == 4) { Fix = -3; }
		else if (i == 5) { Fix = 1; }
		else if (i == 6) { Fix = 1.5; }
		else if (i == 7) { Fix = 2; }
		else if (i == 8) { Fix = -1; }
		else { Fix = -0.5; }

		DrawItemIMG(281, rowY + Fix, 32, 32, JewelIndex[i], 7, 0, 0, 1);

		pBackgroundTextColor(pTextThis(), 0, 0, 0, 180);
		pSetTextColor(pTextThis(), 214, 185, 25, 255);
		pDrawTextOut(pTextThis(), 317, rowY + 3, JewelName[i], 108, 0, (LPINT)3, 0);

		RenderBitmap(253, 351, (float)(rowY + 13), 40, 16, 0, 0, 0.625, 0.5625, 1, 1, 0);

		sprintf_s(Amount[i], "%d", JewelCount[i]);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawTextOut(pTextThis(), 351, rowY + 17, Amount[i], 40, 0, (LPINT)3, 0);

		// Left (Rút ngọc theo mode và count hiện tại)
		if (CheckMouseIn(317, rowY + 14, 15, 15) && IsRelease)
		{
			RenderBitmap(285, 317, (float)(rowY + 14), 15, 15, 0, 0, 0.75, 0.75, 1, 1, 0);
			this->JewelBankWithDrawSend(i, this->m_SelectCount, this->m_SelectMode);
			IsRelease = false;
		}
		else
		{
			RenderBitmap(284, 317, (float)(rowY + 14), 15, 15, 0, 0, 0.75, 0.75, 1, 1, 0);
		}

		// Right (Nạp ngọc theo lựa chọn hiện tại)
		if (CheckMouseIn(410, rowY + 14, 15, 15) && IsRelease)
		{
			RenderBitmap(283, 410, (float)(rowY + 14), 15, 15, 0, 0, 0.75, 0.75, 1, 1, 0);
			this->JewelBankSend(i, this->m_SelectCount, this->m_SelectMode);
			IsRelease = false;
		}
		else
		{
			RenderBitmap(282, 410, (float)(rowY + 14), 15, 15, 0, 0, 0.75, 0.75, 1, 1, 0);
		}
	}
}
