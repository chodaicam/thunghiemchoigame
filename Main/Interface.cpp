#include "stdafx.h"
#include "Interface.h"
#include "Offset.h"
#include "Protect.h"
#include "Util.h"
#include "ClearInv.h"
#include "JewelBank.h"
#include "CustomLuckyWheel.h"
#include "AccountInfo.h"
#include "RewardDaily.h"
#include <ctime>
#include "PrintPlayer.h"

Interface gInterface;


void Interface::Load()
{
	SetCompleteHook(0xE8, 0x0063BC32, &CLoadImagesTGA);

	SetCompleteHook(0xE8, 0x0062CCCA, &CLoadImagesJPG);

	SetCompleteHook(0xE8, 0x0059D3F8, this->Work);

	SetCompleteHook(0xE8, 0x0059D42A, DrawInterfaceToobar);
}

int CLoadImagesTGA(int a1, int a2, int a3, int a4, int a5, int a6)
{
	/*  Change Ware */
	gInterface.LoadImage(1, "Custom\\Interface\\Page0.tga", 145);
	gInterface.LoadImage(1, "Custom\\Interface\\Page1.tga", 146);
	gInterface.LoadImage(1, "Custom\\Interface\\Page2.tga", 147);
	gInterface.LoadImage(1, "Custom\\Interface\\Page3.tga", 148);
	gInterface.LoadImage(1, "Custom\\Interface\\Page4.tga", 149);
	gInterface.LoadImage(1, "Custom\\Interface\\Page5.tga", 150);

	gInterface.LoadImage(1, "Custom\\Interface\\newui_option_check.tga", 151);

	gInterface.LoadImage(1, "Custom\\Interface\\fps_bg.tga", 334);

	///* Reward Daily*/
	gInterface.LoadImage(1, "Custom\\Reward\\closed.tga", 178);
	gInterface.LoadImage(1, "Custom\\Reward\\opened.tga", 179);
	gInterface.LoadImage(1, "Custom\\Reward\\giftboxnotice.tga", 180);

	/* PATENTE */
	gInterface.LoadImage(1, "Custom\\Patente\\Rainha.tga", INTERFACE_IMG::PATENT_02); // Rainha do Mu
	gInterface.LoadImage(1, "Custom\\Patente\\Rei.tga", INTERFACE_IMG::PATENT_03); // Rei
	gInterface.LoadImage(1, "Custom\\Patente\\TOPSM.tga", INTERFACE_IMG::PATENT_04); // DuelEvent SM
	gInterface.LoadImage(1, "Custom\\Patente\\TOPBK.tga", INTERFACE_IMG::PATENT_05); // DuelEvent BK
	gInterface.LoadImage(1, "Custom\\Patente\\TOPELF.tga", INTERFACE_IMG::PATENT_06); // DuelEvent Elf
	gInterface.LoadImage(1, "Custom\\Patente\\TOPMG.tga", INTERFACE_IMG::PATENT_07); // DuelEvent MG
	gInterface.LoadImage(1, "Custom\\Patente\\TOPDL.tga", INTERFACE_IMG::PATENT_08); // DuelEvent DL
	gInterface.LoadImage(1, "Custom\\Patente\\TOPALL.tga", INTERFACE_IMG::PATENT_09); // DuelEvent ALL
	gInterface.LoadImage(1, "Custom\\Patente\\DeathEvent.tga", INTERFACE_IMG::PATENT_10); // DeathEvent
	gInterface.LoadImage(1, "Custom\\Patente\\TheftEvent.tga", INTERFACE_IMG::PATENT_11); // TheftEvent
	gInterface.LoadImage(1, "Custom\\Patente\\SobreEvent.tga", INTERFACE_IMG::PATENT_12); // SobreEvent
	gInterface.LoadImage(1, "Custom\\Patente\\PairEvent1.tga", INTERFACE_IMG::PATENT_13); // PairEvent1
	gInterface.LoadImage(1, "Custom\\Patente\\PairEvent2.tga", INTERFACE_IMG::PATENT_14); // PairEvent2	

	return RLoadImagesTGA(a1, a2, a3, a4, a5, a6);
}

int CLoadImagesJPG(int a1, int a2, int a3, int a4, int a5, int a6)
{
	gInterface.LoadImage(0, "Custom\\Buttons\\accinfo_pressed.jpg", 337);
	gInterface.LoadImage(0, "Custom\\Buttons\\accinfo_view.jpg", 338);

	/* Clear Inv */
	gInterface.LoadImage(0, "Custom\\Interface\\clear_01.jpg", 221);
	gInterface.LoadImage(0, "Custom\\Interface\\clear_02.jpg", 222);

	gInterface.LoadImage(0, "Custom\\Effect\\Fire02.jpg", 329);
	gInterface.LoadImage(0, "Custom\\Effect\\Flare.jpg", 322);
	gInterface.LoadImage(0, "Custom\\Effect\\soketmagic_stape02.jpg", 319);
	gInterface.LoadImage(0, "Custom\\Effect\\shiny04.jpg", 328);
	gInterface.LoadImage(0, "Custom\\Effect\\shiny05.jpg", 321);
	gInterface.LoadImage(0, "Custom\\Effect\\pin_lights.jpg", 323);
	gInterface.LoadImage(0, "Custom\\Effect\\lightning2.jpg", 330);
	gInterface.LoadImage(0, "Custom\\Effect\\lightmarks.jpg", 320);
	gInterface.LoadImage(0, "Custom\\Effect\\lighting_mega01.jpg", 324);
	gInterface.LoadImage(0, "Custom\\Effect\\lighting_mega02.jpg", 325);
	gInterface.LoadImage(0, "Custom\\Effect\\lighting_mega03.jpg", 326);
	gInterface.LoadImage(0, "Custom\\Effect\\flareRed.jpg", 327);
	gInterface.LoadImage(0, "Custom\\Effect\\Impack03.jpg", 332);

	gInterface.LoadImage(0, "Custom\\Buttons\\hp_on.jpg", 2190);
	gInterface.LoadImage(0, "Custom\\Buttons\\hp_off.jpg", 2191);

	gInterface.LoadImage(0, "Custom\\Buttons\\whare_on.jpg", 2192);
	gInterface.LoadImage(0, "Custom\\Buttons\\whare_off.jpg", 2193);

	gInterface.LoadImage(0, "Custom\\Interface\\LuckyWheel\\left.jpg", 1998);
	gInterface.LoadImage(0, "Custom\\Interface\\LuckyWheel\\right.jpg", 1999);

	pLoadImage("Skill\\bossrock1_R.JPG", 1851, 9729, 10496, 0, 1);//2101

	//lightning2
	return RLoadImagesJPG(a1, a2, a3, a4, a5, a6);
}


void Interface::Work()
{
	if (gProtect.m_MainInfo.EnableClearInv != 0)
	{
		gClearInv.Render();
	}

	if (gProtect.m_MainInfo.EnableJewelBank != 0)
	{
		gJewelBank.Render();
	}

	if (gProtect.m_MainInfo.EnableFPSView != 0)
	{
		gInterface.ViewFPS();
	}
	if (gProtect.m_MainInfo.EnableLuckyWeel != 0)
	{
		gLuckyWheel.MainProc();
	}

	DailyReward.Draw();

	pDrawInterface();

	if (gProtect.m_MainInfo.EnableJewelBank != 0)
	{
		if (CheckWindow(WINDOWS_INVENTORY) && !CheckWindow(WINDOWS_WAREHOUSE) && !CheckWindow(WINDOWS_SHOP) && !CheckWindow(WINDOWS_TRADE) && !CheckWindow(WINDOWS_CHAOS_MIX) && !CheckWindow(WINDOWS_REFINERY))
		{
			float FIX = CheckWindow(WINDOWS_CHARACTER) ? -190.0f : 0.0f;

			// Mặc định: Level >= 50 (và level 49 giữ nguyên vị trí hiện tại)
			float jewelX = 553.0f;
			float dailyMouseX = 577.0f;
			float dailyRenderX = 578.0f;
			float wheelMouseX = 601.0f;
			float wheelRenderX = 602.5f;

			if (ViewLevel >= 1 && ViewLevel <= 5)
			{
				// Level 1..5: nút đầu tiên tại x = 498, các nút bên phải giữ nguyên khoảng cách
				jewelX = 498.0f;
				dailyMouseX = 498.0f + 26.0f;   // 524.0f
				dailyRenderX = 498.0f + 27.0f;  // 525.0f
				wheelMouseX = 498.0f + 52.0f;   // 550.0f
				wheelRenderX = 498.0f + 53.5f;  // 551.5f
			}
			else if (ViewLevel >= 6 && ViewLevel < 49)
			{
				// Level 6..<49: chỉ Lucky Wheel dịch về x = 499
				wheelMouseX = 499.0f;
				wheelRenderX = 499.0f;
			}

			if (!CheckWindow(WINDOWS_CHARACTER))
			{
				// 1. Nút Jewel Bank
				if (CheckMouseIn((int)(jewelX + FIX), 395, 24, 24) && IsRelease)
				{
					pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

					JewelOpen = !JewelOpen;
					SetCursorFocus(JewelOpen);

					if (JewelOpen)
					{
						DailyReward.OpenDaily = false;
						gInterface.Data[eLuckyWheelMain].OnShow = false;
						if (ClearRun == true) { ClearRun = false; }
					}

					IsRelease = false;
				}

				// 2. Nút Daily Reward
				if (CheckMouseIn((int)(dailyMouseX + FIX), 395, 24, 24) && IsRelease)
				{
					pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

					DailyReward.OpenDaily = !DailyReward.OpenDaily;
					SetCursorFocus(DailyReward.OpenDaily);

					if (DailyReward.OpenDaily)
					{
						JewelOpen = false;
						ClearRun = false;
						gInterface.Data[eLuckyWheelMain].OnShow = false;

						tm today;
						time_t ltime;
						time(&ltime);
						localtime_s(&today, &ltime);

						int targetDay = (DailyReward.Loaded && DailyReward.CurDay > 0) ? DailyReward.CurDay : today.tm_mday;
						if (DailyReward.MaxDay > 0 && targetDay > DailyReward.MaxDay) { targetDay = DailyReward.MaxDay; }
						if (targetDay < 1) { targetDay = 1; }

						DailyReward.SelectedDay = targetDay;
						DailyReward.OnOpen();
						DailyReward.SendRequest(0x01, DailyReward.SelectedDay);
						DailyReward.ClearDayGift();
					}

					IsRelease = false;
				}

				// 3. Nút Lucky Wheel
				if (gProtect.m_MainInfo.EnableLuckyWeel != 0 && CheckMouseIn((int)(wheelMouseX + FIX), 395, 24, 24) && IsRelease)
				{
					pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

					bool nextState = !gInterface.Data[eLuckyWheelMain].OnShow;
					gInterface.Data[eLuckyWheelMain].EventTick = GetTickCount();
					gInterface.Data[eLuckyWheelMain].OnShow = nextState;
					SetCursorFocus(nextState);

					if (nextState)
					{
						JewelOpen = false;
						ClearRun = false;
						DailyReward.OpenDaily = false;
					}

					IsRelease = false;
				}
			}

			// Tooltip & Render nút Jewel Bank
			if (CheckMouseIn((int)(jewelX + FIX), 395, 24, 24))
			{
				pDrawLegend(0, 0, "");
				pSetTextColor(pTextThis(), 255, 255, 255, 255);
				pDrawTextOut(pTextThis(), (int)(jewelX - 84.0f + FIX), 385, JewelOpen ? "Close Jewel Bank" : "Open Jewel Bank", 190, 0, (LPINT)3, 0);
				pDrawLegend(0, 0, "");
			}
			RenderBitmap(JewelOpen ? 1890 : 1891, jewelX + FIX, 395, 22.0, 24.0, 0, 0, 0.75, 0.75, 1, 1, 0);

			// Tooltip & Render nút Daily Reward
			if (CheckMouseIn((int)(dailyMouseX + FIX), 395, 24, 24))
			{
				pDrawLegend(0, 0, "");
				pSetTextColor(pTextThis(), 255, 255, 255, 255);
				pDrawTextOut(pTextThis(), (int)(dailyMouseX - 83.0f + FIX), 385, DailyReward.OpenDaily ? "Close Daily Reward" : "Open Daily Reward", 190, 0, (LPINT)3, 0);
				pDrawLegend(0, 0, "");
			}
			RenderBitmap(DailyReward.OpenDaily ? 1890 : 1891, dailyRenderX + FIX, 395, 22.0, 24.0, 0, 0, 0.75, 0.75, 1, 1, 0);

			// Tooltip & Render nút Lucky Wheel
			if (gProtect.m_MainInfo.EnableLuckyWeel != 0)
			{
				if (CheckMouseIn((int)(wheelMouseX + FIX), 395, 24, 24))
				{
					pDrawLegend(0, 0, "");
					pSetTextColor(pTextThis(), 255, 255, 255, 255);
					pDrawTextOut(pTextThis(), (int)(wheelMouseX - 85.0f + FIX), 385, gInterface.Data[eLuckyWheelMain].OnShow ? "Close Lucky Wheel" : "Open Lucky Wheel", 190, 0, (LPINT)3, 0);
					pDrawLegend(0, 0, "");
				}
				RenderBitmap(gInterface.Data[eLuckyWheelMain].OnShow ? 1890 : 1891, wheelRenderX + FIX, 395, 22.0, 24.0, 0, 0, 0.75, 0.75, 1, 1, 0);
			}
		}
	}

	if (gProtect.m_MainInfo.EnableClearInv != 0)
	{
		if (CheckWindow(WINDOWS_INVENTORY))
		{
			float FIX;

			if (CheckWindow(WINDOWS_CHARACTER))
			{
				FIX = -190;
			}
			else
			{
				FIX = 0;
			}

			if (CheckMouseIn(600 + FIX, 368, 20.0, 20.0) && IsRelease)
			{
				pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

				ClearRun = !ClearRun;

				if (!ClearRun)
				{
					SetCursorFocus(false);
				}
				else
				{
					SetCursorFocus(true);
				}

				if (JewelOpen == true)
				{
					JewelOpen = false;
				}

				IsRelease = false;

			}

			if (CheckMouseIn(600 + FIX, 368, 20.0, 20.0))
			{
				pDrawLegend(0, 0, "");
				pSetTextColor(pTextThis(), 255, 255, 255, 255);
				pDrawTextOut(pTextThis(), 505 + FIX, 355, "Clear Inventory", 190, 0, (LPINT)3, 0);
				pDrawLegend(0, 0, "");

			}

			if (ClearRun == true)
			{
				RenderBitmap(222, 605 + FIX, 368, 18.0, 18.0, 0, 0, 0.75, 0.75, 1, 1, 0);
			}
			else
			{
				RenderBitmap(221, 605 + FIX, 368, 18.0, 18.0, 0, 0, 0.75, 0.75, 1, 1, 0);
			}

		}
	}

	// Nếu người chơi mở Pet hoặc Quest sau khi đã bật Account Info thì tự tắt Account Info
	if (gAccountInfo.Open && (CheckWindow(WINDOWS_PET) || CheckWindow(WINDOWS_QUEST)))
	{
		gAccountInfo.Open = false;
		SetCursorFocus(false);
	}

	gAccountInfo.Button();
}

void Interface::LoadImage(int Type, char* Folder, int ImageID)
{
	switch (Type)
	{
	case 0:
	{
		pLoadImage(Folder, ImageID, 9728, 10496, 0, 1); //JPG
	}
	break;
	case 1:
	{
		pLoadImageTga(Folder, ImageID, 9729, 10496, 0, 1);  //TGA
	}
	break;
	}
}

void Interface::ViewFPS()
{

	if (World == 30 || World == 34 || World >= 47 && World <= 49)
	{
		return;
	}

	if (CheckWindow(WINDOWS_INVENTORY) && CheckWindow(WINDOWS_CHARACTER) || CheckWindow(WINDOWS_INVENTORY) && CheckWindow(WINDOWS_WAREHOUSE) || CheckWindow(WINDOWS_INVENTORY) && CheckWindow(WINDOWS_TRADE) || CheckWindow(WINDOWS_INVENTORY) && CheckWindow(WINDOWS_CHAOS_MIX) || CheckWindow(WINDOWS_INVENTORY) && CheckWindow(WINDOWS_STORE) || CheckWindow(WINDOWS_INVENTORY) && CheckWindow(WINDOWS_SENIOR_MIX))
	{
		return;
	}

	float pos_x = 0.0;
	float pos_y = 0.0;

	if (MAIN_RESOLUTION_WIDTH > 800)
	{
		pos_y = 0.5;
	}

	char INFO[50] = { 0 };
	// ---
	EnableAlphaTest(true);

	glColor3f(1.0, 1.0, 1.0);

	RenderBitmap(334, pos_x, pos_y, 66.0f, 28.0f, 0.0, 0.0, 0.52, 0.78125, 1, 1, 1.0);

	glColor3f(1.0, 1.0, 1.0);

	DisableAlphaBlend();


	char Fps[60];
	sprintf_s(Fps, "FPS: %.01f", *(float*)0x57FFB88);//5754B58
	EnableAlphaTest(true);

	EnableAlphaBlend();

	glColor3f(1.0, 1.0, 1.0);
	// ---
	pSetBackgroundTextColor(pTextThis2(), 255, 255, 255, 0);
	pSetTextColor(pTextThis(), 255, 255, 255, 255);

	if (MAIN_RESOLUTION_WIDTH > 800)
	{
		pDrawTextOut(pTextThis(), pos_x - 63.0f, pos_y + 5.0f, Fps, 190, 0, (LPINT)3, 0);
	}
	else
	{
		pDrawTextOut(pTextThis(), pos_x - 63.0f, pos_y + 5.5f, Fps, 190, 0, (LPINT)3, 0);
	}

	EnableAlphaBlend();
	// ---
	DisableAlphaBlend();

	glColor3f(1.0, 1.0, 1.0);

}

void DrawInterfaceToobar(double a1, double a2, double a3, double a4)
{
	((int(*)(double, double, double, double))0x0059EDD0)(a1, a2, a3, a4);

	if (*(DWORD*)MAIN_SCREEN_STATE != 5)
	{
		return;
	}

	if (gProtect.m_MainInfo.EnableOpenWare != 0)
	{
		RenderBitmap(2193, 446.0, 452.0, 20.0, 20.0, 0, 0, 0.75, 0.75, 1, 1, 0.0);

		if (CheckMouseIn(446.0, 452.0, 24.0, 24.0))
		{
			pRenderTipText(446.0, 437.0, "WareHouse");

			if (IsRelease)
			{
				RenderBitmap(2192, 446.0, 452.0, 20.0, 20.0, 0, 0, 0.75, 0.75, 1, 1, 0.0);

				pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);

				char info[20];
				sprintf_s(info, "/%s", gProtect.m_MainInfo.StringOpenWare);
				ChatSend(info);
				IsRelease = false;
			}
		}
	}

	if (gProtect.m_MainInfo.EnableAutoPotion != 0)
	{
		RenderBitmap(2190, 175.0, 452.0, 20.0, 20.0, 0, 0, 0.75, 0.75, 1, 1, 0.0);

		if (CheckMouseIn(175.0, 452., 24.0, 24.0))
		{
			pRenderTipText(165.0, 437.0, "Auto Potion");

			if (IsRelease)
			{
				RenderBitmap(2191, 175.0, 452.0, 20.0, 20.0, 0, 0, 0.75, 0.75, 1, 1, 0.0);	//		
				pPlayBuffer(25, 0, 0); pPlayBuffer(28, 0, 0);
				char info2[20];
				sprintf_s(info2, "/%s", gProtect.m_MainInfo.StringAutoPotion);
				ChatSend(info2);
				IsRelease = false;
			}
		}
	}
}

void DrawItemToolTipText(void* item, int x, int y)
{
	const DWORD funcAddress = 0x5B2070;// 005A21A0 1.01t //5B2070 1.4j

	__asm
	{
		push 0
		push item
		push y
		push x
		call funcAddress
		add esp, 16
	}
}