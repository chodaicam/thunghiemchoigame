#include "stdafx.h"
#include "AccountInfo.h"
#include "PrintPlayer.h"
#include "Interface.h"
#include "Protect.h"
#include "Offset.h"
#include "Util.h"

CCAccountInfo gAccountInfo;

CCAccountInfo::CCAccountInfo()
{
	this->Open = false;
}

CCAccountInfo::~CCAccountInfo()
{

}

void CCAccountInfo::Button()
{
	if (CheckWindow(WINDOWS_CHARACTER))
	{
		if (CheckMouseIn(566, 396, 24, 24))
		{
			pDrawLegend(0, 0, "");
			pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
			pSetTextColor(pTextThis(), 255, 255, 255, 255);
			pDrawTextOut(pTextThis(), 560, 383, "Account Info", 60, 0, (LPINT)3, 0);
			pDrawLegend(0, 0, "");

			if (IsRelease)
			{
				pPlayBuffer(25, 0, 0);
				pPlayBuffer(28, 0, 0);

				bool prevOpen = this->Open;
				this->Open = !this->Open;

				if (!prevOpen && this->Open)
				{
					// Chỉ đóng Pet/Quest 1 lần lúc vừa bật Account Info
					if (CheckWindow(WINDOWS_PET))
					{
						CloseWindow(WINDOWS_PET);
					}
					if (CheckWindow(WINDOWS_QUEST))
					{
						CloseWindow(WINDOWS_QUEST);
					}
				}
				else if (!this->Open)
				{
					SetCursorFocus(false);
				}

				IsRelease = false;
			}
		}

		if (this->Open == true)
		{
			RenderBitmap(337, 566, 395, 24.0, 24.0, 0, 0, 0.75, 0.75, 1, 1, 0);
		}
		else
		{
			RenderBitmap(338, 566, 395, 24.0, 24.0, 0, 0, 0.75, 0.75, 1, 1, 0);
		}
	}

	this->Render();
}

void CCAccountInfo::Render()
{
	if (!this->Open)
	{
		return;
	}

	if (!CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_MOVE_LIST) || CheckWindow(WINDOWS_INVENTORY))
	{
		SetCursorFocus(false);
		this->Open = false;
		return;
	}

	if (GetKeyState(VK_ESCAPE) & 0x8000)
	{
		keybd_event(VK_ESCAPE, 0, KEYEVENTF_KEYUP, 0);
		SetCursorFocus(false);
		this->Open = false;
		return;
	}

	float pos_x = 0.0f;
	float pos_y = (MAIN_RESOLUTION_WIDTH > 800) ? 2.5f : 2.0f;

	EnableAlphaTest(true);
	glColor3f(1.0f, 1.0f, 1.0f);

	// FUNDO
	RenderBitmap(260, 260.0f, 0.0f, 190.0f, 256.0f, 0.f, 0.f, 0.7421875f, 1.0f, 1.f, 1.f, 0.f);
	RenderBitmap(261, 260.0f, 256.0f, 190.0f, 177.0f, 0.f, 0.f, 0.7421875f, 0.69140625f, 1.f, 1.f, 0.f);

	// TITULO
	pDrawLegend(0, 0, "");
	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	pSetTextColor(pTextThis(), 255, 255, 255, 255);
	pDrawTextOut(pTextThis(), 260, 15, "Account Info", 190, 0, (LPINT)3, 0);
	pDrawLegend(0, 0, "");

	// DETALHE TOP
	RenderBitmap(279, pos_x + 260.0f, pos_y + 78.0f, 190.0f, 10.0f, 0.f, 0.f, 0.7421875f, 0.625f, 1.f, 1.f, 0.f);

	// PAGE
	this->AccountPage();

	// DETALHE FOOTER
	RenderBitmap(279, pos_x + 260.0f, pos_y + 378.0f, 190.0f, 10.0f, 0, 0, 0.7421875, 0.625, 1, 1, 0);

	// Đặt trong CCAccountInfo::Render() thay cho khối CLOSE FUNCTION hiện tại:
	const float FIX = -190.0f;
	const float closeX = 475.0f + FIX; // 285.0f
	const float closeY = 395.0f;
	const float closeW = 24.0f;
	const float closeH = 24.0f;

	const int hitPadLeft = 18;
	const int hitPadRight = 24;
	const int hitPadTop = 14;
	const int hitPadBottom = 14;
	const int hitX = (int)closeX - hitPadLeft;
	const int hitY = (int)closeY - hitPadTop;
	const int hitW = (int)closeW + hitPadLeft + hitPadRight;
	const int hitH = (int)closeH + hitPadTop + hitPadBottom;

	static bool closeArmed = false;
	const bool mouseInClose = CheckMouseIn(hitX, hitY, hitW, hitH) != 0;
	const bool lbuttonDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;

	if (mouseInClose)
	{
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 255);
		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawTextOut(pTextThis(), closeX, 385.0f, "Close", 0, 0, (LPINT)1, 0);

		if (lbuttonDown)
		{
			closeArmed = true;
		}

		if (IsRelease || (closeArmed && !lbuttonDown))
		{
			RenderBitmap(281, closeX, closeY, closeW, closeH, 0, 0, 0.75f, 0.75f, 1, 1, 0);
			pPlayBuffer(25, 0, 0);
			pPlayBuffer(28, 0, 0);

			SetCursorFocus(false);
			this->Open = false;
			closeArmed = false;
			IsRelease = false;
		}
		else
		{
			RenderBitmap(lbuttonDown ? 281 : 280, closeX, closeY, closeW, closeH, 0, 0, 0.75f, 0.75f, 1, 1, 0);
		}
	}
	else
	{
		if (!lbuttonDown)
		{
			closeArmed = false;
		}
		RenderBitmap(280, closeX, closeY, closeW, closeH, 0, 0, 0.75f, 0.75f, 1, 1, 0);
	}

	EnableAlphaTest(true);
	glColor3f(1.0f, 1.0f, 1.0f);
	glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void CCAccountInfo::AccountPage()
{
	float pos_x = 0.0f;
	float pos_y = (MAIN_RESOLUTION_WIDTH > 800) ? 2.5f : 2.0f;

	EnableAlphaTest(true);
	glColor3f(1.0f, 1.0f, 1.0f);

	char InfoAccountCode[2][50];

	if (ViewAuthority != 1)
	{
		sprintf_s(InfoAccountCode[0], "Status:");
		sprintf_s(InfoAccountCode[1], "GameMaster");

		pDrawLegend(0, 0, "");
		SetFontType(1);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawText2(pTextThis(), pos_x + 280.0f, pos_y + 45.0f, InfoAccountCode[0], 110, 0, (PINT)1, 0);
		pDrawLegend(0, 0, "");

		pDrawLegend(0, 0, "");
		SetFontType(1);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 0, 0, 255);
		pDrawText2(pTextThis(), pos_x + 380.0f, pos_y + 45.0f, InfoAccountCode[1], 50, 0, (PINT)4, 0);
		pDrawLegend(0, 0, "");
	}
	else
	{
		sprintf_s(InfoAccountCode[0], "Status:");
		sprintf_s(InfoAccountCode[1], "Player");

		pDrawLegend(0, 0, "");
		SetFontType(1);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawText2(pTextThis(), pos_x + 280.0f, pos_y + 45.0f, InfoAccountCode[0], 110, 0, (PINT)1, 0);
		pDrawLegend(0, 0, "");

		pDrawLegend(0, 0, "");
		SetFontType(1);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 0, 110, 255, 255);
		pDrawText2(pTextThis(), pos_x + 380.0f, pos_y + 45.0f, InfoAccountCode[1], 50, 0, (PINT)4, 0);
		pDrawLegend(0, 0, "");
	}

	pDrawLegend(0, 0, "");
	SetFontType(1);
	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	pSetTextColor(pTextThis(), 255, 255, 255, 255);
	pDrawText2(pTextThis(), pos_x + 280.0f, pos_y + 55.0f, "Plan:", 110, 0, (PINT)1, 0);
	pDrawLegend(0, 0, "");

	char InfoAccount[50];
	sprintf_s(InfoAccount, "%s", ViewVipName);
	pDrawLegend(0, 0, "");
	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	pSetTextColor(pTextThis(), 255, 215, 0, 255);
	pDrawText2(pTextThis(), pos_x + 380.0f, pos_y + 55.0f, InfoAccount, 50, 0, (PINT)4, 0);
	pDrawLegend(0, 0, "");

	if (ViewAccountLevel >= 1)
	{
		pDrawLegend(0, 0, "");
		SetFontType(1);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawText2(pTextThis(), pos_x + 280.0f, pos_y + 65.0f, "Expire:", 110, 0, (PINT)1, 0);
		pDrawLegend(0, 0, "");

		pDrawLegend(0, 0, "");
		char InfoAccountDuration[50];
		sprintf_s(InfoAccountDuration, "%s", ViewAccountExpireDate);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 215, 0, 255);
		pDrawText2(pTextThis(), pos_x + 360.0f, pos_y + 65.0f, InfoAccountDuration, 70, 0, (PINT)4, 0);
		pDrawLegend(0, 0, "");
	}
	else
	{
		pDrawLegend(0, 0, "");
		SetFontType(1);
		pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
		pSetTextColor(pTextThis(), 255, 255, 255, 255);
		pDrawText2(pTextThis(), pos_x + 280.0f, pos_y + 65.0f, "Use command: /buyvip day, week or month", 150, 0, (PINT)1, 0);
		pDrawLegend(0, 0, "");
	}

	this->StatusPage();

	EnableAlphaTest(true);
	glColor3f(1.0f, 1.0f, 1.0f);
	glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void CCAccountInfo::StatusPage()
{
	float pos_x = 0.0f;
	float pos_y = (MAIN_RESOLUTION_WIDTH > 800) ? 2.5f : 2.0f;

	char TextCharacter[50][50];
	char InfoCharacter[50][50];

	sprintf_s(TextCharacter[0], "Advanced Status");
	sprintf_s(TextCharacter[1], "Resets:");
	sprintf_s(TextCharacter[2], "Master Resets:");
	sprintf_s(TextCharacter[3], "Money Rate:");
	sprintf_s(TextCharacter[4], "Critical Damage Rate:");
	sprintf_s(TextCharacter[5], "Critical Damage Rate (PVM):");
	sprintf_s(TextCharacter[6], "Critical Damage Rate (PVP):");
	sprintf_s(TextCharacter[7], "Excellent Damage Rate:");
	sprintf_s(TextCharacter[8], "Excellent Damage Rate (PVM):");
	sprintf_s(TextCharacter[9], "Excellent Damage Rate (PVP):");
	sprintf_s(TextCharacter[10], "Double Damage Rate:");
	sprintf_s(TextCharacter[11], "Triple Damage Rate:");
	sprintf_s(TextCharacter[12], "Ignore Damage Rate:");
	sprintf_s(TextCharacter[13], "Ignore SD Rate: ");
	sprintf_s(TextCharacter[14], "Damage (PVP) Rate: ");
	sprintf_s(TextCharacter[15], "Shield Skill Damage Reduction Rate: ");
	sprintf_s(TextCharacter[16], "Damage SD Reduction Rate: ");
	sprintf_s(TextCharacter[17], "SD Decrease Damage Rate: ");
	sprintf_s(TextCharacter[18], "Increase Defense (PVP): ");
	sprintf_s(TextCharacter[19], "Reduction Damage:");
	sprintf_s(TextCharacter[20], "Reflect Damage: ");

	sprintf_s(InfoCharacter[0], "Rate %%");
	sprintf_s(InfoCharacter[1], "%d", ViewReset);
	sprintf_s(InfoCharacter[2], "%d", ViewMReset);

	STRUCT_DECRYPT
		sprintf_s(InfoCharacter[3], "%d%%", ViewMoneyRate - 100);
	sprintf_s(InfoCharacter[4], "%d%%", ViewCriticalDamageRate);
	sprintf_s(InfoCharacter[5], "%d%%", ViewCriticalDamagePVM / 10);
	sprintf_s(InfoCharacter[6], "%d%%", ViewCriticalDamagePVP / 10);
	sprintf_s(InfoCharacter[7], "%d%%", ViewExellentDamageRate);
	sprintf_s(InfoCharacter[8], "%d%%", ViewExellentDamagePVM / 10);
	sprintf_s(InfoCharacter[9], "%d%%", ViewExellentDamagePVP / 10);
	sprintf_s(InfoCharacter[10], "%d%%", ViewDoubleDamageRate);
	sprintf_s(InfoCharacter[11], "%d%%", ViewTripleDamageRate);
	sprintf_s(InfoCharacter[12], "%d%%", ViewIgnoreDefenceRate);
	sprintf_s(InfoCharacter[13], "%d%%", ViewIgnoreSDRate);
	sprintf_s(InfoCharacter[14], "%d%%", ViewIncreaseDamagePvP / 100);
	sprintf_s(InfoCharacter[15], "%d%%", ViewShieldSkillDamageReductionRate);
	sprintf_s(InfoCharacter[16], "%d%%", ViewSDDamageReductionRate);
	sprintf_s(InfoCharacter[17], "%d%%", ViewSDDecreaseDamageRate);
	sprintf_s(InfoCharacter[18], "%d%%", ViewIncreaseDefencePvP);
	sprintf_s(InfoCharacter[19], "%d%%", ViewDamageReductionRate);
	sprintf_s(InfoCharacter[20], "%d%%", ViewTotalDamageReflect);
	STRUCT_ENCRYPT

		for (int i = 0; i < 21; i++)
		{
			SetFontType(0);
			EnableAlphaTest(true);
			pBackgroundTextColor(pTextThis(), 0, 0, 0, 100);
			pDrawText2(pTextThis(), pos_x + 280.0f, pos_y + 107.0f + (i * 10), TextCharacter[i], 110, 0, (PINT)1, 0);

			SetFontType(1);
			EnableAlphaTest(true);
			pBackgroundTextColor(pTextThis(), 0, 0, 0, 100);
			pDrawText2(pTextThis(), pos_x + 390.0f, pos_y + 107.0f + (i * 10), InfoCharacter[i], 40, 0, (PINT)4, 0);
		}

	DisableAlphaBlend();
	EnableAlphaTest(true);
	glColor3f(1.0f, 1.0f, 1.0f);
	glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}