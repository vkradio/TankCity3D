#include "pch.h"
#include "EnemyTank1.h"

BOOLEAN EnemyTank1::IncType()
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

void EnemyTank1::Crash(DWORD typ)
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

void EnemyTank1::DoMoveTactic(float x, float y, BOOLEAN is_err, float *nd_x, float *nd_y, DWORD *nd_vector)
{
	if (is_err)
	{
		move_free = TRUE;
		move_went_way = move_need_way;
		if (IsBase())
			move_tactic = 3;
		else if (IsGamer(x, y))
			move_tactic = 2;
		else
			move_tactic = 1;
		move_free = FALSE;
		GenerateMoveSequence(x, y, is_err);
	}
	else if (move_free)
	{
		move_free = TRUE;
		move_went_way = move_need_way;
		if (IsBase())
			move_tactic = 3;
		else if (IsGamer(x, y))
			move_tactic = 2;
		else
			move_tactic = 1;
		move_free = FALSE;
		GenerateMoveSequence(x, y, is_err);
	}
	ExecuteMoveSequence();
	*nd_x      = need_x;
	*nd_y      = need_y;
	*nd_vector = need_vector;
}

void EnemyTank1::DoGunTactic(float x, float y, BOOLEAN *nd_shot)
{
	need_shot = FALSE;
	if (gun_free)
	{
		if (IsBase())
			gun_tactic = 3;
		else if (IsGamer(x, y))
			gun_tactic = 2;
		else
			gun_tactic = 1;
		gun_free = FALSE;
		GenerateGunSequence(x, y);
	}
	ExecuteGunSequence();
	*nd_shot = need_shot;
}

void EnemyTank1::InitETank(DWORD tick)
{
	x                = 0;
	y                = 0;
	fx               = 0.0f;
	fy               = 0.0f;
	vec              = 0;
	vec_gun          = 0;
	tank_type        = 0;
	live             = FALSE;
	last_shot        = 0;
	cur_tim          = 0;

	need_x           = 0;
	need_y           = 0;
	need_vector      = 0;
	need_shot        = FALSE;
	move_free        = TRUE;
	move_tactic      = 0;
	move_need_way    = 0;
	move_went_way    = 0;
	move_need_vector = 0;
	gun_free         = TRUE;
	gun_tactic       = 0;
	gun_need_vector  = 0;
	shots_need       = 0;
	shots_made       = 0;
	freezTime        = 0;
	frozen           = FALSE;
	locTime          = tick;
}

BOOLEAN EnemyTank1::IsFrozen(DWORD tick)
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
	return frozen;
}

void EnemyTank1::Freez(DWORD tick)
{
	locTime   = tick;
	freezTime = 2000;
	frozen    = TRUE;
}

void EnemyTank1::CreateETank(DWORD typ, float xx, float yy, DWORD vector, DWORD start_time)
{
	fx        = xx;
	fy        = yy;
	 x        = int(xx);
	 y        = int(yy);
	vec       = vector;
	vec_gun   = 0;
	tank_type = typ;
	live      = TRUE;
	last_shot = start_time;
}

float EnemyTank1::GetX()
{
	return fx;
}

float EnemyTank1::GetY()
{
	return fy;
}

DWORD EnemyTank1::GetVector()
{
	return vec;
}

DWORD EnemyTank1::GetGunVector()
{
	return vec_gun;
}

DWORD EnemyTank1::GetType()
{
	return tank_type;
}

BOOLEAN EnemyTank1::IsLive()
{
	return live;
}

void EnemyTank1::Move(float xx, float yy, DWORD vector)
{
	fx  = xx;
	 x  = int(xx);
	fy  = yy;
	 y  = int(yy);
	vec = vector;
}

void EnemyTank1::MoveGun(DWORD vector)
{
	vec_gun = vector;
}

BOOLEAN EnemyTank1::Shot(DWORD newtime) // АЛГОРИТМ ПОДСЧЕТА ВРЕМЕНИ СОДЕРЖИТ СБОЙНЫЙ ВАРИАНТ !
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

DWORD EnemyTank1::ShotType()
{
	if (tank_type == 4)
		return 2;
	else
		return 1;
}

DWORD EnemyTank1::ShotSpeed()
{
	if (tank_type == 1)
		return 1;
	else
		return 2;
}

BOOLEAN EnemyTank1::IsGamer(float x, float y)
{
	return FALSE;
}

BOOLEAN EnemyTank1::IsBase()
{
	return FALSE;
}

void EnemyTank1::GenerateMoveSequence(float x, float y, BOOLEAN is_err)
{
	SYSTEMTIME t;
	GetSystemTime(&t);
	srand(unsigned(t.wMilliseconds));
	int vect = 0;
	int way  = 0;
	move_need_way    = 0;
	move_went_way    = 0;
	move_need_vector = 0;
	switch (move_tactic)
	{
	case 1 :  // Random;
		/*while ((vect < 0) || (vect >= 32) || (vect == int(vec)))
			vect = rand();*/
		for (;;)
		{
			vect = rand();
			if (((vect == 0) || (vect == 8) || (vect == 16) || (vect == 24)) && (vect != int(vec)))
				break;
		}
		while ((way <= 0) || (way > 880))
			way = rand();
		move_need_way    = float(way);
		move_need_vector = DWORD(vect);
		break;
	case 2 :
		break;
	case 3 :
		break;
	}
}

void EnemyTank1::GenerateGunSequence(float x, float y)
{
	SYSTEMTIME t;
	GetSystemTime(&t);
	srand(unsigned(t.wMilliseconds));
	int vect   = 32;
	int shots  = 0;
	shots_need = 0;
	shots_made = 0;
	switch (gun_tactic)
	{
	case 1 :
		/*while ((vect < 0) || (vect >= 32))
			vect = rand();*/
		while ((shots <= 0) || (shots > 10))
			shots = rand();
		shots_need      = DWORD(shots);
		//gun_need_vector = DWORD(vect);
		break;
	case 2 :
		break;
	case 3 :
		break;
	}
}

void EnemyTank1::ExecuteMoveSequence()
{
	/*int sumv = int(vec);
	if (move_need_vector != DWORD(sumv))
	{
		int deg;   // ПРИМИТИВНЫЙ АЛГОРИТМ !
		if (move_need_vector == 0)
			move_need_vector = 32;
		if (sumv == 0)
			sumv = 32;
		if (sumv < int(move_need_vector))
		{
			deg = int(move_need_vector) - sumv;
			if (deg <= 16)
				deg =  1;
			else
				deg = -1;
		}
		else
		{
			deg = sumv - move_need_vector;
			if (deg <= 16)
				deg = -1;
			else
				deg =  1;
		}
		if (move_need_vector == 32)
			move_need_vector = 0;
		int new_vec = int(vec) + deg;
		if (new_vec == 32)
			new_vec = 0;
		else if (new_vec == -1)
			new_vec = 31;
		need_vector = DWORD(new_vec);
		need_x = fx;
		need_y = fy;
	}*/



	/*if (move_need_vector != vec)
	{
		int deg;   // ПРИМИТИВНЫЙ АЛГОРИТМ !
		if (vec < move_need_vector)
			deg =  1;
		else
			deg = -1;
		int new_vec = int(vec) + deg;
		if (new_vec >= 32)
			new_vec -= 32;
		else if (new_vec < 0)
			new_vec += 32;
		need_vector = DWORD(new_vec);
		need_x = fx;
		need_y = fy;
	}
	else
	{*/
	if (move_need_vector != vec)
	{
		need_vector = move_need_vector;
		need_x = fx;
		need_y = fy;
	}
	else
		CalcXY(TRUE);
	//}
}

void EnemyTank1::ExecuteGunSequence()
{
	/*int sumv = int(vec) + int(vec_gun);
	if (sumv >= 32)
		sumv -= 32;
	else if (sumv < 0)
		sumv += 32;
	if (gun_need_vector != DWORD(sumv))
	{
		int deg;   // ПРИМИТИВНЫЙ АЛГОРИТМ !
		if (gun_need_vector == 0)
			gun_need_vector = 32;
		if (sumv == 0)
			sumv = 32;
		if (DWORD(sumv) < gun_need_vector)
		{
			deg = int(gun_need_vector) - sumv;
			if (deg <= 16)
				deg =  1;
			else
				deg = -1;
		}
		else
		{
			deg = sumv - gun_need_vector;
			if (deg <= 16)
				deg = -1;
			else
				deg =  1;
		}
		if (gun_need_vector == 32)
			gun_need_vector = 0;
		int new_vec = int(vec_gun) + deg;
		if (new_vec >= 32)
			new_vec -= 32;
		else if (new_vec < 0)
			new_vec += 32;
		vec_gun = DWORD(new_vec);
	}*/
	//else
	//{
		if (shots_made == shots_need)
			gun_free = TRUE;
		else
			need_shot = TRUE;
	//}
}

void EnemyTank1::CalcXY(BOOLEAN fwd)
{
	float step;
	float micro_x, micro_y;
	if (fwd)
		step =  1.0;
	else
		step = -1.0;
	if (vec == 0)
	{
		need_x = fx;
		need_y = fy + step;
	}
	else
	{
		need_x = fx - step * float(cos((vec * 11.25f - 90) * 3.14 / 180));
		need_y = fy - step * float(sin((vec * 11.25f - 90) * 3.14 / 180));
	}
	//need_vector = vec;
	if (need_x > fx)
		micro_x = need_x - fx;
	else if (need_x < fx)
		micro_x = fx - need_x;
	else
		micro_x = 0;
	if (need_y > fy)
		micro_y = need_y - fy;
	else if (need_y < fy)
		micro_y = fy - need_y;
	else
		micro_y = 0;
	move_went_way += float(sqrt(micro_x * micro_x + micro_y * micro_y));
	if (move_went_way >= move_need_way)
		move_free = TRUE;
}

void EnemyTank1::Shooted()
{
	shots_made++;
}

void EnemyTank1::ReloadTime(DWORD tick)
{
	cur_tim = tick;
	last_shot = tick;
}


