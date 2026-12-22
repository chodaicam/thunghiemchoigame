#pragma once

class cClearInv
{
public:
	cClearInv();
	virtual ~cClearInv();
	void Render();
};

extern cClearInv gClearInv;

extern bool ClearRun;
