#pragma once
#include <windows.h>

enum VietBoxMode
{
	VIET_BOX_OFF = 0,
	VIET_BOX_OPAQUE_SOLID,
	VIET_BOX_AUTO_VIETNAMESE
};

struct VietBoxConfig
{
	VietBoxMode mode;
	COLORREF bgColor;
	COLORREF borderColor;
	int padX;
	int padY;
	BOOL drawBorder;

	VietBoxConfig()
		: mode(VIET_BOX_AUTO_VIETNAMESE)
		, bgColor(RGB(18, 22, 28))
		, borderColor(RGB(235, 195, 90))
		, padX(100)
		, padY(2)
		, drawBorder(TRUE)
	{
	}
};

void InitUnicodeRender();
void InitImeHook(HWND hGameWnd);
void InitImeAutoWindow();
void SetVietBoxConfig(const VietBoxConfig& cfg);