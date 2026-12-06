// testprg1.cpp : Defines the entry point for the application.
//

#include "pch.h"
#include "globals.h"
#include "server1.h"
#include "XLoader1.h"
#include "testprg1.h"

HRESULT CALLBACK EnumZBufferCallback( DDPIXELFORMAT* pddpf,
                                           VOID* pddpfDesired )
{
    if (pddpf->dwFlags == DDPF_ZBUFFER)// && (pddpf->dwZBufferBitDepth == 16))
    {
        memcpy( pddpfDesired, pddpf, sizeof(DDPIXELFORMAT) );
 
        // Return with D3DENUMRET_CANCEL to end the search.
        return D3DENUMRET_CANCEL;
    }
 
    // Return with D3DENUMRET_OK to continue the search.
    return D3DENUMRET_OK;
}

HRESULT CALLBACK TextureSearchCallback(LPDDPIXELFORMAT pddpf, LPVOID param)
{
    if (pddpf->dwFlags & (DDPF_LUMINANCE|DDPF_BUMPLUMINANCE|DDPF_BUMPDUDV))
        return DDENUMRET_OK;
 
    // Skip any FourCC formats
    if (pddpf->dwFourCC != 0)
        return DDENUMRET_OK;
 
    // Skip alpha modes
    if (pddpf->dwFlags&DDPF_ALPHAPIXELS)
        return DDENUMRET_OK;
 
    // We only want 16-bit formats, so skip all others
    if (pddpf->dwRGBBitCount != 16)
        return DDENUMRET_OK;
 
    // We found a good match. Copy the current pixel format to our output
    // parameter
    memcpy((DDPIXELFORMAT*)param, pddpf, sizeof(DDPIXELFORMAT));
 
    // Return with DDENUMRET_CANCEL to end enumeration.
    return DDENUMRET_CANCEL;
}

bool g_bQuit = false;

LONG FAR PASCAL WindowProc(HWND win, UINT msg, 
    WPARAM wparam, LPARAM lparam)
{
    switch (msg)
	{
		case WM_DESTROY:
        case WM_CLOSE:
            g_bQuit = true;
			break;
		case WM_ACTIVATE:
			break;
		case WM_PAINT:
			break;
		case WM_KEYDOWN:
			switch( wparam )
			{
			//case VK_ESCAPE:
			case VK_F12:
				PostMessage(win, WM_QUIT, 0, 0);
			break;
			}
			break;
		default:
			return DefWindowProc(win, msg, wparam, lparam);
    };
    return 0;
}

Server1 server;

int APIENTRY WinMain(HINSTANCE hInstance,
                     HINSTANCE hPrevInstance,
                     LPSTR     lpCmdLine,
                     int       nCmdShow)
{
	MSG msg;
	hInst = hInstance;

	// Register the window class
    WNDCLASS wndClass = { CS_HREDRAW | CS_VREDRAW, WindowProc, 0, 0, hInstance,
                          LoadIcon(NULL, IDI_WINLOGO),
                          LoadCursor(NULL, IDC_ARROW), 
                          (HBRUSH)GetStockObject(WHITE_BRUSH), NULL,
                          TEXT("Render Window") };
    RegisterClass( &wndClass );
 
    // Create our main window
    HWND win = CreateWindow( TEXT("Render Window"),
                              TEXT("Tank City 3D"),
                              WS_EX_TOPMOST | WS_SYSMENU | WS_CAPTION, CW_USEDEFAULT,
                              CW_USEDEFAULT, 300, 300, 0L, 0L, hInstance, 0L );
    ShowWindow( win, SW_SHOWNORMAL );
    UpdateWindow( win );

	server.InitGfx(win, hInst);
	/*
	ЛЕГЕНДА game_state:
	1. режим меню / хелп;
	2. режим загрузки этапа (интро);
	3. режим выгрузки этапа (интро).
	4. режим игры;
	*/
	server.game_state    = 1;
	server.mode_filtered = FALSE;
	server.LoadGameMenu();

	BOOLEAN temp_menu1;

	for (;;)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
            if (msg.message == WM_QUIT)
            {
                g_bQuit = true;
            }
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

        if (g_bQuit)
        {
            break;
        }

		switch (server.game_state)
		{
		case 1 : // Меню.
			temp_menu1 = server.DoMenu();
			if (temp_menu1)
			{
				server.UnloadGameMenu();
				if (server.isExit)
					goto br_cycle;
				else if (server.isGame)
				{
					server.hiScore    = 0;
					server.game_state = 2;
					server.GetTicks();
					server.StartGameIntro();
				}
			}
			break;
		case 2 : // Первая загрузка этапа.
			server.GetTicks();
			if (!server.DoGameIntro())
			{
				server.LoadStage(server.curStage, TRUE);
				server.game_state = 4;
			}
			break;
		case 3 : // Меж-этапное интро.
			server.GetTicks();
			if (!server.DoGameIntro())
			{
				server.LoadStage(server.curStage, FALSE);
				server.game_state = 4;
			}
			break;
		case 4 : // Игра.
			if (server.PackKbdSignals() != 0)
			{
				server.game_state = 5;
				server.StartCityDest();
				//server.LoadGameMenu();
				//server.game_state = 1;
			}
			else
			{
				if (!server.UpdateObjects())
				{
					if (!server.isVictory)
					{
						server.game_state = 5;
						server.StartCityDest();
						break;
					}
					else
					{
						server.curStage++;
						if ((!server.isRegistered) && (server.curStage == 4))
							goto br_cycle;
							//server.ShowNag(0);
						else if (server.curStage > server.totalStages)
						{
							server.LoadGameMenu();
							server.game_state = 1;
						}
						else
						{
							server.game_state = 3;
							server.StartGameIntro();
						}
						break;
					}
				}
				server.Visualise();
				//server.TestUpdateFire1();
				//server.TestVisualiseFire1();
			}
			break;
		case 5 : // Поражение / выход.
			server.GetTicks();
			if (!server.DoCityDest())
			{
				server.game_state = 1;
				server.LoadGameMenu();
			}
			break;
		}
	}
br_cycle :
	//server.CloseGfx();
	if (!server.isRegistered)
		server.ShowNag(0);
	else
		server.CloseProgram();
	CloseWindow(win);
	DestroyWindow(win);
	return msg.wParam;
}

