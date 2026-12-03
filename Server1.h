#ifndef __SERVER1_H__
#define __SERVER1_H__

//#define MODE_TEXTURED
//#define MODE_EXTHIDDEN
#include "XLoader1.h"

//#include "globals.h"
#include "objects1.h"

#define OBJECT_ETANK   1
#define OBJECT_GTANK   2
#define OBJECT_WEAPON  3
#define OBJECT_EBASE   4
#define OBJECT_GBASE   5
#define OBJECT_BONUS   6
#define OBJECT_EXPLODE 7
#define MAX_COUNTER1   200

#define TANK_RADIUS    25
#define WEAPON_RADIUS  2


class Server1
{
private:

	void ReloadTime();
	void ShowError(HRESULT hr);
	void SanitizeArr1(int& promtx, int& promty);
	void SanitizeArr1Value(DWORD& arrValue);

BOOLEAN              d_useHardware;
BOOLEAN              d_useFlipping;
BOOLEAN              d_convertRGB;
BOOLEAN              d_mode600;


	Mesh1        mesh;

	EnemyBase1   ebase;
	GamerBase1   gbase;
	BonServer1   bserver;
	Explode1     exp[50];
	FpsCounter1  fps;
	Sound1       snd;
	CameraFocus1 cfoc;

	BOOLEAN    ishal;

	DWORD      current_second;
	DWORD      current_msec;
	DWORD      current_tick;
	DWORD      global_tick;
	DWORD      timeReloaded;

	float      timeScale;
	_int64     lglobal_tick;
	_int64     lcurrent_tick;
	_int64     timeFrequency;
	BOOLEAN    isPrecisionTime;

	DWORD      temp_x;
	DWORD      temp_y;
	DWORD      temp_vec;
	BOOLEAN    temp_crash;
	DWORD      temp_crash_type;
	DWORD      temp_crash_x;
	DWORD      temp_crash_y;
	DWORD      temp_tank;

	DWORD      arr1[22][22];
	DWORD      arr2[5][22][22];
	DWORD      arr3[2][MAX_COUNTER1];

	BOOLEAN    KEY_ESCAPE;
	BOOLEAN    KEY_RETURN;
	BOOLEAN    KEY_NUMPADENTER;
	BOOLEAN    KEY_PAUSE;
	BOOLEAN    KEY_P;
	BOOLEAN    KEY_Y;
	BOOLEAN    KEY_N;

	BOOLEAN    suspended;
	BOOLEAN    escape;

	BOOLEAN    old_go_fwd;
	BOOLEAN    old_go_rew;
	BOOLEAN    old_go_lft;
	BOOLEAN    old_go_rgt;
	BOOLEAN    old_gun_lft;
	BOOLEAN    old_gun_rgt;
	BOOLEAN    old_shot;
	BOOLEAN    new_go_fwd;
	BOOLEAN    new_go_rew;
	BOOLEAN    new_go_lft;
	BOOLEAN    new_go_rgt;
	BOOLEAN    new_gun_lft;
	BOOLEAN    new_gun_rgt;
	BOOLEAN    new_shot;

	DWORD      currentstage;
	DWORD      hiscore;

	Weapon1    wep[50];
	Gamer1     gamer;
	GamerTank1 gtank;
	EnemyTank1 etank[20];
	Map1       map;
	
	DWORD     DoEscapeMenu();
	DWORD     DoPause();
	

	BOOLEAN   IsVictory();
	BOOLEAN   IsFailed();
	void      RenderVictory();
	void      RenderFailed();

	DWORD     CalcLength(float x1, float y1, float x2, float y2);
	BOOLEAN   GunShot(BOOLEAN gamer, int eindex);
	BOOLEAN   TestETank(int ind, float x, float y, DWORD vec);
	BOOLEAN   TestGTank(float x, float y, DWORD vec);
	BOOLEAN   TestEBase(int ind);
	BOOLEAN   TestGBase();
	float     CalcX(float x, float y, DWORD vec, float step);
	float     CalcY(float x, float y, DWORD vec, float step);
	void      TurnGGun(BOOLEAN lft);
	BOOLEAN   TurnGTank(BOOLEAN left);
	BOOLEAN   MoveGTank(BOOLEAN up);
	BOOLEAN   MoveGTankE(DWORD kind);
	void      UpdateBonuses();
	void      UpdateMapQ();
	void      UpdateWeaponsQ();
	void      UpdateGTankQ();
	BOOLEAN   UpdateETanksQ();
	void      UpdateGamer();
	BOOLEAN   UpdateEnemy();
	void      UpdateExplodes();
	void      UpdateMIDI();
	DWORD     timeOfMIDILoading;
	DWORD     markOfMIDILoadingTime;
	BOOLEAN   isMIDILoading;
	WCHAR*    namesOfMIDIs[7];
	void      StartMIDILoaderTimer(DWORD tick);
	BOOLEAN   IsMIDIReady(DWORD tick);
	BOOLEAN   isNewLevel;

	BOOLEAN   HelperCreateExplosion(int x, int y, DWORD typ);
	DWORD     HelperGetExplosionType(DWORD x, DWORD y);
	

	void      FillArr();
	void      Rend(int xx, int yy);
	void      Rendering();
	void      Sound();
	

	BOOLEAN   LoadTextures();
	void      LoadGeometry();

	void      SetMX(D3DMATRIX *mat);
	void      MultMX(D3DMATRIX *result, D3DMATRIX *first, D3DMATRIX *second);
	void      SetTransMX(D3DMATRIX *mat, D3DVALUE x, D3DVALUE y, D3DVALUE z);
	void      SetRotMX(D3DMATRIX *mat, D3DVALUE x, D3DVALUE y, D3DVALUE z);

public:
	DWORD      GetTicks();

	BOOLEAN    mode_filtered;

	BOOLEAN    isRegistered;  // Зарегистрированная версия?
	SYSTEMTIME shareTime;     // Сколько времени дано на регистрацию?
	DWORD      curStage;      // Следующий этап.
	DWORD      hiScore;       // Набрано очков.
	DWORD      gLives;        // Сколько жизней у игрока?
	BOOLEAN    isMenuOrHelp;  // Сейчас меню или хелп?
	DWORD      helpPage;      // Номер текущей страницы хелпа.
	DWORD      menuButton;    // Текущая кнопка меню.
	BOOLEAN    isMenuLoad;    // Меню загружается?
	BOOLEAN    isMenuUnload;  // Меню выгружается?
	DWORD      loadStep;      // Шаг погрузочной секвенции меню.
	DWORD      loadStep2;     // Вспомогательный шаг меню.
	BOOLEAN    isButtonChange;// Кнопка меняется сейчас?
	DWORD      nextButton;    // Какая кнопка будет следующей?
	DWORD      changeStep;    // Шаг секвенции смены кнопок.
	BOOLEAN    isExit;        // Сейчас следует выйти из игры?
	BOOLEAN    isHelp;        // Сейчас следует вывести хелп?
	BOOLEAN    isGame;        // Сейчас следует запустить игру?
	BOOLEAN    pressedSpace;  // Был ли нажат пробел? (в хелпе)
	DWORD      killedT1;      // Убито танков типа 1
	DWORD      killedT2;      // -//-
	DWORD      killedT3;      // -//-
	DWORD      killedT4;      // -//-
	BOOLEAN    isVictory;     // Этап завершен победой?
	BOOLEAN    IsRegistered();
	BOOLEAN    ShareOff();
	void       RenderMenu();
	//void       InitMenu();
	void       ButtonUp();
	void       ButtonDown();
	void       ChangeButton();
	void       LoadGameMenu();
	void       UnloadGameMenu();
	void       CloseMenu();
	BOOLEAN    DoMenu();
	void       ChangeStage();
	void       DoHelpPages();
	void       ShowNag(DWORD numb);
	void       ExitSequence();
	// ============================================= //
	
	DWORD      gamerBaseX;
	DWORD      gamerBaseY;
	DWORD      numSurfTexture;
	BOOLEAN    isEBase[10];
	DWORD      EBaseX[10];
	DWORD      EBaseY[10];
	DWORD      ETypeBase[10];
	DWORD      EDelayBase[10];
	BOOLEAN    BonusMask[4];
	void       LoadStage(DWORD numb, BOOLEAN isn);


	DWORD     game_state;
	DWORD     totalStages;
	/*
	ЛЕГЕНДА:
	1. Меню;
	2. Загрузка этапа;
	3. Выгрузка этапа;
	4. Игра.
	*/

	BOOLEAN   InitGfx(HWND win, HINSTANCE hInst);
	void      CloseGfx();
	BOOLEAN   PackKbdSignals();
	void      Visualise();
	BOOLEAN   UpdateObjects();
	void      IncScore(DWORD num);

	// =======
	BOOLEAN   enemyBases; // Есть ли базы врагов?
	BOOLEAN   enemyTanks; // Есть ли танки врагов?
	DWORD     endTime;    // Время до выхода из этапа.
	BOOLEAN   gamerBase;  // Жива ли база игрока?
	BOOLEAN   isCFocMove; // Движется ли фокус камеры?

	DWORD      timeGI;
	DWORD      locGI;
	void       StartGameIntro();
	BOOLEAN    DoGameIntro();
	DWORD      timeCD;
	DWORD      locCD;
	void       StartCityDest();
	BOOLEAN    DoCityDest();

	void       CloseProgram();

	void       TestVisualiseFire1();
	void       TestUpdateFire1();
};

#endif




