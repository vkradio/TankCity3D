#ifndef __GAMERBASE1_H__
#define __GAMERBASE1_H__

class GamerBase1
{
public:
	BOOLEAN is;
	DWORD   x;
	DWORD   y;
	DWORD   resist;

	void    InitBase(DWORD xx, DWORD yy);
	BOOLEAN CrashBase(DWORD cr_type);
	DWORD   GetX();
	DWORD   GetY();
	DWORD   GetResist();
	BOOLEAN Is();
};

#endif




