#include "pch.h"
#include "Explode1.h"
#include "Helpers1.h"

DWORD Explode1::GetType()
{
	return eType;
}

void Explode1::InitExplodes(DWORD tick)
{
	x       = 0;
	y       = 0;
	vector1 = 0;
	eType   = 0;
	eFrame  = 0;
	lTime   = tick;
	is      = FALSE;
}

void Explode1::CreateExplode(DWORD tick, int xx, int yy, DWORD vec, DWORD typ)
{
	x       = xx;
	y       = yy;
	vector1 = vec;
	eType   = typ;
	eFrame  = 0;
	lTime   = tick;
	is      = TRUE;
}

BOOLEAN Explode1::IsExplode()
{
	return is;
}

void Explode1::UpdateExplode(DWORD tick)
{
	if (is)
	{
		DWORD t;
		if (tick > lTime)
			t = tick - lTime;
		else
			t = lTime - tick;
		lTime = tick;
		eFrame = eFrame + t;
		if (eFrame >= 121)
		{
			eFrame = 0;
			is     = FALSE;
		}
	}
}

int Explode1::GetX()
{
	return x;
}

int Explode1::GetY()
{
	return y;
}

DWORD Explode1::GetEFrame()
{
	return eFrame;
}

//********************************************************//

void Explode1::InitExplodes2(DWORD tick)
{
	x2       = 0;
	y2       = 0;
	is2      = FALSE;
	isExplode2 = FALSE;
	locTime2 = 0;
	ZeroMemory(pX,      50 * sizeof(float));
	ZeroMemory(pY,      50 * sizeof(float));
	ZeroMemory(pZ,      50 * sizeof(float));
	ZeroMemory(pVec,    50 * sizeof(DWORD));
	ZeroMemory(pIs,     50 * sizeof(DWORD));
	ZeroMemory(pM,      50 * sizeof(float));
	ZeroMemory(pT,      50 * sizeof(float));
	ZeroMemory(pVvert,  50 * sizeof(float));
	ZeroMemory(pVhoriz, 50 * sizeof(float));
	ZeroMemory(verts,  150 * sizeof(D3DVERTEX));
	ZeroMemory(trail,  150 * 20 * sizeof(D3DVERTEX));
	for (DWORD i = 0; i < 50; i++)
	{
		verts[i * 3].x = 0.0f;
		verts[i * 3].y = 0.5f;
		verts[i * 3].z = 0.0f;
		verts[i * 3].nx =  0.0f;
		verts[i * 3].ny =  0.0f;
		verts[i * 3].nz = -1.0f;

		verts[i * 3 + 1].x =  0.5f;
		verts[i * 3 + 1].y = -0.5f;
		verts[i * 3 + 1].z =  0.0f;
		verts[i * 3 + 1].nx =  0.0f;
		verts[i * 3 + 1].nx =  0.0f;
		verts[i * 3 + 1].nx = -1.0f;

		verts[i * 3 + 2].x = -0.5f;
		verts[i * 3 + 2].y = -0.5f;
		verts[i * 3 + 2].z =  0.0f;
		verts[i * 3 + 2].nx =  0.0f;
		verts[i * 3 + 2].nx =  0.0f;
		verts[i * 3 + 2].nx = -1.0f;
	}
}

void Explode1::CreateExplode2(DWORD tick, int xx, int yy, DWORD typ)
{
	DWORD i, j;

	is2      = TRUE;
	isExplode2 = TRUE;
	x2       = xx;
	y2       = yy;
	locTime2 = tick;

	for (i = 0; i < 50; i++)
	{
		verts[i * 3].x = 0.0f;
		verts[i * 3].y = 0.5f;
		verts[i * 3].z = 0.0f;
		verts[i * 3].nx =  0.0f;
		verts[i * 3].ny =  0.0f;
		verts[i * 3].nz = -1.0f;

		verts[i * 3 + 1].x =  0.5f;
		verts[i * 3 + 1].y = -0.5f;
		verts[i * 3 + 1].z =  0.0f;
		verts[i * 3 + 1].nx =  0.0f;
		verts[i * 3 + 1].ny =  0.0f;
		verts[i * 3 + 1].nz = -1.0f;

		verts[i * 3 + 2].x = -0.5f;
		verts[i * 3 + 2].y = -0.5f;
		verts[i * 3 + 2].z =  0.0f;
		verts[i * 3 + 2].nx =  0.0f;
		verts[i * 3 + 2].ny =  0.0f;
		verts[i * 3 + 2].nz = -1.0f;
	}
	/*for (i = 0; i < 20; i++)
		for (j = 0; j < 150; j++)
		{
			trail[i][j].x = 0.0f;
			trail[i][j].y = 0.0f;
			trail[i][j].z = 0.0f;
			trail[i][j].nx = 0.0f;
			trail[i][j].ny = 0.0f;
			trail[i][j].nz = 0.0f;
		}*/
	for (i = 0; i < 50; i++)
	{
		pX[i]      = float(RandomizeDigit(0, 400)) / 100.0f - 2.0f;
		pY[i]      = float(RandomizeDigit(0, 400)) / 100.0f - 2.0f;
		pZ[i]      = float(RandomizeDigit(50, 300)) / 100.0f;
		pVec[i]    = RandomizeDigit(0, 359);
		pIs[i]     = TRUE;
		pM[i]      = float(RandomizeDigit(100, 1000));
		float tM = pM[i] / 500.0f;
		verts[i * 3].y *= tM;
		verts[i * 3 + 1].x *= tM;
		verts[i * 3 + 1].y *= tM;
		verts[i * 3 + 2].x *= tM;
		verts[i * 3 + 2].y *= tM;
		tM = (900.0f - (pM[i] - 100.0f)) / 3.0f;
		pT[i]      = float(RandomizeDigit(100, DWORD(tM) + 100));//400));
		tM = (900.0f - (pM[i] - 100.0f)) / 4.5f;
		pVvert[i]  = float(RandomizeDigit(0, /*200*/DWORD(tM))) / 10.0f;
		pVhoriz[i] = float(RandomizeDigit(0, /*200*/DWORD(tM))) / 10.0f;
		for (j = 0; j < 3; j++)
		{
			verts[i * 3 + j].x +=  pX[i];
			verts[i * 3 + j].y +=  pY[i];
			verts[i * 3 + j].z += -pZ[i];
		}
	}
}

BOOLEAN Explode1::IsExplode2()
{
	return isExplode2;
}

void Explode1::RenderExplode2(D3DVERTEX *vtx, DWORD tick)
{
	DWORD i;//, j;
	if (tick > locTime2)
		deltaTime2 = float(tick - locTime2);
	else
		deltaTime2 = float(locTime2 - tick);
	locTime2 = tick;
	deltaTime2 = deltaTime2 / 100.0f;

	DWORD est = 0;
	for (i = 0; i < 50; i++)
	{
		if (pIs[i])
		{
			verts[i * 3].z     =
			verts[i * 3 + 1].z =
			verts[i * 3 + 2].z = -CalcDeltaH2(i);

			float ds_loc = CalcDeltaS2(i);
			float x = ds_loc * float(cos(pVec[i] * 3.14f / 180.0f));
			pX[i] += x;
			verts[i * 3].x     += x;
			verts[i * 3 + 1].x += x;
			verts[i * 3 + 2].x += x;
			float y = ds_loc * float(sin(pVec[i] * 3.14f / 180.0f));
			pY[i] += y;
			verts[i * 3].y     += y;
			verts[i * 3 + 1].y += y;
			verts[i * 3 + 2].y += y;
			
			pT[i] = pT[i] - CalcDeltaT2(i);
			if (pT[i] <= 0.0f)
			{
				pT[i]  = 0.0f;
				pIs[i] = FALSE;
				verts[i * 3].z     =
				verts[i * 3 + 1].z =
				verts[i * 3 + 2].z = -1.0f;
			}
		}
		else
			est++;
	}
	if (est == 50)
		isExplode2 = FALSE;
	/*for (i = 0; i < 150; i++)
	{
		trail[0][i].x = verts[i].x;
		trail[0][i].y = verts[i].y;
		trail[0][i].z = verts[i].z;
	}
	for (i = 1; i < 20; i++)
		for (j = 0; j < 150; j++)
		{
			trail[i][j].x = trail[i - 1][j].x;
			trail[i][j].y = trail[i - 1][j].y;
			trail[i][j].z = trail[i - 1][j].z;
		}*/
	memcpy(vtx, &verts, 150 * sizeof(D3DVERTEX));
}

void Explode1::RenderTrail2(D3DVERTEX *vtx, DWORD layer)
{
	memcpy(vtx, &trail[layer], 150 * sizeof(D3DVERTEX));
}

int Explode1::GetX2()
{
	return x2;
}

int Explode1::GetY2()
{
	return y2;
}

float Explode1::CalcDeltaH2(DWORD i)
{
	float groundTime1, groundTime2, D;
	float Dh = (-10.0f) * (deltaTime2 * deltaTime2) / 2.0f + pVvert[i] * deltaTime2;
	if ((Dh + pZ[i]) <= 0.0f)
	{
new_calc :
		D = ((2.0f * pVvert[i]) * (2.0f * pVvert[i])) - 4.0f * (-10.0f) * (2.0f * pZ[i]);
		if (D > 0.0f)
		{
			groundTime1 = (-(2.0f * pVvert[i]) + float(sqrt(D))) / (2.0f * (-10.0f));
			groundTime2 = (-(2.0f * pVvert[i]) - float(sqrt(D))) / (2.0f * (-10.0f));
			if (groundTime2 > 0.0f)
				groundTime1 = groundTime2;
		}
		else if (D == 0.0f)
			groundTime1 = -(2.0f * pVvert[i]) / (2.0f * (-10.0f));
		else
			groundTime1 = 0.0f;
		// Вычислили время до падения (groundTime1),
		// теперь вычисляем расстояние при "подскоке",
		// делая поправки на потерю скорости и пр.:
		pVvert[i] = -(pVvert[i] + (-10.0f) * groundTime1) / 5.0f;
		pVhoriz[i] = pVhoriz[i] / 5.0f;
		groundTime2 = deltaTime2 - groundTime1;
		pZ[i] = 0.0f;
		Dh = -10.0f * (groundTime2 * groundTime2) / 2.0f + pVvert[i] * groundTime2;
		if (Dh <= 0.0f)
			if ((pVvert[i] >= -0.5f) && (pVvert[i] <= 0.5f))
			{
				pVvert[i]  =  0.0f;
				pVhoriz[i] =  0.0f;
				pZ[i]      = -0.1f;
				Dh         =  pZ[i];
			}
			else
			{
				goto new_calc;
			}
		else
		{
			pVvert[i] = pVvert[i] + (-10.0f) * groundTime2;
			pZ[i] += Dh;
		}
	}
	else
	{
		pZ[i] += Dh;
		pVvert[i] = pVvert[i] + (-10.0f) * deltaTime2;
	}
	return pZ[i];
}

float Explode1::CalcDeltaS2(DWORD i)
{
	float Ds = 0.0f;
	if (pVhoriz[i] != 0.0f)
	{
		if (pZ[i] <= 0.1f)
		{
			Ds = (-1.0f) * (deltaTime2 * deltaTime2) / 2.0f + pVhoriz[i] * deltaTime2;
			pVhoriz[i] = pVhoriz[i] + (-1.0f) * deltaTime2;
		}
		else
		{
			Ds = pVhoriz[i] * deltaTime2;
		}
	}
	return Ds;
}

float Explode1::CalcDeltaT2(DWORD i)
{
	float modVvert, modVhoriz;
	if (pVvert[i] < 0.0f)
		modVvert = -pVvert[i];
	else
		modVvert =  pVvert[i];
	if (pVhoriz[i] < 0.0f)
		modVhoriz = -pVhoriz[i];
	else
		modVhoriz =  pVhoriz[i];
	return ((float(sqrt((modVvert * modVvert) + (modVhoriz * modVhoriz))) + 1.0f) * 2500.0f * deltaTime2 / pM[i]);
}


