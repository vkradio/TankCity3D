#include "pch.h"
#include "EnemyBase1.h"

void EnemyBase1::InitBase(DWORD numb, BOOLEAN iss, DWORD xx, DWORD yy, DWORD ttype, DWORD delay)
{
	is[numb]       = iss;
	x[numb]        = xx;
	y[numb]        = yy;
	tType[numb]    = ttype;
	lTime[numb]    = delay;
	lTime2[numb]   = delay;
	resist[numb]   = 4;
}

void EnemyBase1::InitEmptys()
{
	for (int i = 0; i < 10; i++)
	{
		if (!is[i])
		{
			x[i]        = 0;
			y[i]        = 0;
			tType[i]    = 0;
			lTime[i]    = 0;
			resist[i]   = 0;
		}
	}
}

BOOLEAN EnemyBase1::CrashBase(DWORD numb, DWORD cr_type)
{
	if (cr_type == 2)
	{
		resist[numb] = 0;
		is[numb]     = FALSE;
		return TRUE;
	}
	else
	{
		resist[numb]--;
		if (resist[numb] == 0)
		{
			is[numb] = FALSE;
			return TRUE;
		}
		else
			return FALSE;
	}
}

DWORD EnemyBase1::GetX(DWORD numb)
{
	return x[numb];
}

DWORD EnemyBase1::GetY(DWORD numb)
{
	return y[numb];
}

DWORD EnemyBase1::GetResist(DWORD numb)
{
	return resist[numb];
}

BOOLEAN EnemyBase1::IsLive(DWORD numb)
{
	return is[numb];
}

BOOLEAN EnemyBase1::CreateTank(DWORD numb)
{
	if (is[numb])
	{
		if (lTime[numb] == 0)
		{
			lTime[numb] = lTime2[numb];
			return TRUE;
		}
		else
			return FALSE;
	}
	else
		return FALSE;
}

void EnemyBase1::RefreshTime(DWORD tick)
{
	DWORD tt;
	if (tick > locTime)
		tt = tick - locTime;
	else
		tt = locTime - tick;
	locTime = tick;
	for (int i = 0; i < 10; i++)
	{
		if (is[i])
		{
			if (lTime[i] >= tt)
				lTime[i] -= tt;
			else if (lTime[i] > 0)
				lTime[i] = 0;
		}
	}
}

void EnemyBase1::InitTime(DWORD tick)
{
	//for (int i = 0; i < 10; i++)
	//	is[i] = FALSE;
	locTime = tick;
}

BOOLEAN EnemyBase1::Is(DWORD numb)
{
	return is[numb];
}

DWORD EnemyBase1::EGetType(DWORD numb)
{
	return tType[numb];
}

void EnemyBase1::ReloadTime(DWORD tick)
{
	locTime = tick;
}

