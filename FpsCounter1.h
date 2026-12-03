#ifndef __FPSCOUNTER1_H__
#define __FPSCOUNTER1_H__

class FpsCounter1
{
private:
	DWORD startTime;
	DWORD locTime;
	DWORD curFrame;
	DWORD curFps;
protected:
public:
	void  Init(DWORD tick);
	void  MarkFrame(DWORD tick);
	DWORD ReadFps();
	DWORD GetFirst();
	DWORD GetSecond();
};

#endif



