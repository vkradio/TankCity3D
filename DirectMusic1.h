#ifndef __DIRECTMUSIC1_H__
#define __DIRECTMUSIC1_H__

/*
Архитектура модуля MIDI:

1. Инициализация.                  void InitMIDI(HWND win);
2. Деинициализация.                void CloseMIDI();
3. Загрузка файла.                 void LoadMIDIFile(WCHAR* fName);
5. Воспроизведение файла.          void PlayMIDIFile();
4. Остановка и выгрузка файла.     void StopAndUnloadMIDIFile();
*/

void InitMIDI(HWND win);
void CloseMIDI();
void LoadMIDIFile(WCHAR* fName);
void PlayMIDIFile();
void StopAndUnloadMIDIFile();


#define MULTI_TO_WIDE( x,y )  MultiByteToWideChar( CP_ACP, \
        MB_PRECOMPOSED, y, 1, x, _MAX_PATH );

#endif

