/*
	game/menu/options.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#include "afx.h"
#include "options.h"
#include "../ui/ui.h"
#include "mainmenu.h"
#include "../soundengine.h"

using namespace CEGUI;

void OptionsScene::OnEnter()
{

	CEGUI::String fn= "full_image";
	iOptionsMain = ImagesetManager::getSingleton().createImagesetFromImageFile("OptionsMainImg", "options.tga");
	iOptionsMain->setNativeResolution(Size(800,600));
	iShadows = ImagesetManager::getSingleton().createImagesetFromImageFile("Shadows", "optionsbg.tga");
	iShadows->setNativeResolution(Size(800,600));
	/*iBright = ImagesetManager::getSingleton().createImagesetFromImageFile("Bright", "brightness.tga");
	iBright->setNativeResolution(Size(800,600));*/


	Options = WindowManager::getSingleton().createWindow("DefaultWindow", "OptionsScreen");
	GUI::getSystem()->setGUISheet(Options);
	/**Options->setPosition(Point(0.0f,0.0f));
	Options->setSize(Size(1.0f,1.0f));
	GUI::getRoot()->addChildWindow( Options );*/

	OptionsMainWnd = WindowManager::getSingleton().createWindow("DefaultWindow", "OptionsMainWnd");
	OptionsMainWnd->setPosition(Point(ABSPOSX(265.0f), ABSPOSY(195.0f)));
	OptionsMainWnd->setSize(Size(ABSPOSX(630.0f), ABSPOSY(466.0f)));
	Options->addChildWindow( OptionsMainWnd );

	OptionsMain = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "OptionsMain");
	OptionsMainWnd->addChildWindow( OptionsMain );
	OptionsMain->setPosition( Point( 0, 0));
	OptionsMain->setSize( Size( 1, 1));
	OptionsMain->setImage(&iOptionsMain->getImage(fn));
	OptionsMain->setBackgroundEnabled(false);
	OptionsMain->setFrameEnabled(false);

	CEGUI::Imageset *sharedimg = ((MainMenuScene*)CGameSceneManager::getSingleton().getScene(L"MainMenuScene"))->getSharedImgset();
	char str[128];
	int i;
	for (i = 0; i<40; ++i)
	{
		sprintf(str,"OptionsBar %d",i);
		BarBtn[i] = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", str);
		OptionsMain->addChildWindow(BarBtn[i]);
		if (i<10)
			BarBtn[i]->setPosition( Point(RELPOS(74.0f+i*34.0f, 630.0f),RELPOS(104.0f,466.0f)));
		else if(i<20)
			BarBtn[i]->setPosition( Point(RELPOS(75.0f+(i-10)*34.0f, 630.0f),RELPOS(170.0f,466.0f)));
		else if(i<30)
			BarBtn[i]->setPosition( Point(RELPOS(75.0f+(i-20)*34.0f, 630.0f),RELPOS(245.0f,466.0f)));
		else
			BarBtn[i]->setPosition( Point(RELPOS(75.0f+(i-30)*34.0f, 630.0f),RELPOS(341.0f,466.0f)));
		BarBtn[i]->setSize( Size(RELPOS(22.0f, 630.0f),RELPOS(8.0f,466.0f)));
		BarBtn[i]->setImage(&sharedimg->getImage("bar_btn"));
		BarBtn[i]->setBackgroundEnabled(false);
		BarBtn[i]->setFrameEnabled(false);
		BarBtn[i]->subscribeEvent(
			Window::EventMouseButtonDown, 
			Event::Subscriber(&OptionsScene::HandleBars, this));
		BarBtn[i]->subscribeEvent(
			Window::EventMouseMove, 
			Event::Subscriber(&OptionsScene::HandleBarsMove, this));
	}

	/*BrightBg = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "BrightBg");
	Options->addChildWindow( BrightBg );
	BrightBg->setPosition( Point( ABSPOSX(921), ABSPOSY(195)));
	BrightBg->setSize( Size( ABSPOSX(103), ABSPOSY(542)));
	BrightBg->setImage(&iBright->getImage(fn));
	BrightBg->setBackgroundEnabled(false);
	BrightBg->setFrameEnabled(false);

	for (i = 40; i<50; ++i)
	{
		sprintf(str,"OptionsBar %d",i);
		BarBtn[i] = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", str);
		BrightBg->addChildWindow(BarBtn[i]);
		BarBtn[i]->setPosition( Point(RELPOS(53.0f, 103.0f),RELPOS(70.0f+(i-40)*34.0f,542.0f)));
		BarBtn[i]->setSize( Size(RELPOS(8.0f, 103.0f),RELPOS(22.0f,542.0f)));
		BarBtn[i]->setImage(&sharedimg->getImage("barvert_btn"));
		BarBtn[i]->setBackgroundEnabled(false);
		BarBtn[i]->setFrameEnabled(false);
		BarBtn[i]->subscribeEvent(
			Window::EventMouseButtonDown, 
			Event::Subscriber(&OptionsScene::HandleBars, this));
		BarBtn[i]->subscribeEvent(
			Window::EventMouseMove, 
			Event::Subscriber(&OptionsScene::HandleBarsMove, this));
	}*/

	ShadowsBg = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "ShadowsBg");
	Options->addChildWindow( ShadowsBg );
	ShadowsBg->setPosition( Point( ABSPOSX(20), ABSPOSY(195)));
	ShadowsBg->setSize( Size( ABSPOSX(226), ABSPOSY(308)));
	ShadowsBg->setImage(&iShadows->getImage("full_image"));
	ShadowsBg->setBackgroundEnabled(false);
	ShadowsBg->setFrameEnabled(false);

	for(i=0; i<3; ++i)
	{
		sprintf(str,"Shadows %d",i);
		Shadows[i] = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", str);
		ShadowsBg->addChildWindow( Shadows[i] );
		sprintf(str,"switch_%d",i+1);
		Shadows[i]->setImage(&sharedimg->getImage(str));
		Shadows[i]->setBackgroundEnabled(false);
		Shadows[i]->setFrameEnabled(false);

		Shadows[i]->hide();
		Shadows[i]->subscribeEvent(
			Window::EventMouseClick, 
			Event::Subscriber(&OptionsScene::HandleShadows, this));
		sprintf(str,"ShadowsDummy %d",i);
		Dummy[i] = WindowManager::getSingleton().createWindow("DefaultWindow", str);
		ShadowsBg->addChildWindow(Dummy[i]);
		Dummy[i]->subscribeEvent(
			Window::EventMouseClick, 
			Event::Subscriber(&OptionsScene::HandleShadows, this));
	}
	Shadows[0]->setPosition( Point( RELPOS(72,226), RELPOS(131,308)));
	Shadows[0]->setSize( Size( RELPOS(88,226), RELPOS(85,308)));
	Dummy[0]->setPosition( Point( RELPOS(6,226), RELPOS(175,308)));
	Dummy[0]->setSize( Size( RELPOS(100,226), RELPOS(125,308)));
	Shadows[1]->setPosition( Point( RELPOS(76,226), RELPOS(115,308)));
	Shadows[1]->setSize( Size( RELPOS(77,226), RELPOS(100,308)));
	Dummy[1]->setPosition( Point( RELPOS(30,226), RELPOS(60,308)));
	Dummy[1]->setSize( Size( RELPOS(150,226), RELPOS(60,308)));
	Shadows[2]->setPosition( Point( RELPOS(69,226), RELPOS(129,308)));
	Shadows[2]->setSize( Size( RELPOS(87,226), RELPOS(87,308)));
	Dummy[2]->setPosition( Point( RELPOS(115,226), RELPOS(175,308)));
	Dummy[2]->setSize( Size( RELPOS(100,226), RELPOS(125,308)));

	/*numshadows=0;
	Shadows[0]->show();*/


	RenderableImage img;
	img.setHorzFormatting(RenderableImage::HorzStretched);
	img.setVertFormatting(RenderableImage::VertStretched);
	img.setImage(&sharedimg->getImage("back_up"));
	BackBtn = (PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button","Options Back");
	Options->addChildWindow(BackBtn);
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
			Event::Subscriber(&OptionsScene::HandleBack, this));
	ApplyCfg();
}

void OptionsScene::OnLeave()
{
	SaveCfg();
	int i;
	for (i=0; i<40; ++i)//brightnessnél 50
		WindowManager::getSingleton().destroyWindow(BarBtn[i]);
	WindowManager::getSingleton().destroyWindow(BackBtn);
	for (i=0; i<3; ++i)
		WindowManager::getSingleton().destroyWindow(Shadows[i]);
	WindowManager::getSingleton().destroyWindow(ShadowsBg);
	//WindowManager::getSingleton().destroyWindow(BrightBg);
	WindowManager::getSingleton().destroyWindow(OptionsMain);
	WindowManager::getSingleton().destroyWindow(OptionsMainWnd);
	GUI::getSystem()->setGUISheet(NULL);
	WindowManager::getSingleton().destroyWindow(Options);
	ImagesetManager::getSingleton().destroyImageset(iOptionsMain);
	ImagesetManager::getSingleton().destroyImageset(iShadows);
	//ImagesetManager::getSingleton().destroyImageset(iBright);
}

bool OptionsScene::HandleShadows(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	if(WE.window == Shadows[0] || WE.window == Dummy[1])
	{
		Shadows[0]->hide();
		Shadows[2]->hide();
		Shadows[1]->show();
		numshadows = 1;
	}
	else if(WE.window == Shadows[1] || WE.window == Dummy[2])
	{
		Shadows[1]->hide();
		Shadows[0]->hide();
		Shadows[2]->show();
		numshadows = 2;
	}
	else if(WE.window == Shadows[2] || WE.window == Dummy[0])
	{
		Shadows[2]->hide();
		Shadows[1]->hide();
		Shadows[0]->show();
		numshadows = 0;
	}
	else
		return false;
	return true;
}

bool OptionsScene::HandleBack(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	if (WE.window == BackBtn)
	{
		CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
		return true;
	}
	return false;
}

bool OptionsScene::HandleBars(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	for (int i=0; i<40; ++i)//brightnessnél 50
	{
		if(BarBtn[i] == WE.window)
		{
			int j = i%10;
			for (int k = i-j; k<=i; ++k)
				BarBtn[k]->setAlpha(1);
			for (int k = i+1; k<i-j+10; ++k)
				BarBtn[k]->setAlpha(0);
			if(i<10)
			{
				effects = j;
				SoundEngine::getSingleton().setSampleDefaultVol((255*effects)/9);
			}
			else if(i<20)
			{
				music = j;
				SoundEngine::getSingleton().setMusicVol((255*music)/9);
			}
			else if(i<30)
			{
				scroll = j;
			}
			else if(i<40)
			{
				gameplay = j;
			}
			/*else
			{
				brightness = j;
			}*/
			return true;
		}
	}
	return false;
}

bool OptionsScene::HandleBarsMove(const CEGUI::EventArgs &E)
{
	const MouseEventArgs &ME = (const MouseEventArgs &)E;
	if (ME.sysKeys == LeftMouse)
		return HandleBars(E);
	return false;
}

void OptionsScene::OnMouseDown(int Btn)
{
}

void OptionsScene::OnMouseMove(float X, float Y, float dx, float dy)
{
}

void OptionsScene::OnMouseUp(int Btn)
{
}

void OptionsScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
	if (Code == KC_ESCAPE)
		CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
}

void OptionsScene::OnRender(const FrameEvent& evt)
{
}

void OptionsScene::ApplyCfg()
{
	int i;
	for(i=0; i<10; ++i)
		if (i<=effects)
			BarBtn[i]->setAlpha(1);
		else
			BarBtn[i]->setAlpha(0);
	for(i=10; i<20; ++i)
		if (i<=10+music)
			BarBtn[i]->setAlpha(1);
		else
			BarBtn[i]->setAlpha(0);
	for(i=20; i<30; ++i)
		if (i<=20+scroll)
			BarBtn[i]->setAlpha(1);
		else
			BarBtn[i]->setAlpha(0);
	for(i=30; i<40; ++i)
		if (i<=30+gameplay)
			BarBtn[i]->setAlpha(1);
		else
			BarBtn[i]->setAlpha(0);
	/*for(i=40; i<50; ++i)
		if (i<=40+brightness)
			BarBtn[i]->setAlpha(1);
		else
			BarBtn[i]->setAlpha(0);*/
	switch(numshadows)
	{
	case 1:
		Shadows[0]->hide();
		Shadows[2]->hide();
		Shadows[1]->show();
		break;
	case 2:
		Shadows[0]->hide();
		Shadows[1]->hide();
		Shadows[2]->show();
		break;
	default:
		Shadows[1]->hide();
		Shadows[2]->hide();
		Shadows[0]->show();
	}
}

void OptionsScene::LoadCfg()
{
	FILE* f = fopen("kitaszitottak.cfg","rt");
	if(f)
	{
		fscanf(f,"EffesVol=%d\n",&effects);
		fscanf(f,"MusicVol=%d\n",&music);
		fscanf(f,"Scroll=%d\n",&scroll);
		fscanf(f,"Gameplay=%d\n",&gameplay);
		fscanf(f,"Shadows=%d\n",&numshadows);
		//fscanf(f,"Brightness=%d\n",&brightness);
		int temp=0;
		fscanf(f,"Nologo=%d\n",&temp);
		nologo = (temp!=0);
		fclose(f);
	}
	effects = effects < 0 ? 0 : effects;
	effects = effects > 9 ? 9 : effects;
	music = music < 0 ? 0 : music;
	music = music > 9 ? 9 : music;
	scroll = scroll < 0 ? 0 : scroll;
	scroll = scroll > 9 ? 9 : scroll;
	gameplay = gameplay < 0 ? 0 : gameplay;
	gameplay = gameplay > 9 ? 9 : gameplay;
	numshadows = numshadows < 0 ? 0 : numshadows;
	numshadows = numshadows > 2 ? 2 : numshadows;
	/*brightness = brightness < 0 ? 0 : brightness;
	brightness = brightness > 9 ? 9 : brightness;*/
	ApplySettings();
	//set shadows, brightness
}

void OptionsScene::ApplySettings()
{
	SoundEngine::getSingleton().setSampleDefaultVol((255*effects)/9);
	SoundEngine::getSingleton().setMusicVol((255*music)/9);
	switch(numshadows)
	{
	case 1:		SceneMgr->setShadowTechnique( SHADOWTYPE_TEXTURE_MODULATIVE ); break;
	case 2:		SceneMgr->setShadowTechnique( SHADOWTYPE_STENCIL_MODULATIVE ); break;
	default:	SceneMgr->setShadowTechnique( SHADOWTYPE_NONE ); 
	}
	lastshadows = numshadows;
}

float OptionsScene::getScrollSpeed()
{
	return 0.5+1.5*scroll/9.0;
}

float OptionsScene::getGameSpeed()
{
	return 0.5+1.5*gameplay/9.0;
}

void OptionsScene::SaveCfg()
{
	effects = 9;
	music = 9;
	scroll = 9;
	gameplay = 9;
//	brightness = 9;
	int i;
	for(i=0; i<10; ++i)
		if (BarBtn[i]->getAlpha()==0)
		{
			effects = i-1;
			break;
		}
	for(i=10; i<20; ++i)
		if (BarBtn[i]->getAlpha()==0)
		{
			music = i-11;
			break;
		}
	for(i=20; i<30; ++i)
		if (BarBtn[i]->getAlpha()==0)
		{
			scroll = i-21;
			break;
		}
	for(i=30; i<40; ++i)
		if (BarBtn[i]->getAlpha()==0)
		{
			gameplay = i-31;
			break;
		}
	if(numshadows!=lastshadows)
	{
		//((MainMenuScene*)CGameSceneManager::getSingleton().getScene(L"MainMenuScene"))->ReloadGeom();		
		ApplySettings();
	}

	/*for(i=40; i<50; ++i)
		if (BarBtn[i]->getAlpha()==0)
		{
			brightness = i-41;
			float temp = brightness/9;
			
			Light *light = SceneMgr->getLight("Sun");
			float mindiff = 0;
			float diffdiff = 0;
			float minamb= 0;
			float diffamb = 0;
			light->setDiffuseColour(mindiff+diffdiff*temp, mindiff+diffdiff*temp, mindiff+diffdiff*temp);
			SceneMgr->setAmbientLight(ColourValue(minamb+diffamb*temp, minamb+diffamb*temp, minamb+diffamb*temp));
			SceneMgr
			light->setSpecularColour( 0.0, 0.0, 0.0); 
			TexturePtr tex = TextureManager::getSingleton().getByName("terrain_texture.jpg");
			if(!tex.isNull())
			{
				tex->setGamma(temp);
				tex->reload();
			}
			tex = TextureManager::getSingleton().getByName("terrain_detail.jpg");
			if(!tex.isNull())
			{
				tex->setGamma(temp);
				tex->reload();
			}*/
			/*MaterialPtr mat = MaterialManager::getSingleton().getByName("TerrainSceneManager/Terrain");
			mat->load();*/
			/*TextureManager::getSingleton().remove();
			TextureManager::getSingleton().load("terrain_texture.jpg",ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
			TEX_TYPE_2D,-1,temp);
			TextureManager::getSingleton().remove("terrain_detail.jpg");
			TextureManager::getSingleton().load("terrain_detail.jpg",ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
			TEX_TYPE_2D,-1,temp);*/
			/*
			const String& name, const String& group, 
            TextureType texType = TEX_TYPE_2D, int numMipmaps = -1, 
            Real gamma = 1.0f
			*/
			/*TextureManager::ResourceMapIterator it = 
				TextureManager::getSingleton().getResourceIterator();
			while(it.hasMoreElements)
			{
				ResourceHandle temp = it.getNextKey();

			}
			break;
		}*/
	FILE* f = fopen("kitaszitottak.cfg","wt");
	if(f)
	{
		fprintf(f,"EffesVol=%d\n",effects);
		fprintf(f,"MusicVol=%d\n",music);
		fprintf(f,"Scroll=%d\n",scroll);
		fprintf(f,"Gameplay=%d\n",gameplay);
		fprintf(f,"Shadows=%d\n",numshadows);
		//fprintf(f,"Brightness=%d\n",brightness);
		if(nologo)
			fprintf(f,"Nologo=1\n");
		else
			fprintf(f,"Nologo=0\n");
		fclose(f);
	}
}