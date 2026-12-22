#include "StdAfx.h"
#include "Util.h"
#include "wsctlc.h"

BOOL CWsctlc::Close()
{
	m_nSendBufLen = 0;
	m_nRecvBufLen = 0;
	ZeroMemory(m_RecvBuf, sizeof(MAX_RECVBUF));
	ZeroMemory(m_SendBuf, sizeof(MAX_SENDBUF));
	return TRUE;
}

void PackedFixOverflow()
{
	SetCompleteHook(0xE8, 0x004046C4, FuncToDWORD(&CWsctlc::Close));
}
