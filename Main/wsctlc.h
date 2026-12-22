#pragma once
#define MAX_SENDBUF		8192
#define MAX_RECVBUF		8192


#define CWsctlc__Close								((BOOL(__thiscall*)(void*)) 0x006A2630)//0050FD80
#define CWsctlc__Connect							((int(__thiscall*)(void*, char* ip_addr, unsigned short port, DWORD WinMsgNum)) 0x006A276B)//00510001




class CWsctlc
{
public: //-- 00639E10
	/*+00000*/ HWND		m_hWnd;
	/*+00004*/ BOOL		m_bGame;
	/*+00008*/ int		m_iMaxSockets;
	/*+00012*/ SOCKET	m_socket;
	/*+00016*/ BYTE		m_SendBuf[MAX_SENDBUF];
	/*+08208*/ int		m_nSendBufLen;
	/*+08212*/ BYTE		m_RecvBuf[MAX_RECVBUF];
	/*+16404*/ int		m_nRecvBufLen;
	/*+16408*/ int		m_LogPrint;
	/*+16412*/ DWORD	m_logfp;
	/*+16416*/ DWORD	m_pPacketQueue;
	/*+16420*/ DWORD	m_pBuff;
public:
	BOOL Close();
};

extern void PackedFixOverflow();