#include "pch.h"
#include "FpsCounter1.h"

void FpsCounter1::Init(DWORD tick)
{
	startTime = 0;
	locTime   = tick;
	curFrame  = 0;
	curFps    = 0;
}

void FpsCounter1::MarkFrame(DWORD tick)
{
	curFrame++;
	DWORD t;
	if (tick > locTime)
		t = tick - locTime;
	else
		t = locTime - tick;
	locTime = tick;
	startTime = startTime + t;
	if (startTime >= 100)
	{
		curFps    = curFrame;
		startTime = 0;
		curFrame  = 0;
		if (curFps > 99)
			curFps = 99;
	}
}

DWORD FpsCounter1::ReadFps()
{
	return curFps;
}

DWORD FpsCounter1::GetFirst()
{
	return curFps / 10;
}

DWORD FpsCounter1::GetSecond()
{
	return curFps % 10;
}

