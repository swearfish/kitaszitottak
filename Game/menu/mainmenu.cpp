/*
	game/menu/mainmenu.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/


#include "afx.h"
#include "mainmenu.h"
#include "../ui/ui.h"
#include "../listener.h"
#include "../soundengine.h"
#include "options.h"

//MainMenuScene(SceneManager *SceneMan){	Registered = false;	SceneMgr = SceneMan;	}
//~MainMenuScene();
using namespace CEGUI;

const char *MenuNames[4]={"newgame","options","credits","quit"};
const float FACTOR = 4.0/3.0;

void MainMenuScene::Load()
{
	if (Loaded)
		return;
	SceneMgr->setAmbientLight(ColourValue(0.5, 0.5, 0.5));
	SceneMgr->setShadowTextureSize( 1024 );
	SceneMgr->setShadowFarDistance(500);
	SceneMgr->setShadowDirLightTextureOffset(0.7);
	Light *light = SceneMgr->createLight( "Sun" );
	light->setType( Light::LT_DIRECTIONAL );
	light->setDirection(-0.75,-0.6,-0.75);
	light->setCastShadows(true);
	//light->setPosition( Vector3(80, 270, -190) );
	light->setDiffuseColour( 0.5, 0.5, 0.5 );
	light->setSpecularColour( 1.0, 1.0, 1.0 ); 

	myCamera = SceneMgr->getCamera("PlayerCam");
	/*
	11,130,80,1

	*/
    SceneMgr->setSkyDome(true, "SkyBox", 5, 8);

	SoundEngine::getSingleton().ClearPlayList();
	SoundEngine::getSingleton().AddtoPlayList("sound\\music\\menu.ogg");
	SoundEngine::getSingleton().PlayMusic(true);

	myCamera->setPosition(Ogre::Vector3(385*FACTOR,125,230.0f+80*FACTOR));
	myCamera->lookAt(Ogre::Vector3(385*FACTOR,50,80*FACTOR));

	node = SceneMgr->getRootSceneNode()->createChildSceneNode("MenuRoot");
	Entity* ent = SceneMgr->createEntity("Menu Mesh 1","heroessquare.mesh");
	effect = ParticleSystemManager::getSingleton().createSystem("hosoktere_menu", "shield");
	node->attachObject(effect);
	node->attachObject(ent);
	node->setPosition(Ogre::Vector3(385*FACTOR+FACTOR/2,0.03f,45*FACTOR+FACTOR/2));

	node = SceneMgr->getRootSceneNode()->createChildSceneNode("Muzeum");
	ent = SceneMgr->createEntity("Menu Mesh 2","museum.mesh");
	node->attachObject(ent);
	node->setPosition(Ogre::Vector3(270*FACTOR+FACTOR/2,0.01f,60*FACTOR+FACTOR/2));
	node->rotate(Ogre::Vector3(0.0,1.0,0.0),Radian(3.14f));

	node = SceneMgr->getRootSceneNode()->createChildSceneNode("Csarnok");
	ent = SceneMgr->createEntity("Menu Mesh 3","csarnok.mesh");
	node->attachObject(ent);
	node->setPosition(Ogre::Vector3(505*FACTOR+FACTOR/2,0.01f,60*FACTOR+FACTOR/2));
	node->scale(1.25,1.25,1.25);



	iHeader = ImagesetManager::getSingleton().createImagesetFromImageFile("MainHeader", "mainheader.tga");
	iHeader->setNativeResolution(Size(800,600));
	iMenu1 = ImagesetManager::getSingleton().createImageset("mainbuttons1.imageset");
	iMenu2 = ImagesetManager::getSingleton().createImageset("mainbuttons2.imageset");

	MainMenu = WindowManager::getSingleton().createWindow("DefaultWindow", "MainMenu");
	/*MainMenu->setPosition(Point(0.0f,0.0f));
	MainMenu->setSize(Size(1.0f,1.0f));
	GUI::getRoot()->addChildWindow( MainMenu );*/


	Header = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "Header");
	MainMenu->addChildWindow( Header );
	Header->setPosition( Point( ABSPOSX(76.0f), ABSPOSY(17.0f) ) );
	Header->setSize( Size( ABSPOSX(831.0f), ABSPOSY(120.0f) ) );
	Header->setImage(&iHeader->getImage("full_image"));
	Header->setBackgroundEnabled(false);
	Header->setFrameEnabled(false);
	Header->setEnabled(false);

	Loading = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "Loading");
	GUI::getRoot()->addChildWindow( Loading );
	Loading->setPosition( Point( 0,0 ) );
	Loading->setSize( Size( 1,1 ) );
	Loading->setBackgroundEnabled(false);
	Loading->setFrameEnabled(false);
	Loading->setEnabled(false);
	Loading->hide();

	RenderableImage img;
	img.setHorzFormatting(RenderableImage::HorzStretched);
	img.setVertFormatting(RenderableImage::VertStretched);
	int i;
	char s[128];
	for(i=0; i<4; ++i)
	{		
		sprintf(s,"MainMenuBtn %s",MenuNames[i]);
		MenuBtn[i] = (PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button",s);
		MainMenu->addChildWindow(MenuBtn[i]);
		MenuBtn[i]->setPosition(Point(ABSPOSX(20.0f),ABSPOSY(513.0f+i*41.0f)));
		MenuBtn[i]->setSize(Size(ABSPOSX(212.0f),ABSPOSY(31.0f)));
		//MenuBtn[i]->setSize(Size(ABSPOSX(21.0f),ABSPOSY(22.0f)));
		MenuBtn[i]->setStandardImageryEnabled(false);
		MenuBtn[i]->setCustomImageryAutoSized(true);
		sprintf(s,"%s_up",MenuNames[i]);
		if (i==1 || i==2)
			img.setImage(&iMenu1->getImage(s));
		else
			img.setImage(&iMenu2->getImage(s));
		MenuBtn[i]->setNormalImage(&img);
		MenuBtn[i]->setHoverImage(&img);
		sprintf(s,"%s_down",MenuNames[i]);
		if (i==0)
			img.setImage(&iMenu2->getImage(s));
		else
			img.setImage(&iMenu1->getImage(s));
		MenuBtn[i]->setPushedImage(&img);
		MenuBtn[i]->subscribeEvent(
			PushButton::EventClicked, 
			Event::Subscriber(&MainMenuScene::HandleButtons, this));

	}
	//MainMenu->hide();
	Loaded = true;
}

void MainMenuScene::KillMenu()
{
	if(!Loaded)
		return;
	WindowManager::getSingleton().destroyWindow(Header);
	for(int i=0; i<4; ++i)
	{
		WindowManager::getSingleton().destroyWindow(MenuBtn[i]);
	}
	WindowManager::getSingleton().destroyWindow(Loading);
	WindowManager::getSingleton().destroyWindow(MainMenu);
	ImagesetManager::getSingleton().destroyImageset(iHeader);
	if (iLoading)
		ImagesetManager::getSingleton().destroyImageset(iLoading);
	iLoading = NULL;
	ImagesetManager::getSingleton().destroyImageset(iMenu1);
	ImagesetManager::getSingleton().destroyImageset(iMenu2);
	SceneMgr->setSkyDome(false, "SkyBox");
	node->detachAllObjects();
	SceneMgr->getRootSceneNode()->removeAndDestroyChild("MenuRoot");
	SceneMgr->getRootSceneNode()->removeAndDestroyChild("Muzeum");
	SceneMgr->getRootSceneNode()->removeAndDestroyChild("Csarnok");
	ParticleSystemManager::getSingleton().destroySystem(effect);
	SceneMgr->removeAllEntities();
	SceneMgr->removeAllLights();
	Loaded = false;
}

void MainMenuScene::OnEnter()
{
	if (!iLoading)
		srand(GetTickCount());
	if (loadingnum==0)
		loadingnum=1+rand()%3;
	Load();
	GUI::getSystem()->setGUISheet(MainMenu);
	MainMenu->show();
}

void MainMenuScene::OnLeave()
{
	if(Loaded)
		MainMenu->hide();
}

bool MainMenuScene::HandleButtons(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	if (WE.window == MenuBtn[0])
	{
		char s[32];
		sprintf(s,"loading%d.jpg",loadingnum);
		if (!iLoading)
		{
			iLoading = ImagesetManager::getSingleton().createImagesetFromImageFile("LoadingScreen", s);
			iLoading->setNativeResolution(Size(800,600));
		}
		Loading->setImage(&iLoading->getImage("full_image"));
		GUI::getSystem()->setGUISheet(GUI::getRoot());
		Loading->show();
		int temp=1+rand()%3;
		if (temp!=loadingnum)
			loadingnum = temp;
		else
		{
			if(rand()%2)
				++loadingnum;
			else
				--loadingnum;
			loadingnum = loadingnum < 1 ? 3 : loadingnum;
			loadingnum = loadingnum > 3 ? 1 : loadingnum;
		}
		CGameSceneManager::getSingleton().GotoScene(L"LoadingScene");
	}
	else if(WE.window == MenuBtn[1])
		CGameSceneManager::getSingleton().GotoScene(L"OptionsScene");
	else if(WE.window == MenuBtn[2])
		CGameSceneManager::getSingleton().GotoScene(L"AboutScene");
	else if(WE.window == MenuBtn[3])
	{
		KillMenu();
		MyFrameListener::requestShutdown();
	}
	else
		return false;
	return true;
}

void MainMenuScene::OnMouseDown(int Btn)
{
}

void MainMenuScene::OnMouseMove(float X, float Y, float dx, float dy)
{
}

void MainMenuScene::OnMouseUp(int Btn)
{
}

void MainMenuScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
}

void MainMenuScene::OnRender(const FrameEvent& evt)
{
	//ans->addTime(evt.timeSinceLastFrame);
}