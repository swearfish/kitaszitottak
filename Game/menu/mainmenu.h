/*
	game/menu/mainmenu.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __MAINMENU_H__
#define __MAINMENU_H__

#include "../scenemgr.h"

class MainMenuScene: public CGameScene
{
private:
	CEGUI::Window *MainMenu;
	CEGUI::Imageset  *iMenu1,*iMenu2,*iHeader, *iLoading;
	CEGUI::StaticImage *Header,*Loading;
	CEGUI::PushButton *MenuBtn[4];
	Camera *myCamera;
	AnimationState* ans;
	ParticleSystem *effect;
	SceneNode *node;
	int loadingnum;
	bool Loaded;
	void Load();
public:
	//~MainMenuScene();
	MainMenuScene(SceneManager *SceneMan):CGameScene(SceneMan){Loaded = false;loadingnum=0;iLoading=NULL;}
	void OnEnter();
	void OnLeave();
	void OnMouseDown(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnMouseUp(int Btn);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
	void OnRender(const FrameEvent& evt);
	bool HandleButtons(const CEGUI::EventArgs &E);
	void KillMenu();
	CEGUI::Imageset  *getSharedImgset(){	return iMenu2;	}
};

#endif