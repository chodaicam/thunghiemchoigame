#include "stdafx.h"
#include "VietUnicode.h"
#include "Util.h"
#include <imm.h>

#pragma comment(lib, "imm32.lib")

namespace
{
	WNDPROC g_OldWndProc = NULL;
	HWND g_GameHwnd = NULL;
	VietBoxConfig g_BoxConfig;
	__declspec(thread) BOOL g_InTextOut = FALSE;

	typedef HFONT(WINAPI* tCreateFontA)(
		int cHeight, int cWidth, int cEscapement, int cOrientation,
		int cWeight, DWORD bItalic, DWORD bUnderline, DWORD bStrikeOut,
		DWORD iCharSet, DWORD iOutPrecision, DWORD iClipPrecision,
		DWORD iQuality, DWORD iPitchAndFamily, LPCSTR pszFaceName);

	typedef BOOL(WINAPI* tTextOutA)(HDC hdc, int x, int y, LPCSTR lpString, int c);
	typedef BOOL(WINAPI* tGetTextExtentPoint32A)(HDC hdc, LPCSTR lpString, int c, LPSIZE psizl);

	tCreateFontA Real_CreateFontA = CreateFontA;
	tTextOutA Real_TextOutA = TextOutA;
	tGetTextExtentPoint32A Real_GetTextExtentPoint32A = GetTextExtentPoint32A;

	bool HasUtf8OrVietnamese(LPCSTR lpString, int c)
	{
		if (!lpString || c <= 0)
		{
			return false;
		}
		for (int i = 0; i < c; ++i)
		{
			if (static_cast<unsigned char>(lpString[i]) >= 0x80)
			{
				return true;
			}
		}
		return false;
	}

	int ConvertMixedToWide(LPCSTR lpString, int c, wchar_t* wBuf, int wBufSize)
	{
		if (!lpString || c <= 0 || !wBuf || wBufSize <= 1)
		{
			return 0;
		}

		int wLen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, lpString, c, wBuf, wBufSize - 1);
		if (wLen > 0)
		{
			wBuf[wLen] = L'\0';
			return wLen;
		}

		wLen = MultiByteToWideChar(CP_ACP, 0, lpString, c, wBuf, wBufSize - 1);
		if (wLen > 0)
		{
			wBuf[wLen] = L'\0';
		}
		return wLen;
	}

	int WideToUtf8(const wchar_t* wStr, int wLen, char* outUtf8, int outSize)
	{
		if (!wStr || wLen <= 0 || !outUtf8 || outSize <= 1)
		{
			return 0;
		}

		int len = WideCharToMultiByte(CP_UTF8, 0, wStr, wLen, outUtf8, outSize - 1, NULL, NULL);
		if (len > 0)
		{
			outUtf8[len] = '\0';
		}
		return len;
	}

	BOOL ShouldDrawBox(LPCSTR rawStr, int rawLen, const wchar_t* wBuf, int wLen)
	{
		if (wLen <= 0)
		{
			return FALSE;
		}

		switch (g_BoxConfig.mode)
		{
		case VIET_BOX_OFF:
			return FALSE;
		case VIET_BOX_OPAQUE_SOLID:
			return TRUE;
		case VIET_BOX_AUTO_VIETNAMESE:
			if (HasUtf8OrVietnamese(rawStr, rawLen))
			{
				return TRUE;
			}
			for (int i = 0; i < wLen; ++i)
			{
				if ((unsigned int)wBuf[i] >= 0x00C0)
				{
					return TRUE;
				}
			}
			return FALSE;
		}
		return FALSE;
	}

	void DrawTextBackdropBox(HDC hdc, int x, int y, const wchar_t* wBuf, int wLen)
	{
		SIZE extent = { 0, 0 };
		if (!GetTextExtentPoint32W(hdc, wBuf, wLen, &extent) || extent.cx <= 0 || extent.cy <= 0)
		{
			return;
		}

		RECT rc;
		rc.left = x - g_BoxConfig.padX;
		rc.top = y - g_BoxConfig.padY;
		rc.right = x + extent.cx + g_BoxConfig.padX;
		rc.bottom = y + extent.cy + g_BoxConfig.padY;

		HBRUSH bgBrush = CreateSolidBrush(g_BoxConfig.bgColor);
		FillRect(hdc, &rc, bgBrush);
		DeleteObject(bgBrush);

		if (g_BoxConfig.drawBorder)
		{
			HPEN pen = CreatePen(PS_SOLID, 1, g_BoxConfig.borderColor);
			HGDIOBJ oldPen = SelectObject(hdc, pen);
			HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
			Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
			SelectObject(hdc, oldBrush);
			SelectObject(hdc, oldPen);
			DeleteObject(pen);
		}
	}

	HFONT WINAPI Hook_CreateFontA(
		int cHeight, int cWidth, int cEscapement, int cOrientation,
		int cWeight, DWORD bItalic, DWORD bUnderline, DWORD bStrikeOut,
		DWORD iCharSet, DWORD iOutPrecision, DWORD iClipPrecision,
		DWORD iQuality, DWORD iPitchAndFamily, LPCSTR pszFaceName)
	{
		return CreateFontW(
			cHeight, cWidth, cEscapement, cOrientation,
			cWeight, bItalic, bUnderline, bStrikeOut,
			VIETNAMESE_CHARSET, iOutPrecision, iClipPrecision,
			CLEARTYPE_QUALITY, iPitchAndFamily, L"Tahoma");
	}

	BOOL WINAPI Hook_TextOutA(HDC hdc, int x, int y, LPCSTR lpString, int c)
	{
		int actualLen = (c < 0 && lpString) ? lstrlenA(lpString) : c;
		wchar_t wBuf[1024];
		int wLen = ConvertMixedToWide(lpString, actualLen, wBuf, 1024);
		if (wLen <= 0)
		{
			return Real_TextOutA(hdc, x, y, lpString, c);
		}

		if (!g_InTextOut && ShouldDrawBox(lpString, actualLen, wBuf, wLen))
		{
			g_InTextOut = TRUE;

			int prevBkMode = GetBkMode(hdc);
			COLORREF prevBkColor = GetBkColor(hdc);

			DrawTextBackdropBox(hdc, x, y, wBuf, wLen);

			SetBkMode(hdc, TRANSPARENT);
			BOOL ok = TextOutW(hdc, x, y, wBuf, wLen);

			SetBkColor(hdc, prevBkColor);
			SetBkMode(hdc, prevBkMode);

			g_InTextOut = FALSE;
			return ok;
		}

		return TextOutW(hdc, x, y, wBuf, wLen);
	}

	BOOL WINAPI Hook_GetTextExtentPoint32A(HDC hdc, LPCSTR lpString, int c, LPSIZE psizl)
	{
		int actualLen = (c < 0 && lpString) ? lstrlenA(lpString) : c;
		wchar_t wBuf[1024];
		int wLen = ConvertMixedToWide(lpString, actualLen, wBuf, 1024);
		if (wLen > 0)
		{
			return GetTextExtentPoint32W(hdc, wBuf, wLen, psizl);
		}
		return Real_GetTextExtentPoint32A(hdc, lpString, c, psizl);
	}

	bool HookIAT(HMODULE hModule, const char* dllName, const char* funcName, void* newFunc, void** oldFunc)
	{
		if (!hModule)
		{
			return false;
		}

		PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)hModule;
		if (pDos->e_magic != IMAGE_DOS_SIGNATURE)
		{
			return false;
		}

		PIMAGE_NT_HEADERS pNt = (PIMAGE_NT_HEADERS)((BYTE*)hModule + pDos->e_lfanew);
		DWORD importRVA = pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
		if (!importRVA)
		{
			return false;
		}

		PIMAGE_IMPORT_DESCRIPTOR pImport = (PIMAGE_IMPORT_DESCRIPTOR)((BYTE*)hModule + importRVA);
		for (; pImport->Name; pImport++)
		{
			const char* modName = (const char*)((BYTE*)hModule + pImport->Name);
			if (_stricmp(modName, dllName) != 0)
			{
				continue;
			}

			PIMAGE_THUNK_DATA pOrigThunk = (PIMAGE_THUNK_DATA)((BYTE*)hModule + pImport->OriginalFirstThunk);
			PIMAGE_THUNK_DATA pFirstThunk = (PIMAGE_THUNK_DATA)((BYTE*)hModule + pImport->FirstThunk);

			for (; pOrigThunk->u1.AddressOfData; pOrigThunk++, pFirstThunk++)
			{
				if (IMAGE_SNAP_BY_ORDINAL(pOrigThunk->u1.Ordinal))
				{
					continue;
				}

				PIMAGE_IMPORT_BY_NAME pByName = (PIMAGE_IMPORT_BY_NAME)((BYTE*)hModule + pOrigThunk->u1.AddressOfData);
				if (strcmp((const char*)pByName->Name, funcName) == 0)
				{
					DWORD oldProtect = 0;
					VirtualProtect(&pFirstThunk->u1.Function, sizeof(void*), PAGE_READWRITE, &oldProtect);
					if (oldFunc)
					{
						*oldFunc = (void*)pFirstThunk->u1.Function;
					}
					pFirstThunk->u1.Function = (DWORD)newFunc;
					VirtualProtect(&pFirstThunk->u1.Function, sizeof(void*), oldProtect, &oldProtect);
					return true;
				}
			}
		}

		return false;
	}

	LRESULT CALLBACK Hook_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		switch (uMsg)
		{
		case WM_INPUTLANGCHANGE:
		case WM_SETFOCUS:
		{
			HIMC hImc = ImmGetContext(hWnd);
			if (hImc)
			{
				ImmSetOpenStatus(hImc, TRUE);
				ImmReleaseContext(hWnd, hImc);
			}
			break;
		}

		case WM_IME_CHAR:
		{
			wchar_t wc = (wchar_t)wParam;
			char utf8Buf[8] = { 0 };
			int utf8Len = WideToUtf8(&wc, 1, utf8Buf, sizeof(utf8Buf));

			if (utf8Len > 0 && g_OldWndProc)
			{
				for (int i = 0; i < utf8Len; ++i)
				{
					CallWindowProc(g_OldWndProc, hWnd, WM_CHAR, (unsigned char)utf8Buf[i], lParam);
				}
				return 0;
			}
			break;
		}
		}

		return CallWindowProc(g_OldWndProc, hWnd, uMsg, wParam, lParam);
	}

	BOOL CALLBACK EnumFindGameWindowProc(HWND hWnd, LPARAM lParam)
	{
		DWORD pid = 0;
		GetWindowThreadProcessId(hWnd, &pid);
		if (pid == GetCurrentProcessId() && IsWindowVisible(hWnd) && GetWindow(hWnd, GW_OWNER) == NULL)
		{
			*(HWND*)lParam = hWnd;
			return FALSE;
		}
		return TRUE;
	}

	DWORD WINAPI WatchGameWindowThread(LPVOID)
	{
		for (int i = 0; i < 200; ++i)
		{
			HWND hFound = NULL;
			EnumWindows(EnumFindGameWindowProc, (LPARAM)&hFound);
			if (hFound)
			{
				InitImeHook(hFound);
				break;
			}
			Sleep(100);
		}
		return 0;
	}
}

void SetVietBoxConfig(const VietBoxConfig& cfg)
{
	g_BoxConfig = cfg;
}

void InitUnicodeRender()
{
	HMODULE hMain = GetModuleHandle(NULL);
	HookIAT(hMain, "gdi32.dll", "CreateFontA", (void*)Hook_CreateFontA, (void**)&Real_CreateFontA);
	HookIAT(hMain, "gdi32.dll", "TextOutA", (void*)Hook_TextOutA, (void**)&Real_TextOutA);
	HookIAT(hMain, "gdi32.dll", "GetTextExtentPoint32A", (void*)Hook_GetTextExtentPoint32A, (void**)&Real_GetTextExtentPoint32A);
}

void InitImeHook(HWND hGameWnd)
{
	if (!hGameWnd || g_OldWndProc)
	{
		return;
	}

	g_GameHwnd = hGameWnd;

	HIMC hImc = ImmGetContext(hGameWnd);
	if (hImc)
	{
		ImmSetOpenStatus(hImc, TRUE);
		ImmReleaseContext(hGameWnd, hImc);
	}

	g_OldWndProc = (WNDPROC)SetWindowLongPtr(hGameWnd, GWLP_WNDPROC, (LONG_PTR)Hook_WndProc);
}

void InitImeAutoWindow()
{
	HANDLE hThread = CreateThread(NULL, 0, WatchGameWindowThread, NULL, 0, NULL);
	if (hThread)
	{
		CloseHandle(hThread);
	}
}