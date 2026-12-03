#ifndef __CAMERAFOCUS1_H__
#define __CAMERAFOCUS1_H__

#define CF1_STATE_EXPLODE 1
#define CF1_STATE_MOVE    2
#define CF1_STATE_BIRTH   3
#define CF1_STEP          5.0f

class CameraFocus1
{
private:
	float   beg_x;
	float   beg_y;
	float   end_x;
	float   end_y;
	float   cur_x;
	float   cur_y;
	DWORD   locTime;
	DWORD   timer;
	DWORD   state;
	BOOLEAN isXInc;
	BOOLEAN isYInc;
	BOOLEAN isXNone;
	BOOLEAN isYNone;

	void    FillDirection();
	BOOLEAN Step();
	void    StepX();
	void    StepY();
	void    StepXY();
	BOOLEAN TestEnd();
	BOOLEAN TestX();
	BOOLEAN TestY();
protected:
public:
	void    ReloadTime(DWORD tick);
	void    Init();
	void    Start(DWORD tick, float ex, float ey, float bx, float by);
	BOOLEAN Update(DWORD tick);
	float   GetX();
	float   GetY();
};

#endif

