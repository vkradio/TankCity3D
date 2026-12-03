#include "pch.h"
#include "CameraFocus1.h"

void CameraFocus1::Init()
{
	beg_x   = 0.0f;
	beg_y   = 0.0f;
	end_x   = 0.0f;
	end_y   = 0.0f;
	cur_x   = 0.0f;
	cur_y   = 0.0f;
	locTime = 0;
	timer   = 0;
	state   = 0;
	isXInc  = FALSE;
	isYInc  = FALSE;
	isXNone = FALSE;
	isYNone = FALSE;
}

void CameraFocus1::Start(DWORD tick, float ex, float ey, float bx, float by)
{
	locTime = tick;
	timer   = 0;
	beg_x = cur_x = ex;
	beg_y = cur_y = ey;
	end_x = bx;
	end_y = by;
	state = CF1_STATE_EXPLODE;
	FillDirection();
}

BOOLEAN CameraFocus1::Update(DWORD tick)
{
	DWORD ttime = 0;
	if (tick > locTime)
		ttime = tick - locTime;
	else
		ttime = locTime - tick;
	locTime = tick;
	switch (state)
	{
	case CF1_STATE_EXPLODE :
		timer += ttime;
		if (timer >= 100) // 1 сек для задержки при подрыве танка игрока
		{
			timer = 0;
			state = CF1_STATE_MOVE;
		}
		break;
	case CF1_STATE_MOVE :
		if (Step())
		{
			cur_x = end_x;
			cur_y = end_y;
			state = CF1_STATE_BIRTH;
		}
		break;
	case CF1_STATE_BIRTH :
		timer += ttime;
		if (timer >= 100) // 1 сек задержки перед рождением танка игрока
		{
			Init();
			return TRUE;
		}
		break;
	}
	return FALSE;
}

float CameraFocus1::GetX()
{
	return cur_x;
}

float CameraFocus1::GetY()
{
	return cur_y;
}

void CameraFocus1::FillDirection()
{
	if (end_x > beg_x)
		isXInc = TRUE;
	else if (end_x == beg_x)
		isXNone = TRUE;
	if (end_y > beg_y)
		isYInc = TRUE;
	else if (end_y == beg_y)
		isYNone = TRUE;
}

BOOLEAN CameraFocus1::Step()
{
	if (isXNone && isYNone)
		return TRUE;
	else if (isXNone)
		StepY();
	else if (isYNone)
		StepX();
	else
		StepXY();
	if (TestEnd())
		return TRUE;
	else
		return FALSE;
}

void CameraFocus1::StepX()
{
	if (isXInc)
		cur_x += CF1_STEP;
	else
		cur_x -= CF1_STEP;
}

void CameraFocus1::StepY()
{
	if (isYInc)
		cur_y += CF1_STEP;
	else
		cur_y -= CF1_STEP;
}

void CameraFocus1::StepXY()
{
	float tx, ty;
	BOOLEAN xplus, yplus;
	if (cur_x > end_x)
	{
		tx = cur_x - end_x;
		xplus = FALSE;
	}
	else
	{
		tx = end_x - cur_x;
		xplus = TRUE;
	}
	if (cur_y > end_y)
	{
		ty = cur_y - end_y;
		yplus = FALSE;
	}
	else
	{
		ty = end_y - cur_y;
		yplus = TRUE;
	}
	if (xplus)
		cur_x = cur_x + CF1_STEP * (tx / float(sqrt(tx * tx + ty * ty)));
	else
		cur_x = cur_x - CF1_STEP * (tx / float(sqrt(tx * tx + ty * ty)));
	if (yplus)
		cur_y = cur_y + CF1_STEP * (ty / float(sqrt(tx * tx + ty * ty)));
	else
		cur_y = cur_y - CF1_STEP * (ty / float(sqrt(tx * tx + ty * ty)));
}

BOOLEAN CameraFocus1::TestEnd()
{
	BOOLEAN result = FALSE;
	if (isXNone)
		result = TestY();
	else if (isYNone)
		result = TestX();
	else
		result = ((TestX()) || (TestY()));
	return result;
}

BOOLEAN CameraFocus1::TestX()
{
	BOOLEAN result = FALSE;
	if (cur_x > end_x)
		result = ((cur_x - end_x) <= CF1_STEP);
	else
		result = ((end_x - cur_x) <= CF1_STEP);
	return result;
}

BOOLEAN CameraFocus1::TestY()
{
	BOOLEAN result = FALSE;
	if (cur_y > end_y)
		result = ((cur_y - end_y) <= CF1_STEP);
	else
		result = ((end_y - cur_y) <= CF1_STEP);
	return result;
}

void CameraFocus1::ReloadTime(DWORD tick)
{
	locTime = tick;
}

