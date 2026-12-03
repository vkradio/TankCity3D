#ifndef __ENEMYBASE1_H__
#define __ENEMYBASE1_H__

class EnemyBase1
{
public:
	BOOLEAN is[10];
	DWORD   x[10];
	DWORD   y[10];
	DWORD   resist[10];
	DWORD   tType[10];
	DWORD   lTime[10];
	DWORD   lTime2[10];
	DWORD   locTime;

	void    ReloadTime(DWORD tick);
	void    InitTime(DWORD tick);
	void    InitBase(DWORD numb, BOOLEAN iss, DWORD xx, DWORD yy, DWORD ttype, DWORD delay);
	void    InitEmptys();
	BOOLEAN CrashBase(DWORD numb, DWORD cr_type);
	DWORD   GetX(DWORD numb);
	DWORD   GetY(DWORD numb);
	DWORD   GetResist(DWORD numb);
	BOOLEAN IsLive(DWORD numb);
	BOOLEAN CreateTank(DWORD numb);
	void    RefreshTime(DWORD tick);
	BOOLEAN Is(DWORD numb);
	DWORD   EGetType(DWORD numb);
};

#endif



