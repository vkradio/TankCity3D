#ifndef __MAP1_H__
#define __MAP1_H__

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

class Map1
{
private:
	BOOLEAN destroyed;
	DWORD   des_item;
	float   des_x;
	float   des_y;
	DWORD   map[44][44];

	void    WriteDestroyed(DWORD x, DWORD y, DWORD build_type);
protected:
public:
	DWORD   GetContent(DWORD x, DWORD y);
	void    InitMap(DWORD stage);
	void    LoadMap(DWORD x, DWORD y, DWORD cont);
	BOOLEAN CrashContent(DWORD x, DWORD y, DWORD typ);
};

#endif



