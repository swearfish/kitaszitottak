/*
	game/menu/about.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __ABOUT_H__
#define __ABOUT_H__

#include "../scenemgr.h"

class AboutScene: public CGameScene
{
private:
	CEGUI::Window *Credits;
	CEGUI::Imageset* iCredits;
	CEGUI::StaticImage* CreditsBg;
	CEGUI::PushButton* BackBtn;
public:
	AboutScene(SceneManager *SceneMan):CGameScene(SceneMan)	{}
	void OnEnter();
	void OnLeave();
	void OnMouseDown(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnMouseUp(int Btn);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
	void OnRender(const FrameEvent& evt);
	bool AboutScene::HandleBack(const CEGUI::EventArgs &E);
};

#endif