#include "pch.h"
#include "Helpers1.h"
#include "globals.h"
#include "server1.h"
#include <stdio.h>

//#define MODE_TEXTURED
//#define MODE_EXTHIDDEN

void Server1::CloseGfx()
{
}

BOOLEAN Server1::PackKbdSignals()
{
	new_go_fwd  = FALSE;
	new_go_rew  = FALSE;
	new_go_lft  = FALSE;
	new_go_rgt  = FALSE;
	new_gun_lft = FALSE;
	new_gun_rgt = FALSE;
	new_shot    = FALSE;
	char buffer[256];
	lp_DIKeyboard->GetDeviceState(sizeof(buffer), (LPVOID)&buffer);

	if ((KEY_RETURN) && (!KEYDOWN(buffer, DIK_RETURN)))
		KEY_RETURN = FALSE;
	if ((KEY_NUMPADENTER) && (!KEYDOWN(buffer, DIK_NUMPADENTER)))
		KEY_NUMPADENTER = FALSE;
	if ((KEY_ESCAPE) && (!KEYDOWN(buffer, DIK_ESCAPE)))
		KEY_ESCAPE = FALSE;
	if ((KEY_P) && (!KEYDOWN(buffer, DIK_P)))
		KEY_P = FALSE;
	if ((KEY_Y) && (!KEYDOWN(buffer, DIK_Y)))
		KEY_Y = FALSE;
	if ((KEY_N) && (!KEYDOWN(buffer, DIK_N)))
		KEY_N = FALSE;
	if ((KEY_PAUSE) && (!KEYDOWN(buffer, DIK_PAUSE)))
		KEY_PAUSE = FALSE;

	if (suspended)
	{
		if (escape)
		{
			if (DoEscapeMenu() != 0)
			{
				snd.SoundStopAll();
				StopAndUnloadMIDIFile();
				return 1;
			}
			else
			{
				suspended = FALSE;
				escape    = FALSE;
			}
		}
		else // пауза
		{
			DoPause();
			suspended = FALSE;
		}
	}
	else
	{
		if ((KEYDOWN(buffer, DIK_ESCAPE)) && (!KEY_ESCAPE))
		{
			suspended  = TRUE;
			escape     = TRUE;
			KEY_ESCAPE = TRUE;
		}
		else if ((KEYDOWN(buffer, DIK_P)) && (!KEY_P))
		{
			suspended  = TRUE;
			KEY_P      = TRUE;
		}
		else if ((KEYDOWN(buffer, DIK_PAUSE)) && (!KEY_PAUSE))
		{
			suspended  = TRUE;
			KEY_PAUSE  = TRUE;
		}
		// неслужебные сигналы:
		else
		{
			if (KEYDOWN(buffer, DIK_UP))
			{
				new_go_fwd = TRUE;
			}
			else if (KEYDOWN(buffer, DIK_DOWN))
			{
				new_go_rew = TRUE;
			}
			else if (KEYDOWN(buffer, DIK_LEFT))
			{
				new_go_lft = TRUE;
			}
			else if (KEYDOWN(buffer, DIK_RIGHT))
			{
				new_go_rgt = TRUE;
			}
			else if (KEYDOWN(buffer, DIK_Z))              // башня влево
			{
				new_gun_lft = TRUE;
			}
			else if (KEYDOWN(buffer, DIK_X))         // башня вправо
			{
				new_gun_rgt = TRUE;
			}

			if (KEYDOWN(buffer, DIK_LSHIFT))         // стрельба
			{
				new_shot = TRUE;
			}
		}
	}
	return 0;
}

BOOLEAN Server1::IsVictory()
{
	return FALSE;
}

BOOLEAN Server1::IsFailed()
{
	return FALSE;
}

void Server1::RenderVictory()
{
}

void Server1::RenderFailed()
{
}

BOOLEAN Server1::UpdateObjects()
{
#ifdef MODE_TEXTURED
	lp_D3DDevice->SetTexture(0, lp_DDSTexture);
#endif
	DWORD ticks = GetTicks();
	if ((!enemyBases) && (!enemyTanks))
	{
		if (endTime >= ticks)
			endTime -= ticks;
		else if (endTime > 0)
			endTime = 0;
		if (endTime == 0)
		{
			isVictory = TRUE;
			snd.SoundStopAll();
			StopAndUnloadMIDIFile();
			return FALSE;
		}
	}
	if (isNewLevel)
	{
		isVictory = TRUE;
		snd.SoundStopAll();
		StopAndUnloadMIDIFile();
		return FALSE;
	}
	if ((!gamerBase) || (!gtank.IsLive() && (gLives == 0)))
	{
		if (endTime >= ticks)
			endTime -= ticks;
		else if (endTime > 0)
			endTime = 0;
		if (endTime == 0)
		{
			isVictory = FALSE;
			snd.SoundStopAll();
			StopAndUnloadMIDIFile();
			return FALSE;
		}
	}
	if (ticks != 0)
		for (DWORD i = 1; i <= ticks; i++)
		{
			UpdateWeaponsQ();
			UpdateGTankQ();
			UpdateMapQ();
			UpdateGamer();
			UpdateBonuses();
			UpdateExplodes();
			UpdateMIDI();
			if (isCFocMove)
			{
				if (cfoc.Update(global_tick))
					isCFocMove = FALSE;
			}
			if (enemyBases || enemyTanks)
			{
				if (!UpdateETanksQ())
					enemyTanks = FALSE;
				else
					enemyTanks = TRUE;
				if (!UpdateEnemy())
					enemyBases = FALSE;
			}
		}
	return TRUE;
}

void Server1::UpdateExplodes()
{
	for (int i = 0; i < 50; i++)
		exp[i].UpdateExplode(global_tick);
}

void Server1::UpdateBonuses()
{
	bserver.UpdateBonus(global_tick);
	if (bserver.IsBonusCreated())
	{
		DWORD bx = bserver.GetX();
		DWORD by = bserver.GetY();
		while (map.GetContent(bx, by) != 0)
		{
			bserver.RecreateBonus();
			bx = bserver.GetX();
			by = bserver.GetY();
		}
	}
}

void Server1::UpdateGamer()
{
	old_go_fwd  = new_go_fwd;
	old_go_rew  = new_go_rew;
	old_go_lft  = new_go_lft;
	old_go_rgt  = new_go_rgt;
	old_gun_lft = new_gun_lft;
	old_gun_rgt = new_gun_rgt;
	old_shot    = new_shot;
	gamerBase = TestGBase();
	if ((!gtank.IsLive()) && (gLives != 0))
	{
		if (gbase.Is())
		{
			if (!isCFocMove)
			{
				float x = (float(gbase.GetX()) - 22) * 40;
				float y = (float(gbase.GetY()) - 22) * 40;
				BOOLEAN passed = TRUE;
				for (int i = 0; i < 20; i++)
				{
					if (etank[i].IsLive())
					{
						float xx = etank[i].GetX();
						float yy = etank[i].GetY();
						if ((xx >= x - 55.0f) && (xx <= x + 55.0f) && (yy >= y - 55.0f) && (yy <= y + 55.0f))
							passed = FALSE;
					}
				}
				if (passed)
				{
					gLives--;
					gtank.CreateGTank(global_tick, gbase.GetX(), gbase.GetY(), 1);
				}
			}
		}
		else
			gamerBase = FALSE;
	}
}

BOOLEAN Server1::UpdateEnemy()
{
	ebase.RefreshTime(global_tick);
	BOOLEAN to_ret = FALSE;
	int i = 0;
	int j = 0;
	int k = 0;
	for (i = 0; i < 10; i++)
	{
		float x = (float(ebase.x[i]) - 22) * 40;
		float y = (float(ebase.y[i]) - 22) * 40;
		if (ebase.Is(i))
		{
			if (!TestEBase(i))
				continue;
			to_ret = TRUE;
			if (ebase.CreateTank(i))
			{
				float xx, yy;
				if (gtank.IsLive())
				{
					xx = gtank.GetX();
					yy = gtank.GetY();
					if (!((xx >= x - 55) && (xx <= x + 55) && (yy >= y - 55) && (yy <= y + 55)))
					{
						BOOLEAN passed1 = TRUE;
						for (k = 0; k < 20; k++)
						{
							if (etank[k].IsLive())
							{
								xx = etank[k].GetX();
								yy = etank[k].GetY();
								if ((xx >= x - 55) && (xx <= x + 55) && (yy >= y - 55) && (yy <= y + 55))
								{
									passed1 = FALSE;
									break;
								}
							}
						}
						if (passed1)
						{
							for (j = 0; j < 20; j++)
							{
								if (!etank[j].IsLive())
								{
									etank[j].CreateETank(ebase.EGetType(i), x, y, 16, global_tick);
									break;
								}
							}
						}
					}
				}
			}
		}
	}
	return to_ret;
}

DWORD Server1::GetTicks()
{
	if (isPrecisionTime)
	{
		DWORD         deltaTime;
		_int64 ttemp;
		QueryPerformanceCounter((LARGE_INTEGER*)&ttemp);
		if (ttemp >= lglobal_tick)
			deltaTime = DWORD(ttemp - lglobal_tick);
		else
			deltaTime = DWORD(lglobal_tick - ttemp);
		lglobal_tick = ttemp;
		lcurrent_tick += deltaTime;
		float temp_lcurrent = float(lcurrent_tick) * timeScale;
		if (temp_lcurrent >= 1)
		{
			global_tick   = global_tick + DWORD(temp_lcurrent);
			lcurrent_tick = 0;
			return DWORD(temp_lcurrent);
		}
		else
			return 0;
	}
	else
	{
		SYSTEMTIME t;
		GetSystemTime(&t);
		DWORD t_sec = t.wSecond;
		DWORD t_mil = t.wMilliseconds;
		DWORD tiks;
		if (t_sec > current_second)
		{
			DWORD d = t_sec - current_second;
			DWORD d_old = 1000 - current_msec;
			DWORD d_new = t_mil;
			tiks = d_new + d_old;
			if (d > 1)
				tiks += 1000 * (d - 1);
			current_second = t_sec;
			current_msec   = t_mil;
			current_tick  += tiks;
			global_tick   += tiks;
		}
		else if (t_sec < current_second)
		{
			DWORD d = 1;
			DWORD d_old = 1000 - current_msec;
			DWORD d_new = t_mil;
			tiks = d_new + d_old;
			current_second = t_sec;
			current_msec   = t_mil;
			current_tick  += tiks;
			global_tick   += tiks;
		}
		else if (t_mil > current_msec)
		{
			tiks = t_mil  - current_msec;
			current_msec  = t_mil;
			current_tick += tiks;
			global_tick  += tiks;
		}
		if (current_tick >= 10)
		{
			DWORD tks     = current_tick / 10;
			current_tick -= tks * 10;
			return tks;
		}
		else
			return 0;
	}
}

BOOLEAN Server1::MoveGTankE(DWORD kind)
{
	float newx, newy;
	newx = gtank.fx;
	newy = gtank.fy;
	switch (kind)
	{
	case 1 :
		gtank.vec = 8;
		newx -= 2.0f;
		break;
	case 2 :
		gtank.vec = 24;
		newx += 2.0f;
		break;
	case 3 :
		gtank.vec = 0;
		newy += 2.0f;
		break;
	case 4 :
		gtank.vec = 16;
		newy -= 2.0f;
		break;
	}
	return TestGTank(newx, newy, gtank.vec);
}

BOOLEAN Server1::TurnGTank(BOOLEAN left)
{
/*	int deg;
	if (left)
		deg =  1;
	else
		deg = -1;
	int new_vec = int(gtank.GetVector()) + deg;
	if (new_vec >= 32)
		new_vec -= 32;
	else if (new_vec < 0)
		new_vec += 32;
	if (TestGTank(gtank.GetX(), gtank.GetY(), new_vec))
		return TRUE;
	else*/
		return FALSE;
}

BOOLEAN Server1::MoveGTank(BOOLEAN up)
{
	/*DWORD vec = gtank.GetVector();
	float x   = gtank.GetX();
	float y   = gtank.GetY();
	float step;
	if (up)
		step =  5;
	else
		step = -5;
	if (TestGTank(CalcX(x, y, vec, step), CalcY(x, y, vec, step), vec))
		return TRUE;
	else*/
		return FALSE;
}

void Server1::TurnGGun(BOOLEAN lft)
{
/*	int deg;
	if (lft)
		deg =  1;
	else
		deg = -1;
	int new_vec = gtank.GetGunVector() + deg;
	if (new_vec >= 32)
		new_vec -= 32;
	else if (new_vec < 0)
		new_vec += 32;
	gtank.MoveGun(new_vec);*/
}

DWORD Server1::CalcLength(float x1, float y1, float x2, float y2)
{
	float dx;
	float dy;
	if (x1 > x2)
		dx = x1 - x2;
	else if (x1 < x2)
		dx = x2 - x1;
	else
		dx = 0;
	if (y1 > y2)
		dy = y1 - y2;
	else if (y1 < y2)
		dy = y2 - y1;
	else
		dy = 0;
	return DWORD(sqrt(double(dx * dx) + double(dy * dy)));
}

BOOLEAN Server1::TestEBase(int ind)
{
	float x = (float(ebase.GetX(ind)) - 22) * 40;
	float y = (float(ebase.GetY(ind)) - 22) * 40;
	for (int i = 0; i < 50; i++)
		if ((wep[i].IsLive()) && (wep[i].GetTeam() == 1))
		{
			float xx = wep[i].GetX();
			float yy = wep[i].GetY();
			if ((xx >= x - 20) && (xx <= x + 20) && (yy >= y - 20) && (yy <= y + 20))
			{
				DWORD ttype = ebase.GetResist(ind);
				ebase.CrashBase(ind, wep[i].GetType());
				IncScore(1);
				wep[i].DeathWeapon();
				snd.WeaponCrash();
				if (!ebase.Is(ind))
				{
					if (ttype > 1)
						IncScore(ttype - 1);
					for (int j = 0; j < 50; j++)
					{
						if (!exp[j].IsExplode2())
						{
							exp[j].CreateExplode2(global_tick, (int(ebase.GetX(ind)) - 22) * 40, (int(ebase.GetY(ind)) - 22) * 40, 1);
							break;
						}
					}
					return FALSE;
				}
			}
		}
	return TRUE;
}

BOOLEAN Server1::TestGBase()
{
	if (gbase.Is())
	{
		float x = (float(gbase.GetX()) - 22) * 40;
		float y = (float(gbase.GetY()) - 22) * 40;
		for (int i = 0; i < 50; i++)
			if ((wep[i].IsLive()) && (wep[i].GetTeam() == 2))
			{
				float xx = wep[i].GetX();
				float yy = wep[i].GetY();
				if ((xx >= x - 60) && (xx <= x + 60) && (yy >= y - 60) && (yy <= y + 60))
				{
					gbase.CrashBase(wep[i].GetType());
					snd.BaseCrash();
					wep[i].DeathWeapon();
					snd.WeaponCrash();
					if (!gbase.Is())
					{
						for (int yk = -1; yk <= 1; yk++)
							for (int xk = -1; xk <= 1; xk++)
								for (int j = 0; j < 50; j++)
								{
									if (!exp[j].IsExplode2())
									{
										exp[j].CreateExplode2(global_tick, (int(gbase.GetX()) - 22 + xk) * 40, (int(gbase.GetY()) - 22 + yk) * 40, 1);
										break;
									}
								}
						return FALSE;
					}
				}
			}
		return TRUE;
	}
	else
		return FALSE;
}

BOOLEAN Server1::TestETank(int ind, float x, float y, DWORD vec)
{
	int i;
	int j;
	int mx;
	int my;
	BOOLEAN temp = TRUE;
	if ((gtank.IsLive()) && (CalcLength(x, y, gtank.GetX(), gtank.GetY()) < 2 * TANK_RADIUS))
		return FALSE;
	for (i = 0; i < 50; i++)
		if ((wep[i].IsLive()) && (wep[i].GetTeam() == 1) && (CalcLength(x, y, wep[i].GetX(), wep[i].GetY()) < TANK_RADIUS + WEAPON_RADIUS))
		{
			DWORD ttype = etank[ind].GetType();
			etank[ind].Crash(wep[i].GetType());
			IncScore(1);
			wep[i].DeathWeapon();
			if (!etank[ind].IsLive())
			{
				if (ttype > 1)
					IncScore(ttype - 1);
				snd.TankExplode();
				for (j = 0; j < 50; j++)
				{
					if (!exp[j].IsExplode2())
					{
						exp[j].CreateExplode2(global_tick, int(etank[ind].GetX()), int(etank[ind].GetY()), 4);
						break;
					}
				}
				return FALSE;
			}
		}
	for (i = 0; i < 20; i++)
		if ((ind != i) && (etank[i].IsLive()) && (CalcLength(x, y, etank[i].GetX(), etank[i].GetY()) < 2 * TANK_RADIUS))
			return FALSE;
	DWORD fx;
	DWORD fy;
	if (x <= 0)
		fx = (int(x) - 20) / 40 + 22;
	else
		fx = (int(x) + 20) / 40 + 22;
	if (y <= 0)
		fy = (int(y) - 20) / 40 + 22;
	else
		fy = (int(y) + 20) / 40 + 22;
	for (i = int(fy) - 2; i < int(fy) + 2; i++)
		for (j = int(fx) - 2; j < int(fx) + 2; j++)
		{
			switch (map.GetContent(j, i))
			{
			case 0 :
				break;
			case 1 :
			case 2 :
				mx = (j - 22) * 40;
				my = (i - 22) * 40;
				if ((int(x) > mx - (20 + TANK_RADIUS)) && (int(x) < mx + (20 + TANK_RADIUS)) && (int(y) > my - (20 + TANK_RADIUS)) && (int(y) < my + (20 + TANK_RADIUS)))
					temp = FALSE;
				break;
			case 3 :
				break;
			case 4 :
				mx = (j - 22) * 40;
				my = (i - 22) * 40;
				if ((int(x) > mx - (20 + TANK_RADIUS)) && (int(x) < mx + (20 + TANK_RADIUS)) && (int(y) > my - (20 + TANK_RADIUS)) && (int(y) < my + (20 + TANK_RADIUS)))
					temp = FALSE;
			case 5 :
			case 6 :
			case 7 :
			case 8 :
				mx = (j - 22) * 40;
				my = (i - 22) * 40;
				if ((int(x) > mx - (20 + TANK_RADIUS)) && (int(x) < mx + (20 + TANK_RADIUS)) && (int(y) > my - (20 + TANK_RADIUS)) && (int(y) < my + (20 + TANK_RADIUS)))
					temp = FALSE;
				break;
			}
		}
	int k = 0;
	if ((temp) && (bserver.IsBonus()) && ((int(x) > (int(bserver.GetX()) - 22) * 40 - (20 + TANK_RADIUS)) && (int(x) < (int(bserver.GetX()) - 22) * 40 + (20 + TANK_RADIUS)) && (int(y) > (int(bserver.GetY()) - 22) * 40 - (20 + TANK_RADIUS)) && (int(y) < (int(bserver.GetY()) - 22) * 40 + (20 + TANK_RADIUS))))
	{
		switch (bserver.GetType())
		{
		case 1 : // Звезда.
			if (!((!isRegistered) && (etank[ind].GetType() == 2)))
			{
				if (!etank[ind].IncType())
				{
					if (gLives != 0)
						gLives--;
				}
			}
			break;
		case 2 : // Граната.
			if (gtank.IsLive())
				gtank.Crash(2);
			snd.TankExplode();
			cfoc.Start(global_tick, gtank.GetX(), gtank.GetY(), float(gamerBaseX * 40) - 880.0f, float(gamerBaseY * 40) - 880.0f);
			gtank.Move(float(gamerBaseX * 40) - 880.0f, float(gamerBaseY * 40) - 880.0f, 0);
			isCFocMove = TRUE;
			for (k = 0; k < 50; k++)
			{
				if (!exp[k].IsExplode2())
				{
					exp[k].CreateExplode2(global_tick, int(cfoc.GetX()), int(cfoc.GetY()), 4);
					break;
				}
			}
			break;
		case 3 : // Часы.
			if (gtank.IsLive())
				gtank.Freez(global_tick);
			break;
		case 4 : // Этап.
			break;
		}
		bserver.GetBonus(global_tick);
		snd.Bonus();
	}
	if (temp)
		etank[ind].Move(x, y, vec);
	return temp;
}

BOOLEAN Server1::TestGTank(float x, float y, DWORD vec)
{
	int i;
	int j;
	int mx;
	int my;
	if (gtank.IsFrozen(global_tick))
		return FALSE;
	BOOLEAN temp = TRUE;
	for (i = 0; i < 50; i++)
		if ((wep[i].IsLive()) && (wep[i].GetTeam() == 2) && (CalcLength(x, y, wep[i].GetX(), wep[i].GetY()) < TANK_RADIUS + WEAPON_RADIUS))
		{
			gtank.Crash(wep[i].GetType());
			wep[i].DeathWeapon();
			if (!gtank.IsLive())
			{
				cfoc.Start(global_tick, gtank.GetX(), gtank.GetY(), float(gamerBaseX * 40) - 880.0f, float(gamerBaseY * 40) - 880.0f);
				gtank.Move(float(gamerBaseX * 40) - 880.0f, float(gamerBaseY * 40) - 880.0f, 0);
				isCFocMove = TRUE;
				snd.TankExplode();
				for (int k = 0; k < 50; k++)
				{
					if (!exp[k].IsExplode2())
					{
						exp[k].CreateExplode2(global_tick, int(cfoc.GetX()), int(cfoc.GetY()), 4);
						break;
					}
				}
				return FALSE;
			}
		}
	for (i = 0; i < 20; i++)
		if ((etank[i].IsLive()) && (CalcLength(x, y, etank[i].GetX(), etank[i].GetY()) < 2 * TANK_RADIUS))
			return FALSE;
	DWORD fx;
	DWORD fy;
	if (x <= 0)
		fx = (int(x) - 20) / 40 + 22;
	else
		fx = (int(x) + 20) / 40 + 22;
	if (y <= 0)
		fy = (int(y) - 20) / 40 + 22;
	else
		fy = (int(y) + 20) / 40 + 22;
	for (i = int(fy) - 2; i < int(fy) + 2; i++)
		for (j = int(fx) - 2; j < int(fx) + 2; j++)
		{
			switch (map.GetContent(j, i))
			{
			case 0 :
				break;
			case 1 :
			case 2 :
				mx = (j - 22) * 40;
				my = (i - 22) * 40;
				if ((int(x) > mx - (20 + TANK_RADIUS)) && (int(x) < mx + (20 + TANK_RADIUS)) && (int(y) > my - (20 + TANK_RADIUS)) && (int(y) < my + (20 + TANK_RADIUS)))
					temp = FALSE;
				break;
			case 3 :
				break;
			case 4 :
				mx = (j - 22) * 40;
				my = (i - 22) * 40;
				if ((int(x) > mx - (20 + TANK_RADIUS)) && (int(x) < mx + (20 + TANK_RADIUS)) && (int(y) > my - (20 + TANK_RADIUS)) && (int(y) < my + (20 + TANK_RADIUS)))
					temp = FALSE;
			case 5 :
			case 6 :
			case 7 :
			case 8 :
				mx = (j - 22) * 40;
				my = (i - 22) * 40;
				if ((int(x) > mx - (20 + TANK_RADIUS)) && (int(x) < mx + (20 + TANK_RADIUS)) && (int(y) > my - (20 + TANK_RADIUS)) && (int(y) < my + (20 + TANK_RADIUS)))
					temp = FALSE;
				break;
			}
		}
	int k = 0;
	if ((temp) && (bserver.IsBonus()) && ((int(x) > (int(bserver.GetX()) - 22) * 40 - (20 + TANK_RADIUS)) && (int(x) < (int(bserver.GetX()) - 22) * 40 + (20 + TANK_RADIUS)) && (int(y) > (int(bserver.GetY()) - 22) * 40 - (20 + TANK_RADIUS)) && (int(y) < (int(bserver.GetY()) - 22) * 40 + (20 + TANK_RADIUS))))
	{
		IncScore(5);
		switch (bserver.GetType())
		{
		case 1 : // Звезда.
			if (!((!isRegistered) && (gtank.GetType() == 2)))
			{
				if (!gtank.IncType())
					gLives++;
			}
			break;
		case 2 : // Граната.
			for (i = 0; i < 20; i++)
			{
				if (etank[i].IsLive())
					etank[i].Crash(2);
				snd.TankExplode();
				for (k = 0; k < 50; k++)
				{
					if (!exp[k].IsExplode2())
					{
						exp[k].CreateExplode2(global_tick, int(etank[i].GetX()), int(etank[i].GetY()), 4);
						break;
					}
				}
			}
			break;
		case 3 : // Часы.
			for (i = 0; i < 20; i++)
			{
				if (etank[i].IsLive())
					etank[i].Freez(global_tick);
			}
			break;
		case 4 : // Этап.
			isNewLevel = TRUE;
			break;
		}
		bserver.GetBonus(global_tick);
		snd.Bonus();
	}
	if (temp)
		gtank.Move(x, y, vec);
	return temp;
}

float Server1::CalcX(float x, float y, DWORD vec, float step)
{
	return x - step * float(cos((vec * 11.25f - 90) * 3.14 / 180));
}

float Server1::CalcY(float x, float y, DWORD vec, float step)
{
	return y - step * float(sin((vec * 11.25f - 90) * 3.14 / 180));
}

BOOLEAN Server1::GunShot(BOOLEAN gamer, int eindex)
{
	float x, y, xx, yy;
	DWORD vect;
	if (gamer)
	{
		if (gtank.Shot(global_tick))
			for (int i = 0; i < 50; i++)
				if (!wep[i].IsLive())
				{
					x = gtank.GetX();
					y = gtank.GetY();
					vect = gtank.GetVector() + gtank.GetGunVector();
					xx = CalcX(x, y, vect, 55);
					yy = CalcY(x, y, vect, 55);
					wep[i].CreateWeapon(xx, yy, vect, gtank.ShotType(), gtank.ShotSpeed(), 1);
					return TRUE;
				}
	}
	else if (etank[eindex].Shot(global_tick))
		for (int i = 0; i < 50; i++)
			if (!wep[i].IsLive())
			{
				x = etank[eindex].GetX();
				y = etank[eindex].GetY();
				vect = etank[eindex].GetVector() + etank[eindex].GetGunVector();
				xx = CalcX(x, y, vect, 55);
				yy = CalcY(x, y, vect, 55);
				wep[i].CreateWeapon(xx, yy, vect, etank[eindex].ShotType(), etank[eindex].ShotSpeed(), 2);
				return TRUE;
			}
	return FALSE;
}

void Server1::UpdateWeaponsQ()
{
	int i = 0;
	for (i = 0; i < 50; i++)
		if (wep[i].IsLive())
		{
			float x   = wep[i].GetX();
			float y   = wep[i].GetY();
			float spd = wep[i].GetSpeed();
			DWORD vec = wep[i].GetVector();
			wep[i].Move(CalcX(x, y, vec, spd), CalcY(x, y, vec, spd));
		}
}

void Server1::UpdateGTankQ()
{
	BOOLEAN moved = FALSE;
	if (gtank.IsLive())
	{
		if (old_go_fwd)
		{
			MoveGTankE(3);
			//MoveGTank(TRUE);
			moved = TRUE;
		}
		else if (old_go_rew)
		{
			MoveGTankE(4);
			//MoveGTank(FALSE);
			moved = TRUE;
		}
		else if (old_go_lft)
		{
			MoveGTankE(1);
			//TurnGTank(TRUE);
			moved = TRUE;
		}
		else if (old_go_rgt)
		{
			MoveGTankE(2);
			//TurnGTank(FALSE);
			moved = TRUE;
		}
		/*if (old_gun_lft)
			TurnGGun(TRUE);
		else if (old_gun_rgt)
			TurnGGun(FALSE);*/
		if (old_shot)
		{
			if (GunShot(TRUE, 0))
				snd.TankShoot();
		}
		if (moved)
			snd.TankMove();
		if (!moved)
			TestGTank(gtank.GetX(), gtank.GetY(), gtank.GetVector());
	}
}

BOOLEAN Server1::UpdateETanksQ()
{
	float   xx = gtank.GetX();
	float   yy = gtank.GetY();
	float   x, y;
	DWORD   vect;
	BOOLEAN is_shot = FALSE;
	BOOLEAN to_ret  = FALSE;
	for (int i = 0; i < 20; i++)
		if (etank[i].IsLive())
		{
			to_ret = TRUE;
			if (!etank[i].IsFrozen(global_tick))
			{
				etank[i].DoMoveTactic(xx, yy, FALSE, &x, &y, &vect);
				while(!TestETank(i, x, y, vect))
					etank[i].DoMoveTactic(xx, yy, FALSE, &x, &y, &vect);
				etank[i].DoGunTactic(xx, yy, &is_shot);
				snd.TankMove();
				if (is_shot)
				{
					if (GunShot(FALSE, i))
					{
						snd.TankShoot();
						etank[i].Shooted();
					}
				}
			}
			else
			{
				TestETank(i, etank[i].GetX(), etank[i].GetY(), etank[i].GetVector());
			}
		}
	return to_ret;
}

void Server1::Visualise()
{
	Rendering();
	snd.UpdateSound();
	//Sound();
}

void Server1::Rendering()
{
	HRESULT hr;
	int i = 0;
	int j = 0;

	FillArr();
	int x;
	int y;
	if (isCFocMove)
	{
		x = int(-cfoc.GetX());
		y = int(-cfoc.GetY());
	}
	else
	{
		x = int(-gtank.GetX());
		y = int(-gtank.GetY());
	}
	D3DMATRIX matView;
	SetRotMX(&matView, 0.384f, 0.0f, 0.0f);
	//SetRotMX(&matView, 1.5f, 0.0f, 0.0f);
	D3DMATRIX matTemp1;
	SetTransMX(&matTemp1, float(x) / 10.0f + 4.0f, float(y) / 10.0f + 60.0f, 150.0f);
	//SetTransMX(&matTemp1, float(x) / 10, float(y) / 10 + 60, 10.0f);
	MultMX(&matView, &matTemp1, &matView);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &matView);
	//int dx, dy;
	//dx = x - x / 160;
	//dy = y - y / 160;
	x = -x / 160;
	y = -y / 160;
	D3DMATRIX mat;
	if (!mode_filtered)
	{
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	//hr = lp_D3DDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER|D3DCLEAR_TARGET, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	hr = lp_D3DDevice->BeginScene();
#ifdef MODE_TEXTURED
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexGameSurface1);
#endif
	for (i = -3; i <= 3; i++)
	{
		SetTransMX(&mat, float(x) * 16, float(y) * 16 + 16.0f * i, 0.0f);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_surface1, 54, D3DDP_WAIT);
#else
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_surface1, 54, D3DDP_WAIT);
#endif
	}
#ifdef MODE_TEXTURED
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexture);
#endif
	for (i = 21; i >= 0; i--)
	{
		for (j = 0; j < 11; j++)
			Rend(j, i);
		for (j = 21; j >= 11 ; j--)
			Rend(j, i);
	}
	/*// Цикл первой четверти.
	for (i = 21; i >= 0; i--)
		for (j = 0; j < 11; j++)
			Rend(j, i);
	// Цикл второй четверти.
	for (i = 21; i >= 0; i--)
		for (j = 21; j >= 11 ; j--)
			Rend(j, i);
/*	// Цикл третьей четверти.
	for (i = 0; i < 11; i++)
		for (j = 0; j < 11; j++)
			Rend(j, i);
	// Цикл четвертой четверти.
	for (i = 0; i < 11; i++)
		for (j = 21; j >= 11 ; j--)
			Rend(j, i);*/
	hr = lp_D3DDevice->EndScene();

	fps.MarkFrame(global_tick);
/*	DWORD dig1 = fps.GetFirst();
	DWORD dig2 = fps.GetSecond();
	DDBLTFX dfx;
	ZeroMemory(&dfx, sizeof(DDBLTFX));
	dfx.dwSize = sizeof(DDBLTFX);
	RECT drec, srec;
#ifdef MODE_TEXTURED
	drec.left   = 47;
	drec.right  = 53;
	drec.top    = 87;
	drec.bottom = 98;
	srec.left   = dig1 * 7 + 1;
	srec.right  = dig1 * 7 + 7;
	srec.top    = 1;
	srec.bottom = 12;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);
	drec.left   = 54;
	drec.right  = 60;
	srec.left   = dig2 * 7 + 1;
	srec.right  = dig2 * 7 + 7;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);

	hr = lp_D3DDevice->BeginScene();
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	if (mode_filtered)
	{
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
		mode_filtered = FALSE;
	}
// Рендеринг сердца и флага:
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_heart1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_flag1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_star1, 6, D3DDP_WAIT);

// Рендеринг FPS:
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_fps1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();

// Рендеринг жизней:
	dig1 = gLives / 10;
	dig2 = gLives % 10;
	drec.left   = 47;
	drec.right  = 53;
	drec.top    = 87;
	drec.bottom = 98;
	srec.left   = dig1 * 7 + 1;
	srec.right  = dig1 * 7 + 7;
	srec.top    = 1;
	srec.bottom = 12;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);
	drec.left   = 54;
	drec.right  = 60;
	srec.left   = dig2 * 7 + 1;
	srec.right  = dig2 * 7 + 7;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);

	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_lifes1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();

// Рендеринг номера этапа:
	dig1 = curStage / 10;
	dig2 = curStage % 10;
	drec.left   = 47;
	drec.right  = 53;
	drec.top    = 87;
	drec.bottom = 98;
	srec.left   = dig1 * 7 + 1;
	srec.right  = dig1 * 7 + 7;
	srec.top    = 1;
	srec.bottom = 12;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);
	drec.left   = 54;
	drec.right  = 60;
	srec.left   = dig2 * 7 + 1;
	srec.right  = dig2 * 7 + 7;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);

	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_levels1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();
#else
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexture);
#endif
// Рендеринг очков:
	dig1 = hiScore / 10;
	dig2 = hiScore % 10;
	drec.left   = 47;
	drec.right  = 53;
	drec.top    = 87;
	drec.bottom = 98;
	srec.left   = dig1 * 7 + 1;
	srec.right  = dig1 * 7 + 7;
	srec.top    = 1;
	srec.bottom = 12;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);
	drec.left   = 54;
	drec.right  = 60;
	srec.left   = dig2 * 7 + 1;
	srec.right  = dig2 * 7 + 7;
	hr = lp_DDSTexture->Blt(&drec, lp_DDSFont, &srec, DDBLT_WAIT, &dfx);

	hr = lp_D3DDevice->BeginScene();
#ifndef MODE_TEXTURED
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	if (mode_filtered)
	{
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
		mode_filtered = FALSE;
	}
#endif
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_bucks1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();
#ifndef MODE_TEXTURED
	hr = lp_D3DDevice->SetTexture(0, NULL);
#endif
	if (!isRegistered)
	{
		if (!mode_filtered)
		{
			lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
			lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
			mode_filtered = TRUE;
		}
		D3DMATRIX mat;
		SetMX(&mat);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
		hr = lp_D3DDevice->BeginScene();
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack1);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_unreg1, 6, D3DDP_WAIT);
		hr = lp_D3DDevice->SetTexture(0, NULL);
		hr = lp_D3DDevice->EndScene();
	}*/
	if (!suspended)
		//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
		hr = pContext->UpdateFrame(0);
}

// Процедура рендеринга.
void Server1::Rend(int xx, int yy)
{
	DWORD i = 0;
	int   j = 0;
	int   k = 0;
	HRESULT hr;

	// Взятие координат фокуса.
	int x;
	int y;
	if (isCFocMove)
	{
		x = int(cfoc.GetX());
		y = int(cfoc.GetY());
	}
	else
	{
		x = int(gtank.GetX());
		y = int(gtank.GetY());
	}

	// Проекция рендерирумого массива на карту.
	int xxx = xx + x / 40 + 11;
	int yyy = yy + y / 40 + 11;


	// Рендеринг динамических объектов.
	D3DMATRIX mat;
	D3DMATRIX temp;
	DWORD counter1 = 0;
	DWORD inumber  = 0;
	if (!mode_filtered)
	{
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	if (arr1[yy][xx] != 0)
		for (i = 1; i <= arr1[yy][xx]; i++)
		{
			counter1 = arr2[i][yy][xx];
			/*int frmLength;
			int frmY;
			int frmX;*/
			D3DVERTEX *vexp;
			switch (arr3[0][counter1])
			{
			case OBJECT_ETANK :
				inumber = arr3[1][counter1];

				// Рендеринг корпуса.
				SetRotMX(&mat, 0, 0, (3.14f * 11.25f * etank[inumber].GetVector() / 180));
				SetTransMX(&temp, float(etank[inumber].GetX()) / 10, float(etank[inumber].GetY()) / 10, 0);
				MultMX(&mat, &mat, &temp);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_tbody1[/*etank[inumber].GetType() - 1*/0], geomv_tbody1[/*etank[inumber].GetType() - 1*/0], D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_tbody1[/*etank[inumber].GetType() - 1*/0], geomv_tbody1[/*etank[inumber].GetType() - 1*/0], D3DDP_WAIT);
#endif

				// Рендеринг башни.
				SetRotMX(&mat, 0, 0, (3.14f * 11.25f * (etank[inumber].GetVector() + etank[inumber].GetGunVector()) / 180));
				SetTransMX(&temp, float(etank[inumber].GetX()) / 10, float(etank[inumber].GetY()) / 10, 0);
				MultMX(&mat, &mat, &temp);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_tgun1[etank[inumber].GetType() - 1], geomv_tgun1[etank[inumber].GetType() - 1], D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_tgun1[etank[inumber].GetType() - 1], geomv_tgun1[etank[inumber].GetType() - 1], D3DDP_WAIT);
#endif
				break;
			case OBJECT_GTANK :
				if (!gtank.IsHidden())
				{
					// Рендеринг корпуса.
					SetRotMX(&mat, 0, 0, (3.14f * 11.25f * gtank.GetVector() / 180));
					SetTransMX(&temp, float(gtank.GetX()) / 10, float(gtank.GetY()) / 10, 0);
					MultMX(&mat, &mat, &temp);
					hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_tbody1[/*gtank.GetType() - 1*/0], geomv_tbody1[/*gtank.GetType() - 1*/0], D3DDP_WAIT);
#else
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_tbody1[/*gtank.GetType() - 1*/0], geomv_tbody1[/*gtank.GetType() - 1*/0], D3DDP_WAIT);
#endif

					// Рендеринг башни.
					SetRotMX(&mat, 0, 0, (3.14f * 11.25f * (gtank.GetVector() + gtank.GetGunVector()) / 180));
					SetTransMX(&temp, float(gtank.GetX()) / 10, float(gtank.GetY()) / 10, 0);
					MultMX(&mat, &mat, &temp);
					hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_tgun1[gtank.GetType() - 1], geomv_tgun1[gtank.GetType() - 1], D3DDP_WAIT);
#else
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_tgun1[gtank.GetType() - 1], geomv_tgun1[gtank.GetType() - 1], D3DDP_WAIT);
#endif
				}
				break;
			case OBJECT_WEAPON :
				inumber = arr3[1][counter1];
				SetRotMX(&mat, 0, 0, (3.14f * 11.25f * wep[inumber].GetVector() / 180));
				SetTransMX(&temp, float(wep[inumber].GetX()) / 10, float(wep[inumber].GetY()) / 10, 0);
				MultMX(&mat, &mat, &temp);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_weapon1, 15, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_weapon1, 15, D3DDP_WAIT);
#endif
				break;
			case OBJECT_EBASE :
				inumber = arr3[1][counter1];
				SetTransMX(&mat, (float(ebase.GetX(inumber)) - 22) * 4, (float(ebase.GetY(inumber)) - 22) * 4, 0);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_ebase1[ebase.GetResist(inumber) - 1], 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_ebase1[ebase.GetResist(inumber) - 1], 6, D3DDP_WAIT);
#endif
				break;
			case OBJECT_GBASE :
				inumber = arr3[1][counter1];
				SetTransMX(&mat, (float(gbase.GetX()) - 22) * 4, (float(gbase.GetY()) - 22) * 4, 0);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_gbase1[gbase.GetResist() - 1], 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_gbase1[gbase.GetResist() - 1], 6, D3DDP_WAIT);
#endif
				break;
			case OBJECT_BONUS :
				inumber = arr3[1][counter1];
				SetTransMX(&mat, (float(bserver.GetX()) - 22) * 4, (float(bserver.GetY()) - 22) * 4, 0);
				SetRotMX(&temp, 0.0f, 0.0f, (3.14f * 2.0f * float(bserver.GetVector()) / 180));
				MultMX(&mat, &temp, &mat);
				if (mode_filtered)
				{
					hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
					hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
					mode_filtered = FALSE;
				}
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_bonus1[bserver.GetType() - 1], 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_bonus1[bserver.GetType() - 1], 6, D3DDP_WAIT);
#endif
				break;
			case OBJECT_EXPLODE :
				/*if (mode_filtered)
				{
					hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
					hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
					mode_filtered = FALSE;
				}*/
				inumber = arr3[1][counter1];

				vexp = (D3DVERTEX*)malloc(150 * sizeof(D3DVERTEX));
				exp[inumber].RenderExplode2(vexp, global_tick);

				SetTransMX(&mat, float(exp[inumber].GetX2()) / 10, float(exp[inumber].GetY2()) / 10, 0);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				hr = lp_D3DDevice->SetMaterial(&mtr_exp1[4]);
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, vexp, 150, D3DDP_WAIT);
				
				free(vexp);

				hr = lp_D3DDevice->SetMaterial(&mtrl);
//
				//hr = lp_D3DDevice->SetTexture(0, lp_DDSTexGameFire1);
				/*frmLength = int(exp[inumber].GetEFrame() / 4);
				if ((exp[inumber].GetType() == 4) || (exp[inumber].GetType() == 1))
				{
					if (frmLength <= 15)
					{
						hr = lp_D3DDevice->SetTexture(0, lp_DDSTexGameFire_t1);
					}
					else
					{
						hr = lp_D3DDevice->SetTexture(0, lp_DDSTexGameFire_t2);
						frmLength = frmLength - 16;
					}
					frmY = frmLength / 4;
					frmX = frmLength % 4;
					geom2_test_fire1[0][0].tu = frmX * 64.0f / 256.0f;
					geom2_test_fire1[0][1].tu = frmX * 64.0f / 256.0f;
					geom2_test_fire1[0][2].tu = (frmX * 64.0f + 63.0f) / 256.0f;
					geom2_test_fire1[0][3].tu = frmX * 64.0f / 256.0f;
					geom2_test_fire1[0][4].tu = (frmX * 64.0f + 63.0f) / 256.0f;
					geom2_test_fire1[0][5].tu = (frmX * 64.0f + 63.0f) / 256.0f;

					geom2_test_fire1[0][0].tv = (frmY * 64.0f + 63.0f) / 256.0f;
					geom2_test_fire1[0][1].tv = frmY * 64.0f / 256.0f;
					geom2_test_fire1[0][2].tv = frmY * 64.0f / 256.0f;
					geom2_test_fire1[0][3].tv = (frmY * 64.0f + 63.0f) / 256.0f;
					geom2_test_fire1[0][4].tv = frmY * 64.0f / 256.0f;
					geom2_test_fire1[0][5].tv = (frmY * 64.0f + 63.0f) / 256.0f;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[0], 6, D3DDP_WAIT);
				/*	frmY = frmLength / 8;
					frmX = frmLength % 8;
					geom2_test_fire1[0][0].tu = frmX * 64.0f / 512.0f;
					geom2_test_fire1[0][1].tu = frmX * 64.0f / 512.0f;
					geom2_test_fire1[0][2].tu = (frmX * 64.0f + 63.0f) / 512.0f;
					geom2_test_fire1[0][3].tu = frmX * 64.0f / 512.0f;
					geom2_test_fire1[0][4].tu = (frmX * 64.0f + 63.0f) / 512.0f;
					geom2_test_fire1[0][5].tu = (frmX * 64.0f + 63.0f) / 512.0f;

					geom2_test_fire1[0][0].tv = (frmY * 64.0f + 63.0f) / 512.0f;
					geom2_test_fire1[0][1].tv = frmY * 64.0f / 512.0f;
					geom2_test_fire1[0][2].tv = frmY * 64.0f / 512.0f;
					geom2_test_fire1[0][3].tv = (frmY * 64.0f + 63.0f) / 512.0f;
					geom2_test_fire1[0][4].tv = frmY * 64.0f / 512.0f;
					geom2_test_fire1[0][5].tv = (frmY * 64.0f + 63.0f) / 512.0f;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[0], 6, D3DDP_WAIT);
					*/
				/*}
				else if (exp[inumber].GetType() == 2)
				{
					hr = lp_D3DDevice->SetTexture(0, lp_DDSTexGameFire_b1);
					//frmX = frmLength;// % 8;
					frmY = frmLength / 4;
					frmX = frmLength % 4;
					geom2_test_fire1[1][0].tu = (frmX * 15.0f) / 128.0f;
					geom2_test_fire1[1][1].tu = (frmX * 15.0f) / 128.0f;
					geom2_test_fire1[1][2].tu = (frmX * 15.0f + 14.0f) / 128.0f;
					geom2_test_fire1[1][3].tu = (frmX * 15.0f) / 128.0f;
					geom2_test_fire1[1][4].tu = (frmX * 15.0f + 14.0f) / 128.0f;
					geom2_test_fire1[1][5].tu = (frmX * 15.0f + 14.0f) / 128.0f;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[1], 6, D3DDP_WAIT);
					geom2_test_fire1[1][0].z  = -4;
					geom2_test_fire1[1][1].z  = -4;
					geom2_test_fire1[1][2].z  = -4;
					geom2_test_fire1[1][3].z  = -4;
					geom2_test_fire1[1][4].z  = -4;
					geom2_test_fire1[1][5].z  = -4;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[1], 6, D3DDP_WAIT);
					geom2_test_fire1[1][0].z  = -8;
					geom2_test_fire1[1][1].z  = -8;
					geom2_test_fire1[1][2].z  = -8;
					geom2_test_fire1[1][3].z  = -8;
					geom2_test_fire1[1][4].z  = -8;
					geom2_test_fire1[1][5].z  = -8;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[1], 6, D3DDP_WAIT);
					geom2_test_fire1[1][0].z  = -12;
					geom2_test_fire1[1][1].z  = -12;
					geom2_test_fire1[1][2].z  = -12;
					geom2_test_fire1[1][3].z  = -12;
					geom2_test_fire1[1][4].z  = -12;
					geom2_test_fire1[1][5].z  = -12;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[1], 6, D3DDP_WAIT);
				}
				else if (exp[inumber].GetType() == 3)
				{
					hr = lp_D3DDevice->SetTexture(0, lp_DDSTexGameFire_b1);
					//frmX = frmLength;
					frmY = frmLength / 4;
					frmX = frmLength % 4;
					geom2_test_fire1[2][0].tu = (frmX * 15.0f) / 128.0f;
					geom2_test_fire1[2][1].tu = (frmX * 15.0f) / 128.0f;
					geom2_test_fire1[2][2].tu = (frmX * 15.0f + 14.0f) / 128.0f;
					geom2_test_fire1[2][3].tu = (frmX * 15.0f) / 128.0f;
					geom2_test_fire1[2][4].tu = (frmX * 15.0f + 14.0f) / 128.0f;
					geom2_test_fire1[2][5].tu = (frmX * 15.0f + 14.0f) / 128.0f;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[2], 6, D3DDP_WAIT);
					geom2_test_fire1[2][0].z  = -1;
					geom2_test_fire1[2][1].z  = -1;
					geom2_test_fire1[2][2].z  = -1;
					geom2_test_fire1[2][3].z  = -1;
					geom2_test_fire1[2][4].z  = -1;
					geom2_test_fire1[2][5].z  = -1;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[2], 6, D3DDP_WAIT);
					geom2_test_fire1[2][0].z  = -2;
					geom2_test_fire1[2][1].z  = -2;
					geom2_test_fire1[2][2].z  = -2;
					geom2_test_fire1[2][3].z  = -2;
					geom2_test_fire1[2][4].z  = -2;
					geom2_test_fire1[2][5].z  = -2;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[2], 6, D3DDP_WAIT);
					geom2_test_fire1[2][0].z  = -3;
					geom2_test_fire1[2][1].z  = -3;
					geom2_test_fire1[2][2].z  = -3;
					geom2_test_fire1[2][3].z  = -3;
					geom2_test_fire1[2][4].z  = -3;
					geom2_test_fire1[2][5].z  = -3;
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[2], 6, D3DDP_WAIT);
				}*/
#ifndef MODE_TEXTURED
				hr = lp_D3DDevice->SetTexture(0, /*lp_DDSTexture*/NULL);
#else
				hr = lp_D3DDevice->SetTexture(0, lp_DDSTexture);
				//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_explode1[exp[inumber].GetType() - 1], 6, D3DDP_WAIT);
#endif
				break;
			}
		}
	
	// Рендеринг объекта карты.
	DWORD content = map.GetContent(DWORD(xxx), DWORD(yyy));
	if (content != 0 && content <= 8)
	{
		if ((content == 3) && (mode_filtered))
		{
				hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
				hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
				mode_filtered = FALSE;
		}
		else if ((content != 3) && (!mode_filtered))
		{
				hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
				hr = lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
				mode_filtered = TRUE;
		}
		D3DMATRIX mat;
		SetTransMX(&mat, float((xxx - 22) * 4), float((yyy - 22) * 4), 0.0f);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_map1[content - 1], geomv_map1[content - 1], D3DDP_WAIT);
#else
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_map1[content - 1], geomv_map1[content - 1], D3DDP_WAIT);
#endif
	}

}

void Server1::Sound()
{
}

// TODO: There is a quick fix for a memory error. Need to analyze the logic and make a really correct fix.
void Server1::SanitizeArr1(int& promtx, int& promty)
{
    if (promtx >= 22)
    {
        promtx = 21;
    }
    else if (promtx < 0)
    {
        promtx = 0;
    }

    if (promty >= 22)
    {
        promty = 21;
    }
    else if (promty < 0)
    {
        promty = 0;
    }
}

// TODO: There is a quick fix for a memory error. Need to analyze the logic and make a really correct fix.
void Server1::SanitizeArr1Value(DWORD& arrValue)
{
    if (arrValue >= 5)
    {
        arrValue = 4;
    }
}

void Server1::FillArr()
{
// ЛОКАЛЬНЫЕ:

// Координаты фокуса.
int x;
int y;
if (isCFocMove)
{
	x = int(cfoc.GetX());
	y = int(cfoc.GetY());
}
else
{
	x = int(gtank.GetX());
	y = int(gtank.GetY());
}

int i = 0;
int j = 0;

// Инициализация счетчика.
DWORD counter1 = 0;

// Обнуление основного массива.
for (i = 0; i < 22; i++)
	for (j = 0; j < 22; j++)
		arr1[i][j] = 0;

// Просмотр бонуса.
if ((bserver.IsBonus()) && (bserver.IsVisible()))
{
	// Координаты рассматриваемого объекта.
	int xx = (int(bserver.GetX()) - 22) * 40;
	int yy = (int(bserver.GetY()) - 22) * 40;
	int promtx = xx / 40 - x / 40 + 11;
	int promty = yy / 40 - y / 40 + 11;

    SanitizeArr1(promtx, promty);

	// Проверка на попадание объекта в поле зрения.
	if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
	{
		arr1[promty][promtx] += 1;

        SanitizeArr1Value(arr1[promty][promtx]);

		arr2[arr1[promty][promtx]][promty][promtx] = counter1;
		arr3[0][counter1] = OBJECT_BONUS;
		arr3[1][counter1] = i;
		if (counter1 < MAX_COUNTER1)
			counter1++;
	}
}
	
// Просмотр базы геймера.
if (gbase.Is())
{
	//for (i = -1; i <= 1; i++)
	//	for (j = -1; j <= 1; j++)
		{
			// Координаты рассматриваемого объекта.
			int xx = (int(gbase.GetX()) - 22) * 40;
			int yy = (int(gbase.GetY()) - 22) * 40;
			int promtx = xx / 40 - x / 40 + 11;
			int promty = yy / 40 - y / 40 + 11;

            SanitizeArr1(promtx, promty);

			// Проверка на попадание объекта в поле зрения.
			if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
			{
				arr1[promty][promtx]++;

                SanitizeArr1Value(arr1[promty][promtx]);

				arr2[arr1[promty][promtx]][promty][promtx] = counter1;
				arr3[0][counter1] = OBJECT_GBASE;
				arr3[1][counter1] = i;
				if (counter1 < MAX_COUNTER1)
					counter1++;
			}
		}
}
	
// Просмотр баз врага.
for (i = 0; i < 10; i++) // 10 - количество проверяемых объектов
	if (ebase.Is(i))
	{
		// Координаты рассматриваемого объекта.
		int xx = (int(ebase.GetX(i)) - 22) * 40;
		int yy = (int(ebase.GetY(i)) - 22) * 40;
		int promtx = xx / 40 - x / 40 + 11;
		int promty = yy / 40 - y / 40 + 11;

        SanitizeArr1(promtx, promty);

		// Проверка на попадание объекта в поле зрения.
		if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
		{
			arr1[promty][promtx] += 1;

            SanitizeArr1Value(arr1[promty][promtx]);

			arr2[arr1[promty][promtx]][promty][promtx] = counter1;
			arr3[0][counter1] = OBJECT_EBASE;
			arr3[1][counter1] = i;
			if (counter1 < MAX_COUNTER1)
				counter1++;
		}
	}
	
// Просмотр танков противника.
for (i = 0; i < 20; i++) // 20 - количество проверяемых объектов
	if (etank[i].IsLive())
	{
		// Координаты рассматриваемого объекта.
		int xx = int(etank[i].GetX());
		int yy = int(etank[i].GetY());
		int promtx = xx / 40 - x / 40 + 11;
		int promty = yy / 40 - y / 40 + 11;

        SanitizeArr1(promtx, promty);

		// Проверка на попадание объекта в поле зрения.
		if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
		{
			arr1[promty][promtx] += 1;

            SanitizeArr1Value(arr1[promty][promtx]);

			arr2[arr1[promty][promtx]][promty][promtx] = counter1;
			arr3[0][counter1] = OBJECT_ETANK;
			arr3[1][counter1] = i;
			if (counter1 < MAX_COUNTER1)
				counter1++;
		}
	}

for (i = 0; i < 50; i++)
	if (wep[i].IsLive())
	{
		// Координаты рассматриваемого объекта.
		int xx = int(wep[i].GetX());
		int yy = int(wep[i].GetY());
		int promtx = xx / 40 - x / 40 + 11;
		int promty = yy / 40 - y / 40 + 11;

        SanitizeArr1(promtx, promty);

		// Проверка на попадание объекта в поле зрения.
		if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
		{
			arr1[promty][promtx] += 1;

            SanitizeArr1Value(arr1[promty][promtx]);

			arr2[arr1[promty][promtx]][promty][promtx] = counter1;
			arr3[0][counter1] = OBJECT_WEAPON;
			arr3[1][counter1] = i;
			if (counter1 < MAX_COUNTER1)
				counter1++;
		}
	}

// Просмотр танка игрока.
if (gtank.IsLive())
{
	// Координаты рассматриваемого объекта.
	int xx = int(gtank.GetX());
	int yy = int(gtank.GetY());
	int promtx = xx / 40 - x / 40 + 11;
	int promty = yy / 40 - y / 40 + 11;

    SanitizeArr1(promtx, promty);

	if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
	{
		arr1[promty][promtx] += 1;

        SanitizeArr1Value(arr1[promty][promtx]);

		arr2[arr1[promty][promtx]][promty][promtx] = counter1;
		arr3[0][counter1] = OBJECT_GTANK;
		arr3[1][counter1] = 0;
		if (counter1 < MAX_COUNTER1)
			counter1++;
	}
}

// Просмотр взрывов.
for (i = 0; i < 50; i++)
{
	if (exp[i].IsExplode2())
	{
		// Координаты рассматриваемого объекта.
		int xx = exp[i].GetX2();
		int yy = exp[i].GetY2();
		int promtx = xx / 40 - x / 40 + 11;
		int promty = yy / 40 - y / 40 + 11;

        SanitizeArr1(promtx, promty);

		if ((arr1[promty][promtx] < 5) && (((xx > (x - 400)) && (xx < (x + 400))) && ((yy > (y - 400)) && (yy < (y + 400)))))
		{
			arr1[promty][promtx] += 1;

            SanitizeArr1Value(arr1[promty][promtx]);

			arr2[arr1[promty][promtx]][promty][promtx] = counter1;
			arr3[0][counter1] = OBJECT_EXPLODE;
			arr3[1][counter1] = i;
			if (counter1 < MAX_COUNTER1)
				counter1++;
		}
	}
}
}

DWORD Server1::DoEscapeMenu()
{
	HRESULT hr;
	Rendering();
	if (mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
		mode_filtered = FALSE;
	}
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexture);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_exit1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->SetTexture(0, NULL);
	hr = lp_D3DDevice->EndScene();
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
	snd.SoundStopAll();
	for (;;)
	{
		UpdateMIDI();
		char buffer[256];
		lp_DIKeyboard->GetDeviceState(sizeof(buffer), (LPVOID)&buffer);
		if (KEY_ESCAPE)
		{
			if (!(KEYDOWN(buffer, DIK_ESCAPE)))
				KEY_ESCAPE = FALSE;
		}
		else if (KEYDOWN(buffer, DIK_ESCAPE))
		{
			KEY_ESCAPE = TRUE;
			ReloadTime();
			return 0;
		}
		else if (KEYDOWN(buffer, DIK_N))
		{
			KEY_N = TRUE;
			ReloadTime();
			return 0;
		}
		else if (KEYDOWN(buffer, DIK_Y))
		{
			KEY_Y = TRUE;
			return 1;
		}
	}
}

DWORD Server1::DoPause()
{
	HRESULT hr;
	Rendering();
	if (mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
		mode_filtered = FALSE;
	}
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexture);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_pause1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->SetTexture(0, NULL);
	hr = lp_D3DDevice->EndScene();
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
	snd.SoundStopAll();
	for (;;)
	{
		UpdateMIDI();
		char buffer[256];
		lp_DIKeyboard->GetDeviceState(sizeof(buffer), (LPVOID)&buffer);
		if (KEY_P)
		{
			if (!(KEYDOWN(buffer, DIK_P)))
				KEY_P = FALSE;
		}
		else if (KEY_PAUSE)
		{
			if (!(KEYDOWN(buffer, DIK_PAUSE)))
				KEY_PAUSE = FALSE;
		}
		else if (KEYDOWN(buffer, DIK_P))
		{
			KEY_P = TRUE;
			ReloadTime();
			return 0;
		}
		else if (KEYDOWN(buffer, DIK_PAUSE))
		{
			KEY_PAUSE = TRUE;
			ReloadTime();
			return 0;
		}
	}
}

BOOLEAN Server1::HelperCreateExplosion(int x, int y, DWORD typ)
{
	for (int k = 0; k < 50; k++)
	{
		if (!exp[k].IsExplode2())
		{
			exp[k].CreateExplode2(global_tick, x, y, typ);
			break;
		}
	}
	return TRUE;
}

DWORD Server1::HelperGetExplosionType(DWORD x, DWORD y)
{
	//if ((x < 0) || (x > 43) || (y < 0) || (y > 43))
	//	return 0;
	DWORD tCont = map.GetContent(x, y);
	switch (tCont)
	{
	case 4 :
		tCont = 3;
		break;
	case 5 :
	case 6 :
	case 7 :
	case 8 :
		tCont = 2;
		break;
	default :
		tCont = 0;
		break;
	}
	return tCont;
}

void Server1::IncScore(DWORD num)
{
	hiScore += num;
	if (hiScore > 99)
	{
		hiScore = hiScore - 99;
		if (isRegistered)
			gLives++;
		snd.Bonus();
	}
}

void Server1::UpdateMIDI()
{
	if (!isMIDILoading)
	{
		DMUS_NOTIFICATION_PMSG* pPmsg;
		while (S_OK == g_pPerf->GetNotificationPMsg(&pPmsg))
		{
			if (pPmsg->dwNotificationOption == DMUS_NOTIFICATION_SEGEND)
			{
				StopAndUnloadMIDIFile();
				LoadMIDIFile(namesOfMIDIs[RandomizeDigit(1, 6)]);//LoadMIDIFile(L"thmenu2.mid");
				StartMIDILoaderTimer(global_tick);
			}
			g_pPerf->FreePMsg((DMUS_PMSG*)pPmsg); 
		}
	}
	else
	{
		if (IsMIDIReady(global_tick))
			PlayMIDIFile();
	}
}

void Server1::StartMIDILoaderTimer(DWORD tick)
{
	timeOfMIDILoading     = 200;
	markOfMIDILoadingTime = tick;
	isMIDILoading         = TRUE;
}

BOOLEAN Server1::IsMIDIReady(DWORD tick)
{
	DWORD t;
	if (tick > markOfMIDILoadingTime)
		t = tick - markOfMIDILoadingTime;
	else
		t = markOfMIDILoadingTime - tick;
	markOfMIDILoadingTime = tick;
	if (timeOfMIDILoading <= t)
		timeOfMIDILoading = 0;
	else
		timeOfMIDILoading = timeOfMIDILoading - t;
	if (timeOfMIDILoading == 0)
	{
		isMIDILoading = FALSE;
		return TRUE;
	}
	else
		return FALSE;
}

void Server1::StartGameIntro()
{
	locGI  = global_tick;
	timeGI = 500;
	HRESULT hr;
	if (!mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	//hr = lp_D3DDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack1);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_getready1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
#ifndef MODE_TEXTURED
	hr = lp_D3DDevice->SetTexture(0, NULL);
#endif
}

BOOLEAN Server1::DoGameIntro()
{
	DWORD t;
	if (global_tick > locGI)
		t = global_tick - locGI;
	else
		t = locGI - global_tick;
	locGI = global_tick;
	if (timeGI <= t)
		timeGI = 0;
	else
		timeGI = timeGI - t;
	if (timeGI == 0)
		return FALSE;
	else
		return TRUE;
}

void Server1::StartCityDest()
{
	locCD  = global_tick;
	timeCD = 500;
	HRESULT hr;
	if (!mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	//hr = lp_D3DDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack1);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_citydest1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
#ifndef MODE_TEXTURED
	hr = lp_D3DDevice->SetTexture(0, NULL);
#endif
}

BOOLEAN Server1::DoCityDest()
{
	DWORD t;
	if (global_tick > locCD)
		t = global_tick - locCD;
	else
		t = locCD - global_tick;
	locCD = global_tick;
	if (timeCD <= t)
		timeCD = 0;
	else
		timeCD = timeCD - t;
	if (timeCD == 0)
		return FALSE;
	else
		return TRUE;
}

void Server1::ReloadTime()
{
	_int64 ttemp;
	QueryPerformanceCounter((LARGE_INTEGER*)&ttemp);
	lglobal_tick = ttemp;
}

void Server1::ShowError(HRESULT hr)
{
    char errText[512];
    char d3dxStr[256] = { 0 };
    D3DXGetErrorString(hr, 256, d3dxStr);
    sprintf(errText, "D3DXCreateContextEx failed!\nHRESULT: 0x%08X\n%s", hr, d3dxStr);
    MessageBoxA(win, errText, "D3DX Error", MB_OK | MB_ICONERROR);
}

BOOLEAN Server1::InitGfx(HWND win, HINSTANCE hInst)
{
	Mesh1* m = new Mesh1();
	m->ReadMesh();
	m->LoadMesh();
	m->ConvertMesh1();
	DWORD memor = m->AskMemoryLength();
	vtx = (D3DVERTEX*)malloc(memor);
	ZeroMemory(vtx, memor);
	m->ReadD3DMesh(vtx);
	delete m;

	timeReloaded    = 0;
	isMIDILoading   = FALSE;
	namesOfMIDIs[0] = L"thmenu2.mid";
	namesOfMIDIs[1] = L"thgame1.mid";
	namesOfMIDIs[2] = L"thgame2.mid";
	namesOfMIDIs[3] = L"thgame3.mid";
	namesOfMIDIs[4] = L"thgame4.mid";
	namesOfMIDIs[5] = L"thgame5.mid";
	namesOfMIDIs[6] = L"thgame6.mid";
	isRegistered    = IsRegistered();
	HRESULT hr;
	//---
	hr = DirectSoundCreate(NULL, &lp_DS, NULL);
	hr = lp_DS->SetCooperativeLevel(win, DSSCL_PRIORITY);
	snd.SoundInit();
	InitMIDI(win);
	
	DirectInputCreateEx(hInst, DIRECTINPUT_VERSION, IID_IDirectInput7, (void**)&lp_DI, NULL);
	lp_DI->CreateDeviceEx(GUID_SysKeyboard, IID_IDirectInputDevice7, (void**)&lp_DIKeyboard, NULL);
	lp_DIKeyboard->SetCooperativeLevel(win, /*DISCL_BACKGROUND|DISCL_EXCLUSIVE*/ DISCL_NONEXCLUSIVE);
	lp_DIKeyboard->SetDataFormat(&c_dfDIKeyboard);
	lp_DIKeyboard->Acquire();
	lp_DI->CreateDeviceEx(GUID_SysMouse, IID_IDirectInputDevice7, (void**)&lp_DIMouse, NULL);
	lp_DIMouse->SetCooperativeLevel(win, /*DISCL_FOREGROUND|DISCL_EXCLUSIVE*/ DISCL_NONEXCLUSIVE);
	lp_DIMouse->SetDataFormat(&c_dfDIMouse);
	lp_DIMouse->Acquire();
	//---

//****************************************************//

	
	/*
	Необходимая инициализационная работа:
		1. Инициализировать библиотеку D3DX.
		2. Создать Контекст.
		3. Взять устройство lp_D3DDevice и настроить его рендеринг.
		4. Создать текстуры из файлов.
		5. Создать и включить источник света.
		6. Создать материал.
		7. Создать и настроить основные матрицы.

	Внешние изменения:
		1. Заменить флипы нарендеренного изображения на pContext->UpdateFrame(0);
		2. Заменить очистку экрана на pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
		3. Временно отключить рендеринг дисплея.
		4. Проверить матрицу камеры на соответствие повороту-сдвигу. - (?)
	*/
	
	
	
	
	// Инициализация библиотеки D3DX:
	if ( FAILED( D3DXInitialize() ) )
	{
		//return E_FAIL;
	}



	// Создание контекста, содержащего устройства:
	if ( FAILED( hr = D3DXCreateContextEx(
		D3DX_DEFAULT,            // Наивысший возможный уровень акселерации.
		0, //D3DX_CONTEXT_FULLSCREEN, // (было 0)
		win,                     // Окно.
		NULL,                    // Фокус окна.
		D3DX_DEFAULT,            // 16-бит цвет по дефолту в фул-скрине.
		0,                       // Резервируемая глубина альфа-канала.
		D3DX_DEFAULT,            // Глубина, дефолт - максимум.
		0,                       // Стенцил.
		1,                       // Количество бэк-буферов. Можно ставить дефолт (1).
		640, // D3DX_DEFAULT,            // Ширина. Дефолт - 640.
		480, // D3DX_DEFAULT,            // Высота. Дефолт - 480.
		D3DX_DEFAULT,            // Частота.
		&pContext ) ) )          // Контекст.
	{
        ShowError(hr);
        return FALSE;
	}




	// Взятие устройства D3D:
	lp_D3DDevice = pContext->GetD3DDevice();
	if ( lp_D3DDevice == NULL )
	{
		//return E_FAIL; // Остальные по аналогии.
	}




	// Создание текстур:
	// LPDIRECTDRAWSURFACE7 lp_DDSTexture;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexMenuBack1;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp1;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp2;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp3;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp4;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexMenuNag1;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexGameSurface1;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire_t1;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire_t2;
	// LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire_b1;
	DWORD mipLevel = 1;
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,      // Устройство.
									NULL,              // Флаги.
									NULL,      // Ширина.
									NULL,      // Высота.
									NULL,   // Формат пиксела.
									NULL,              // Палитра.
									&lp_DDSTexture,    // Сурфейс.
									&mipLevel,         // Мипмап-левел.
									"texture.bmp",     // Имя файла.
									D3DX_FT_DEFAULT ); // Тип фильтрации.
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexMenuBack1,
									&mipLevel,
									"texmenuback1.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexMenuHelp1,
									&mipLevel,
									"help1.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexMenuHelp2,
									&mipLevel,
									"help2.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexMenuHelp3,
									&mipLevel,
									"help3.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexMenuHelp4,
									&mipLevel,
									"help4.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexMenuNag1,
									&mipLevel,
									"nag1.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexGameFire_t1,
									&mipLevel,
									"expl_t1.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexGameFire_t2,
									&mipLevel,
									"expl_t2.bmp",
									D3DX_FT_DEFAULT );
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,
									NULL,
									NULL,
									NULL,
									&lp_DDSTexGameFire_b1,
									&mipLevel,
									"expl_b1.bmp",
									D3DX_FT_DEFAULT );




	D3DMATRIX matProj;
	SetMX(&matProj);
	matProj._11 =   2 * 0.5f / 0.27f;
	matProj._22 =   2 * 0.5f / 0.20f;
	matProj._33 =   200 / (200 - 0.5f);
	matProj._34 =   1.00f;
	matProj._43 =  -(200 / (200 - 0.5f)) * 0.5f;
	matProj._44 =   0.00f;
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &matProj);




	hr = lp_D3DDevice->SetRenderState(D3DRENDERSTATE_AMBIENT, 0x55555555);


    ZeroMemory(mtr_exp1, sizeof(mtr_exp1));
	for (DWORD ii = 0; ii < 9; ii++)
	{
		mtr_exp1[ii].specular.r = 0.0f;
		mtr_exp1[ii].specular.g = 0.0f;
		mtr_exp1[ii].specular.b = 0.0f;
		mtr_exp1[ii].power = 0.0f;
	}
	mtr_exp1[0].ambient.r  =
	mtr_exp1[0].diffuse.r  =
	mtr_exp1[0].emissive.r = 0.0f;
	mtr_exp1[0].ambient.g  =
	mtr_exp1[0].diffuse.g  =
	mtr_exp1[0].emissive.g = 0.0f;

	mtr_exp1[1].ambient.r  =
	mtr_exp1[1].diffuse.r  =
	mtr_exp1[1].emissive.r = 0.5f;
	mtr_exp1[1].ambient.g  =
	mtr_exp1[1].diffuse.g  =
	mtr_exp1[1].emissive.g = 0.0f;

	mtr_exp1[2].ambient.r  =
	mtr_exp1[2].diffuse.r  =
	mtr_exp1[2].emissive.r = 1.0f;
	mtr_exp1[2].ambient.g  =
	mtr_exp1[2].diffuse.g  =
	mtr_exp1[2].emissive.g = 0.3f;

	mtr_exp1[3].ambient.r  =
	mtr_exp1[3].diffuse.r  =
	mtr_exp1[3].emissive.r = 2.0f;
	mtr_exp1[3].ambient.g  =
	mtr_exp1[3].diffuse.g  =
	mtr_exp1[3].emissive.g = 0.5f;

	mtr_exp1[4].ambient.r  =
	mtr_exp1[4].diffuse.r  =
	mtr_exp1[4].emissive.r = 3.0f;
	mtr_exp1[4].ambient.g  =
	mtr_exp1[4].diffuse.g  =
	mtr_exp1[4].emissive.g = 0.0f;

	mtr_exp1[5].ambient.r  =
	mtr_exp1[5].diffuse.r  =
	mtr_exp1[5].emissive.r = 3.0f;
	mtr_exp1[5].ambient.g  =
	mtr_exp1[5].diffuse.g  =
	mtr_exp1[5].emissive.g = 1.0f;

	mtr_exp1[6].ambient.r  =
	mtr_exp1[6].diffuse.r  =
	mtr_exp1[6].emissive.r = 3.0f;
	mtr_exp1[6].ambient.g  =
	mtr_exp1[6].diffuse.g  =
	mtr_exp1[6].emissive.g = 3.0f;
	mtr_exp1[8].ambient.b  =
	mtr_exp1[8].diffuse.b  =
	mtr_exp1[8].emissive.b = 2.0f;

	mtr_exp1[7].ambient.r  =
	mtr_exp1[7].diffuse.r  =
	mtr_exp1[7].emissive.r = 4.0f;
	mtr_exp1[7].ambient.g  =
	mtr_exp1[7].diffuse.g  =
	mtr_exp1[7].emissive.g = 4.0f;
	mtr_exp1[8].ambient.b  =
	mtr_exp1[8].diffuse.b  =
	mtr_exp1[8].emissive.b = 4.0f;

	mtr_exp1[8].ambient.r  =
	mtr_exp1[8].diffuse.r  =
	mtr_exp1[8].emissive.r = 5.0f;
	mtr_exp1[8].ambient.g  =
	mtr_exp1[8].diffuse.g  =
	mtr_exp1[8].emissive.g = 5.0f;
	mtr_exp1[8].ambient.b  =
	mtr_exp1[8].diffuse.b  =
	mtr_exp1[8].emissive.b = 5.0f;
			
	ZeroMemory(&mtrl, sizeof(mtrl));
	mtrl.ambient.r = 1.0f;
	mtrl.ambient.g = 1.0f;
	mtrl.ambient.b = 1.0f;
	mtrl.diffuse.r = 1.0f;
	mtrl.diffuse.g = 1.0f;
	mtrl.diffuse.b = 1.0f;
	mtrl.specular.r = 0.0f;
	mtrl.specular.g = 0.0f;
	mtrl.specular.b = 0.0f;
	mtrl.power = 0.0f;
	hr = lp_D3DDevice->SetMaterial(&mtrl);

	v_D3DLight.dltType = D3DLIGHT_DIRECTIONAL;
	v_D3DLight.dvDirection.dvX = 0.0f;
	v_D3DLight.dvDirection.dvY = 0.0f;
	v_D3DLight.dvDirection.dvZ = 1.0f;
	v_D3DLight.dcvDiffuse.r = 1.0f;
	v_D3DLight.dcvDiffuse.g = 1.0f;
	v_D3DLight.dcvDiffuse.b = 1.0f;
	v_D3DLight.dcvAmbient.r = 0.0f;
	v_D3DLight.dcvAmbient.g = 0.0f;
	v_D3DLight.dcvAmbient.b = 0.0f;
	v_D3DLight.dcvSpecular.r = 0.0f;
	v_D3DLight.dcvSpecular.g = 0.0f;
	v_D3DLight.dcvSpecular.b = 0.0f;
	hr = lp_D3DDevice->SetLight(0, &v_D3DLight);
	hr = lp_D3DDevice->LightEnable(0, TRUE);




	// Взятие бэк-буфера.
	lp_DDSBack = pContext->GetBackBuffer(0);
	if (lp_DDSBack == NULL)
		lp_DDSBack = pContext->GetBackBuffer(1);




	
	
//****************************************************//
	
	
	
	
	if (QueryPerformanceFrequency((LARGE_INTEGER*)&timeFrequency) && (timeFrequency >= 100))
	{
		isPrecisionTime = TRUE;
		QueryPerformanceCounter((LARGE_INTEGER*)&lglobal_tick);
		lcurrent_tick = 0;
		timeScale     = 100.0f / float(timeFrequency);
		global_tick   = 0;
	}
	else
		isPrecisionTime = FALSE;

	cfoc.Init();
	gtank.InitGTank();

	DWORD temp  = 0;
#ifdef MODE_EXTHIDDEN
	LPSTR fname = "data1.ctf";
#else
	LPSTR fname = "data1.txt";
#endif
	HANDLE hndl = CreateFile(fname, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	totalStages = ReadDigits(hndl, 2);
	CloseHandle(hndl);


	return TRUE;
}

void Server1::CloseProgram()
{
	HRESULT hr;




	if (lp_DDSTexture != NULL)
		hr = lp_DDSTexture->Release();
	if (lp_DDSTexMenuBack1 != NULL)
		hr = lp_DDSTexMenuBack1->Release();
	if (lp_DDSTexMenuHelp1 != NULL)
		hr = lp_DDSTexMenuHelp1->Release();
	if (lp_DDSTexMenuHelp2 != NULL)
		hr = lp_DDSTexMenuHelp2->Release();
	if (lp_DDSTexMenuHelp3 != NULL)
		hr = lp_DDSTexMenuHelp3->Release();
	if (lp_DDSTexMenuHelp4 != NULL)
		hr = lp_DDSTexMenuHelp4->Release();
	if (lp_DDSTexMenuNag1 != NULL)
		hr = lp_DDSTexMenuNag1->Release();
	if (lp_DDSTexGameFire_t1 != NULL)
		hr = lp_DDSTexGameFire_t1->Release();
	if (lp_DDSTexGameFire_t2 != NULL)
		hr = lp_DDSTexGameFire_t2->Release();
	if (lp_DDSTexGameFire_b1 != NULL)
		hr = lp_DDSTexGameFire_b1->Release();





	if (lp_D3DDevice != NULL)
		hr = lp_D3DDevice->Release();




	if (pContext != NULL)
		hr = pContext->Release();




	if (lp_DIMouse != NULL)
		hr = lp_DIMouse->Release();
	if (lp_DIKeyboard != NULL)
		hr = lp_DIKeyboard->Release();
	if (lp_DI != NULL)
		hr = lp_DI->Release();




	CloseMIDI();




	snd.SoundDestroy();




	if (lp_DS != NULL)
		hr = lp_DS->Release();



	D3DXUninitialize();
	CoUninitialize();
}

/*

ЛЕГЕНДА КНОПОК МЕНЮ:

1 - старт
2 - хелп
3 - выход

*/

BOOLEAN Server1::IsRegistered()
{
//	isRegistered = FALSE;
//DWORD temp   = 0;
//LPSTR fname  = "sdata.txt";
//HANDLE hndl  = CreateFile(fname, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
//DWORD regKey = 0;
//DWORD locI;
//if (SeekNewLine(hndl))
//{
//	//regKey = ReadDigits(hndl, 8);
//	DWORD tempResult = 0;
//	for (locI = 0; locI < 8; locI++)
//	{
//		tempResult += ReadDigits(hndl, 1);//DigitAtX(regKey, 8 - locI);
//	}
//	while (DigitsInNumber(tempResult) > 1)
//	{
//		DWORD temp2 = 0;
//		for (locI = 0; locI < DigitsInNumber(tempResult); locI++)
//			temp2 += DigitAtX(tempResult, DigitsInNumber(tempResult) - locI);
//		tempResult = temp2;
//	}
//	if (tempResult == 7)
//		isRegistered = TRUE;
//}
//CloseHandle(hndl);
    isRegistered = TRUE;

	return isRegistered;
}

BOOLEAN Server1::ShareOff()
{
	return FALSE;
}

void Server1::RenderMenu()
{
	if (!mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	HRESULT hr;
	//hr = lp_D3DDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	hr = lp_D3DDevice->BeginScene();
	if (isMenuLoad)
	{
		/*if (mode_filtered)
		{
			lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
			lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
			mode_filtered = FALSE;
		}*/
#ifdef MODE_TEXTURED
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack1);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback1, 6, D3DDP_WAIT);
		/*hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack2);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback2, 6, D3DDP_WAIT);
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack3);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback3, 6, D3DDP_WAIT);
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack4);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback4, 6, D3DDP_WAIT);*/
#else
	//	if (vtx)
		SetTransMX(&mat, 0.0f, 0.0f, 180.0f);
		D3DMATRIX mx2;
		SetRotMX(&mx2, 0.5f, 0.3f, 0.0f);
		MultMX(&mat, &mx2, &mat);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, /*&geom2_menuback1*/vtx, 240, D3DDP_WAIT);
		SetMX(&mat);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
		//else
		//	hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback1, 6, D3DDP_WAIT);
		//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback2, 6, D3DDP_WAIT);
		//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback3, 6, D3DDP_WAIT);
		//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback4, 6, D3DDP_WAIT);
#endif
		DWORD but = 0;
		if ((loadStep >= 0) && (loadStep < 10))
			but = 1;
		else if ((loadStep >= 10) && (loadStep < 20))
			but = 2;
		else if ((loadStep >= 20) && (loadStep < 30))
			but = 3;
		else if ((loadStep >= 30) && (loadStep < 40))
			but = 4;
		DWORD   inseq = 0;
		BOOLEAN butup = FALSE;
		switch (but)
		{
		case 1 :
			inseq = loadStep;
			break;
		case 2 :
			inseq = loadStep - 10;
			break;
		case 3 :
			inseq = loadStep - 20;
			break;
		case 4 :
			inseq = loadStep - 30;
			butup = TRUE;
			break;
		}
		if (!butup)
		{
			if ((but == 2) || (but == 3))
			{
				SetTransMX(&mat, 0.0f, 0.0f, 0.0f);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
#endif
			}
			else if (but == 1)
			{
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(inseq)) * 5);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
#endif
			}
			if (but == 3)
			{
				SetTransMX(&mat, 0.0f, 0.0f, 0.0f);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
			}
			else if (but == 2)
			{
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(inseq)) * 5);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
#endif
			}
			if (but == 3)
			{
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(inseq)) * 5);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
#else
				hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
#endif
			}
		}
		else
		{
			SetTransMX(&mat, 0.0f, 0.0f, 0.0f);
			hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
#else
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
#endif
			SetTransMX(&mat, 0.0f, 0.0f, (10 - float(inseq)) / 10 - 1);
			hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
#ifdef MODE_TEXTURED
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
#else
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
#endif
		}
	}
	else if (isMenuUnload)
	{
	}
	else
	{
		if (isMenuOrHelp)
		{
			/*if (mode_filtered)
			{
				lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
				lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
				mode_filtered = FALSE;
			}*/
#ifdef MODE_TEXTURED
			hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack1);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback1, 6, D3DDP_WAIT);
			/*hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack2);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback2, 6, D3DDP_WAIT);
			hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack3);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback3, 6, D3DDP_WAIT);
			hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack4);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menuback4, 6, D3DDP_WAIT);*/
#else
			SetTransMX(&mat, 2.0f, 2.0f, 170.0f);
			hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, /*&geom2_menuback1*/vtx, 240, D3DDP_WAIT);
			SetTransMX(&mat, 0.0f, 0.0f, 180.0f);
			hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
			hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, /*&geom2_menuback1*/vtx, 240, D3DDP_WAIT);
			SetMX(&mat);
			hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
			//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback2, 6, D3DDP_WAIT);
			//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback3, 6, D3DDP_WAIT);
			//hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menuback4, 6, D3DDP_WAIT);
#endif
#ifdef MODE_TEXTURED
			if (isButtonChange)
			{
				if ((menuButton != 1) && (nextButton != 1))
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
				if ((menuButton != 2) && (nextButton != 2))
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
				if ((menuButton != 3) && (nextButton != 3))
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
				SetTransMX(&mat, 0.0f, 0.0f, (float(changeStep)) / 10 - 1);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				switch (menuButton)
				{
				case 1 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
					break;
				case 2 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
					break;
				case 3 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
					break;
				}
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(changeStep)) / 10 - 1);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				switch (nextButton)
				{
				case 1 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
					break;
				case 2 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
					break;
				case 3 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
					break;
				}
			}
			else
			{
				if (menuButton != 1)
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
				if (menuButton != 2)
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
				if (menuButton != 3)
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(10)) / 10 - 1);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				switch (menuButton)
				{
				case 1 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
					break;
				case 2 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
					break;
				case 3 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
					break;
				}
			}
#else
			if (isButtonChange)
			{
				if ((menuButton != 1) && (nextButton != 1))
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
				if ((menuButton != 2) && (nextButton != 2))
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
				if ((menuButton != 3) && (nextButton != 3))
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
				SetTransMX(&mat, 0.0f, 0.0f, (float(changeStep)) / 10 - 1);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				switch (menuButton)
				{
				case 1 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
					break;
				case 2 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
					break;
				case 3 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
					break;
				}
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(changeStep)) / 10 - 1);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				switch (nextButton)
				{
				case 1 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
					break;
				case 2 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
					break;
				case 3 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
					break;
				}
			}
			else
			{
				if (menuButton != 1)
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
				if (menuButton != 2)
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
				if (menuButton != 3)
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
				SetTransMX(&mat, 0.0f, 0.0f, (10 - float(10)) / 10 - 1);
				hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
				switch (menuButton)
				{
				case 1 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut1, 6, D3DDP_WAIT);
					break;
				case 2 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut2, 6, D3DDP_WAIT);
					break;
				case 3 :
					hr = lp_D3DDevice->DrawPrimitive(D3DPT_LINELIST, D3DFVF_VERTEX, &geom2_menubut3, 6, D3DDP_WAIT);
					break;
				}
			}
#endif
		}
		else
		{
		}
	}
///////////////
	hr = lp_D3DDevice->EndScene();
	if (!isRegistered)
	{
		if (!mode_filtered)
		{
			lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
			lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
			mode_filtered = TRUE;
		}
		D3DMATRIX mat;
		SetMX(&mat);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
		hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
		hr = lp_D3DDevice->BeginScene();
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuBack1);
		hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_unreg1, 6, D3DDP_WAIT);
		hr = lp_D3DDevice->SetTexture(0, NULL);
		hr = lp_D3DDevice->EndScene();
	}
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
}

/*void Server1::InitMenu()
{
	//if ((!isRegistered) && (ShareOff()))
	//	ShowNag(2);
}*/

void Server1::ButtonUp()
{
}

void Server1::ButtonDown()
{
}

void Server1::ChangeButton()
{
}

void Server1::LoadGameMenu()
{
	isMenuOrHelp   = TRUE;
	helpPage       = 1;
	menuButton     = 1;
	isMenuLoad     = TRUE;
	isMenuUnload   = FALSE;
	loadStep       = 0;
	isButtonChange = FALSE;
	nextButton     = 1;
	changeStep     = 0;
	isExit         = FALSE;
	isHelp         = FALSE;
	isGame         = FALSE;
	pressedSpace   = FALSE;
	killedT1       = 0;
	killedT2       = 0;
	killedT3       = 0;
	killedT4       = 0;
	loadStep2      = 0;
	GetTicks();
	RenderMenu();
	while (loadStep != 40)
	{
		DWORD tt = GetTicks();
		if (tt > 0)
		{
			loadStep2 += tt;
			if (loadStep2 >= 5)
			{
				loadStep += loadStep2 / 5;
				loadStep2 = 0;
				if (loadStep > 40)
					loadStep = 40;
				RenderMenu();
			}
		}
	}
	isMenuLoad = FALSE;
}

void Server1::UnloadGameMenu()
{
	isMenuUnload = TRUE;
	loadStep     = 0;
	GetTicks();
	RenderMenu();
	while (loadStep != 40)
	{
		DWORD tt = GetTicks();
		if (tt > 0)
		{
			loadStep2 += tt;
			if (loadStep2 >= 5)
			{
				loadStep += loadStep2 / 5;
				loadStep2 = 0;
				if (loadStep > 40)
					loadStep = 40;
				RenderMenu();
			}
		}
	}
	isMenuUnload = FALSE;
	//if ((isExit) && (!isRegistered))
	//	ShowNag(1);
}

void Server1::CloseMenu()
{
}

BOOLEAN Server1::DoMenu()
{
	BOOLEAN exitMenu = FALSE;
	if (isMenuOrHelp)
	{
		if (isButtonChange)
		{
			if (changeStep == 10)
			{
				isButtonChange = FALSE;
				menuButton = nextButton;
			}
			else
			{
				DWORD tt = GetTicks();
				if (tt > 0)
				{
					loadStep2 += tt;
					if (loadStep2 >= 5)
					{
						changeStep += loadStep2 / 5;
						loadStep2 = 0;
						if (changeStep > 10)
							changeStep = 10;
					}
				}
			}
		}
		else
		{
			char buffer[256];
			lp_DIKeyboard->GetDeviceState(sizeof(buffer), (LPVOID)&buffer);;
			if ((KEYDOWN(buffer, DIK_RETURN)) || (KEYDOWN(buffer, DIK_NUMPADENTER)))
			{
				switch (menuButton)
				{
				case 1 :
					isMenuUnload = TRUE;
					loadStep     = 0;
					curStage     = 1;
					gLives       = 2;
					hiScore      = 0;
					isGame       = TRUE;
					exitMenu     = TRUE;
					break;
				case 2 :
					isMenuOrHelp = FALSE;
					DoHelpPages();
					helpPage     = 1;
					isHelp       = TRUE;
					pressedSpace = FALSE;
					return exitMenu;
					//break;
				case 3 :
					isMenuUnload = TRUE;
					loadStep     = 0;
					isExit       = TRUE;
					exitMenu     = TRUE;
					break;
				}
			}
			else if (KEYDOWN(buffer, DIK_UP))
			{
				isButtonChange = TRUE;
				if (menuButton == 1)
					nextButton = 3;
				else
					nextButton--;
				changeStep = 0;
				GetTicks();
			}
			else if (KEYDOWN(buffer, DIK_DOWN))
			{
				isButtonChange = TRUE;
				if (menuButton == 3)
					nextButton = 1;
				else
					nextButton++;
				changeStep = 0;
				GetTicks();
			}
		}
	}
	else
	{
		char buffer[256];
		lp_DIKeyboard->GetDeviceState(sizeof(buffer), (LPVOID)&buffer);
		if (pressedSpace)
		{
			if (!KEYDOWN(buffer, DIK_SPACE))
			{
				pressedSpace = FALSE;
			}
		}
		else
		{
			if (KEYDOWN(buffer, DIK_SPACE))
			{
				if (helpPage == 4)
				{
					isMenuOrHelp = TRUE;
					RenderMenu();
				}
				else
				{
					helpPage++;
					DoHelpPages();
					pressedSpace = TRUE;
				}
			}
		}
		return exitMenu;
	}
	RenderMenu();
	//if (!isRegistered)
	//	return TRUE;
	return exitMenu;
}

void Server1::ChangeStage()
{
}

void Server1::DoHelpPages()
{
	HRESULT hr;
	switch (helpPage)
	{
	case 1 :
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuHelp1);
		break;
	case 2 :
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuHelp2);
		break;
	case 3 :
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuHelp3);
		break;
	case 4 :
		hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuHelp4);
		break;
	}
	if (!mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	//hr = lp_D3DDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_nag1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
#ifndef MODE_TEXTURED
	hr = lp_D3DDevice->SetTexture(0, NULL);
#endif
}

void Server1::ShowNag(DWORD numb) // Для чего нужен параметр numb ?
{
	HRESULT hr;
	if (!mode_filtered)
	{
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
		lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
		mode_filtered = TRUE;
	}
	D3DMATRIX mat;
	SetMX(&mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &mat);
	hr = lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &mat);
	//hr = lp_D3DDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	hr = lp_D3DDevice->BeginScene();
	hr = lp_D3DDevice->SetTexture(0, lp_DDSTexMenuNag1);
	hr = lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_nag1, 6, D3DDP_WAIT);
	hr = lp_D3DDevice->EndScene();
	//hr = lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);

	BOOLEAN endNag = FALSE;
	while (!endNag)
	{
		char buffer[256];
		lp_DIKeyboard->GetDeviceState(sizeof(buffer), (LPVOID)&buffer);
		if ((KEYDOWN(buffer, DIK_SPACE)) || (KEYDOWN(buffer, DIK_ESCAPE)))
			endNag = TRUE;
	}
	CloseProgram();
}

void Server1::ExitSequence()
{
}

#define MAP_SIZE_STAGE 2221//2264

void Server1::LoadStage(DWORD numb, BOOLEAN isn)
{
	isNewLevel = FALSE;
	DWORD prestep = 4;
	/*if (numb == 1)
		prestep = 0;
	else
		prestep = 2;*/
/*

ЛЕГЕНДА ЭЛЕМЕНТОВ КАРТЫ:

1. Координаты базы игрока.
2. Наличие базы врага 1.
   ...
12. Наличие базы врага 10.
13. Координаты базы врага 1.
    ...
23. Координаты базы врага 10.
24. Тип рождаемых танков базы врага 1.
    ...
34. Тип рождаемых танков базы врага 10.
35. Задержка при рождаении танков в базе врага 1.
    ...
45. Задержка при рождаении танков в базе врага 10.
46. Маска разрешенных бонусов.
47. Массив карты.
 
*/
	new_go_fwd  = FALSE;
	new_go_rew  = FALSE;
	new_go_lft  = FALSE;
	new_go_rgt  = FALSE;
	new_gun_lft = FALSE;
	new_gun_rgt = FALSE;
	new_shot    = FALSE;
	old_go_fwd  = FALSE;
	old_go_rew  = FALSE;
	old_go_lft  = FALSE;
	old_go_rgt  = FALSE;
	old_gun_lft = FALSE;
	old_gun_rgt = FALSE;
	old_shot    = FALSE;

	GetTicks();
	DWORD temp  = 0;
#ifdef MODE_EXTHIDDEN
	LPSTR fname = "data1.ctf";
#else
	LPSTR fname = "data1.txt";
#endif
	HANDLE hndl = CreateFile(fname, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	SetFilePointer(hndl, (numb - 1) * MAP_SIZE_STAGE + prestep, NULL, FILE_BEGIN);
	/*
	ЛЕГЕНДА БАЙТОВ:
	1. X, Y базы игрока.
	2. Список наличия баз.
	3. Список координат (x, y) баз.
	4. Типы баз.
	5. Задержки баз.
	6. Маска бонусов.
	*/
	numSurfTexture = ReadDigits(hndl, 1);
	ShiftLine(hndl);
	TextureLoad2(numSurfTexture);

	gamerBaseX = ReadDigits(hndl, 2);
	ShiftLine(hndl);
	gamerBaseY = ReadDigits(hndl, 2);
	ShiftLine(hndl);
	int i = 0;
	int j = 0;
	for (i = 0; i < 10; i++)
	{
		isEBase[i] = ReadBoolAndConvert(hndl);
		ShiftLine(hndl);
	}
	for (i = 0; i < 10; i++)
	{
		EBaseX[i] = ReadDigits(hndl, 2);
		ShiftLine(hndl);
		EBaseY[i] = ReadDigits(hndl, 2);
		ShiftLine(hndl);
	}
	for (i = 0; i < 10; i++)
	{
		ETypeBase[i] = ReadDigits(hndl, 1);
		if ((!isRegistered) && (ETypeBase[i] > 2))
			ETypeBase[i] = 2;
		ShiftLine(hndl);
	}
	for (i = 0; i < 10; i++)
	{
		EDelayBase[i] = ReadDigits(hndl, 6);
		ShiftLine(hndl);
	}
	for (i = 0; i < 4; i++)
	{
		BonusMask[i] = ReadBoolAndConvert(hndl);
		ShiftLine(hndl);
	}
	for (i = 0; i < 10; i++)
	{
		ebase.InitBase(i, isEBase[i], EBaseX[i], EBaseY[i], ETypeBase[i], EDelayBase[i]);
	}
	ebase.InitTime(global_tick);
	enemyBases = TRUE;
	enemyTanks = TRUE;
	endTime    = 500;
	for (i = 43; i >= 0; i--)
	{
		for (j = 0; j < 44; j++)
			map.LoadMap(j, i, ReadDigits(hndl, 1));
		ShiftLine(hndl);
	}
	gbase.InitBase(gamerBaseX, gamerBaseY);
	gamerBase = TRUE;
	if (!isRegistered)
		BonusMask[3] = FALSE;
	bserver.InitBonServer(global_tick, BonusMask[0], BonusMask[1], BonusMask[2], BonusMask[3]);
	for (i = 0; i < 50; i++)
		exp[i].InitExplodes2(global_tick);
	CloseHandle(hndl);

	old_go_fwd  = FALSE;
	old_go_rew  = FALSE;
	old_go_lft  = FALSE;
	old_go_rgt  = FALSE;
	old_gun_lft = FALSE;
	old_gun_rgt = FALSE;
	old_shot    = FALSE;

	suspended = FALSE;
	escape    = FALSE;

	KEY_ESCAPE      = FALSE;
	KEY_RETURN      = FALSE;
	KEY_NUMPADENTER = FALSE;
	KEY_PAUSE       = FALSE;
	KEY_P           = FALSE;
	KEY_Y           = FALSE;
	KEY_N           = FALSE;

	//gtank.InitGTank();
	if (isn)
		gtank.CreateGTank(global_tick, gbase.GetX(), gbase.GetY(), 1);
	else
		gtank.CreateGTank(global_tick, gbase.GetX(), gbase.GetY(), gtank.GetType());
	for (i = 0; i < 50; i++)
		wep[i].InitWeapon();
	for (i = 0; i < 20; i++)
		etank[i].InitETank(global_tick);

	//exp[0].InitExplodes(global_tick);
	//exp[0].CreateExplode(global_tick, 0, 0, 0, 4);

	fps.Init(global_tick);
	isCFocMove = FALSE;

	LoadMIDIFile(namesOfMIDIs[RandomizeDigit(1, 6)]);
	PlayMIDIFile();

}

void Server1::TestUpdateFire1()
{
	GetTicks();
	exp[0].UpdateExplode(global_tick);
	if ((exp[0].GetEFrame() >= 120) || (!exp[0].IsExplode2()))
		exp[0].CreateExplode(global_tick, 0, 0, 0, 4);
}

void Server1::TestVisualiseFire1()
{
	HRESULT hr;
	lp_D3DDevice->SetTexture(0, lp_DDSTexGameFire1);
	int frmLength = int(exp[0].GetEFrame() / 4);
	int frmY = frmLength / 8;
	int frmX = frmLength % 8;
	geom2_test_fire1[0][0].tu = frmX * 64.0f / 512.0f;// + 0.001953125f;
	geom2_test_fire1[0][1].tu = frmX * 64.0f / 512.0f;// + 0.001953125f;
	geom2_test_fire1[0][2].tu = (frmX * 64.0f + 63.0f) / 512.0f;
	geom2_test_fire1[0][3].tu = frmX * 64.0f / 512.0f;// + 0.001953125f;
	geom2_test_fire1[0][4].tu = (frmX * 64.0f + 63.0f) / 512.0f;
	geom2_test_fire1[0][5].tu = (frmX * 64.0f + 63.0f) / 512.0f;

	geom2_test_fire1[0][0].tv = (frmY * 64.0f + 63.0f) / 512.0f;
	geom2_test_fire1[0][1].tv = frmY * 64.0f / 512.0f;
	geom2_test_fire1[0][2].tv = frmY * 64.0f / 512.0f;
	geom2_test_fire1[0][3].tv = (frmY * 64.0f + 63.0f) / 512.0f;
	geom2_test_fire1[0][4].tv = frmY * 64.0f / 512.0f;
	geom2_test_fire1[0][5].tv = (frmY * 64.0f + 63.0f) / 512.0f;

	/*geom2_test_fire1[0][0].tv = frmY * 64.0f / 512.0f;// + 0.001953125f;
	geom2_test_fire1[0][1].tv = frmY * 64.0f / 512.0f;// + 0.001953125f;
	geom2_test_fire1[0][2].tv = (frmY * 64.0f + 63.0f) / 512.0f;
	geom2_test_fire1[0][3].tv = frmY * 64.0f / 512.0f;// + 0.001953125f;
	geom2_test_fire1[0][4].tv = (frmY * 64.0f + 63.0f) / 512.0f;
	geom2_test_fire1[0][5].tv = (frmY * 64.0f + 63.0f) / 512.0f;*/
	D3DMATRIX matView;
	SetRotMX(&matView, 0.384f, 0.0f, 0.0f);
	D3DMATRIX matTemp1;
	SetTransMX(&matTemp1, 0.0f, 60.0f, 150.0f);
	MultMX(&matView, &matTemp1, &matView);
	lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &matView);
	SetMX(&matTemp1);
	lp_D3DDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &matTemp1);
	//lp_D3DDevice->Clear(0, NULL, D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER, 0x00000000, 1, 0);
	hr = pContext->Clear( D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER );
	lp_D3DDevice->BeginScene();
	lp_D3DDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
	lp_D3DDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTFN_POINT);
	lp_D3DDevice->DrawPrimitive(D3DPT_TRIANGLELIST, D3DFVF_VERTEX, &geom2_test_fire1[0], 6, D3DDP_WAIT);
	lp_D3DDevice->EndScene();
	//lp_DDSPrimary->Flip(NULL, DDFLIP_WAIT);
	hr = pContext->UpdateFrame(0);
}

void Server1::UpdateMapQ()
{
	BOOLEAN addCrash = FALSE;
	BOOLEAN isCrashX = FALSE;
	DWORD   tCont    = 1;
	int x, y, ax, ay, wx, wy, tx, ty;

	for (int i = 0; i < 50; i++)
	{
		if (wep[i].IsLive())
		{
			wx = int(wep[i].GetX());
			wy = int(wep[i].GetY());
			if (wx <= 0)
				x = (wx - 20) / 40 + 22;
			else if (wx > 0)
				x = (wx + 20) / 40 + 22;
			if (wy <= 0)
				y = (wy - 20) / 40 + 22;
			else if (wy > 0)
				y = (wy + 20) / 40 + 22;
			if ((x < 0) || (x > 43) || (y < 0) || (y > 43))
				break;
			tx = (x - 22) * 40;
			ty = (y - 22) * 40;
			tCont = HelperGetExplosionType(x, y);
			if (map.CrashContent(x, y, wep[i].GetType()))
			{
				wep[i].DeathWeapon();
				snd.WeaponCrash();
				addCrash = TRUE;
				if (map.GetContent(x, y) == 0)
				{
					snd.BuildingExplode();
					HelperCreateExplosion(tx, ty, tCont);
				}
			}
			if (addCrash)
			{
				DWORD tVec = wep[i].GetVector();
				if ((tVec == 0) || (tVec == 16))
					isCrashX = TRUE;
				else
					isCrashX = FALSE;
				if (isCrashX)
				{
					if ((tx > wx) && (x != 0))
					{
						ax = x - 1;
						ay = y;
					}
					else if ((tx <= wx) && (x != 43))
					{
						ax = x + 1;
						ay = y;
					}
					else
						addCrash = FALSE;
				}
				else
				{
					if ((ty > wy) && (y != 0))
					{
						ax = x;
						ay = y - 1;
					}
					else if ((ty <= wy) && (y != 43))
					{
						ax = x;
						ay = y + 1;
					}
					else
						addCrash = FALSE;
				}
				if (addCrash)
				{
					tCont = HelperGetExplosionType(ax, ay);
					if (map.CrashContent(ax, ay, wep[i].GetType()))
					{
						if (map.GetContent(ax, ay) == 0)
							HelperCreateExplosion((ax - 22) * 40, (ay - 22) * 40, tCont);
					}
				}
			}
		}
	}


/*	int x, y, xx, yy, xxx, yyy;
	for (int i = 0; i < 50; i++)
		if (wep[i].IsLive())
		{
			xx = int(wep[i].GetX());
			if (xx <= 0)
				x = (xx - 20) / 40 + 22;
			else if (xx > 0)
				x = (xx + 20) / 40 + 22;
			yy = int(wep[i].GetY());
			if (yy <= 0)
				y = (yy - 20) / 40 + 22;
			else if (yy > 0)
				y = (yy + 20) / 40 + 22;
			if ((x < 0) || (x > 87) || (y < 0) || (y > 87))
				break;
			DWORD tCont = map.GetContent(x, y);
			switch (tCont)
			{
			case 4 :
				tCont = 3;
				break;
			case 5 :
			case 6 :
			case 7 :
			case 8 :
				tCont = 2;
				break;
			default :
				tCont = 0;
				break;
			}
			if (map.CrashContent(x, y, wep[i].GetType()))
			{
				if (map.GetContent(x, y) == 0)
				{
					for (int k = 0; k < 50; k++)
					{
						if (!exp[k].IsExplode())
						{
							exp[k].CreateExplode(global_tick, (x - 22) * 40, (y - 22) * 40, 0, tCont);
							break;
						}
					}
				}
				DWORD vv = wep[i].GetVector();
				if ((vv == 0) || (vv == 16))
				{
					if (xx <= 0)
						xxx = (x - 22) * 40 + 20;
					else if (xx > 0)
						xxx = (x - 22) * 40 - 20;
					BOOLEAN addCr = FALSE;
					if ((xxx > xx) && (x != 87))
					{
						x++;
						tCont = map.GetContent(x, y);
						switch (tCont)
						{
						case 4 :
							tCont = 3;
							break;
						case 5 :
						case 6 :
						case 7 :
						case 8 :
							tCont = 2;
							break;
						default :
							tCont = 0;
							break;
						}
						if (map.CrashContent(x, y, wep[i].GetType()))// && (map.GetContent == 0))
							for (int k = 0; k < 50; k++)
							{
								if (!exp[k].IsExplode())
								{
									exp[k].CreateExplode(global_tick, (x - 22) * 40, (y - 22) * 40, 0, tCont);
									break;
								}
							}
					}
					else if (x != 0)
					{
						x--;
						if (map.GetContent(x, y) != 0)
						{
							map.CrashContent(x, y, wep[i].GetType());
							addCr = TRUE;
						}
					}
					if ((addCr) && (map.GetContent(x, y) == 0))
					{
						for (int k = 0; k < 50; k++)
						{
							if (!exp[k].IsExplode())
							{
								exp[k].CreateExplode(global_tick, (x - 22) * 40, (y - 22) * 40, 0, tCont);
								break;
							}
						}
					}
				}
				else
				{
				}
				wep[i].DeathWeapon();
				if (map.GetContent(x, y) == 0)
				{
					for (int k = 0; k < 50; k++)
					{
						if (!exp[k].IsExplode())
						{
							exp[k].CreateExplode(global_tick, (x - 22) * 40, (y - 22) * 40, 0, tCont);
							break;
						}
					}
				}
			}
		}*/
}

void Server1::SetMX(D3DMATRIX *mat)
{
	mat->_11 = mat->_22 = mat->_33 = mat->_44 = 1.0f;
	mat->_12 = mat->_13 = mat->_14 = mat->_41 = 0.0f;
	mat->_21 = mat->_23 = mat->_24 = mat->_42 = 0.0f;
	mat->_31 = mat->_32 = mat->_34 = mat->_43 = 0.0f;
}

void Server1::MultMX(D3DMATRIX *result, D3DMATRIX *first, D3DMATRIX *second)
{
	D3DMATRIX temp;
	SetMX(&temp);

	temp._11 = first->_11 * second->_11 + first->_12 * second->_21 + first->_13 * second->_31 + first->_14 * second->_41;
	temp._12 = first->_11 * second->_12 + first->_12 * second->_22 + first->_13 * second->_32 + first->_14 * second->_42;
	temp._13 = first->_11 * second->_13 + first->_12 * second->_23 + first->_13 * second->_33 + first->_14 * second->_43;
	temp._14 = first->_11 * second->_14 + first->_12 * second->_24 + first->_13 * second->_34 + first->_14 * second->_44;

	temp._21 = first->_21 * second->_11 + first->_22 * second->_21 + first->_23 * second->_31 + first->_24 * second->_41;
	temp._22 = first->_21 * second->_12 + first->_22 * second->_22 + first->_23 * second->_32 + first->_24 * second->_42;
	temp._23 = first->_21 * second->_13 + first->_22 * second->_23 + first->_23 * second->_33 + first->_24 * second->_43;
	temp._24 = first->_21 * second->_14 + first->_22 * second->_24 + first->_23 * second->_34 + first->_24 * second->_44;

	temp._31 = first->_31 * second->_11 + first->_32 * second->_21 + first->_33 * second->_31 + first->_34 * second->_41;
	temp._32 = first->_31 * second->_12 + first->_32 * second->_22 + first->_33 * second->_32 + first->_34 * second->_42;
	temp._33 = first->_31 * second->_13 + first->_32 * second->_23 + first->_33 * second->_33 + first->_34 * second->_43;
	temp._34 = first->_31 * second->_14 + first->_32 * second->_24 + first->_33 * second->_34 + first->_34 * second->_44;

	temp._41 = first->_41 * second->_11 + first->_42 * second->_21 + first->_43 * second->_31 + first->_44 * second->_41;
	temp._42 = first->_41 * second->_12 + first->_42 * second->_22 + first->_43 * second->_32 + first->_44 * second->_42;
	temp._43 = first->_41 * second->_13 + first->_42 * second->_23 + first->_43 * second->_33 + first->_44 * second->_43;
	temp._44 = first->_41 * second->_14 + first->_42 * second->_24 + first->_43 * second->_34 + first->_44 * second->_44;

	result->_11 = temp._11;
	result->_12 = temp._12;
	result->_13 = temp._13;
	result->_14 = temp._14;

	result->_21 = temp._21;
	result->_22 = temp._22;
	result->_23 = temp._23;
	result->_24 = temp._24;

	result->_31 = temp._31;
	result->_32 = temp._32;
	result->_33 = temp._33;
	result->_34 = temp._34;

	result->_41 = temp._41;
	result->_42 = temp._42;
	result->_43 = temp._43;
	result->_44 = temp._44;
}

void Server1::SetTransMX(D3DMATRIX *mat, D3DVALUE x, D3DVALUE y, D3DVALUE z)
{
	SetMX(mat);
	mat->_41 = x;
	mat->_42 = y;
	mat->_43 = z;
}

void Server1::SetRotMX(D3DMATRIX *mat, D3DVALUE x, D3DVALUE y, D3DVALUE z)
{
	BOOLEAN isMult = FALSE;
	SetMX(mat);
	if (0.0f != x)
	{
		isMult = TRUE;
		mat->_22 =  (float)cos(x);
		mat->_23 =  (float)sin(x);
		mat->_32 = -(float)sin(x);
		mat->_33 =  (float)cos(x);
	};
	if (0.0f != y)
	{
		if (isMult)
		{
			D3DMATRIX temp;
			SetMX(&temp);
			temp._11 =  (float)cos(y);
			temp._13 = -(float)sin(y);
			temp._31 =  (float)sin(y);
			temp._33 =  (float)cos(y);
			MultMX(mat, mat, &temp);
		}
		else
		{
			mat->_11 =  (float)cos(y);
			mat->_13 = -(float)sin(y);
			mat->_31 =  (float)sin(y);
			mat->_33 =  (float)cos(y);
		};
		isMult = TRUE;
	};
	if (0.0f != z)
	{
		if (isMult)
		{
			D3DMATRIX temp;
			SetMX(&temp);
			temp._11 =  (float)cos(z);
			temp._12 =  (float)sin(z);
			temp._21 = -(float)sin(z);
			temp._22 =  (float)cos(z);
			MultMX(mat, mat, &temp);
		}
		else
		{
			mat->_11 =  (float)cos(z);
			mat->_12 =  (float)sin(z);
			mat->_21 = -(float)sin(z);
			mat->_22 =  (float)cos(z);
		};
	};
}

