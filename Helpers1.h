#ifndef __HELPERS1_H__
#define __HELPERS1_H__

#define KEYDOWN(name,key) (name[key] & 0x80)

DWORD   ReadByteAndConvert(HANDLE hndl);
BOOLEAN ReadBoolAndConvert(HANDLE hndl);
DWORD   Multer(int numb);
DWORD   ReadDigits(HANDLE hndl, DWORD numb);
void    ShiftLine(HANDLE hndl);
BOOLEAN SeekNewLine(HANDLE hndl);
DWORD   DigitAtX(DWORD dig, DWORD x);
DWORD   DigitsInNumber(DWORD dig);
DWORD   RandomizeDigit(DWORD min, DWORD max);
void    TextureLoad2(DWORD num);

#endif





