#pragma once

#include "Protocol.h"

#define WINDOW_POSX 450
#define WINDOW_POSY 0
#define CLOSE_BT_POSX WINDOW_POSX + 25
#define CLOSE_BT_POSY WINDOW_POSY + 395

struct PMSG_EVENT_TIME_LIST_RECV
{
	PSWMSG_HEAD header; // C2:F3:EF
	BYTE count;
};

struct PMSG_EVENT_TIME_MOVE_SEND
{
	PSBMSG_HEAD header; // C1:F3:F0
	BYTE eventType;
	BYTE eventIndex;
};

struct EVENT_TIME_INFO
{
	BYTE eventType;
	BYTE eventIndex;
	char name[32];
	BYTE status;
	DWORD time;
	char requirement[64];
	char bossStatus[64];
	char reward[64];
	char note[64];
};

enum eEventTimeState
{
	EVENT_STATE_BLANK = 0,
	EVENT_STATE_STAND = 1,
	EVENT_STATE_OPEN  = 2,
	EVENT_STATE_START = 3,
};

void InitWindowTime();
void WindowButtonToggle();
void DrawWindowTime();
void DrawEventTooltip(int rowY, EVENT_TIME_INFO* lpInfo);
void ControlWindowTime();
void WindowRenderText(int x,int y,HFONT fold,int align,int color,char* text,...);
int GetEventRenderColor(int status,int time);
char* GetEventRemainTime(int status,int time);
void GCEventTimeListRecv(PMSG_EVENT_TIME_LIST_RECV* lpMsg);