#include "pch.h"
#include "GamerBase1.h"

void GamerBase1::InitBase(DWORD xx, DWORD yy)
{
	x      = xx;
	y      = yy;
	is     = TRUE;
	resist = 4;
}

BOOLEAN GamerBase1::CrashBase(DWORD cr_type)
{
	if (cr_type == 2)
	{
		is = FALSE;
		resist = 0;
		return TRUE;
	}
	else
	{
		resist--;
		if (resist == 0)
		{
			is = FALSE;
			return TRUE;
		}
		else
			return FALSE;
	}
}

DWORD GamerBase1::GetX()
{
	return x;
}

DWORD GamerBase1::GetY()
{
	return y;
}

DWORD GamerBase1::GetResist()
{
	return resist;
}

BOOLEAN GamerBase1::Is()
{
	return is;
}

