#include "afx.h"
#include "endscene.h"
#include "../ui/ui.h"

using namespace CEGUI;

void EndScene::OnEnter()
{
	Camera*	mycam = SceneMgr->getCamera("PlayerCam");
	mycam->setPosition(Ogre::Vector3(-1500,0,600));
	mycam->lookAt(Ogre::Vector3(-1500,25,550));
	CEGUI::MouseCursor::getSingleton().hide();
	if(iswin)
		iEnd = ImagesetManager::getSingleton().createImagesetFromImageFile("EndImgset", "win.jpg");
	else
		iEnd = ImagesetManager::getSingleton().createImagesetFromImageFile("EndImgset", "loose.jpg");
	iEnd->setNativeResolution(Size(800,600));

	EndMain = WindowManager::getSingleton().createWindow("DefaultWindow", "EndingScreen");
	GUI::getSystem()->setGUISheet(EndMain);

	EndImg = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "EndBg");
	EndMain->addChildWindow( EndImg );
	EndImg->setPosition( Point( 0, 0));
	EndImg->setSize( Size( 1, 1));
	EndImg->setImage(&iEnd->getImage("full_image"));
	EndImg->setBackgroundEnabled(false);
	EndImg->setFrameEnabled(false);
	/*redraw = false;
	CEGUI::MouseCursor::getSingleton().hide();
	GUI::getSystem()->signalRedraw();*/
}
void EndScene::OnLeave()
{
	WindowManager::getSingleton().destroyWindow(EndImg);
	GUI::getSystem()->setGUISheet(NULL);
	WindowManager::getSingleton().destroyWindow(EndMain);
	ImagesetManager::getSingleton().destroyImageset(iEnd);
	CEGUI::MouseCursor::getSingleton().show();
}
void EndScene::OnMouseDown(int Btn)
{
}
void EndScene::OnMouseMove(float X, float Y, float dx, float dy)
{
}

void EndScene::OnMouseUp(int Btn)
{
}

void EndScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
	CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
}

void EndScene::OnRender(const FrameEvent& evt)
{
	/*if (redraw)
		CGameSceneManager::getSingleton().GotoScene(L"GameScene");
	else
		redraw = true;*/
}