#include "pch.h"
#include "Weapon1.h"

void Weapon1::InitWeapon()
{
	live = FALSE;
}

void Weapon1::CreateWeapon(float xx, float yy, DWORD vec, DWORD typ, DWORD spd, DWORD tim)
{
	live   = TRUE;
	fx     = xx;
	fy     = yy;
	 x     = int(xx);
	 y     = int(yy);
	vector = vec;
	type   = typ;
	speed  = spd;
	team   = tim;
	way    = 0;
}

float Weapon1::GetX()
{
	return fx;
}

float Weapon1::GetY()
{
	return fy;
}

DWORD Weapon1::GetVector()
{
	return vector;
}

float Weapon1::GetSpeed()
{
	if (speed == 1)
		return 2.0f;
	else
		return 4.0f;
}

DWORD Weapon1::GetType()
{
	return type;
}

DWORD Weapon1::GetTeam()
{
	return team;
}

BOOLEAN Weapon1::IsLive()
{
	return live;
}

void Weapon1::DeathWeapon()
{
	live = FALSE;
}

void Weapon1::Move(float xx, float yy)
{
	way++;
	if (way == 500)
		live = FALSE;
	else
	{
		fx = xx;
		fy = yy;
		 x = int(xx);
		 y = int(yy);
	}
}

