/*
	game/menu/about.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#include "afx.h"
#include "about.h"
#include "../ui/ui.h"
#include "mainmenu.h"

using namespace CEGUI;

void AboutScene::OnEnter()
{
	iCredits = ImagesetManager::getSingleton().createImagesetFromImageFile("CreditsImg", "credits.tga");
	iCredits->setNativeResolution(Size(800,600));
	Credits = WindowManager::getSingleton().createWindow("DefaultWindow", "CreditsScreen");
	GUI::getSystem()->setGUISheet(Credits);
	CreditsBg = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "OptionsMain");
	Credits->addChildWindow( CreditsBg );
	CreditsBg->setPosition( Point( ABSPOSX(150), ABSPOSY(100)));
	CreditsBg->setSize( Size( ABSPOSX(687), ABSPOSY(540)));
	CreditsBg->setImage(&iCredits->getImage("full_image"));
	CreditsBg->setBackgroundEnabled(false);
	CreditsBg->setFrameEnabled(false);

	CEGUI::Imageset *sharedimg = ((MainMenuScene*)CGameSceneManager::getSingleton().getScene(L"MainMenuScene"))->getSharedImgset();
	RenderableImage img;
	img.setHorzFormatting(RenderableImage::HorzStretched);
	img.setVertFormatting(RenderableImage::VertStretched);
	img.setImage(&sharedimg->getImage("back_up"));
	BackBtn = (PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button","Options Back");
	Credits->addChildWindow(BackBtn);
	BackBtn->setPosition(Point(ABSPOSX(20.0f),ABSPOSY(700.0f)));
	BackBtn->setSize(Size(ABSPOSX(212.0f),ABSPOSY(31.0f)));
	BackBtn->setStandardImageryEnabled(false);
	BackBtn->setCustomImageryAutoSized(true);
	BackBtn->setNormalImage(&img);
	BackBtn->setHoverImage(&img);
	img.setImage(&sharedimg->getImage("back_down"));
	BackBtn->setPushedImage(&img);
	BackBtn->subscribeEvent(
			PushButton::EventClicked, 
			Event::Subscriber(&AboutScene::HandleBack, this));
}

void AboutScene::OnLeave()
{
	WindowManager::getSingleton().destroyWindow(CreditsBg);
	WindowManager::getSingleton().destroyWindow(BackBtn);
	GUI::getSystem()->setGUISheet(NULL);
	WindowManager::getSingleton().destroyWindow(Credits);
	ImagesetManager::getSingleton().destroyImageset(iCredits);
}

bool AboutScene::HandleBack(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	if (WE.window == BackBtn)
	{
		CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
		return true;
	}
	return false;
}

void AboutScene::OnMouseDown(int Btn)
{
}

void AboutScene::OnMouseMove(float X, float Y, float dx, float dy)
{
}

void AboutScene::OnMouseUp(int Btn)
{
}

void AboutScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
	if (Code == KC_ESCAPE)
		CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
}

void AboutScene::OnRender(const FrameEvent& evt)
{
}