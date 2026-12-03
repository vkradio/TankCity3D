#include "pch.h"
#include "Sound1.h"
#include "globals.h"

DWORD Sound1::WavRead(LPSTR fname)
{
	DWORD temp = 0;
	DWORD fs   = 0;
	HANDLE hndl = CreateFile(fname, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	fs = GetFileSize(hndl, NULL);
	if (fs == 0xFFFFFFFF)
		return fs;
	fs = fs - 58;
	SetFilePointer(hndl, 58, NULL, FILE_BEGIN);
	lpData = GlobalAlloc(0, fs);
	ReadFile(hndl, lpData, fs, &temp, NULL);
	CloseHandle(hndl);
	return fs;
}

void Sound1::SoundLoad(DWORD sType)
{	
	DSBUFFERDESC         dsbd;
	PCMWAVEFORMAT        pcmwf;
	LPVOID  lp_audio1;
	LPVOID  lp_audio2;
	DWORD   tWord1;
	DWORD   tWord2;
	DWORD   bSize;

	ZeroMemory(&pcmwf, sizeof(PCMWAVEFORMAT));
	pcmwf.wf.wFormatTag      = WAVE_FORMAT_PCM;
	pcmwf.wf.nChannels       = 1;     // Моно
	pcmwf.wf.nSamplesPerSec  = 22050; // 22 КГц
	pcmwf.wBitsPerSample     = 16;    // 16 бит
	pcmwf.wf.nBlockAlign     = 2;     // 2 байта на сэмпл
	pcmwf.wf.nAvgBytesPerSec = pcmwf.wf.nSamplesPerSec * pcmwf.wf.nBlockAlign;
	ZeroMemory(&dsbd, sizeof(DSBUFFERDESC));
	dsbd.dwSize        = sizeof(DSBUFFERDESC);
	dsbd.dwFlags       = DSBCAPS_STATIC;
	dsbd.lpwfxFormat   = (LPWAVEFORMATEX)&pcmwf;
	switch (sType)
	{
	case SOUNDTYPE_TANKMOVE :
		bSize = WavRead(WAVFILE_TANKMOVE);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBTankMove, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBTankMove, NULL);
		hr = lp_DSBTankMove->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBTankMove->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_TANKSHOOT :
		bSize = WavRead(WAVFILE_TANKSHOOT);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBTankShoot, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBTankShoot, NULL);
		hr = lp_DSBTankShoot->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBTankShoot->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_TANKEXPLODE :
		bSize = WavRead(WAVFILE_TANKEXPLODE);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBTankExplode, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBTankExplode, NULL);
		hr = lp_DSBTankExplode->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBTankExplode->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_WEAPONCRASH :
		bSize = WavRead(WAVFILE_WEAPONCRASH);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBWeaponCrash, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBWeaponCrash, NULL);
		hr = lp_DSBWeaponCrash->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBWeaponCrash->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_BUILDINGEXPLODE :
		bSize = WavRead(WAVFILE_BUILDINGEXPLODE);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBBuildingExplode, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBBuildingExplode, NULL);
		hr = lp_DSBBuildingExplode->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBBuildingExplode->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_BASECRASH :
		bSize = WavRead(WAVFILE_BASECRASH);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBBaseCrash, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBBaseCrash, NULL);
		hr = lp_DSBBaseCrash->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBBaseCrash->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_CAPITULATION :
		bSize = WavRead(WAVFILE_CAPITULATION);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBCapitulation, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBCapitulation, NULL);
		hr = lp_DSBCapitulation->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBCapitulation->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_VICTORY :
		bSize = WavRead(WAVFILE_VICTORY);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBVictory, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBVictory, NULL);
		hr = lp_DSBVictory->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBVictory->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	case SOUNDTYPE_BONUS :
		bSize = WavRead(WAVFILE_BONUS);
		if (bSize == 0xFFFFFFFF)
		{
			dsbd.dwBufferBytes = 10;
			hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBBonus, NULL);
			break;
		}
		dsbd.dwBufferBytes = bSize;
		hr = lp_DS->CreateSoundBuffer(&dsbd, &lp_DSBBonus, NULL);
		hr = lp_DSBBonus->Lock(0, bSize, &lp_audio1, &tWord1, &lp_audio2, &tWord2, 0);
		memcpy(lp_audio1, lpData, bSize);
		hr = lp_DSBBonus->Unlock(lp_audio1, tWord1, lp_audio2, tWord2);
		GlobalFree(lpData);
		break;
	}
}

void Sound1::SoundInit()
{
	SoundLoad(SOUNDTYPE_TANKMOVE);
	SoundLoad(SOUNDTYPE_TANKSHOOT);
	SoundLoad(SOUNDTYPE_TANKEXPLODE);
	SoundLoad(SOUNDTYPE_WEAPONCRASH);
	SoundLoad(SOUNDTYPE_BUILDINGEXPLODE);
	SoundLoad(SOUNDTYPE_BASECRASH);
	SoundLoad(SOUNDTYPE_CAPITULATION);
	SoundLoad(SOUNDTYPE_VICTORY);
	SoundLoad(SOUNDTYPE_BONUS);
	isTankMove        = FALSE;
	wasTankMoved      = FALSE;
	isTankShoot       = FALSE;
	isTankExplode     = FALSE;
	isWeaponCrash     = FALSE;
	isBuildingExplode = FALSE;
	isBaseCrash       = FALSE;
	isCapitulation    = FALSE;
	isVictory         = FALSE;
	isBonus           = FALSE;
}

void Sound1::SoundDestroy()
{
	HRESULT hr;
	for (int i = 0; i < 5; i++)
	{
		if (lp_DSBBackground[i] != NULL)
			hr = lp_DSBBackground[i]->Release();
	}
	if (lp_DSBTankMove != NULL)
		hr = lp_DSBTankMove->Release();
	if (lp_DSBTankShoot != NULL)
		hr = lp_DSBTankShoot->Release();
	if (lp_DSBTankExplode != NULL)
		hr = lp_DSBTankExplode->Release();
	if (lp_DSBWeaponCrash != NULL)
		hr = lp_DSBWeaponCrash->Release();
	if (lp_DSBBuildingExplode != NULL)
		hr = lp_DSBBuildingExplode->Release();
	if (lp_DSBBaseCrash != NULL)
		hr = lp_DSBBaseCrash->Release();
	if (lp_DSBCapitulation != NULL)
		hr = lp_DSBCapitulation->Release();
	if (lp_DSBVictory != NULL)
		hr = lp_DSBVictory->Release();
	if (lp_DSBBonus != NULL)
		hr = lp_DSBBonus->Release();
	if (lp_DSBPause != NULL)
		hr = lp_DSBPause->Release();
}

void Sound1::SoundPlay(DWORD sound_type)
{
}

void Sound1::SoundPlayBackground()
{
}

void Sound1::SoundPause()
{
}

void Sound1::SoundEndPause()
{
}

void Sound1::SoundStopAll()
{
	isTankMove        = FALSE;
	wasTankMoved      = FALSE;
	isTankShoot       = FALSE;
	isTankExplode     = FALSE;
	isWeaponCrash     = FALSE;
	isBuildingExplode = FALSE;
	isBaseCrash       = FALSE;
	isCapitulation    = FALSE;
	isVictory         = FALSE;
	isBonus           = FALSE;
	hr = lp_DSBTankMove->Stop();
	hr = lp_DSBTankShoot->Stop();
	hr = lp_DSBTankExplode->Stop();
	hr = lp_DSBWeaponCrash->Stop();
	hr = lp_DSBBuildingExplode->Stop();
	hr = lp_DSBBaseCrash->Stop();
	hr = lp_DSBCapitulation->Stop();
	hr = lp_DSBVictory->Stop();
	hr = lp_DSBBonus->Stop();
}

void Sound1::UpdateSound()
{
	if (isTankMove)
	{
		if (!wasTankMoved)
		{
			hr = lp_DSBTankMove->Play(0, 0, DSBPLAY_LOOPING);
			wasTankMoved = TRUE;
		}
	}
	else
	{
		if (wasTankMoved)
		{
			hr = lp_DSBTankMove->Stop();
			wasTankMoved = FALSE;
		}
	}
	if (isTankShoot)
	{
		hr = lp_DSBTankShoot->Stop();
		hr = lp_DSBTankShoot->Play(0, 0, 0);
	}
	if (isTankExplode)
	{
		hr = lp_DSBTankExplode->Stop();
		hr = lp_DSBTankExplode->Play(0, 0, 0);
	}
	if (isWeaponCrash)
	{
		hr = lp_DSBWeaponCrash->Stop();
		hr = lp_DSBWeaponCrash->Play(0, 0, 0);
	}
	if (isBuildingExplode)
	{
		hr = lp_DSBBuildingExplode->Stop();
		hr = lp_DSBBuildingExplode->Play(0, 0, 0);
	}
	if (isBaseCrash)
	{
		hr = lp_DSBBaseCrash->Stop();
		hr = lp_DSBBaseCrash->Play(0, 0, 0);
	}
	if (isCapitulation)
	{
		hr = lp_DSBCapitulation->Stop();
		hr = lp_DSBCapitulation->Play(0, 0, 0);
	}
	if (isVictory)
	{
		hr = lp_DSBVictory->Stop();
		hr = lp_DSBVictory->Play(0, 0, 0);
	}
	if (isBonus)
	{
		hr = lp_DSBBonus->Stop();
		hr = lp_DSBBonus->Play(0, 0, 0);
	}
	isTankMove        = FALSE;
	isTankShoot       = FALSE;
	isTankExplode     = FALSE;
	isWeaponCrash     = FALSE;
	isBuildingExplode = FALSE;
	isBaseCrash       = FALSE;
	isCapitulation    = FALSE;
	isVictory         = FALSE;
	isBonus           = FALSE;
}

void Sound1::TankMove()
{
	isTankMove = TRUE;
}

void Sound1::TankShoot()
{
	isTankShoot = TRUE;
}

void Sound1::TankExplode()
{
	isTankExplode = TRUE;
}

void Sound1::WeaponCrash()
{
	isWeaponCrash = TRUE;
}

void Sound1::BuildingExplode()
{
	isBuildingExplode = TRUE;
}

void Sound1::BaseCrash()
{
	isBaseCrash = TRUE;
}

void Sound1::Capitulation()
{
	isCapitulation = TRUE;
}

void Sound1::Victory()
{
	isVictory = TRUE;
}

void Sound1::Bonus()
{
	isBonus = TRUE;
}
