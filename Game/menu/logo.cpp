/*
	game/menu/logo.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#include "afx.h"
#include "logo.h"
#include "../ui/ui.h"

using namespace CEGUI;

void LogoScene::OnEnter()
{
	//Pozícionáljunk a nagy feketeségre :)
	Camera*	mycam = SceneMgr->getCamera("PlayerCam");
	mycam->setPosition(Ogre::Vector3(-1500,0,600));
	mycam->lookAt(Ogre::Vector3(-1500,25,550));

	iLogo = ImagesetManager::getSingleton().createImagesetFromImageFile("SFLogo", "sflogo.jpg");
	iLogo->setNativeResolution(Size(800,600));
	iCopyr = ImagesetManager::getSingleton().createImagesetFromImageFile("Copyright", "copyright.jpg");
	iCopyr->setNativeResolution(Size(800,600));

	Logo = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "LogoImg");
	GUI::getRoot()->addChildWindow( Logo );
	Logo->setPosition( Point( 0, 0) );
	Logo->setSize( Size( 1, 1) );
	Logo->setImage(&iLogo->getImage("full_image"));
	Logo->setBackgroundEnabled(false);
	Logo->setFrameEnabled(false);
	//Logo->setEnabled(false);
	Logo->setAlpha(0);
	//GUI::getSystem()->setGUISheet(Logo);
	CEGUI::MouseCursor::getSingleton().hide();

	Copyr = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "CopyRightImg");
	GUI::getRoot()->addChildWindow( Copyr );
	Copyr->setPosition( Point( 0, 0) );
	Copyr->setSize( Size( 1, 1) );
	Copyr->setImage(&iCopyr->getImage("full_image"));
	Copyr->setBackgroundEnabled(false);
	Copyr->setFrameEnabled(false);
	//Copyr->setEnabled(false);
	Copyr->setAlpha(0);
	Copyr->hide();

	Cnt = 0;
	state = 0;
}

void LogoScene::OnLeave()
{
	WindowManager::getSingleton().destroyWindow(Logo);
	WindowManager::getSingleton().destroyWindow(Copyr);
	ImagesetManager::getSingleton().destroyImageset(iLogo);
	ImagesetManager::getSingleton().destroyImageset(iCopyr);
	CEGUI::MouseCursor::getSingleton().show();
	//GUI::getSystem()->setGUISheet(GUI::getRoot());
}

void LogoScene::OnMouseDown(int Btn)
{
	/*if (state<2)
	{
		state = 2;
		Cnt = 0;
		Logo->setAlpha(1);
	} else
	if (state<5)
	{
		state = 5;
		Cnt = 0;
		Copyr->setAlpha(1);
	}*/
}

void LogoScene::OnMouseMove(float X, float Y, float dx, float dy)
{
}

void LogoScene::OnMouseUp(int Btn)
{
}

void LogoScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
	if (Code == KC_ESCAPE)
	{
		if(state<3)
		{
			//GUI::getSystem()->setGUISheet(Copyr);
			Logo->hide();
			Copyr->show();
			Cnt = 0;
			state = 3;
		}
		else
		{
			//Copyr->hide();
			state = 6;
		}
		
	}
	/*if (Code == KC_ESCAPE)
		state=6;
	if (state<2)
	{
		state = 2;
		Cnt = 0;
		Logo->setAlpha(1);
	} else
	if (state<5)
	{
		state = 5;
		Cnt = 0;
		Copyr->setAlpha(1);
	}*/
}

void LogoScene::OnRender(const FrameEvent& evt)
{
	Cnt += evt.timeSinceLastFrame;
	switch (state)
	{
	case 0:
		if (Cnt<=2)
			Logo->setAlpha(Cnt*0.5f);
		else
		{
			Logo->setAlpha(1.0f);
			Cnt = 0.0f;
			++state;
		}
		break;
	case 1:
	case 4:
		if (Cnt>2)
		{
			Cnt = 0;
			++state;
		}
		break;
	case 2:
		if (Cnt<=1)
			Logo->setAlpha(1.0f-Cnt);
		else
		{
			Logo->hide();
			Copyr->show();
			//GUI::getSystem()->setGUISheet(Copyr);
			Cnt = 0;
			++state;
		}
		break;
	case 3:
		if (Cnt<=2)
			Copyr->setAlpha(Cnt*0.5f);
		else
		{
			Copyr->setAlpha(1);
			Cnt = 0;
			++state;
		}
		break;
	case 5:
		if (Cnt<=1)
			Copyr->setAlpha(1.0f-Cnt);
		else
		{
			//Copyr->hide();
			++state;
		}
		break;
	default:
		CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
	}

}