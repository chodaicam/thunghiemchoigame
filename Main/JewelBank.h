#pragma once

#include "Protocol.h"

struct CUSTOM_JEWELBANK_DATA
{
	int Chaos;
	int Life;
	int Soul;
	int Bless;
	int Creation;
	int Guardian;
	int Harmony;
	int GemStone;
	int LowStone;
	int HighStone;
};
enum eJewelSelectMode
{
	JEWEL_MODE_NOMAL = 0,  // 1, 10, All (64)
	JEWEL_MODE_BUNDLE = 1, // x10, x20, x30 (lấy 1 cụm nén mỗi lần)
};

struct PSBMSG_JEWELBANK_SEND
{
	PSBMSG_HEAD header; // C1:F3:F5
	int slot;           // Loại ngọc (0 -> 9)
	int count;          // Số lượng nạp: 1, 10, 64 (All), hoặc 10/20/30 khi ở mode Bundle
	int mode;           // 0: Nomal, 1: Bundle
};

struct PSBMSG_JEWELBANKWITHDRAW_SEND
{
	PSBMSG_HEAD header; // C1:F3:F6
	int type;           // Loại ngọc (0 -> 9)
	int count;          // Số lượng (1, 10, 64 hoặc 10, 20, 30)
	int mode;           // 0: Nomal (viên lẻ), 1: Bundle (cụm nén)
};

struct PSBMSG_JEWELBANK_RECV
{
	PSBMSG_HEAD h;
	int Chaos;
	int Life;
	int Soul;
	int Bless;
	int Creation;
	int Guardian;
	int Harmony;
	int GemStone;
	int LowStone;
	int HighStone;
};

class cJewelBank
{
public:
	cJewelBank();
	void Render();

	bool OpenJB;
	bool FocusJewelBank;

	void JewelBankSend(int slot, int count, int mode);
	void JewelBankWithDrawSend(int type, int count, int mode); // Nếu có struct rút thì thêm mode tương tự

	int m_SelectMode;  // JEWEL_MODE_NOMAL hoặc JEWEL_MODE_BUNDLE
	int m_SelectCount; // Nomal: 1, 10, 64 | Bundle: 10, 20, 30
	void GCCustomJewelBankInfoRecv(PSBMSG_JEWELBANK_RECV* lpMsg);
private:
	CUSTOM_JEWELBANK_DATA m_Data;
	int JewelEnable;
	int Chaos;
	int Bless;
	int Soul;
	int Life;
	int Creation;
	int Guardian;
	int Harmony;
	int GemStone;
	int LowStone;
	int HighStone;
};

extern cJewelBank gJewelBank;

extern bool	JewelOpen;
