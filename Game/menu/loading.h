/*
	game/menu/loading.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __LOADING_H__
#define __LOADING_H__

#include "../scenemgr.h"

class LoadingScene: public CGameScene
{
private:
	bool redraw;
public:
	LoadingScene(SceneManager *SceneMan):CGameScene(SceneMan)	{}
	void OnEnter();
	void OnLeave();
	void OnMouseDown(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnMouseUp(int Btn);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
	void OnRender(const FrameEvent& evt);
};

#endif