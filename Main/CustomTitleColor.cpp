// CustomItem.cpp: implementation of the CCustomItem class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CustomTitleColor.h"

CCustomTitleColor gCustomTitleColor;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCustomTitleColor::CCustomTitleColor() // OK
{
	this->Init();
}

CCustomTitleColor::~CCustomTitleColor() // OK
{

}

void CCustomTitleColor::Init() // OK
{
	for (int n = 0; n < MAX_CUSTOM_TITLE_COLOR; n++)
	{
		this->m_CustomTitleColorInfo[n].Index = -1;
	}
}

void CCustomTitleColor::Load(CUSTOM_TITLE_COLOR_INFO* info) // OK
{
	for (int n = 0; n < MAX_CUSTOM_TITLE_COLOR; n++)
	{
		this->SetInfo(info[n]);
	}
}

void CCustomTitleColor::SetInfo(CUSTOM_TITLE_COLOR_INFO info) // OK
{
	if (info.Index < 0 || info.Index >= MAX_CUSTOM_TITLE_COLOR)
	{
		return;
	}

	this->m_CustomTitleColorInfo[info.Index] = info;
}



CUSTOM_TITLE_COLOR_INFO* CCustomTitleColor::GetInfo(int index) // OK
{
	if (index < 0 || index >= MAX_CUSTOM_TITLE_COLOR)
	{
		return 0;
	}

	if (this->m_CustomTitleColorInfo[index].Index != index)
	{
		return 0;
	}

	return &this->m_CustomTitleColorInfo[index];
}



CUSTOM_TITLE_COLOR_INFO* CCustomTitleColor::GetInfoByItem(int ItemIndex) // OK
{
	for (int n = 0; n < MAX_CUSTOM_TITLE_COLOR; n++)
	{
		CUSTOM_TITLE_COLOR_INFO* lpInfo = this->GetInfo(n);

		if (lpInfo == 0)
		{
			continue;
		}

		if (lpInfo->ItemIndex == ItemIndex)
		{
			return lpInfo;
		}
	}

	return 0;
}


BOOL CCustomTitleColor::GetCustomItemTitle(int ItemIndex) // OK
{
	CUSTOM_TITLE_COLOR_INFO* lpInfo = this->GetInfoByItem(ItemIndex);

	if (lpInfo == 0)
	{
		return 0;
	}

	return 1;
}

int CCustomTitleColor::GetColor(int ItemIndex)
{
	CUSTOM_TITLE_COLOR_INFO* lpInfo = this->GetInfoByItem(ItemIndex);

	if (lpInfo == 0)
	{
		return 0;
	}

	return lpInfo->TitleColor;
}