#ifndef __BONSERVER1_H__
#define __BONSERVER1_H__

/*
ЛЕГЕНДА БОНУСОВ:
1. Звезда.
2. Граната.
3. Часы.
4. Этап.
*/

#define BONUS_NONE            1
#define BONUS_NORMAL          2
#define BONUS_BLINK_VISIBLE   3
#define BONUS_BLINK_INVISIBLE 4

class BonServer1
{
private:
	DWORD   bState;
	BOOLEAN mask[4];
	DWORD   curBonus;
	DWORD   lTime;
	int     eTime;
	DWORD   tacts;
	DWORD   x;
	DWORD   y;
	DWORD   vector;
	BOOLEAN bonusCreated;
protected:
public:
	void    ReloadTime(DWORD tick);
	void    GenerateBonus();
	void    InitBonServer(DWORD tick, BOOLEAN m1, BOOLEAN m2, BOOLEAN m3, BOOLEAN m4);
	BOOLEAN IsBonus();
	BOOLEAN IsVisible();
	BOOLEAN IsBonusCreated();
	void    CorrectXY(DWORD xx, DWORD yy);
	DWORD   GetX();
	DWORD   GetY();
	DWORD   GetVector();
	DWORD   GetType();
	void    GetBonus(DWORD tick);
	void    UpdateBonus(DWORD tick);
	void    RecreateBonus();
};

#endif


