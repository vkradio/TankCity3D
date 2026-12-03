#include "pch.h"
#include "GamerTank1.h"

BOOLEAN GamerTank1::IncType()
{
	if (tank_type != 4)
	{
		tank_type++;
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

BOOLEAN GamerTank1::IsFrozen(DWORD tick)
{
	DWORD t;
	if (tick > locTime)
		t = tick - locTime;
	else
		t = locTime - tick;
	locTime = tick;
	if (freezTime < t)
		freezTime = 0;
	else
		freezTime = freezTime - t;
	if (freezTime == 0)
		frozen = FALSE;
	if (frozen)
	{
		freezSwitch += t;
		if (freezSwitch >= 30)
		{
			freezSwitch = freezSwitch - 30;
			if (hidden)
				hidden = FALSE;
			else
				hidden = TRUE;
		}
	}
	else
		hidden = FALSE;
	return frozen;
}

BOOLEAN GamerTank1::IsHidden()
{
	return hidden;
}

void GamerTank1::Freez(DWORD tick)
{
	locTime     = tick;
	freezTime   = 2000;
	frozen      = TRUE;
	freezSwitch = 0;
	hidden      = FALSE;
}

void GamerTank1::InitGTank()
{
	 x          = 0;
	fx          = 0.0f;
	 y          = 0;
	fy          = 0.0f;
	vec         = 0;
	vec_gun     = 0;
	tank_type   = 0;
	live        = FALSE;
	last_shot   = 0;
	freezTime   = 0;
	freezSwitch = 0;
	frozen      = FALSE;
	hidden      = FALSE;
}

void GamerTank1::Crash(DWORD typ)
{
	if (typ == 2)
		live = FALSE;
	else
	{
		tank_type--;
		if (tank_type == 0)
			live = FALSE;
	}
}

void GamerTank1::CreateGTank(DWORD start_time, DWORD xx, DWORD yy, DWORD typ) // ÂÐÅÌß !
{
	 x        = (int(xx) - 22) * 40;
	fx        = (float(xx) - 22) * 40;
	 y        = (int(yy) - 22) * 40;
	fy        = (float(yy) - 22) * 40;
	vec       = 0;
	vec_gun   = 0;
	tank_type = typ;
	live      = TRUE;
	last_shot = start_time;
}

float GamerTank1::GetX()
{
	return fx;
}

float GamerTank1::GetY()
{
	return fy;
}

DWORD GamerTank1::GetVector()
{
	return vec;
}

DWORD GamerTank1::GetGunVector()
{
	return vec_gun;
}

DWORD GamerTank1::GetType()
{
	return tank_type;
}

BOOLEAN GamerTank1::IsLive()
{
	return live;
}

void GamerTank1::Move(float xx, float yy, DWORD vector)
{
	fx  = xx;
	 x  = int(xx);
	fy  = yy;
	 y  = int(yy);
	vec = vector;
}

void GamerTank1::MoveGun(DWORD vector)
{
	vec_gun = vector;
}

BOOLEAN GamerTank1::Shot(DWORD newtime) // ÀËÃÎÐÈÒÌ ÏÎÄÑ×ÅÒÀ ÂÐÅÌÅÍÈ ÑÎÄÅÐÆÈÒ ÑÁÎÉÍÛÉ ÂÀÐÈÀÍÒ !
{
	switch (tank_type)
	{
	case 1 :
		if ((newtime - last_shot) >= 100)
		{
			last_shot = newtime;
			return TRUE;
		}
		break;
	case 2 :
		if ((newtime - last_shot) >= 100)
		{
			last_shot = newtime;
			return TRUE;
		}
		break;
	case 3 :
		if ((newtime - last_shot) >= 60)
		{
			last_shot = newtime;
			return TRUE;
		}
		break;
	case 4 :
		if ((newtime - last_shot) >= 30)
		{
			last_shot = newtime;
			return TRUE;
		}
		break;
	case 5 :
		if ((newtime - last_shot) >= 50)
		{
			last_shot = newtime;
			return TRUE;
		}
		break;
	}
	return FALSE;
}

DWORD GamerTank1::ShotType()
{
	if (tank_type == 4)
		return 2;
	else
		return 1;
}

DWORD GamerTank1::ShotSpeed()
{
	if (tank_type == 1)
		return 1;
	else
		return 2;
}

