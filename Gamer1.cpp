#include "pch.h"
#include "Gamer1.h"

void Gamer1::InitGamer(DWORD lifs)
{
	lifes = lifs;
}

BOOLEAN Gamer1::IsLive()
{
	if (lifes != 0)
	{
		lifes--;
		return TRUE;
	}
	else
		return FALSE;
}

