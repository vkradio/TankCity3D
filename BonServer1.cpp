#include "pch.h"
#include "BonServer1.h"
#include "Helpers1.h"

/*
ЛЕГЕНДА БОНУСОВ:
1. Звезда.
2. Граната.
3. Часы.
4. Этап.
*/

void BonServer1::RecreateBonus()
{
	GenerateBonus();
}

void BonServer1::InitBonServer(DWORD tick, BOOLEAN m1, BOOLEAN m2, BOOLEAN m3, BOOLEAN m4)
{
	bState       = BONUS_NONE;
	lTime        = tick;
	eTime        = 0; // Время до рождения бонуса.
	mask[0]      = m1;
	mask[1]      = m2;
	mask[2]      = m3;
	mask[3]      = m4;
	curBonus     = 0;
	x            = 0;
	y            = 0;
	vector       = 0;
	bonusCreated = FALSE;
	UpdateBonus(tick);
}

BOOLEAN BonServer1::IsBonus()
{
	if (bState == BONUS_NONE)
		return FALSE;
	else
		return TRUE;
}

BOOLEAN BonServer1::IsVisible()
{
	if ((bState == BONUS_NORMAL) || (bState == BONUS_BLINK_VISIBLE))
		return TRUE;
	else
		return FALSE;
}

DWORD BonServer1::GetX()
{
	return x;
}

DWORD BonServer1::GetY()
{
	return y;
}

DWORD BonServer1::GetVector()
{
	return vector;
}

DWORD BonServer1::GetType()
{
	return curBonus;
}

void BonServer1::GetBonus(DWORD tick)
{
	curBonus  = 0;
	eTime     = 2000;
	lTime     = tick;
	bState    = BONUS_NONE;
}

void BonServer1::UpdateBonus(DWORD tick)
{
	DWORD t;
	if (tick < lTime)
		t = 0;
	else
		t = tick - lTime;
	lTime = tick;
	switch (bState)
	{
	case BONUS_NONE :
		eTime = eTime - t;
		if (eTime <= 0)
		{
			GenerateBonus();
			eTime        = 1000; // Время нормального сущ-ния бонуса.
			bonusCreated = TRUE;
			bState       = BONUS_NORMAL;
		}
		break;
	case BONUS_NORMAL :
		eTime = eTime - t;
		if (eTime <= 0)
		{
			tacts  = 0;
			eTime  = 30; // Время интервала мигания бонуса.
			bState = BONUS_BLINK_INVISIBLE;
		}
		vector += t;
		if (vector >= 180)
			vector = vector - 180;
		break;
	case BONUS_BLINK_VISIBLE :
		eTime = eTime - t;
		if (eTime <= 0)
		{
			eTime  = 30;
			bState = BONUS_BLINK_INVISIBLE;
			tacts++;
		}
		vector += t;
		if (vector >= 180)
			vector = vector - 180;
		if (tacts == 30)
		{
			eTime  = 2000; // Время до рождения бонуса.
			bState = BONUS_NONE;
			vector = 0;
		}
		break;
	case BONUS_BLINK_INVISIBLE :
		eTime = eTime - t;
		if (eTime <= 0)
		{
			eTime  = 30;
			bState = BONUS_BLINK_VISIBLE;
			tacts++;
		}
		vector += t;
		if (vector >= 180)
			vector = vector - 180;
		if (tacts == 30)
		{
			eTime  = 2000; // Время до рождения бонуса.
			bState = BONUS_NONE;
			vector = 0;
		}
		break;
	}
}

void BonServer1::GenerateBonus()
{
	curBonus = RandomizeDigit(1, 4);
	while (!(mask[curBonus]))
		curBonus = RandomizeDigit(1, 4);
	x = RandomizeDigit(11, 33);
	y = RandomizeDigit(11, 33);
}

BOOLEAN BonServer1::IsBonusCreated()
{
	if (bonusCreated)
	{
		bonusCreated = FALSE;
		return TRUE;
	}
	else
		return FALSE;
}

void BonServer1::CorrectXY(DWORD xx, DWORD yy)
{
	x = xx;
	y = yy;
}

void BonServer1::ReloadTime(DWORD tick)
{
	lTime = tick;
}
