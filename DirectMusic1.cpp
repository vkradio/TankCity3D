#include "pch.h"
#include "globals.h"
#include "DirectMusic1.h"


////////////////////////////////////////////////

IDirectMusicPerformance* CreatePerformance(void)
{
    IDirectMusicPerformance* pPerf;
 
    if (FAILED(CoCreateInstance(
            CLSID_DirectMusicPerformance,
            NULL,
            CLSCTX_INPROC, 
            IID_IDirectMusicPerformance,
            (void**)&pPerf
		)))
    {
        pPerf = NULL;
    }
    return pPerf;
}

////////////////////////////////////////////////

IDirectMusicLoader* CreateLoader(void)
{
    IDirectMusicLoader* pLoader;
 
    if (FAILED(CoCreateInstance(
            CLSID_DirectMusicLoader,
            NULL,
            CLSCTX_INPROC, 
            IID_IDirectMusicLoader,
            (void**)&pLoader
        )))
    {
        pLoader = NULL;
    }
    return pLoader;
}

////////////////////////////////////////////////

IDirectMusicSegment* LoadMIDISegment(IDirectMusicLoader* pLoader, 
        WCHAR* wszMidiFileName)
{
    DMUS_OBJECTDESC ObjDesc; 
    IDirectMusicSegment* pSegment = NULL;

    ObjDesc.dwSize = sizeof(DMUS_OBJECTDESC);
	ObjDesc.dwValidData = DMUS_OBJ_CLASS | DMUS_OBJ_FILENAME | DMUS_OBJ_FULLPATH;
	ObjDesc.guidClass = CLSID_DirectMusicSegment;
    wcscpy(ObjDesc.wszFileName, wszMidiFileName);//L"thmenu2.mid"); //&wszMidiFileName);

    pLoader->GetObject(&ObjDesc, IID_IDirectMusicSegment, (void**)&pSegment);
    return pSegment;
}

////////////////////////////////////////////////

HRESULT FreeDirectMusic()
{
    // If there is any music playing, stop it. This is 
    // not really necessary, because the music will stop when
    // the instruments are unloaded or the performance is
    // closed down.
    g_pPerf->Stop(NULL, NULL, 0, 0);
 
    // Unload instruments – this will cause silence.
    // CloseDown unloads all instruments, so this call is also not 
    // strictly necessary.
    g_pMIDIseg->SetParam(GUID_Unload, -1, 0, 0, (void*)g_pPerf);
 
    // Release the segment.
    g_pMIDIseg->Release();
 
    // CloseDown and Release the performance object.
    g_pPerf->CloseDown();
    g_pPerf->Release();
 
    // Release the loader object.
    g_pLoader->Release();
 
    // Release COM.
    //CoUninitialize();
 
    return S_OK;
}

////////////////////////////////////////////////
////////////////////////////////////////////////
////////////////////////////////////////////////

void Test1PlayMidi(HWND win)
{

if (FAILED(CoInitialize(NULL)))
{
    // Terminate the application.
}   // Else full speed ahead!

////////////////////////////////////////////////

g_pPerf = CreatePerformance();
if (g_pPerf == NULL)
{
    // Failure -- performance not created
}

////////////////////////////////////////////////

if (FAILED(g_pPerf->Init(&g_pDirectMusic, lp_DS, win)))
{
    // Failure -- performance not initialized
}

////////////////////////////////////////////////

if (FAILED(g_pPerf->AddPort(NULL)))
{
    // Failure -- port not initialized
}

////////////////////////////////////////////////

g_pLoader = CreateLoader();

////////////////////////////////////////////////

/*if (g_pLoader)
{
    IDirectMusicSegment* g_pMIDIseg = LoadMIDISegment(g_pLoader,
            L"Thmenu2.mid");//tune.mid");
}*/
//WCHAR tmn;

//MULTI_TO_WIDE(&tmn, "thmenu2.mid");

g_pMIDIseg = LoadMIDISegment(g_pLoader,L"thmenu2.mid");//tune.mid");
g_pMIDIseg->SetParam(GUID_StandardMIDIFile, -1, 0, 0, (void*)g_pPerf);
g_pMIDIseg->SetParam(GUID_Download, -1, 0, 0, (void*)g_pPerf);

////////////////////////////////////////////////

g_pPerf->PlaySegment(g_pMIDIseg, 0, 0, &g_pSegState);

////////////////////////////////////////////////

// g_pPerf->Stop(NULL, NULL, 0, 0);
// */

//FreeDirectMusic();
}


void InitMIDI(HWND win)
{
	HRESULT hr;
	hr = CoInitialize(NULL);
	g_pPerf = CreatePerformance();
	hr = g_pPerf->Init(&g_pDirectMusic, lp_DS, win);
	hr = g_pPerf->AddPort(NULL);
	g_pLoader = CreateLoader();
}

void CloseMIDI()
{
	/*HRESULT hr;
	hr = g_pPerf->CloseDown();
	hr = g_pPerf->Release();
	hr = g_pLoader->Release();*/
	//CoUninitialize();
}

void LoadMIDIFile(WCHAR* fName)
{
	/*HRESULT hr;
	g_pMIDIseg = LoadMIDISegment(g_pLoader, fName);
	hr = g_pMIDIseg->SetParam(GUID_StandardMIDIFile, -1, 0, 0, (void*)g_pPerf);
	hr = g_pMIDIseg->SetParam(GUID_Download, -1, 0, 0, (void*)g_pPerf);*/
}

void PlayMIDIFile()
{
	/*HRESULT hr;
	hr = g_pPerf->PlaySegment(g_pMIDIseg, 0, 0, &g_pSegState);
	GUID guid = GUID_NOTIFICATION_SEGMENT;
	hr = g_pPerf->AddNotificationType(guid);*/
}

void StopAndUnloadMIDIFile()
{
	/*HRESULT hr;
	hr = g_pPerf->Stop(NULL, NULL, 0, 0);
	hr = g_pMIDIseg->SetParam(GUID_Unload, -1, 0, 0, (void*)g_pPerf);
    hr = g_pMIDIseg->Release();*/

}

