#include "stdafx.h"
#include "ChangeWare.h"
#include "CustomMessage.h"
#include "Interface.h"
#include "Offset.h"
#include "Util.h"

cSelectBau gSelectBau;

int BauSelected = 0;
int AmountWare = 0;
char TextTittle[50];
bool VaultSendPacket;

void cSelectBau::ReceiveAmountWarehouse(PMSG_WAREHOUSE_STATE_RECV* lpMsg)
{
	AmountWare = lpMsg->Amount;
}

void RenderButtons()
{
	VaultSendPacket = false;

	gSelectBau.Left();

	gSelectBau.Right();

	if (VaultSendPacket == true)
	{
		PMSG_WAREHOUSE_CHANGE_SEND pMsg;
		pMsg.header.set(0xF3, 0xF7, sizeof(pMsg));
		pMsg.BauID = BauSelected;
		DataSend((LPBYTE)&pMsg, pMsg.header.size);
	}

}

void cSelectBau::BauTittle(LPVOID This, int X, int Y, char* Text, int Size, int Tab, int* Pos, int Init)
{
	sprintf_s(TextTittle, "%s - %d/%d", Text, BauSelected, AmountWare);
	pBackgroundTextColor(pTextThis(), 0, 0, 0, 0);
	pDrawText2(This, WarehouseX, Y, TextTittle, 190, 0, (int*)3, 0);
	RenderButtons();
}

void cSelectBau::Load()
{
	SetCompleteHook(0xE8, 0x005FF15F, &BauTittle);
}

void cSelectBau::Left()
{
	DWORD LButton;

	DWORD start = GetTickCount(); // Armazena o tempo inicial

	static DWORD Announce = 0;

	if (BauSelected <= 0)
	{
		return;
	}
	else
	{
		if (CheckMouseIn(WarehouseX + 30, WarehouseY + 9, 15, 15))
		{
			DWORD duration = (start - gSelectBau.EventTick); // Calcula a duração em milissegundos

			if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
			{
				if (BauSelected > 0)
				{
					LButton = 147;
				}
				else
				{
					LButton = 145;
				}
			}
			else
			{
				LButton = 145;
			}

			if (IsRelease)
			{
				if (duration < 4000)
				{
					if ((++Announce) >= 4)
					{
						Announce = 0;
						char info[50];
						sprintf_s(info, gCustomMessage.GetMessage(60), gInterface.ConverTimeSeconds(duration));
						((void* (*)(char*, char*, int))0x0053EC70)("", info, 2);
					}
					return;
				}

				gSelectBau.EventTick = GetTickCount(); // Armazena o tempo final

				if (BauSelected > 0)
				{
					BauSelected--;
					VaultSendPacket = true;
				}
				IsRelease = false;
			}
		}
		else
		{
			LButton = 146;
		}
		RenderBitmap(LButton, WarehouseX + 30, WarehouseY + 9, 15.0, 15.0, 0, 0, 0.62, 0.62, 1, 1, 0);
	}
}

void cSelectBau::Right()
{
	DWORD RButton;

	DWORD start = GetTickCount(); // Armazena o tempo inicial

	static DWORD Announce = 0;

	if (BauSelected >= AmountWare)
	{
		return;
	}
	else
	{

		if (CheckMouseIn(WarehouseX + 140, WarehouseY + 10, 15, 15))
		{
			DWORD duration = (start - gSelectBau.EventTick); // Calcula a duração em milissegundos

			if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
			{
				if (BauSelected < AmountWare)
				{
					RButton = 150;
				}
				else
				{
					RButton = 148;
				}
			}
			else
			{
				RButton = 148;
			}

			if (IsRelease)
			{
				if (duration < 4000)
				{
					if ((++Announce) >= 4)
					{
						Announce = 0;

						char info[50];
						sprintf_s(info, gCustomMessage.GetMessage(60), gInterface.ConverTimeSeconds(duration));
						((void* (*)(char*, char*, int))0x0053EC70)("", info, 2);
					}
					return;
				}

				gSelectBau.EventTick = GetTickCount(); // Armazena o tempo final

				if (BauSelected < AmountWare)
				{
					BauSelected++;
					VaultSendPacket = true;
				}

				IsRelease = false;
			}
		}
		else
		{
			RButton = 149;
		}
		RenderBitmap(RButton, WarehouseX + 140, WarehouseY + 10, 15.0, 15.0, 0, 0, 0.62, 0.62, 1, 1, 0);
	}
}