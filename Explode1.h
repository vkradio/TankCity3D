#ifndef __EXPLODE1_H__
#define __EXPLODE1_H__

/*
ЛЕГЕНДА ТИПОВ ВЗРЫВОВ:
1. База.
2. Дом.
3. Бетон.
4. Танк.
*/

class Explode1
{
private:
	int     x;
	int     y;
	DWORD   vector1;
	DWORD   eType;
	DWORD   eFrame;
	DWORD   lTime;
	BOOLEAN is;

	int     x2;
	int     y2;
	BOOLEAN is2;
	BOOLEAN isExplode2;
	DWORD   locTime2;
	float   deltaTime2;
	float   pX[50];       // X
	float   pY[50];       // Y
	float   pZ[50];       // Z
	DWORD   pVec[50];     // Направление по оси Z
	BOOLEAN pIs[50];      // Жив?
	float   pM[50];       // масса, m
	float   pT[50];       // температура, T
	float   pVvert[50];   // Вертикальная скорость, vверт
	float   pVhoriz[50];  // Горизонтальная скорость, vгориз
	D3DVERTEX verts[150]; // Партиклы, 50 шт. по 3 вертекса
	D3DVERTEX trail[20][150]; // Хвост
protected:
public:
	void    InitExplodes(DWORD tick);
	void    CreateExplode(DWORD tick, int xx, int yy, DWORD vec, DWORD typ);
	BOOLEAN IsExplode();
	void    UpdateExplode(DWORD tick);
	int     GetX();
	int     GetY();
	DWORD   GetEFrame();
	DWORD   GetType();

	int     GetX2();
	int     GetY2();
	void    InitExplodes2(DWORD tick);
	void    CreateExplode2(DWORD tick, int xx, int yy, DWORD typ);
	BOOLEAN IsExplode2();
	void    RenderExplode2(D3DVERTEX *vtx, DWORD tick);
	void    RenderTrail2(D3DVERTEX *vtx, DWORD layer);
	float   CalcDeltaH2(DWORD i);
	float   CalcDeltaS2(DWORD i);
	float   CalcDeltaT2(DWORD i);
};

#endif

