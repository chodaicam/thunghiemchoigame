#pragma once

typedef unsigned __int64 QWORD;

#define WIN32_LEAN_AND_MEAN

#define _WIN32_WINNT _WIN32_WINNT_WINXP

#ifndef DEBUG_CONSOLE
#define DEBUG_CONSOLE 0
#endif

// System Include
#include <windows.h>
#include <iostream>
#include <map>
#include <math.h>
#include <stdlib.h>
#include <winsock2.h>
#include <Mmsystem.h>
#include <gl\GL.h>
#include <shellapi.h>
#include <vector>
#include <direct.h>
#include <regex>

#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib,"Winmm.lib")
#pragma comment(lib,"Opengl32.lib")
#pragma comment(lib, "rpcrt4.lib")

using namespace std;

static DWORD Dword;

extern HWND Window2;

extern DWORD gLevelExperience[1001];