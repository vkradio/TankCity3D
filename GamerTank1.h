#ifndef __GAMERTANK1_H__
#define __GAMERTANK1_H__

class GamerTank1
{
public:
	int     x;
	int     y;
	float   fx;
	float   fy;
	DWORD   vec;
	DWORD   vec_gun;
	DWORD   tank_type;
	BOOLEAN live;
	DWORD   last_shot;
	DWORD   freezTime;
	DWORD   freezSwitch;
	BOOLEAN hidden;
	DWORD   locTime;
	BOOLEAN frozen;

	void    InitGTank();
	void    Crash(DWORD typ);
	void    CreateGTank(DWORD start_time, DWORD xx, DWORD yy, DWORD typ);
	float   GetX();
	float   GetY();
	DWORD   GetVector();
	DWORD   GetGunVector();
	DWORD   GetType();
	BOOLEAN IsLive();
	void    Move(float xx, float yy, DWORD vec);
	void    MoveGun(DWORD vector);
	BOOLEAN Shot(DWORD newtime);
	DWORD   ShotType();
	DWORD   ShotSpeed();

	void    Freez(DWORD tick);
	BOOLEAN IsFrozen(DWORD tick);
	BOOLEAN IsHidden();
	BOOLEAN IncType();
};

#endif



