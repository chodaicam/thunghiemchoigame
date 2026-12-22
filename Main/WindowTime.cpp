#include "stdafx.h"
#include "WindowTime.h"
#include "CustomMessage.h"
#include "Offset.h"
#include "Protect.h"
#include "Util.h"
std::vector<EVENT_TIME_INFO> m_EventTimeInfo;

void InitWindowTime() // OK
{
	if (gProtect.m_MainInfo.WindowEventTimeSwitch == 0)
	{
		return;
	}

	SetCompleteHook(0xE9, 0x00601DB0, &DrawWindowTime);

	SetCompleteHook(0xE9, 0x005EF010, &ControlWindowTime);
}

void WindowButtonToggle() // OK
{
	if (gProtect.m_MainInfo.WindowEventTimeSwitch == 0)
	{
		return;
	}

	if (*(BYTE*)0x0076EFC9 || *(BYTE*)0x075AE938)
	{
		return;
	}

	if (CheckWindow(WINDOWS_MOVING_SERVER))
	{
		CloseWindow(WINDOWS_MOVING_SERVER);
	}
	else
	{
		OpenWindow(WINDOWS_MOVING_SERVER);

		PBMSG_HEAD pMsg;

		pMsg.set(0x06, sizeof(pMsg));

		DataSend((BYTE*)&pMsg, pMsg.size);
	}
}

void DrawEventTooltip(int rowY, EVENT_TIME_INFO* lpInfo) // OK
{
	if (lpInfo == 0)
	{
		return;
	}

	// Thu thập các dòng cần hiển thị
	std::vector<std::pair<int, std::string>> lines;
	char buff[160];

	// Tiêu đề tên sự kiện
	lines.push_back(std::make_pair(1, std::string(lpInfo->name)));

	// Thông tin yêu cầu
	sprintf_s(buff, "Yêu cầu: %s", (lpInfo->requirement[0] != 0) ? lpInfo->requirement : "Không");
	lines.push_back(std::make_pair(0, std::string(buff)));

	// Số lượng boss còn lại (chỉ hiển thị khi là Invasion và có dữ liệu)
	if (lpInfo->eventType == 4 && lpInfo->bossStatus[0] != 0)
	{
		sprintf_s(buff, "Boss còn lại: %s", lpInfo->bossStatus);
		lines.push_back(std::make_pair(3, std::string(buff)));
	}

	// Phần thưởng
	sprintf_s(buff, "Phần thưởng: %s", (lpInfo->reward[0] != 0) ? lpInfo->reward : "Chưa cập nhật");
	lines.push_back(std::make_pair(0, std::string(buff)));

	// Ghi chú
	sprintf_s(buff, "Ghi chú: %s", (lpInfo->note[0] != 0) ? lpInfo->note : "Không");
	lines.push_back(std::make_pair(0, std::string(buff)));

	// Gợi ý click move nếu đang OPEN hoặc START
	if (lpInfo->status == EVENT_STATE_OPEN || lpInfo->status == EVENT_STATE_START)
	{
		lines.push_back(std::make_pair(4, std::string("[Click chuột trái để di chuyển nhanh]")));
	}

	int boxW = 195;
	int lineH = 11;
	int boxH = 10 + ((int)lines.size() * lineH);

	// Đặt Tooltip kế bên và bên trái WindowTime
	int boxX = WINDOW_POSX - boxW - 6;
	if (boxX < 5)
	{
		boxX = 5;
	}

	int boxY = rowY - 4;
	if (boxY + boxH > 430)
	{
		boxY = 430 - boxH;
	}
	if (boxY < 5)
	{
		boxY = 5;
	}

	EnableAlphaTest(true);

	// Nền tối bán trong suốt
	glColor4f(0.0f, 0.0f, 0.0f, 0.85f);
	pDrawBarForm((float)boxX, (float)boxY, (float)boxW, (float)boxH);

	// Viền khung tooltip
	glColor4f(0.85f, 0.70f, 0.30f, 0.90f);
	pDrawBarForm((float)boxX, (float)boxY, (float)boxW, 1.0f);
	pDrawBarForm((float)boxX, (float)(boxY + boxH - 1), (float)boxW, 1.0f);
	pDrawBarForm((float)boxX, (float)boxY, 1.0f, (float)boxH);
	pDrawBarForm((float)(boxX + boxW - 1), (float)boxY, 1.0f, (float)boxH);

	glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

	pTextureBlind();
	DisableAlphaBlend();

	for (size_t i = 0; i < lines.size(); i++)
	{
		HFONT font = (i == 0) ? pFontBold : pFontNormal;
		WindowRenderText(boxX + 6, boxY + 9 + ((int)i * lineH), font, 0, lines[i].first, "%s", lines[i].second.c_str());
	}
}

void DrawWindowTime() // OK
{
	//WindowRenderText(215, 215, pFontNormal, 8, 0, "Mouse [X: %d] [Y: %d]", pCursorX, pCursorY);
	if (CheckWindow(WINDOWS_MOVING_SERVER))
	{
		pDrawImage(260, WINDOW_POSX, WINDOW_POSY, 190.0f, 256.0f, 0.0f, 0.0f, 0.7421875f, 1, 1, 1, 0.0f);

		pDrawImage(261, WINDOW_POSX, WINDOW_POSY + 256, 190.0f, 177.0f, 0.0f, 0.0f, 0.7421875f, 0.69140625, 1, 1, 0.0f);

		pDrawImage(280, CLOSE_BT_POSX, CLOSE_BT_POSY, 24.0f, 24.0f, 0.0f, 0.0f, 24.0f / 32.0f, 24.0f / 32.0f, 1, 1, 0.0f);

		WindowRenderText((int)WINDOW_POSX + 95, 15, pFontBold, 8, 0, gCustomMessage.GetMessage(33));

		int count = 0;
		int hoveredIndex = -1;
		int hoveredRowY = 0;

		for each(EVENT_TIME_INFO lpInfo in m_EventTimeInfo)
		{
			int rowX = WINDOW_POSX + 19;
			int rowY = WINDOW_POSY + 48 + (12 * count);
			bool isHover = pMouseOnZone(rowX, rowY, 152, 10, 1);

			if (isHover)
			{
				hoveredIndex = count;
				hoveredRowY = rowY;
			}

			EnableAlphaTest(true);

			// Highlight nhẹ dòng đang trỏ chuột
			if (isHover)
			{
				glColor4f(0.35f, 0.28f, 0.10f, 0.75f);
			}
			else
			{
				glColor4f(0.0f, 0.0f, 0.0f, 0.55f);
			}

			pDrawBarForm((float)rowX, (float)rowY, 152, 9.5);

			glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

			pTextureBlind();

			DisableAlphaBlend();

			int nameColor = (isHover && (lpInfo.status == EVENT_STATE_OPEN || lpInfo.status == EVENT_STATE_START)) ? 1 : 0;

			WindowRenderText(WINDOW_POSX + 20, WINDOW_POSY + 52 + (12 * count), pFontBold, 0, nameColor, "%s", lpInfo.name);

			WindowRenderText(WINDOW_POSX + 170, WINDOW_POSY + 52 + (12 * count), pFontNormal, 7, GetEventRenderColor(lpInfo.status, lpInfo.time), "%s", GetEventRemainTime(lpInfo.status, lpInfo.time));

			count++;
		}

		// Vẽ Tooltip sau cùng để không bị đè bởi các dòng bên dưới
		if (hoveredIndex >= 0 && hoveredIndex < (int)m_EventTimeInfo.size())
		{
			DrawEventTooltip(hoveredRowY, &m_EventTimeInfo[hoveredIndex]);
		}

		if (pMouseOnZone(CLOSE_BT_POSX, CLOSE_BT_POSY, 24, 24, 1))
		{
			pRenderTipText(CLOSE_BT_POSX + 2, CLOSE_BT_POSY - 13, gCustomMessage.GetMessage(39));
		}
	}
}

void ControlWindowTime() // OK
{
	if (CheckWindow(WINDOWS_MOVING_SERVER))
	{
		if (pMouseOnZone(WINDOW_POSX, WINDOW_POSY, 190, 433, 1))
		{
			MouseOnWindow = true;

			if (pMouseOnZone(CLOSE_BT_POSX, CLOSE_BT_POSY, 24, 24, 1) && MouseLButtonPush)
			{
				MouseLButtonPush = 0;

				MouseUpdateTime = 0;
				MouseUpdateTimeMax = 6;

				pPlayBuffer(25, 0, 0);

				CloseWindow(WINDOWS_MOVING_SERVER);
				return;
			}

			// Kiểm tra click vào tên sự kiện để move
			if (MouseLButtonPush)
			{
				for (size_t i = 0; i < m_EventTimeInfo.size(); i++)
				{
					int rowX = WINDOW_POSX + 19;
					int rowY = WINDOW_POSY + 48 + (12 * (int)i);

					if (pMouseOnZone(rowX, rowY, 152, 10, 1))
					{
						if (m_EventTimeInfo[i].status == EVENT_STATE_OPEN || m_EventTimeInfo[i].status == EVENT_STATE_START)
						{
							MouseLButtonPush = 0;
							MouseUpdateTime = 0;
							MouseUpdateTimeMax = 6;

							pPlayBuffer(25, 0, 0);

							PMSG_EVENT_TIME_MOVE_SEND pMsg;
							pMsg.header.set(0xF3, 0xF0, sizeof(pMsg));
							pMsg.eventType = m_EventTimeInfo[i].eventType;
							pMsg.eventIndex = m_EventTimeInfo[i].eventIndex;

							DataSend((BYTE*)&pMsg, pMsg.header.size);
						}
						break;
					}
				}
			}
		}
	}
}

void WindowRenderText(int x, int y, HFONT fold, int align, int color, char* text, ...) // OK
{
	char buff[256];

	memset(buff, 0, sizeof(buff));

	va_list arg;
	va_start(arg, text);
	vsprintf_s(buff, text, arg);
	va_end(arg);

	SIZE sz;

	GetTextExtentPoint(pGetFontDC(pTextThis()), buff, strlen(buff), &sz);

	int py = (y - (480 * sz.cy / *(DWORD*)MAIN_RESOLUTION_Y >> 1));

	EnableAlphaTest(true);

	pSetTextFont(pTextThis(), fold);

	pSetBGTextColor(pTextThis(), 0, 0, 0, 0);

	if (color == 0)
	{
		pSetTextColor(pTextThis(), 220, 220, 220, 255);
	}
	else if (color == 1)
	{
		pSetTextColor(pTextThis(), 223, 191, 103, 255);
	}
	else if (color == 2)
	{
		pSetTextColor(pTextThis(), 230, 5, 5, 255);
	}
	else if (color == 3)
	{
		pSetTextColor(pTextThis(), 73, 183, 0, 255);
	}
	else if (color == 4)
	{
		pSetTextColor(pTextThis(), 100, 150, 255, 255);
	}

	pDrawText(pTextThis(), x, py, buff, 0, 0, align, 0);
}

int GetEventRenderColor(int status, int time) // OK
{
	int color = 1;

	if (status == EVENT_STATE_BLANK)
	{
		color = 2;
	}
	else if (status == EVENT_STATE_STAND)
	{
		if (time >= 0 && time <= 300)
		{
			color = 2;
		}
	}
	else if (status == EVENT_STATE_OPEN)
	{
		color = 3;
	}
	else if (status == EVENT_STATE_START)
	{
		color = 4;
	}

	return color;
}

char* GetEventRemainTime(int status, int time) // OK
{
	static char buff[256];

	memset(buff, 0, sizeof(buff));

	if (status == EVENT_STATE_BLANK)
	{
		sprintf_s(buff, gCustomMessage.GetMessage(34));
	}
	else if (status == EVENT_STATE_STAND)
	{
		int day = time / 86400;
		time %= 86400;

		int hr = time / 3600;
		time %= 3600;

		int min = time / 60;
		time %= 60;

		if (day > 0)
		{
			sprintf_s(buff, gCustomMessage.GetMessage(35), day);
		}
		else
		{
			sprintf_s(buff, gCustomMessage.GetMessage(36), hr, min, time);
		}
	}
	else if (status == EVENT_STATE_OPEN)
	{
		sprintf_s(buff, gCustomMessage.GetMessage(37));
	}
	else if (status == EVENT_STATE_START)
	{
		sprintf_s(buff, gCustomMessage.GetMessage(38));
	}

	return buff;
}

void GCEventTimeListRecv(PMSG_EVENT_TIME_LIST_RECV* lpMsg) // OK
{
	m_EventTimeInfo.clear();

	if (CheckWindow(WINDOWS_MOVING_SERVER))
	{
		for (int n = 0; n < lpMsg->count; n++)
		{
			EVENT_TIME_INFO* lpInfo = (EVENT_TIME_INFO*)(((BYTE*)lpMsg) + sizeof(PMSG_EVENT_TIME_LIST_RECV) + (sizeof(EVENT_TIME_INFO) * n));

			EVENT_TIME_INFO info;

			info.eventType = lpInfo->eventType;
			info.eventIndex = lpInfo->eventIndex;
			strcpy_s(info.name, lpInfo->name);
			info.status = lpInfo->status;
			info.time = lpInfo->time;
			strcpy_s(info.requirement, lpInfo->requirement);
			strcpy_s(info.bossStatus, lpInfo->bossStatus);
			strcpy_s(info.reward, lpInfo->reward);
			strcpy_s(info.note, lpInfo->note);

			m_EventTimeInfo.push_back(info);
		}
	}
}
