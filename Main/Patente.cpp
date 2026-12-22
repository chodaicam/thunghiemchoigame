#include "StdAfx.h"
#include "Offset.h"
#include "HealthBar.h"
#include "Patente.h"
#include "Protocol.h"
#include "Interface.h"

void cPatent::GCReqRankLevelUser(PMSG_CUSTOM_RANKUSER* lpMsg)
{
	if (lpMsg == NULL)
	{
		return;
	}

	this->RankStruct[lpMsg->Index].Rank = lpMsg->Rank;
}

void cPatent::Run()
{
	int X, Y;
	VAngle Angle;

	for (int i = 0; i < 400; i++)
	{
		DWORD ViewPort = pViewportAddress + (i * 1148);

		if ((((MAIN_CURRENT_MAP) < 18) ? 0 : ((MAIN_CURRENT_MAP) > 23) ? (((MAIN_CURRENT_MAP) == 53) ? 1 : 0) : 1) == 1)
		{
			continue;
		}

		if ((*(BYTE*)ViewPort != 0) && (*(BYTE*)(ViewPort + 188) == 1))
		{
			int index = *(WORD*)(ViewPort + 556);

			Angle.X = *(float*)(ViewPort + 16);

			Angle.Y = *(float*)(ViewPort + 20);

			Angle.Z = *(float*)(ViewPort + 364) + *(float*)(ViewPort + 24) + 100.0f;

			plGetPosFromAngle2(&Angle, &X, &Y);

			X -= 42;

			glColor3f(1.0f, 1.0f, 1.0f);

			EnableAlphaTest(true);

			if (this->RankStruct[index].Rank > 1)
			{
				RenderBitmap(INTERFACE_IMG::PATENT_00 + this->RankStruct[index].Rank, (float)X + 30, (float)Y - 60, 27.0f, 29.0f, 0, 0, 0.62f, 0.62f, 1, 1, 1.0);
			}

			DisableAlphaBlend();
		}

		DisableAlphaBlend();

		glColor3f(1.0f, 1.0f, 1.0f);
	}
}

cPatent Patent;