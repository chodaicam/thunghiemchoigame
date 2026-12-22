#pragma once

#define MAX_SMOKE_EFFECT 500

struct CUSTOM_SMOKE_EFFECT
{
	int Index;
	int ItemIndex;
	float Red;
	float Green;
	float Blue;
};

class cSmokeEffect
{
public:
	cSmokeEffect();
	virtual ~cSmokeEffect();
	void Init();
	void Load(CUSTOM_SMOKE_EFFECT* info);
	void SetInfo(CUSTOM_SMOKE_EFFECT info);
	CUSTOM_SMOKE_EFFECT* GetEffect(int ItemID);
	CUSTOM_SMOKE_EFFECT* GetEffectByIndex(int Index);
	int GetItemID(int ItemID);
	float GetRedColor(int ItemID);
	float GetGreenColor(int ItemID);
	float GetBlueColor(int ItemID);
public:
	CUSTOM_SMOKE_EFFECT m_CustomSmokeEffect[MAX_SMOKE_EFFECT];
};

extern cSmokeEffect gSmokeEffect;

void SetItemEffect();
void SetColorEffect();
void SmokeeffectHook();

#define HDK_SET_ITEM_EFFECT			0x00528864
#define HDK_SET_COLOR_EFFECT		0x005288BA
#define HDK_ITEM_EFFECT_ALLOW		0x0052887F
#define HDK_ITEM_EFFECT_NOT_ALLOW	0x00528EC6
#define HDK_NEXT_ITEM_COLOR			0x005288E9