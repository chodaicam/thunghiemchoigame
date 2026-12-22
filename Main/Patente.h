#pragma once

#include "Protocol.h"

struct VAngle
{
	float X;
	float Y;
	float Z;
};


class cPatent
{
public:
	void GCReqRankLevelUser(PMSG_CUSTOM_RANKUSER* aRecv);
	void Run();

private:
	CUSTOM_RANKUSER_DATA RankStruct[10000];
};

extern cPatent Patent;