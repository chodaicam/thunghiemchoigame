#include "stdafx.h"
#include "Interface.h"
#include "InterfaceBase.h"
#include "RewardDaily.h"
#include "CustomLuckyWheel.h"
#include "Offset.h"
#include <ctime>
#include "Util.h"

cDailyReward DailyReward;

static float GetInventoryLeftX()
{
	const float inventoryWidth = 190.0f;
	float invX = (float)MAX_WIN_WIDTH - inventoryWidth;
	return (invX < 0.0f) ? 0.0f : invX;
}

cDailyReward::cDailyReward()
{
	this->Init();

	this->MainWidth = 440.0f;

	this->MainHeight = 270.0f;

	this->MainPosX = ImgCenterScreenPosX(this->MainWidth);

	this->MainPosY = ImgCenterScreenPosY(this->MainHeight);

	this->SectionWidth = 100;

	this->SectionPosY = this->MainPosY + 20.0f;

	this->GeneralPosX = 240.0f;
}

cDailyReward::~cDailyReward()
{

}

void cDailyReward::Init()
{
	this->OpenDaily = false;
	this->SetWindow(false);
	this->SetRect(120, 70, 400, 255);
	this->SelectedDay = 1;
}

unsigned char last_day_of_month(int year, unsigned char month) {
	return month != 2 ? ((month ^ (month >> 3))) | 30 :
		year % 4 ? 29 : 28;
}

void cDailyReward::ToggleWindow(bool mode)
{
	SetWindow(!pCheckWindow(), mode);
}
void cDailyReward::pOpenWindow(bool mode)
{
	SetWindow(true, mode);
}
void cDailyReward::pCloseWindow(bool mode)
{
	SetWindow(false, mode);
}

void cDailyReward::SetWindow(bool state, bool mode)
{
	cInterfaceBase::SetWindow(state, mode);
}

void cDailyReward::OnOpen()
{
	this->Loaded = false;
	this->DayInfo = false;
	this->SendRequest(0x0, 0x0);
}
void cDailyReward::OnClose()
{

}

void cDailyReward::ClearDayGift()
{
	this->DayInfo = false;
	this->Type = -1;
	this->Level = 0;
	this->Ex = 0;
}

int ImgTag100 = 0;

void cDailyReward::DrawIcon()
{
	if (!Blink)
	{
		return;
	}

	EnableAlphaTest(1);
	glColor3f(1.0, 1.0, 1.0);
	glColor4f(1.0, 1.0, 1.0, 1.0);

	if (this->OpenDaily == false)
	{
		RenderBitmap(178, 10.0, 160.0, 90.0, 90.0, 0.f, 0.f, 0.95, 0.95, 0, 1, 0.0);
	}
	else
	{
		RenderBitmap(179, 10.0, 160.0, 90.0, 90.0, 0.f, 0.f, 0.95, 0.95, 0, 1, 0.0);
	}

	if (CheckWindow(WINDOWS_MOVE_LIST) || CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_QUEST) || CheckWindow(WINDOWS_PET))
	{
		this->OpenDaily = false;
	}

	if (CheckMouseIn(10, 160, 30, 30) && !gInterface.Data[eLuckyWheelMain].OnShow)
	{
		this->DrawMain();
	}

	glEnable(GL_TEXTURE_2D);
	EnableAlphaBlend();
}

static bool IsAnyKeyboardKeyDown()
{
	for (int vk = 0x08; vk <= 0xFE; vk++)
	{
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

void cDailyReward::Draw()
{
	if (this->OpenDaily && !gInterface.Data[eLuckyWheelMain].OnShow)
	{
		if (GetForegroundWindow() == pGameWindow && (GetTickCount() - gInterface.Data[eRewardDay].EventTick) > 150)
		{
			if (IsAnyKeyboardKeyDown())
			{
				gInterface.Data[eRewardDay].EventTick = GetTickCount();
				this->OpenDaily = false;
				SetCursorFocus(false);
				return;
			}
		}
	}

	this->DrawIcon();

	if (this->OpenDaily == true)
	{
		this->DrawBase();
	}
}

void cDailyReward::DrawBase()
{
	if (gInterface.Data[eLuckyWheelMain].OnShow)
	{
		this->OpenDaily = false;
		return;
	}

	if (!CheckWindow(WINDOWS_INVENTORY) || CheckWindow(WINDOWS_SHOP) || CheckWindow(WINDOWS_STORE_OTHER) ||
		CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_STORE) || CheckWindow(WINDOWS_WAREHOUSE) ||
		(GetKeyState(VK_ESCAPE) & 0x8000))
	{
		SetCursorFocus(false);
		this->OpenDaily = false;
		return;
	}

float invLeft = GetInventoryLeftX();
	const float wheelWidth = 385.0f;
	const float wheelLeft  = invLeft - wheelWidth - 4.0f;
	const float wheelTop   = 70.0f;

	float maxAvailWidth = invLeft - 8.0f;
	float drawWidth = invLeft - wheelLeft - 2.0f;

	// Khớp mép trái / vị trí theo khung LuckyWheel hiện tại
	this->MainPosX = wheelLeft;
	this->MainPosY = wheelTop;

	this->x = this->MainPosX;
	this->y = this->MainPosY;
	this->w = drawWidth;
	this->h = this->MainHeight;

	EnableAlphaTest(1);

	glColor4f(0.0f, 0.0f, 0.0f, 0.8f);

	pDrawBarForm(this->MainPosX, this->MainPosY, drawWidth, this->MainHeight);

	glColor3f(1.0, 1.0, 1.0);

	DisableAlphaBlend();

	pDrawLegend(0, 0, "");
	pSetBackgroundTextColor(pTextThis2(), 153, 0, 0, 255);
	pDrawText(pTextThis(), (int)this->MainPosX + 5, (int)this->MainPosY + 5, "DAILY REWARD", (int)drawWidth - 10, 0, 3, 0);
	pDrawLegend(0, 0, "");

	tm today;
	time_t ltime;
	time(&ltime);
	localtime_s(&today, &ltime);

	char* DoW[] = { "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY", "SUNDAY" };

	float sW = 35, sH = 38;
	int i, v1, v2, v3, v4, v5;
	v3 = this->FWday;
	v4 = this->MaxDay;

	for (i = 0; i < 7; i++)
	{
		pDrawLegend(0, 0, "");
		pBackgroundTextColor(pTextThis(), 125, 125, 125, 125);
		pSetTextColor(pTextThis(), 255, 255, 255, 180);
		pDrawTextOut(pTextThis(), x + 15 + sW * i, y + 42, DoW[i], sW - 2, 0, (LPINT)3, 0);
		pDrawLegend(0, 0, "");
	}

	if (Loaded)
	{
		for (i = v3; i < (v3 + v4); i++)
		{
			v1 = i % cDR_SPLIT_DAY;
			v2 = (i - v1) / cDR_SPLIT_DAY;
			v5 = i - v3 + 1;

			EnableAlphaTest(1);

			glColor4f(0.5f, 0.5f, 0.5f, 0.5f);

			pDrawBarForm(x + 9 + sW * v1 + (sW - 16) / 2, y + 77 + v2 * sH, 27, 10);

			glColor3f(1.0, 1.0, 1.0);

			DisableAlphaBlend();

			if (SelectedDay == v5)
			{
				EnableAlphaTest(1);

				glColor4f(1.0f, 1.0f, 0.0f, 0.5f);

				pDrawBarForm(x + 19 + sW * v1, y + 77 + v2 * sH, 26, 10);

				glColor3f(1.0, 1.0, 1.0);

				DisableAlphaBlend();
			}

			EnableAlphaTest(1);
			glColor3f(1.0, 1.0, 1.0);
			glColor4f(1.0, 1.0, 1.0, 1.0);

			if (SelectedDay == v5 && State[v5 - 1] == 0)
			{
				RenderBitmap(178, x + 7 + sW * v1 + (sW - 16) / 2, y + 48 + v2 * sH, 45, 45, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
			}
			else if (CheckMouseIn(x + 15 + sW * v1, y + 52 + v2 * sH, sW - 2, sH - 2))
			{
				RenderBitmap(178, x + 7 + sW * v1 + (sW - 16) / 2, y + 48 + v2 * sH, 45, 45, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);

				if (GetAsyncKeyState(VK_LBUTTON))
				{
					SelectedDay = v5;

					if (State[v5 - 1] == 0)
					{
						this->SendRequest(0x01, SelectedDay);
						this->ClearDayGift();
					}
				}
			}
			else if (State[v5 - 1] == 0)
			{
				RenderBitmap(178, x + 7 + sW * v1 + (sW - 16) / 2, y + 48 + v2 * sH, 45, 45, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
			}
			else
			{
				RenderBitmap(179, x + 7 + sW * v1 + (sW - 16) / 2, y + 48 + v2 * sH, 45, 45, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
			}

			char infor[256];
			sprintf_s(infor, "%d", v5);

			pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
			pSetTextColor(pTextThis(), 255, 255, 255, 180);
			pDrawTextOut(pTextThis(), x + 15 + sW * v1, y + 52 + v2 * sH + sH - 13, infor, sW - 2, 2, (LPINT)3, 0);

			glEnable(GL_TEXTURE_2D);
			EnableAlphaBlend();
		}

		if (SelectedDay != 0)
		{
			if (State[SelectedDay - 1] != 0)
			{
				pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
				pSetTextColor(pTextThis(), 255, 255, 255, 180);
				pDrawTextOut(pTextThis(), x + 265, y + 100, "COMPLETED", 125, 0, (LPINT)3, 0);

				pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
				pSetTextColor(pTextThis(), 255, 255, 255, 180);
				pDrawTextOut(pTextThis(), x + 265, y + 110, "This reward has been redeemed,", 125, 0, (LPINT)3, 0);

				pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
				pSetTextColor(pTextThis(), 255, 255, 255, 180);
				pDrawTextOut(pTextThis(), x + 265, y + 120, "Keep playing every day", 125, 0, (LPINT)3, 0);

				pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
				pSetTextColor(pTextThis(), 255, 255, 255, 180);
				pDrawTextOut(pTextThis(), x + 265, y + 130, "to redeem more rewards!", 125, 0, (LPINT)3, 0);
			}
			else if (DayInfo)
			{
				pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
				pSetTextColor(pTextThis(), 255, 255, 255, 180);
				pDrawTextOut(pTextThis(), x + 260, y + 50, Text, 129, 0, (LPINT)3, 0);

				if (SelectedDay < today.tm_mday)
				{
					EnableAlphaTest(1);
					glColor4f(0.5f, 0.5f, 0.5f, 0.5f);
					if (CheckMouseIn(x - 5 + 74 * 4, y + h - 50, 73, 27))
					{
						glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
					}
					pDrawBarForm(x - 5 + 74 * 4, y + h - 50, 73, 27);
					glColor3f(1.0, 1.0, 1.0);
					DisableAlphaBlend();

					this->DrawButton(x - 5 + 74 * 4, y + h - 50, 73, 27, DailyReward.RecvGiftAction);

					EnableAlphaTest(1);
					glColor4f(1.0, 1.0, 1.0, 1.0);
					pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
					pSetTextColor(pTextThis(), 255, 255, 255, 180);
					pDrawTextOut(pTextThis(), x - 5 + 74 * 4, y + h - 42.5, "Unavailable", 73, 0, (LPINT)3, 0);
					glColor3f(1.0, 1.0, 1.0);
					DisableAlphaBlend();
				}
				else if (SelectedDay == today.tm_mday)
				{
					EnableAlphaTest(1);
					glColor4f(0.5f, 0.5f, 0.5f, 0.5f);
					if (CheckMouseIn(x - 5 + 74 * 4, y + h - 50, 73, 27))
					{
						glColor4f(1.0f, 1.0f, 0.0f, 0.5f);
					}
					pDrawBarForm(x - 5 + 74 * 4, y + h - 50, 73, 27);
					glColor3f(1.0, 1.0, 1.0);
					DisableAlphaBlend();

					this->DrawButton(x - 5 + 74 * 4, y + h - 50, 73, 27, DailyReward.RecvGiftAction);

					EnableAlphaTest(1);
					glColor4f(1.0, 1.0, 1.0, 1.0);
					pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
					pSetTextColor(pTextThis(), 255, 255, 255, 180);
					pDrawTextOut(pTextThis(), x - 5 + 74 * 4, y + h - 42.5, "Redeem", 73, 0, (LPINT)3, 0);
					glColor3f(1.0, 1.0, 1.0);
					DisableAlphaBlend();
				}
				else if (SelectedDay > today.tm_mday)
				{
					EnableAlphaTest(1);
					glColor4f(0.5f, 0.5f, 0.5f, 0.5f);
					if (CheckMouseIn(x - 5 + 74 * 4, y + h - 50, 73, 27))
					{
						glColor4f(0.0f, 1.0f, 1.0f, 0.5f);
					}
					pDrawBarForm(x - 5 + 74 * 4, y + h - 50, 73, 27);
					glColor3f(1.0, 1.0, 1.0);
					DisableAlphaBlend();

					this->DrawButton(x - 5 + 74 * 4, y + h - 50, 73, 27, DailyReward.RecvGiftAction);

					EnableAlphaTest(1);
					glColor4f(1.0, 1.0, 1.0, 1.0);
					pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
					pSetTextColor(pTextThis(), 255, 255, 255, 180);
					pDrawTextOut(pTextThis(), x - 5 + 74 * 4, y + h - 42.5, "Coming Soon", 73, 0, (LPINT)3, 0);
					glColor3f(1.0, 1.0, 1.0);
					DisableAlphaBlend();
				}

				if (this->Type < 2960)
				{
					DrawItemIMG(x + 280, y + 100, 70, 85, this->Type, this->Level, this->Ex, 0, 0);
				}
				else if (this->Type >= 6144 && this->Type < 6444)
				{
					DrawItemIMG(x + 280, y + 100, 90, 90, this->Type, this->Level, this->Ex, 0, 0);
				}
				else
				{
					DrawItemIMG(x + 280, y + 100, 90, 65, this->Type, this->Level, this->Ex, 0, 0);
				}
			}
			else
			{
				pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
				pSetTextColor(pTextThis(), 255, 255, 255, 180);
				pDrawTextOut(pTextThis(), x + 260, y + 50, "No information available...", 130, 0, (LPINT)3, 0);
			}
		}
	}
	else
	{
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 180);
		pDrawTextOut(pTextThis(), x + 60, y + 50, "No information available...", 200, 0, (LPINT)3, 0);
	}
}

void cDailyReward::DrawMain()
{
	//if (this->OpenDaily == false)
	//{
	//	pDrawLegend(0, 0, "");
	//	SetFontType(1);
	//	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	//	pSetTextColor(pTextThis(), 255, 255, 255, 180);
	//	pDrawTextOut(pTextThis(), (int)10, (int)195, "Open (V)", 0, 0, (LPINT)1, 0);
	//	pDrawLegend(0, 0, "");
	//}
	//else
	//{
	//	pDrawLegend(0, 0, "");
	//	SetFontType(1);
	//	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	//	pSetTextColor(pTextThis(), 255, 255, 255, 180);
	//	pDrawTextOut(pTextThis(), (int)10, (int)195, "Close (V)", 0, 0, (LPINT)1, 0);
	//	pDrawLegend(0, 0, "");
	//}

	if (this->OpenDaily == false)
	{
		EnableAlphaTest(1);

		glColor4f(0.0f, 0.0f, 0.0f, 0.5f);

		pDrawBarForm(65, 155, 100, 40);

		glColor3f(1.0, 1.0, 1.0);

		DisableAlphaBlend();

		EnableAlphaTest(1);
		glColor4f(1.0, 1.0, 1.0, 1.0);

		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 0, 0, 180);
		pDrawTextOut(pTextThis(), (int)70, (int)160, "REWARD DAILY:", 0, 0, (LPINT)1, 0);

		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 180);
		pDrawTextOut(pTextThis(), (int)73, (int)170, "- Check in daily to receive rewards.", 0, 0, (LPINT)1, 0);
		pDrawTextOut(pTextThis(), (int)73, (int)180, "- Open Daily Reward in Inventory (V).", 0, 0, (LPINT)1, 0);

		glColor3f(1.0, 1.0, 1.0);

		DisableAlphaBlend();
	}
}

void cDailyReward::SendRequest(BYTE type, int value)
{
	PMSG_DAILY_REWARD_SEND pRequest;

	pRequest.h.set((LPBYTE)&pRequest, 0xFB, 0x02, sizeof(pRequest));
	pRequest.Type = type;
	pRequest.Value = value;

	DataSend((LPBYTE)&pRequest, pRequest.h.size);
}

bool cDailyReward::AllowedGift()
{
	return Loaded && State[SelectedDay - 1] == 0 && SelectedDay <= CurDay;
}

void cDailyReward::RecvGiftAction(LPVOID pClass)
{
	static DWORD lastSend = 0;
	if ((GetTickCount() - lastSend) < 400)
	{
		return;
	}

	cDailyReward* This = (cDailyReward*)pClass;

	if (This->AllowedGift())
	{
		lastSend = GetTickCount();
		This->SendRequest(0x02, This->SelectedDay);
	}
}

void cDailyReward::GCRecvUserInfo(BYTE* a)
{
	PMSG_DAILY_REWARD_USER_INFO_RECV* Data = (PMSG_DAILY_REWARD_USER_INFO_RECV*)a;
	this->CurDay = Data->CurDay;
	this->MaxDay = Data->MaxDay;
	this->FWday = Data->FWday;
	this->Timer = Data->Timer;

	for (int i = 0; i < 31; i++)
	{
		this->State[i] = Data->State[i];
	}

	if (State[CurDay - 1] == 0)
	{
		Blink = true;
	}
	else
	{
		Blink = false;
	}

	Loaded = true;
}

int cDailyReward::CheckItemInfo(signed int a1)
{
	if (a1 > 3092)
	{
		if (a1 > 4661)
		{
			if (a1 > 5685 || a1 < 5676 && (a1 < 5164 || a1 > 5173))
				return 0;
		}
		else if (a1 < 4652 && (a1 > 4149 || a1 < 4140 && (a1 < 3628 || a1 > 3637)))
		{
			return 0;
		}

		return 1;
	}

	if (a1 >= 3089)
		return 1;

	if (a1 > 2071)
	{
		if (a1 != 2580 && (a1 <= 2589 || a1 > 2592))
			return 0;
		return 1;
	}

	if (a1 == 2071 || a1 <= 1041 && (a1 >= 1040 || a1 >= 26 && a1 <= 28))
		return 1;

	return 0;
}

void cDailyReward::GCRecvDayInfo(BYTE* a)
{
	PMSG_DAILY_REWARD_DAY_INFO_RECV* Data = (PMSG_DAILY_REWARD_DAY_INFO_RECV*)a;

	DayInfo = true;

	if (Data->Type != -1)
	{
		this->Type = Data->Type;

		DWORD dwAddress;
		int a5;
		int a6;
		int a7;
		int a8;
		int a9;
		DWORD a10;

		dwAddress = (DWORD)&this->Item;

		*(WORD*)dwAddress = Data->Type;
		a5 = Data->Dur;
		*(BYTE*)(dwAddress + 22) = a5;
		a6 = Data->Item[3];
		*(BYTE*)(dwAddress + 23) = a6;
		a7 = Data->Item[4];
		*(BYTE*)(dwAddress + 24) = a7;
		a8 = Data->Item[5];
		*(BYTE*)(dwAddress + 97) = (a8 & 2) >> 1 > 0;
		*(BYTE*)(dwAddress + 98) = (a8 & 4) >> 2 > 0;
		*(BYTE*)(dwAddress + 73) = 16 * (a8 & 8) >> 7 > 0;
		a9 = Data->Item[6];
		*(WORD*)(dwAddress + 69) = (a9 & 0xF0) >> 4;
		*(WORD*)(dwAddress + 71) = a9 & 0xF;

		a10 = (DWORD)&Data->Item[7];

		if (a10)
		{
			*(BYTE*)(dwAddress + 79) = 5;

			for (int i = 0; i < 5; ++i)
				*(BYTE*)(i + dwAddress + 74) = *(BYTE*)(i + a10);

			for (int j = 0; j < 5; ++j)
			{
				if (*(BYTE*)(j + a10) == 255)
				{
					*(BYTE*)(dwAddress + 79) = j;
					break;
				}

				if (*(BYTE*)(j + a10) == 254)
				{
					*(BYTE*)(j + dwAddress + 80) = -1;
				}
				else
				{
					*(BYTE*)(j + dwAddress + 80) = *(BYTE*)(j + a10) % 50;
					*(BYTE*)(j + dwAddress + 85) = *(BYTE*)(j + a10) / 50 + 1;
				}
			}

			if (this->CheckItemInfo(*(WORD*)dwAddress))
			{
				*(BYTE*)(dwAddress + 90) = a9;
				*(WORD*)(dwAddress + 69) = 0;
				*(WORD*)(dwAddress + 71) = 0;
			}
			else
			{
				*(BYTE*)(dwAddress + 90) = -1;
			}
		}
		else
		{
			*(BYTE*)(dwAddress + 79) = 0;
		}

		*(BYTE*)(dwAddress + 96) = 0;
		*(DWORD*)(dwAddress + 103) = 1;

		if (Data->PeriodTime)
		{
			this->Item.PeriodItem = 1;
			this->Item.ExpireDateConvert = Data->PeriodTime;
		}

		((void(__cdecl*)(ObjectItem * lpItem, BYTE Option, BYTE Special, BYTE Value)) 0x535563)(&this->Item, Data->Item[1], Data->Item[3], Data->Item[4]);
	}

	memcpy_s(Text, 100, Data->Text, 100);
}