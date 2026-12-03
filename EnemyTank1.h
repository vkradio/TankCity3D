#ifndef __ENEMYTANK1_H__
#define __ENEMYTANK1_H__

class EnemyTank1
{
private:
	int     x;
	int     y;
	float   fx;
	float   fy;
	DWORD   vec;
	DWORD   vec_gun;
	DWORD   tank_type;
	BOOLEAN live;
	DWORD   last_shot;
	DWORD   cur_tim;

	float   need_x;
	float   need_y;
	DWORD   need_vector;
	BOOLEAN need_shot;
	BOOLEAN move_free;
	DWORD   move_tactic;
	float   move_need_way;
	float   move_went_way;
	DWORD   move_need_vector;
	BOOLEAN gun_free;
	DWORD   gun_tactic;
	DWORD   gun_need_vector;
	DWORD   shots_need;
	DWORD   shots_made;
	DWORD   freezTime;
	DWORD   locTime;
	BOOLEAN frozen;
protected:
public:
	void    ReloadTime(DWORD tick);
	void    Shooted();
	void    CalcXY(BOOLEAN fwd);
	BOOLEAN IsGamer(float x, float y);
	BOOLEAN IsBase();
	void    GenerateMoveSequence(float x, float y, BOOLEAN is_err);
	void    GenerateGunSequence(float x, float y);
	void    ExecuteMoveSequence();
	void    ExecuteGunSequence();
	void    DoMoveTactic(float x, float y, BOOLEAN is_err, float *nd_x, float *nd_y, DWORD *nd_vector);
	void    DoGunTactic(float x, float y, BOOLEAN *nd_shot);

	void    InitETank(DWORD tick);
	void    Crash(DWORD typ);
	void    CreateETank(DWORD typ, float xx, float yy, DWORD vector, DWORD start_time);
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
	BOOLEAN IncType();

	void    Freez(DWORD tick);
	BOOLEAN IsFrozen(DWORD tick);
};

#endif

