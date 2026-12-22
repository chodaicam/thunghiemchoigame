// CustomItem.h: interface for the CCustomItem class.
//
//////////////////////////////////////////////////////////////////////
#pragma once

#define MAX_CUSTOM_TITLE_COLOR 1000

struct CUSTOM_TITLE_COLOR_INFO
{
	int Index;
	int ItemIndex;
	int TitleColor;
};

class CCustomTitleColor
{
public:
	CCustomTitleColor();
	virtual ~CCustomTitleColor();
	void Init();
	void Load(CUSTOM_TITLE_COLOR_INFO* info);
	void SetInfo(CUSTOM_TITLE_COLOR_INFO info);
	CUSTOM_TITLE_COLOR_INFO* GetInfo(int index);
	CUSTOM_TITLE_COLOR_INFO* GetInfoByItem(int ItemIndex);
	BOOL GetCustomItemTitle(int ItemIndex);
	int GetColor(int ItemIndex);
public:
	CUSTOM_TITLE_COLOR_INFO m_CustomTitleColorInfo[MAX_CUSTOM_TITLE_COLOR];
};

extern CCustomTitleColor gCustomTitleColor;