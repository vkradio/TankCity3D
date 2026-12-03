#ifndef __WEAPON1_H__
#define __WEAPON1_H__

class Weapon1
{
private:
	BOOLEAN live;
	int     x;
	int     y;
	float   fx;
	float   fy;
	DWORD   vector;
	DWORD   type;
	DWORD   speed;
	DWORD   team;
	DWORD   way;
protected:
public:
	void    InitWeapon();
	void    CreateWeapon(float xx, float yy, DWORD vec, DWORD typ, DWORD spd, DWORD tim);
	float   GetX();
	float   GetY();
	DWORD   GetVector();
	float   GetSpeed();
	DWORD   GetType();
	DWORD   GetTeam();
	BOOLEAN IsLive();
	void    DeathWeapon();
	void    Move(float xx, float yy);
};

#endif



