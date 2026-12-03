#ifndef __GLOBALS_H__
#define __GLOBALS_H__

#include "pch.h"
//#include "objects1.h"

extern BOOLEAN              g_rand;

extern LPDIRECTSOUND        lp_DS;
//LPDIRECTSOUNDBUFFER  lp_DSBStartMenu;
//LPDIRECTSOUNDBUFFER  lp_DSBChangeButton;
//LPDIRECTSOUNDBUFFER  lp_DSBFlipPage;
//LPDIRECTSOUNDBUFFER  lp_DSBDenied;
//LPDIRECTSOUNDBUFFER  lp_DSBStartGame;

//LPDIRECTSOUNDBUFFER  lp_DSBTankMove;
//LPDIRECTSOUNDBUFFER  lp_DSBGunMove;
//LPDIRECTSOUNDBUFFER  lp_DSBShot;
//LPDIRECTSOUNDBUFFER  lp_DSBExpEmpty;
//LPDIRECTSOUNDBUFFER  lp_DSBExpTank;
//LPDIRECTSOUNDBUFFER  lp_DSBExpBuilding;
//LPDIRECTSOUNDBUFFER  lp_DSBBonus;

//extern LPDIRECTDRAW7        lp_DD;
//extern LPDIRECTDRAWSURFACE7 lp_DDSPrimary;
extern LPDIRECTDRAWSURFACE7 lp_DDSBack;
//extern LPDIRECTDRAWSURFACE7 lp_DDSZ;
extern LPDIRECTDRAWSURFACE7 lp_DDSFont;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexture;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuBack1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuBack2;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuBack3;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuBack4;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp2;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp3;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuHelp4;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexMenuNag1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameIntro1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameUnload1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameSurface1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire_t1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire_t2;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameFire_b1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameExplode1;
extern LPDIRECTDRAWSURFACE7 lp_DDSTexGameStatus1;
extern LPDIRECTDRAWSURFACE7 lp_DDSGameMidBlt;
extern LPDIRECTDRAWSURFACE7 lp_DDSComFont1;
extern LPDIRECT3D7          lp_D3D;
extern LPDIRECT3DDEVICE7    lp_D3DDevice;
extern D3DLIGHT7            v_D3DLight;

extern IDirectMusicSegment*      g_pMIDIseg;
extern IDirectMusicPerformance*  g_pPerf;
extern IDirectMusicLoader*       g_pLoader;
extern IDirectMusic*             g_pDirectMusic;
extern IDirectMusicSegmentState* g_pSegState;

extern LPDIRECTINPUT7       lp_DI;
extern LPDIRECTINPUTDEVICE7 lp_DIKeyboard;
extern LPDIRECTINPUTDEVICE7 lp_DIMouse;

extern D3DVERTEX geom2_surface1[54];
extern D3DVERTEX geom2_tbody1[1][36];
extern DWORD geomv_tbody1[1];
extern D3DVERTEX geom2_tgun1[4][90];
extern DWORD geomv_tgun1[4];
extern D3DVERTEX geom2_map1[8][30];
extern DWORD geomv_map1[8];
extern D3DVERTEX geom2_weapon1[15];
extern D3DVERTEX geom2_menuback1[6];
extern D3DVERTEX geom2_nag1[6];
extern D3DVERTEX geom2_unreg1[6];
extern D3DVERTEX geom2_menubut1[6];
extern D3DVERTEX geom2_menubut2[6];
extern D3DVERTEX geom2_menubut3[6];
extern D3DVERTEX geom2_ebase1[4][6];
extern D3DVERTEX geom2_gbase1[4][6];
extern D3DVERTEX geom2_bonus1[4][6];
extern D3DVERTEX geom2_explode1[4][6];
extern D3DVERTEX geom2_heart1[6];
extern D3DVERTEX geom2_lifes1[6];
extern D3DVERTEX geom2_flag1[6];
extern D3DVERTEX geom2_levels1[6];
extern D3DVERTEX geom2_star1[6];
extern D3DVERTEX geom2_bucks1[6];
extern D3DVERTEX geom2_fps1[6];
extern D3DVERTEX geom2_getready1[6];
extern D3DVERTEX geom2_citydest1[6];
extern D3DVERTEX geom2_pause1[6];
extern D3DVERTEX geom2_exit1[6];
extern D3DVERTEX geom2_test_fire1[3][6];

extern HRESULT CALLBACK TextureSearchCallback(LPDDPIXELFORMAT pddpf, LPVOID param);
extern HRESULT CALLBACK EnumZBufferCallback(DDPIXELFORMAT* pddpf, VOID* pddpfDesired);

extern D3DVERTEX* vtx;

extern D3DMATERIAL7 mtrl;
extern D3DMATERIAL7 mtr_exp1[9];

extern LPD3DVERTEX geometry[];

extern HWND                  win;
extern HINSTANCE             hInst;

// Переменные D3DX:
extern LPD3DXCONTEXT pContext;

#endif


