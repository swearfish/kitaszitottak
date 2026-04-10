/*
	game/menu/logo.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __LOGO_H__
#define __LOGO_H__

#include "../scenemgr.h"

class LogoScene: public CGameScene
{
private:
	CEGUI::StaticImage *Logo,*Copyr;
	CEGUI::Imageset  *iLogo,*iCopyr;
	float Cnt;
	int state;
public:
	LogoScene(SceneManager *SceneMan):CGameScene(SceneMan)	{}
	void OnEnter();
	void OnLeave();
	void OnMouseDown(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnMouseUp(int Btn);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
	void OnRender(const FrameEvent& evt);
};

#endif