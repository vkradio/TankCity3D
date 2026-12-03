#include "pch.h"
#include "Helpers1.h"
#include "globals.h"

void TextureLoad2(DWORD num)
{
	HRESULT hr;
	LPSTR fName;
#ifdef MODE_EXTHIDDEN
	switch (num)
	{
	case 1 :
		fName = "surf1.cgb";
		break;
	case 2 :
		fName = "surf2.cgb";
		break;
	case 3 :
		fName = "surf3.cgb";
		break;
	case 4 :
		fName = "surf4.cgb";
		break;
	case 5 :
		fName = "surf5.cgb";
		break;
	case 6 :
		fName = "surf6.cgb";
		break;
	case 7 :
		fName = "surf7.cgb";
		break;
	case 8 :
		fName = "surf8.cgb";
		break;
	case 9 :
		fName = "surf9.cgb";
		break;
	case 10 :
		fName = "surf10.cgb";
		break;
	case 11 :
		fName = "surf11.cgb";
		break;
	case 12 :
		fName = "surf12.cgb";
		break;
	}
#else
	switch (num)
	{
	case 1 :
		fName = "surf1.bmp";
		break;
	case 2 :
		fName = "surf2.bmp";
		break;
	case 3 :
		fName = "surf3.bmp";
		break;
	case 4 :
		fName = "surf4.bmp";
		break;
	case 5 :
		fName = "surf5.bmp";
		break;
	case 6 :
		fName = "surf6.bmp";
		break;
	case 7 :
		fName = "surf7.bmp";
		break;
	case 8 :
		fName = "surf8.bmp";
		break;
	case 9 :
		fName = "surf9.bmp";
		break;
	case 10 :
		fName = "surf10.bmp";
		break;
	case 11 :
		fName = "surf11.bmp";
		break;
	case 12 :
		fName = "surf12.bmp";
		break;
	default :
		fName = "nofile";
		break;
	}
#endif
	if ( lp_DDSTexGameSurface1 != NULL )
		lp_DDSTexGameSurface1->Release();
	DWORD mipLevel = 1;
	hr = D3DXCreateTextureFromFile( lp_D3DDevice,
									NULL,
									NULL,//D3DX_DEFAULT,
									NULL,//D3DX_DEFAULT,
									NULL,//D3DX_SF_UNKNOWN,
									NULL,
									&lp_DDSTexGameSurface1,
									&mipLevel,
									fName,
									D3DX_FT_DEFAULT );
}

DWORD DigitsInNumber(DWORD dig)
{
	DWORD tempRes = 1;
	DWORD digs    = 1;
	while ((dig / tempRes) > 0)
	{
		tempRes *= 10;
		digs++;
	}
	digs--;
	return digs;
}

DWORD DigitAtX(DWORD dig, DWORD x)
{
	return (dig % (Multer(int(x)) * 10)) / Multer(int(x));
}

BOOLEAN SeekNewLine(HANDLE hndl)
{
	BOOLEAN isSuspected = FALSE;
	BYTE b              = 0;
	DWORD temp          = 0;
	ReadFile(hndl, &b, 1, &temp, NULL);
	if (temp == 0)
		return FALSE;
	while (temp != 0)
	{
		if (!isSuspected)
		{
			if (b == 0x0D)
				isSuspected = TRUE;
		}
		else
		{
			if (b == 0x0A)
				return TRUE;
			else if (b != 0x0D)
				isSuspected = FALSE;
		}
		ReadFile(hndl, &b, 1, &temp, NULL);
	}
	return FALSE;
}

DWORD ReadByteAndConvert(HANDLE hndl)
{
	BYTE  b    = 0;
	DWORD temp = 0;
	ReadFile(hndl, &b, 1, &temp, NULL);
	return (DWORD(b) - 0x30);
}

BOOLEAN ReadBoolAndConvert(HANDLE hndl)
{
	BYTE  b    = 0;
	DWORD temp = 0;
	ReadFile(hndl, &b, 1, &temp, NULL);
	if (b == 0x30)
		return FALSE;
	else
		return TRUE;
}

DWORD Multer(int numb)
{
	DWORD temp = 1;
	int i      = 1;
	for (i = 1; i < numb; i++)
		temp *= 10;
	return temp;
}

DWORD ReadDigits(HANDLE hndl, DWORD numb)
{
	DWORD result = 0;
	int i        = 0;
	for (i = numb; i >= 1; i--)
		result += ReadByteAndConvert(hndl) * Multer(i);
	return result;
}

void ShiftLine(HANDLE hndl)
{
	BYTE  b    = 0;
	DWORD temp = 0;
	ReadFile(hndl, &b, 1, &temp, NULL);
	ReadFile(hndl, &b, 1, &temp, NULL);
}

DWORD RandomizeDigit(DWORD min, DWORD max)
{
	if (!g_rand)
	{
		srand(g_rand);
		g_rand = TRUE;
	}
	int sVar = rand();
	while (sVar < 0)
		sVar = rand();
	DWORD tVar = DWORD(sVar) % (max + 1);
	while ((tVar < min) || (tVar > max))
	{
		sVar = rand();
		while (sVar < 0)
			sVar = rand();
		tVar = DWORD(sVar) % (max + 1);
	}
	return DWORD(tVar);
}

