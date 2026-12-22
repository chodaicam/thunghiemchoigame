#include "stdafx.h"
#include "VietUnicode.h"
#include "Util.h"
#include <imm.h>
#include <string.h>

#pragma comment(lib, "imm32.lib")

namespace
{
	const UINT CP_VIETNAMESE_1258 = 1258;

	WNDPROC g_OldWndProc = NULL;
	WNDPROC g_OldChatProc = NULL;
	HWND g_GameHwnd = NULL;
	HWND g_ChatEditHwnd = NULL;

	VietBoxConfig g_BoxConfig;
	__declspec(thread) BOOL g_InTextOut = FALSE;
	wchar_t g_PendingHighSurrogate = 0;

	typedef HFONT(WINAPI* tCreateFontA)(
		int cHeight, int cWidth, int cEscapement, int cOrientation,
		int cWeight, DWORD bItalic, DWORD bUnderline, DWORD bStrikeOut,
		DWORD iCharSet, DWORD iOutPrecision, DWORD iClipPrecision,
		DWORD iQuality, DWORD iPitchAndFamily, LPCSTR pszFaceName);

	typedef BOOL(WINAPI* tTextOutA)(HDC hdc, int x, int y, LPCSTR lpString, int c);
	typedef BOOL(WINAPI* tExtTextOutA)(HDC hdc, int x, int y, UINT options, const RECT* lprect, LPCSTR lpString, UINT c, const INT* lpDx);
	typedef BOOL(WINAPI* tGetTextExtentPoint32A)(HDC hdc, LPCSTR lpString, int c, LPSIZE psizl);

	tCreateFontA Real_CreateFontA = CreateFontA;
	tTextOutA Real_TextOutA = TextOutA;
	tExtTextOutA Real_ExtTextOutA = ExtTextOutA;
	tGetTextExtentPoint32A Real_GetTextExtentPoint32A = GetTextExtentPoint32A;

	bool HasHighByte(LPCSTR lpString, int c)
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

		// 1. Ưu tiên UTF-8 chuẩn trước (giữ đúng file config/tooltip UTF-8 như Event Time)
		int wLen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, lpString, c, wBuf, wBufSize - 1);
		if (wLen > 0)
		{
			wBuf[wLen] = L'\0';
			return wLen;
		}

		// 2. Nếu không phải UTF-8 hợp lệ và có byte cao, thử CP1258 (cho dữ liệu chat/packet legacy)
		if (HasHighByte(lpString, c))
		{
			wchar_t cpWide[1024] = { 0 };
			int cpLen = MultiByteToWideChar(CP_VIETNAMESE_1258, 0, lpString, c, cpWide, 1023);
			if (cpLen > 0)
			{
				int composedLen = FoldStringW(MAP_PRECOMPOSED, cpWide, cpLen, wBuf, wBufSize - 1);
				if (composedLen > 0)
				{
					wBuf[composedLen] = L'\0';
					return composedLen;
				}
				int copyLen = (cpLen < wBufSize - 1) ? cpLen : (wBufSize - 1);
				memcpy(wBuf, cpWide, copyLen * sizeof(wchar_t));
				wBuf[copyLen] = L'\0';
				return copyLen;
			}
		}

		// 3. Fallback ACP
		wLen = MultiByteToWideChar(CP_ACP, 0, lpString, c, wBuf, wBufSize - 1);
		if (wLen > 0)
		{
			wBuf[wLen] = L'\0';
		}
		return wLen;
	}

	int WideToCp1258(const wchar_t* wStr, int wLen, char* outBuf, int outSize)
	{
		if (!wStr || wLen <= 0 || !outBuf || outSize <= 1)
		{
			return 0;
		}

		BOOL usedDefault = FALSE;
		int len = WideCharToMultiByte(
			CP_VIETNAMESE_1258,
			0,
			wStr,
			wLen,
			outBuf,
			outSize - 1,
			NULL,
			&usedDefault);

		if (len > 0)
		{
			outBuf[len] = '\0';
		}
		return len;
	}

	void DispatchWideAsCp1258(HWND hWnd, WNDPROC targetProc, const wchar_t* wStr, int wLen, LPARAM lParam)
	{
		if (!hWnd || !targetProc || !wStr || wLen <= 0)
		{
			return;
		}

		char cpBuf[256] = { 0 };
		int cpLen = WideToCp1258(wStr, wLen, cpBuf, sizeof(cpBuf));
		if (cpLen <= 0)
		{
			return;
		}

		for (int i = 0; i < cpLen; ++i)
		{
			CallWindowProc(targetProc, hWnd, WM_CHAR, (WPARAM)(unsigned char)cpBuf[i], lParam);
		}
	}

	BOOL HandleImeResultCp1258(HWND hWnd, WNDPROC targetProc, LPARAM lParam)
	{
		if (!(lParam & GCS_RESULTSTR))
		{
			return FALSE;
		}

		HIMC hImc = ImmGetContext(hWnd);
		if (!hImc)
		{
			return FALSE;
		}

		LONG bytes = ImmGetCompositionStringW(hImc, GCS_RESULTSTR, NULL, 0);
		if (bytes > 0)
		{
			int wLen = bytes / sizeof(wchar_t);
			wchar_t* wBuf = new wchar_t[wLen + 1];
			if (wBuf)
			{
				LONG got = ImmGetCompositionStringW(hImc, GCS_RESULTSTR, wBuf, bytes);
				if (got > 0)
				{
					int actualLen = got / sizeof(wchar_t);
					wBuf[actualLen] = L'\0';
					DispatchWideAsCp1258(hWnd, targetProc, wBuf, actualLen, lParam);
				}
				delete[] wBuf;
			}
		}

		ImmReleaseContext(hWnd, hImc);
		return TRUE;
	}

	BOOL HandleImeCharCp1258(HWND hWnd, WNDPROC targetProc, WPARAM wParam, LPARAM lParam)
	{
		wchar_t wc = (wchar_t)wParam;
		if (wc >= 0xD800 && wc <= 0xDBFF)
		{
			g_PendingHighSurrogate = wc;
			return TRUE;
		}
		if (wc >= 0xDC00 && wc <= 0xDFFF && g_PendingHighSurrogate != 0)
		{
			wchar_t pair[2] = { g_PendingHighSurrogate, wc };
			g_PendingHighSurrogate = 0;
			DispatchWideAsCp1258(hWnd, targetProc, pair, 2, lParam);
			return TRUE;
		}

		g_PendingHighSurrogate = 0;
		if (wc < 0x80)
		{
			CallWindowProc(targetProc, hWnd, WM_CHAR, (WPARAM)(unsigned char)wc, lParam);
			return TRUE;
		}

		DispatchWideAsCp1258(hWnd, targetProc, &wc, 1, lParam);
		return TRUE;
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
			if (HasHighByte(rawStr, rawLen))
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

	BOOL WINAPI Hook_ExtTextOutA(HDC hdc, int x, int y, UINT options, const RECT* lprect, LPCSTR lpString, UINT c, const INT* lpDx)
	{
		if (lpString && c > 0)
		{
			wchar_t wBuf[1024];
			int wLen = ConvertMixedToWide(lpString, (int)c, wBuf, 1024);
			if (wLen > 0)
			{
				return ExtTextOutW(hdc, x, y, options, lprect, wBuf, (UINT)wLen, lpDx);
			}
		}
		return Real_ExtTextOutA(hdc, x, y, options, lprect, lpString, c, lpDx);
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
					pFirstThunk->u1.Function = (ULONG_PTR)newFunc;
					VirtualProtect(&pFirstThunk->u1.Function, sizeof(void*), oldProtect, &oldProtect);
					return true;
				}
			}
		}

		return false;
	}

	LRESULT CALLBACK Hook_ChatInputProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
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
		case WM_IME_COMPOSITION:
			if (HandleImeResultCp1258(hWnd, g_OldChatProc, lParam))
			{
				return 0;
			}
			break;
		case WM_IME_CHAR:
			if (HandleImeCharCp1258(hWnd, g_OldChatProc, wParam, lParam))
			{
				return 0;
			}
			break;
		}

		return CallWindowProc(g_OldChatProc, hWnd, uMsg, wParam, lParam);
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
		case WM_IME_COMPOSITION:
			if (HandleImeResultCp1258(hWnd, g_OldWndProc, lParam))
			{
				return 0;
			}
			break;
		case WM_IME_CHAR:
			if (HandleImeCharCp1258(hWnd, g_OldWndProc, wParam, lParam))
			{
				return 0;
			}
			break;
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

void AttachChatInputHook(HWND hChatEdit)
{
	if (!hChatEdit || !IsWindow(hChatEdit))
	{
		return;
	}
	if (g_ChatEditHwnd == hChatEdit && g_OldChatProc)
	{
		return;
	}

	DetachChatInputHook();
	g_ChatEditHwnd = hChatEdit;

	HIMC hImc = ImmGetContext(hChatEdit);
	if (hImc)
	{
		ImmSetOpenStatus(hImc, TRUE);
		ImmReleaseContext(hChatEdit, hImc);
	}

	g_OldChatProc = (WNDPROC)SetWindowLongPtr(hChatEdit, GWLP_WNDPROC, (LONG_PTR)Hook_ChatInputProc);
}

void DetachChatInputHook()
{
	if (g_ChatEditHwnd && g_OldChatProc && IsWindow(g_ChatEditHwnd))
	{
		SetWindowLongPtr(g_ChatEditHwnd, GWLP_WNDPROC, (LONG_PTR)g_OldChatProc);
	}
	g_ChatEditHwnd = NULL;
	g_OldChatProc = NULL;
}

int EncodeChatTextToCp1258(const wchar_t* wText, int wLen, char* outBuf, int outSize)
{
	if (!wText || !outBuf || outSize <= 1)
	{
		return 0;
	}
	int actualLen = (wLen < 0) ? lstrlenW(wText) : wLen;
	return WideToCp1258(wText, actualLen, outBuf, outSize);
}

BOOL SendChatMessageCp1258(HWND hChatEdit, const wchar_t* wText)
{
	HWND hTarget = hChatEdit ? hChatEdit : g_ChatEditHwnd;
	if (!hTarget || !IsWindow(hTarget) || !wText)
	{
		return FALSE;
	}

	char cpBuf[512] = { 0 };
	int len = EncodeChatTextToCp1258(wText, -1, cpBuf, sizeof(cpBuf));
	if (len <= 0)
	{
		return FALSE;
	}

	SendMessageA(hTarget, WM_SETTEXT, 0, (LPARAM)cpBuf);
	SendMessageA(hTarget, WM_KEYDOWN, VK_RETURN, 0);
	SendMessageA(hTarget, WM_KEYUP, VK_RETURN, 0);
	return TRUE;
}

int BuildChatPacketCp1258(const char* cp1258Text, BYTE* outPacket, int maxPacketSize, BYTE headCode)
{
	if (!cp1258Text || !outPacket || maxPacketSize < 8)
	{
		return 0;
	}

	int textLen = lstrlenA(cp1258Text);
	if (textLen <= 0)
	{
		return 0;
	}

	int totalSize = 3 + textLen + 1;
	if (totalSize > maxPacketSize || totalSize > 255)
	{
		return 0;
	}

	outPacket[0] = 0xC1;
	outPacket[1] = (BYTE)totalSize;
	outPacket[2] = headCode;
	memcpy(outPacket + 3, cp1258Text, (size_t)textLen);
	outPacket[3 + textLen] = 0x00;
	return totalSize;
}

void InitUnicodeRender()
{
	HMODULE hMain = GetModuleHandle(NULL);
	HookIAT(hMain, "gdi32.dll", "CreateFontA", (void*)Hook_CreateFontA, (void**)&Real_CreateFontA);
	HookIAT(hMain, "gdi32.dll", "TextOutA", (void*)Hook_TextOutA, (void**)&Real_TextOutA);
	HookIAT(hMain, "gdi32.dll", "ExtTextOutA", (void*)Hook_ExtTextOutA, (void**)&Real_ExtTextOutA);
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