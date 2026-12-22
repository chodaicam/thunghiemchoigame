#pragma once
#include "Protocol.h"


class CCAccountInfo
{
public:
	CCAccountInfo();
	virtual ~CCAccountInfo();
	void Button();
	void Render();
	void AccountPage();
	void StatusPage();
public:
	bool Open;
};

extern CCAccountInfo gAccountInfo;