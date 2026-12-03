#ifndef __SOUND1_H__
#define __SOUND1_H__

#define SOUND_ON

#define SOUNDTYPE_TANKMOVE        1
#define SOUNDTYPE_TANKSHOOT       2
#define SOUNDTYPE_TANKEXPLODE     3
#define SOUNDTYPE_WEAPONCRASH     4
#define SOUNDTYPE_BUILDINGEXPLODE 5
#define SOUNDTYPE_BASECRASH       6
#define SOUNDTYPE_CAPITULATION    7
#define SOUNDTYPE_VICTORY         8
#define SOUNDTYPE_BONUS           9

#ifdef MODE_EXTHIDDEN
#define WAVFILE_BACKGROUND1     "background1.cwa"
#define WAVFILE_BACKGROUND2     "background2.cwa"
#define WAVFILE_BACKGROUND3     "background3.cwa"
#define WAVFILE_BACKGROUND4     "background4.cwa"
#define WAVFILE_BACKGROUND5     "background5.cwa"
#define WAVFILE_TANKMOVE        "tankmove.cwa"
#define WAVFILE_TANKSHOOT       "tankshoot.cwa"
#define WAVFILE_TANKEXPLODE     "tankexplode.cwa"
#define WAVFILE_WEAPONCRASH     "weaponcrash.cwa"
#define WAVFILE_BUILDINGEXPLODE "buildingexplode.cwa"
#define WAVFILE_BASECRASH       "basecrash.cwa"
#define WAVFILE_CAPITULATION    "capitulation.cwa"
#define WAVFILE_VICTORY         "victory.cwa"
#define WAVFILE_BONUS           "bonus.cwa"
#define WAVFILE_PAUSE           "pause.cwa"
#else
#define WAVFILE_BACKGROUND1     "background1.wav"
#define WAVFILE_BACKGROUND2     "background2.wav"
#define WAVFILE_BACKGROUND3     "background3.wav"
#define WAVFILE_BACKGROUND4     "background4.wav"
#define WAVFILE_BACKGROUND5     "background5.wav"
#define WAVFILE_TANKMOVE        "tankmove.wav"
#define WAVFILE_TANKSHOOT       "tankshoot.wav"
#define WAVFILE_TANKEXPLODE     "tankexplode.wav"
#define WAVFILE_WEAPONCRASH     "weaponcrash.wav"
#define WAVFILE_BUILDINGEXPLODE "buildingexplode.wav"
#define WAVFILE_BASECRASH       "basecrash.wav"
#define WAVFILE_CAPITULATION    "capitulation.wav"
#define WAVFILE_VICTORY         "victory.wav"
#define WAVFILE_BONUS           "bonus.wav"
#define WAVFILE_PAUSE           "pause.wav"
#endif

class Sound1
{
private:
	HRESULT              hr;

	LPDIRECTSOUNDBUFFER  lp_DSBBackground[5];
	LPDIRECTSOUNDBUFFER  lp_DSBTankMove;
	LPDIRECTSOUNDBUFFER  lp_DSBTankShoot;
	LPDIRECTSOUNDBUFFER  lp_DSBTankExplode;
	LPDIRECTSOUNDBUFFER  lp_DSBWeaponCrash;
	LPDIRECTSOUNDBUFFER  lp_DSBBuildingExplode;
	LPDIRECTSOUNDBUFFER  lp_DSBBaseCrash;
	LPDIRECTSOUNDBUFFER  lp_DSBCapitulation;
	LPDIRECTSOUNDBUFFER  lp_DSBVictory;
	LPDIRECTSOUNDBUFFER  lp_DSBBonus;
	LPDIRECTSOUNDBUFFER  lp_DSBPause;

	LPVOID               lpData;

	BOOLEAN              isTankMove;
	BOOLEAN              wasTankMoved;
	BOOLEAN              isTankShoot;
	BOOLEAN              isTankExplode;
	BOOLEAN              isWeaponCrash;
	BOOLEAN              isBuildingExplode;
	BOOLEAN              isBaseCrash;
	BOOLEAN              isCapitulation;
	BOOLEAN              isVictory;
	BOOLEAN              isBonus;

	DWORD                WavRead(LPSTR fname);
	void                 SoundLoad(DWORD sType);
protected:
public:
	void SoundInit();
	void SoundDestroy();

	void SoundPlay(DWORD sound_type);
	void SoundPlayBackground();
	void SoundPause();
	void SoundEndPause();
	void SoundStopAll();
	void UpdateSound();

	void TankMove();
	void TankShoot();
	void TankExplode();
	void WeaponCrash();
	void BuildingExplode();
	void BaseCrash();
	void Capitulation();
	void Victory();
	void Bonus();
};

#endif




