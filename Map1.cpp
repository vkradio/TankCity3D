#include "pch.h"
#include "Map1.h"

/*

ЛЕГЕНДА:

0  - пусто

1  - сталь

2  - вода

3  - дерево 1
4  - бетон

5  - дом - 3
6  - дом - 2
7  - дом - 1
8  - дом - -

*/

void Map1::InitMap(DWORD stage)
{
	int i, j;
	for (i = 0; i < 44; i++)
		for (j = 0; j < 44; j++)
			map[j][i] = 0;
	map[21][21] = 11;
	map[22][22] = 11;
	map[21][19] = 11;
	map[23][19] = 2;
	map[23][23] = 1;
	for (i = 10; i <= 34; i++)
	{
		map[10][i] = 1;
		map[34][i] = 1;
		map[i][10] = 1;
		map[i][34] = 1;

		//map[i][14] = 1;
	}
	map[22][14] = 2;
	map[21][14] = 3;
	map[20][14] = 3;
}

DWORD Map1::GetContent(DWORD x, DWORD y)
{
	if ((x < 0) || (x > 43) || (y < 0) || (y > 43))
		return 0;
	return map[y][x];
}

BOOLEAN Map1::CrashContent(DWORD x, DWORD y, DWORD typ)
{
	if ((x < 0) || (x > 43) || (y < 0) || (y > 43))
		return TRUE;
	BOOLEAN temp = FALSE;
	switch (map[y][x])
	{
	case 0 :
		break;
	case 1 :
		temp = TRUE;
		break;
	case 2 :
		break;
	case 3 :
		break;
	case 4 :
		if (typ == 2)
		{
			map[y][x] = 0;
			//WriteDestroyed(x, y, 7);
		}
		temp = TRUE;
		break;
	case 5 :
	case 6 :
	case 7 :
	case 8 :
		if (typ == 2)
		{
			map[y][x] = 0;
			WriteDestroyed(x, y, 11);
		}
		else
		{
			map[y][x] = map[y][x] - 1;
			if (map[y][x] == 4)
			{
				map[y][x] = 0;
				//WriteDestroyed(x, y, 11);
			}
		}
		temp = TRUE;
		break;
	}
	return temp;
}

void Map1::WriteDestroyed(DWORD x, DWORD y, DWORD build_type)
{
	destroyed = TRUE;
	des_item = build_type;
	des_x = (float(x) - 22) * 40;
	des_y = (float(y) - 22) * 40;
}

void Map1::LoadMap(DWORD x, DWORD y, DWORD cont)
{
	map[y][x] = cont;
}
