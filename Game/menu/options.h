/*
	game/menu/options.h

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __OPTIONS_H__
#define __OPTIONS_H__

#include "../scenemgr.h"

class OptionsScene: public CGameScene
{
private:
	CEGUI::Window *Options, *OptionsMainWnd, *Dummy[3];
	CEGUI::Imageset *iOptionsMain, *iShadows;//, *iBright;
	CEGUI::StaticImage *OptionsMain, *ShadowsBg, *Shadows[3];//, *BrightBg;
	CEGUI::StaticImage *BarBtn[40];//*BarBtn[50];
	CEGUI::PushButton *BackBtn;
	int numshadows, effects, gameplay, scroll, music, /*brightness,*/lastshadows;
	bool nologo;
	bool HandleBars(const CEGUI::EventArgs &E);
	bool HandleBarsMove(const CEGUI::EventArgs &E);
	bool HandleBack(const CEGUI::EventArgs &E);
	bool HandleShadows(const CEGUI::EventArgs &E);
	void ApplyCfg();
	void SaveCfg();
public:
	OptionsScene(SceneManager *SceneMan):CGameScene(SceneMan)
	{
	  	effects = 9;
		music = 9;
		scroll = 4;
		gameplay = 4;
		numshadows = 0;
		//brightness = 4;
		lastshadows = 0;
		nologo = false;
	}
	void OnEnter();
	void OnLeave();
	void OnMouseDown(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnMouseUp(int Btn);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);
	void OnRender(const FrameEvent& evt);
	void LoadCfg();
	float getScrollSpeed();
	float getGameSpeed();
	void ApplySettings();
	bool getNologo(){return nologo;}
};

#endif