#include "stdafx.h"
#include "CustomLuckyWheel.h"
#include "RewardDaily.h"
#include "Interface.h"
#include "Protect.h"
#include "Offset.h"
#include "PrintPlayer.h"
#include "WindowTime.h"
#include "Util.h"

CLuckyWheel gLuckyWheel;

PMSG_LUCKYWHEEL_INFO gLuckyWheels[MAX_ITEM_LUCKY];

static float GetInventoryLeftX()
{
	const float inventoryWidth = 190.0f;
	float invX = (float)MAX_WIN_WIDTH - inventoryWidth;
	return (invX < 0.0f) ? 0.0f : invX;
}

CLuckyWheel::CLuckyWheel()
{
	this->Init();
}

CLuckyWheel::~CLuckyWheel()
{

}

void CLuckyWheel::RecvInfo(CG_LUCKYWHEEL_RECV* lpMsg)
{
	CoinValue = lpMsg->CoinValue;
}

void CLuckyWheel::Init()
{
	LuckyWheelNumber = -1;

	this->ClearLuckyWheelList();
}

void CLuckyWheel::ClearLuckyWheelList() // OK
{
	for (int n = 0; n < MAX_ITEM_LUCKY; n++)
	{
		gLuckyWheels[n].Index = -1;
		gLuckyWheels[n].ItemType = -1;
		gLuckyWheels[n].ItemIndex = -1;
		gLuckyWheels[n].Level = -1;
		gLuckyWheels[n].Luck = -1;
		gLuckyWheels[n].Skill = -1;
		gLuckyWheels[n].Option = -1;
		gLuckyWheels[n].Exc = -1;
		memset(gLuckyWheels[n].Comment, 0, sizeof(gLuckyWheels[n].Comment));
	}
}

void CLuckyWheel::InsertLuckyWheel(PMSG_LUCKYWHEEL_LIST* lpInfo) // OK
{
	for (int n = 0; n < MAX_ITEM_LUCKY; n++)
	{
		if (gLuckyWheels[n].Index == -1)
		{
			gLuckyWheels[n].Index = lpInfo->Index;
			gLuckyWheels[n].ItemType = lpInfo->ItemType;
			gLuckyWheels[n].ItemIndex = lpInfo->ItemIndex;
			gLuckyWheels[n].Level = lpInfo->Level;
			gLuckyWheels[n].Luck = lpInfo->Luck;
			gLuckyWheels[n].Skill = lpInfo->Skill;
			gLuckyWheels[n].Option = lpInfo->Option;
			gLuckyWheels[n].Exc = lpInfo->Exc;
			strncpy_s(gLuckyWheels[n].Comment, sizeof(gLuckyWheels[n].Comment), lpInfo->Comment, _TRUNCATE);
			return;
		}
	}
}

static bool IsAnyKeyboardKeyDown()
{
	for (int vk = 0x08; vk <= 0xFE; vk++)
	{
		// Bo qua cac nut chuot trai/phai/giua/X1/X2
		if (vk == VK_LBUTTON || vk == VK_RBUTTON || vk == VK_MBUTTON || vk == VK_XBUTTON1 || vk == VK_XBUTTON2)
		{
			continue;
		}

		if (GetAsyncKeyState(vk) & 0x8000)
		{
			return true;
		}
	}
	return false;
}

void CLuckyWheel::GetWheelOffset(float& ox, float& oy) const
{
	// Tọa độ khung LuckyWheel (tự chỉnh WHEEL_OFFSET_X / WHEEL_OFFSET_Y theo ý muốn)
	const float wheelWidth = 340.0f;
	const float wheelLeft = GetInventoryLeftX() - wheelWidth - 20.0f;
	const float wheelTop = 70.0f; // Khớp mép trên bitmap (StartY + 50 ở code cũ)

	// Gốc rawX/rawY cũ bắt đầu quanh (134, 100)
	ox = wheelLeft - 134.0f;
	oy = wheelTop - 70.0f; // Trước đây là (20 - 100) = -80 nên bị đẩy lên trên
}

void CLuckyWheel::GetSlotRect(int slotIndex, float& x, float& y, float& w, float& h) const
{
	static const float rawX[12] = { 147, 232, 317, 405, 405, 405, 405, 317, 232, 147, 147, 147 };
	static const float rawY[12] = { 100, 100, 100, 100, 152, 209, 266, 265, 265, 276, 209, 157 };
	static const float rawW[12] = { 50,  50,  50,  50,  50,  50,  50,  50,  50,  50,  50,  50 };
	static const float rawH[12] = { 50,  47,  47,  50,  50,  50,  45,  45,  45,  45,  50,  50 };

	float ox = 0.0f, oy = 0.0f;
	GetWheelOffset(ox, oy);

	x = rawX[slotIndex] + ox;
	y = rawY[slotIndex] + oy;
	w = rawW[slotIndex];
	h = rawH[slotIndex];
}

void CLuckyWheel::GetBarRect(int slotIndex, float& x, float& y, float& w, float& h) const
{
	static const float barX[12] = { 134, 220, 303, 388, 388, 388, 388, 303, 220, 134, 134, 134 };
	static const float barY[12] = { 113, 113, 113, 113, 166, 220, 276, 274, 274, 274, 220, 166 };

	float ox = 0.0f, oy = 0.0f;
	GetWheelOffset(ox, oy);

	x = barX[slotIndex] + ox;
	y = barY[slotIndex] + oy;
	w = 80.0f;
	h = 48.0f;
}

void CLuckyWheel::RenderItemComment()
{
	for (int i = 0; i < MAX_ITEM_LUCKY; i++)
	{
		if (gLuckyWheels[i].Index == -1)
		{
			continue;
		}

		float sx, sy, sw, sh;
		GetSlotRect(i, sx, sy, sw, sh);

		if (CheckMouseIn((int)sx, (int)sy, (int)sw, (int)sh))
		{
			if (gLuckyWheels[i].Comment[0] != '\0')
			{
				float tipX = (float)pCursorX + 10.0f;
				float tipY = (float)pCursorY - 18.0f;

				if (tipY < 5.0f)
				{
					tipY = (float)pCursorY + 16.0f;
				}

				pSetBlend(true);
				glColor3f(1.0f, 1.0f, 1.0f);

				WindowRenderText((int)tipX, (int)tipY, pFontBold, 1, 0, "%s", gLuckyWheels[i].Comment);
			}
			break;
		}
	}
}

void CLuckyWheel::MainProc()
{
	this->Open();

	this->Render();
}

void CLuckyWheel::Open()
{
	if (gInterface.Data[eLuckyWheelMain].OnShow && !DailyReward.OpenDaily)
	{
		if (GetForegroundWindow() == pGameWindow && (GetTickCount() - gInterface.Data[eLuckyWheelMain].EventTick) > 150)
		{
			if (IsAnyKeyboardKeyDown())
			{
				gInterface.Data[eLuckyWheelMain].EventTick = GetTickCount();
				gInterface.Data[eLuckyWheelMain].OnShow = false;
				SetCursorFocus(false);
				return;
			}
		}
	}
}

void CLuckyWheel::Render()
{
	if (!gInterface.Data[eLuckyWheelMain].OnShow)
	{
		return;
	}

	if (DailyReward.OpenDaily)
	{
		gInterface.Data[eLuckyWheelMain].OnShow = false;
		return;
	}

	if (!CheckWindow(WINDOWS_INVENTORY) || CheckWindow(WINDOWS_SHOP) || CheckWindow(WINDOWS_STORE_OTHER) ||
		CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_STORE) || CheckWindow(WINDOWS_WAREHOUSE) ||
		(GetKeyState(VK_ESCAPE) & 0x8000))
	{
		SetCursorFocus(false);
		gInterface.Data[eLuckyWheelMain].OnShow = false;
		return;
	}

	float ox = 0.0f, oy = 0.0f;
	GetWheelOffset(ox, oy);

	const float wheelWidth = 340.0f;
	const float wheelLeft = GetInventoryLeftX() - wheelWidth - 20.0f;
	const float wheelTop = 70.0f;

	// Căn 2 mảnh bitmap (mỗi mảnh 190px) theo tâm khung LuckyWheel
	float centerX = wheelLeft + (wheelWidth * 0.5f);
	RenderBitmap(1998, centerX - 190.0f, wheelTop, 190.0f, 276.0f, 0.f, 0.f, 0.7421875f, 1.f, 1.f, 1.f, 0.f);
	RenderBitmap(1999, centerX, wheelTop, 190.0f, 276.0f, 0.f, 0.f, 0.7421875f, 1.f, 1.f, 1.f, 0.f);

	pGLSwitchBlend();
	glColor3f(1.0f, 1.0f, 1.0f);
	pGLSwitch();

	auto drawHighlight = [&](int idx)
		{
			if (idx < 0 || idx >= MAX_ITEM_LUCKY) return;
			float bx, by, bw, bh;
			GetBarRect(idx, bx, by, bw, bh);
			pDrawBarForm2(bx, by, bw, bh, 0, 0);
		};

	if (this->LuckyWheelNumber >= 0)
	{
		pSetBlend(true);
		glColor4f(0.4f, 0.4f, 0.4f, 0.3f);
		drawHighlight(this->LuckyWheelNumber);
		pGLSwitchBlend();
		glColor3f(1.0f, 1.0f, 1.0f);
	}

	if (this->StartRoll >= 1)
	{
		pSetBlend(true);
		glColor4f(0.4f, 0.4f, 0.4f, 0.3f);
		drawHighlight(rand() % MAX_ITEM_LUCKY);
		pGLSwitchBlend();
		glColor3f(1.0f, 1.0f, 1.0f);
	}

	for (int i = 0; i < MAX_ITEM_LUCKY; i++)
	{
		float sx, sy, sw, sh;
		GetSlotRect(i, sx, sy, sw, sh);
		DrawItemIMG(sx, sy, sw, sh, GET_ITEM(gLuckyWheels[i].ItemType, gLuckyWheels[i].ItemIndex), gLuckyWheels[i].Level, gLuckyWheels[i].Exc, 0, 0);
	}

	if (this->LuckyWheelNumber >= 0)
	{
		DrawItemIMG(275.0f + ox, 180.0f + oy, 50.0f, 50.0f,
			GET_ITEM(gLuckyWheels[this->LuckyWheelNumber].ItemType, gLuckyWheels[this->LuckyWheelNumber].ItemIndex),
			gLuckyWheels[this->LuckyWheelNumber].Level, gLuckyWheels[this->LuckyWheelNumber].Exc, 0, 0);
	}

	float sizey = 16.0f;

	WindowRenderText((int)(270.0f + ox), (int)(180.0f + oy), pFontBold, 1, 0, "Price: %d Online Points", CoinValue);

	pSetBlend(true);

	if (CheckMouseIn((int)(305.0f + ox), (int)(250.0f + oy), 66, (int)sizey))
	{
		WindowRenderText((int)(330.0f + ox), (int)(260.0f + oy), pFontBold, 1, 0, "SPIN");

		if (IsRelease)
		{
			if (ViewCurPoint < CoinValue)
			{
				return;
			}

			this->Send();
			IsRelease = false;
		}
	}
	else
	{
		WindowRenderText((int)(330.0f + ox), (int)(260.0f + oy), pFontBold, 1, 0, "SPIN");
	}
	this->RenderItemComment();
}

void CLuckyWheel::Send()
{
	static DWORD StatusTick = 0;

	if ((GetTickCount() - StatusTick) < 400)
	{
		return;
	}

	StatusTick = GetTickCount();

	UP_TUCHAN_REQ pMsg;
	pMsg.h.set(0xFB, 0x16, sizeof(pMsg));
	DataSend((BYTE*)&pMsg, pMsg.h.size);
	StartRoll = 1;
}