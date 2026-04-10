/*
	game/menu/loading.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#include "afx.h"
#include "loading.h"
#include "mainmenu.h"
#include "../ui/ui.h"

void LoadingScene::OnEnter()
{
	Camera*	mycam = SceneMgr->getCamera("PlayerCam");
	mycam->setPosition(Ogre::Vector3(-1500,0,600));
	mycam->lookAt(Ogre::Vector3(-1500,25,550));
	redraw = false;
	CEGUI::MouseCursor::getSingleton().hide();
	GUI::getSystem()->signalRedraw();
}
void LoadingScene::OnLeave()
{
	((MainMenuScene*)CGameSceneManager::getSingleton().getScene(L"MainMenuScene"))->KillMenu();
}
void LoadingScene::OnMouseDown(int Btn)
{
}
void LoadingScene::OnMouseMove(float X, float Y, float dx, float dy)
{
}

void LoadingScene::OnMouseUp(int Btn)
{
}

void LoadingScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
}

void LoadingScene::OnRender(const FrameEvent& evt)
{
	if (redraw)
		CGameSceneManager::getSingleton().GotoScene(L"GameScene");
	else
		redraw = true;
}