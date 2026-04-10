/*
	game/ui/hud.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "ui.h"
#include "../universe/scenario.h"
#include "hud.h"
#include "../scenemgr.h"

using namespace CEGUI;

const char *Commands[10]={"move","stop","attack","patrol","hold","","","","","stop"};
const wchar_t *Hints[10]={
	L"Mozgás (M)",L"Állj (S)",L"Támadás (A)",L"Õrjárat (P)",L"Tartsd a pozíciót (H)",
	L"",L"",L"",L"Speciális",L"Mégsem (ESC)"};

void HUD::Load()
{
	iPanel = ImagesetManager::getSingleton().createImagesetFromImageFile("RightPanel", "rightpanel.tga");
	iPanel->setNativeResolution(Size(800,600));
	iBar = ImagesetManager::getSingleton().createImagesetFromImageFile("CmdBar", "infobar.tga");
	iBar->setNativeResolution(Size(800,600));
	iCmdBtn = ImagesetManager::getSingleton().createImageset("cmdbuttons.imageset");
	iMenu = ImagesetManager::getSingleton().createImageset("menubutton.imageset");
}

HUD::HUD(CCmdListener *L)
:Cnt(0.0f)
{
	char s[256];
	wchar_t ws[236];
	Load();
	Hud = WindowManager::getSingleton().createWindow("DefaultWindow", "Hud");
	Hud->setPosition(Point(0.0f,0.0f));
	Hud->setSize(Size(1.0f,1.0f));
	GUI::getRoot()->addChildWindow( Hud );

	Panel = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "RightPanel");
	Hud->addChildWindow( Panel );
	Panel->setPosition( Point( 0.80f, 0.0f ) );
	Panel->setSize( Size( 0.20f, 1.0f ) );  // full screen
	Panel->setImage(&iPanel->getImage(  "full_image"));
	Panel->setBackgroundEnabled(false);
	Panel->setFrameEnabled(false);
	Panel->setEnabled(false);


	Bar = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "Bar");
	Hud->addChildWindow( Bar );
	Bar->setPosition( Point( 0.0f, 0.0f ) );
	Bar->setSize( Size( ABSPOSX(824.0f), ABSPOSY(48.0f) ) );  // full screen
	Bar->setImage(&iBar->getImage(  "full_image"));
	Bar->setBackgroundEnabled(false);
	Bar->setFrameEnabled(false);

	Capacity = (StaticText*)WindowManager::getSingleton().createWindow("TaharezLook/StaticText", "ControlCapacity");
	Bar->addChildWindow( Capacity );
	Capacity->setPosition( Point( RELPOS(485.0f,824.0f), RELPOS(3.0f,48.0f) ) );
	Capacity->setSize( Size( RELPOS(122.0f,824.0f), RELPOS(21.0f,48.0f) ) );  // full screen
	Capacity->setBackgroundEnabled(false);
	Capacity->setFrameEnabled(false);
	Capacity->setFont(GUI::getMiniFont());
	Capacity->setHorizontalFormatting(StaticText::HorzCentred);

	Energy = (StaticText*)WindowManager::getSingleton().createWindow("TaharezLook/StaticText", "Energy");
	Bar->addChildWindow( Energy );
	Energy->setPosition( Point( RELPOS(685.0f,824.0f), RELPOS(3.0f,48.0f) ) );
	Energy->setSize( Size( RELPOS(122.0f,824.0f), RELPOS(21.0f,48.0f) ) );  // full screen
	Energy->setBackgroundEnabled(false);
	Energy->setFrameEnabled(false);
	Energy->setFont(GUI::getMiniFont());
	Energy->setHorizontalFormatting(StaticText::HorzCentred);

	Msg = (StaticText*)WindowManager::getSingleton().createWindow("TaharezLook/StaticText", "Message");
	Hud->addChildWindow( Msg );
	Msg->setPosition( Point( ABSPOSX(5.0f), ABSPOSY(720.0f) ) );
	Msg->setSize( Size( ABSPOSX(810.0f), ABSPOSY(42.0f) ) );  // full screen
//	Msg->setBackgroundEnabled(false);
//	Msg->setFrameEnabled(false);
	//Msg->setFont(GUI::getMiniFont());
	Msg->setHorizontalFormatting(StaticText::HorzCentred);
	Msg->setVerticalFormatting(StaticText::TopAligned);
	Msg->hide();

	UnitInfo = new CUnitInfo(Hud,iCmdBtn);
	UnitInfo->Hide();
	StructInfo = new CBuildingInfo(Hud,iCmdBtn);
	StructInfo->Hide();
	GrpInfo = new CGroupInfo(Hud,iCmdBtn);
	GrpInfo->Hide();
	
	RenderableImage img;
	img.setHorzFormatting(RenderableImage::HorzStretched);
	img.setVertFormatting(RenderableImage::VertStretched);	

	CmdPanel = WindowManager::getSingleton().createWindow("DefaultWindow", "CommandPanel");
	CmdPanel->setPosition(Point(0.822265625f,0.7135416667f));
	CmdPanel->setSize(Size(0.15625f,0.2213541667f));
	CancelPanel = WindowManager::getSingleton().createWindow("DefaultWindow", "CancelPanel");
	CancelPanel->setPosition(Point(0.822265625f,0.7135416667f));
	CancelPanel->setSize(Size(0.15625f,0.2213541667f));
	BuildPanel = WindowManager::getSingleton().createWindow("DefaultWindow", "BuildPanel");
	BuildPanel->setPosition(Point(0.822265625f,0.7135416667f));
	BuildPanel->setSize(Size(0.15625f,0.2213541667f));
	Hud->addChildWindow( CmdPanel );
	Hud->addChildWindow( CancelPanel );
	Hud->addChildWindow( BuildPanel );
	for (int j=0; j<10; j++)
		if (strcmp(Commands[j],"")!=0)
		{	
			sprintf(s,"command button %d",j);
			CmdBtn[j]=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button",s);
			if (j<9)
				CmdPanel->addChildWindow(CmdBtn[j]);
			else CancelPanel->addChildWindow(CmdBtn[j]);
			int i;
			if (j<9) 
				i=j;
			else i=8;
			CmdBtn[j]->setPosition(Point(0.025f+(i%3)*1.045f/3.0f,0.02f+(i/3)*1.1f/3.0f));
			CmdBtn[j]->setSize(Size(0.25625f,0.23625f));
			CmdBtn[j]->setStandardImageryEnabled(false);
			CmdBtn[j]->setCustomImageryAutoSized(true);
			
			img.setImage(&iCmdBtn->getImage(Commands[j])); 
			CmdBtn[j]->setNormalImage(&img);
			CmdBtn[j]->setHoverImage(&img);
			sprintf(s,"%s_down",Commands[j]);
			img.setImage(&iCmdBtn->getImage(s)); 
			CmdBtn[j]->setPushedImage(&img);
			CmdBtn[j]->subscribeEvent(
				PushButton::EventClicked, 
				Event::Subscriber(&HUD::HandleCmdButtons, this));
			
			UNICODE_to_UTF8(s,128,Hints[j],wcslen(Hints[j]));
			CmdBtn[j]->setTooltipText((CEGUI::utf8 *)s);
			
		} else CmdBtn[j]=NULL;

	for (int i=0; i<10; i++)
	{
		sprintf(s,"group button %d",i);
		GrpBtn[i]=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button",s);
		Bar->addChildWindow(GrpBtn[i]);
		
		GrpBtn[i]->setPosition(Point(RELPOS((44.0f+i*36.0f),824.0f),RELPOS(4.0f,48.0f)));
		GrpBtn[i]->setSize(Size(RELPOS(24.0f,824.0f),RELPOS(24.0f,48.0f)));
		GrpBtn[i]->setStandardImageryEnabled(false);
		GrpBtn[i]->setCustomImageryAutoSized(true);
		
		img.setImage(&iCmdBtn->getImage("group")); 
		GrpBtn[i]->setNormalImage(&img);
		GrpBtn[i]->setHoverImage(&img);
		img.setImage(&iCmdBtn->getImage("group_down")); 
		GrpBtn[i]->setPushedImage(&img);
		GrpBtn[i]->subscribeEvent(
			PushButton::EventClicked, 
			Event::Subscriber(&HUD::HandleGrpButtons, this));
		if (i<9)
			sprintf(s,"%d",i+1);
		else sprintf(s,"0");
		GrpBtn[i]->setText((CEGUI::utf8 *)s);
		GrpBtn[i]->setFont(GUI::getMiniFont());
		PrevStates[i]=gsIDLE;
	}

	int k=0;
	for (size_t i=0; i<World::getNumClasses(); i++)
	{
		CClass &C = *World::getClass(i);
		if (C.getType()==otUnit && C.getSide()==sREBELS)
		{
			if (((CUnitClass &)C).getBuildTime()==0)
				continue;
			sprintf(s,"build button %d",k);
			BuildBtn[k]=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button",s);
			BuildPanel->addChildWindow(BuildBtn[k]);
			BuildBtn[k]->setPosition(Point(0.025f+(k%3)*1.045f/3.0f,0.02f+(k/3)*1.1f/3.0f));
			BuildBtn[k]->setSize(Size(0.25625f,0.23625f));
			BuildBtn[k]->setStandardImageryEnabled(false);
			BuildBtn[k]->setCustomImageryAutoSized(true);
			
			img.setImage(&iCmdBtn->getImage(((CUnitClass &)C).getPortrait())); 
			BuildBtn[k]->setNormalImage(&img);
			BuildBtn[k]->setHoverImage(&img);
			sprintf(s,"%s_down",((CUnitClass &)C).getPortrait().c_str());
			img.setImage(&iCmdBtn->getImage(s)); 
			BuildBtn[k]->setPushedImage(&img);
			BuildBtn[k]->subscribeEvent(
				PushButton::EventClicked, 
				Event::Subscriber(&HUD::HandleBldButtons, this));
			
			swprintf(ws,128,L"%s\nEnergia: %d\nEllátmány: %d\nSzint: %d",C.getName().c_str(),
				((CUnitClass &)C).getCost(),((CUnitClass &)C).getControlsUsed(),
				((CUnitClass &)C).getTechLevel());
			UNICODE_to_UTF8(s,128,ws,wcslen(ws));
			BuildBtn[k]->setTooltipText((CEGUI::utf8 *)s);
			Classes[k] = (CUnitClass *)&C;
			k++;
		}
	}
	for (int i=k; i<8; i++)
		BuildBtn[i]=NULL;
	BuildBtn[8]=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button","Cancel Build");
	BuildPanel->addChildWindow(BuildBtn[8]);
	BuildBtn[8]->setPosition(Point(0.03f+2.05f/3.0f,0.02f+2.1f/3.0f));
	BuildBtn[8]->setSize(Size(0.25625f,0.23625f));
	BuildBtn[8]->setStandardImageryEnabled(false);
	BuildBtn[8]->setCustomImageryAutoSized(true);
	
	img.setImage(&iCmdBtn->getImage("stop")); 
	BuildBtn[8]->setNormalImage(&img);
	BuildBtn[8]->setHoverImage(&img);
	img.setImage(&iCmdBtn->getImage("stop_down")); 
	BuildBtn[8]->setPushedImage(&img);
	BuildBtn[8]->subscribeEvent(
		PushButton::EventClicked, 
		Event::Subscriber(&HUD::HandleBldButtons, this));
	BuildBtn[8]->setTooltipText(CmdBtn[9]->getTooltipText());
	Classes[8] = NULL;

	MenuBtn=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button","GUIMenuBtn");
	Hud->addChildWindow(MenuBtn);
	MenuBtn->setPosition(Point(0.9115f,0.000f));
	MenuBtn->setSize(Size(0.08789f,0.125f));
	MenuBtn->setStandardImageryEnabled(false);
	MenuBtn->setCustomImageryAutoSized(true);
	img.setImage(&iMenu->getImage("normal")); MenuBtn->setNormalImage(&img);
	MenuBtn->setHoverImage(&img);
	img.setImage(&iMenu->getImage("pushed")); MenuBtn->setPushedImage(&img);
	MenuBtn->subscribeEvent(
		PushButton::EventClicked, 
		Event::Subscriber(&HUD::HandleMenuButton, this));
	//MenuBtn->setAlwaysOnTop(false);

	PauseMenu = (StaticText*)WindowManager::getSingleton().createWindow("TaharezLook/StaticText", "MenuBubble");
	GUI::getRoot()->addChildWindow( PauseMenu );
	PauseMenu->setPosition( Point( ABSPOSX(250.0f), ABSPOSY(334.0f) ) );
	PauseMenu->setSize( Size( ABSPOSX(300.0f), ABSPOSY(150.0f) ) );  // full screen
	PauseMenu->hide();

	GotoMenuBtn=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button","GotoMenuBtn");
	PauseMenu->addChildWindow(GotoMenuBtn);
	GotoMenuBtn->setPosition(Point(RELPOS(30.0f,300.0f),RELPOS(30.0f,150.0f)));
	GotoMenuBtn->setSize(Size(RELPOS(240.0f,300.0f),RELPOS(30.0f,150.0f)));
	swprintf(ws,128,L"Fõmenü");
	UNICODE_to_UTF8(s,128,ws,wcslen(ws));
	GotoMenuBtn->setText((CEGUI::utf8 *)s);
	GotoMenuBtn->subscribeEvent(
		PushButton::EventClicked, 
		Event::Subscriber(&HUD::HandleMenuButton, this));

	ResumeBtn=(PushButton *)WindowManager::getSingleton().createWindow("TaharezLook/Button","ResumeBtn");
	PauseMenu->addChildWindow(ResumeBtn);
	ResumeBtn->setPosition(Point(RELPOS(30.0f,300.0f),RELPOS(90.0f,150.0f)));
	ResumeBtn->setSize(Size(RELPOS(240.0f,300.0f),RELPOS(30.0f,150.0f)));
	swprintf(ws,128,L"Vissza a játékba");
	UNICODE_to_UTF8(s,128,ws,wcslen(ws));
	ResumeBtn->setText((CEGUI::utf8 *)s);
	ResumeBtn->subscribeEvent(
		PushButton::EventClicked, 
		Event::Subscriber(&HUD::HandleMenuButton, this));

	MMap = new Minimap(GUI::getSceneManager());
	StaticImage* si = MMap->getWindow();
	Hud->addChildWindow( si );
	//a kör: 7,7 , mérete: 183*183
	si->setPosition(Point(ABSPOSX(824.0f+34.0f),ABSPOSY(34.0f)));  
    si->setSize(Size(ABSPOSX(128.0f),ABSPOSY(128.0f)));	
	/*si->setPosition(Point(ABSPOSX(824.0f+27.0f),ABSPOSY(27.0f)));
	si->setSize(Size(ABSPOSX(143.0f),ABSPOSY(143.0f)));*/
	si->setBackgroundEnabled(false);
	si->setFrameEnabled(false);
	//si->setEnabled(false);
	si->setAlwaysOnTop(true);

	Listener = L;
}

HUD::~HUD()
{
	delete UnitInfo;
	delete StructInfo;
	delete GrpInfo;
	delete MMap;
	WindowManager::getSingleton().destroyWindow(Panel);
	WindowManager::getSingleton().destroyWindow(PauseMenu);
	for (int i=0; i<10; i++)
		if (CmdBtn[i])
			WindowManager::getSingleton().destroyWindow(CmdBtn[i]);
	WindowManager::getSingleton().destroyWindow(CmdPanel);
	WindowManager::getSingleton().destroyWindow(CancelPanel);
	WindowManager::getSingleton().destroyWindow(Hud);
	ImagesetManager::getSingleton().destroyImageset(iPanel);
	ImagesetManager::getSingleton().destroyImageset(iCmdBtn);
	ImagesetManager::getSingleton().destroyImageset(iBar);
	ImagesetManager::getSingleton().destroyImageset(iMenu);
}

void HUD::Timer(float t)
{
	const char *nimage[3]={"group","group_notify","group_attack"};
	const char *dimage[3]={"group_down","group_notify_down","group_attack_down"};
	Cnt+=t;

	MMap->Update(t);
	RenderableImage img;
	img.setHorzFormatting(RenderableImage::HorzStretched);
	img.setVertFormatting(RenderableImage::VertStretched);	

	if (Cnt>=1.0f)
	{
		char s[128];
		CPlayer &P = World::getScenario().getPlayer(0);
		sprintf(s,"%d/%d",P.getControlsUsed(),P.getControlsMax());
		Capacity->setText(s);
		sprintf(s,"%d",P.getEnergy());
		Energy->setText(s);
		Cnt-=1.0f;
		for (int i=0; i<10; i++)
		{
			CGroup &G = World::getScenario().getPlayer(0).getGroup(i);
			if (G.getState()!=PrevStates[i])
			{
				PrevStates[i]=G.getState();
				int id=0;
				switch (G.getState())
				{
				case gsWORKING: id=1; break;
				case gsATTACKING: id=2; break;
				}
				img.setImage(&iCmdBtn->getImage(nimage[id])); 
				GrpBtn[i]->setNormalImage(&img);
				GrpBtn[i]->setHoverImage(&img);
				img.setImage(&iCmdBtn->getImage(dimage[id])); 
				GrpBtn[i]->setPushedImage(&img);
			}
		}
	}
}

void HUD::setMessage(const std::wstring &ws)
{
	char s[256];
	UNICODE_to_UTF8(s,256,ws.c_str(),ws.length());
	Msg->setText((CEGUI::utf8 *)s);
	Msg->show();
}

void HUD::hideMessage()
{
	Msg->hide();
}

void HUD::UpdateSelection(bool infoonly)
{
	CGroup &Selection = World::getScenario().getPlayer(0).getSelection();
	if (!infoonly)
	{
		CmdPanel->hide();
		CancelPanel->hide();
		BuildPanel->hide();
	}
	UnitInfo->Hide();
	StructInfo->Hide();
	GrpInfo->Hide();
	if (Selection.isEmpty())
		return;
	if (Selection.getBuilding()!=0)
	{
		StructInfo->Show();
		StructInfo->setBuilding(Selection.getBuilding());
		if (Selection.getBuilding()->getOwner()==Selection.getOwner())
		{
			BuildPanel->show();
			if (!infoonly)
			{
				for (int i=0; i<8; i++)
					if (BuildBtn[i])
					{
						if (Classes[i]->getTechLevel()<=Selection.getBuilding()->getTechLevel())
							BuildBtn[i]->show();
						else BuildBtn[i]->hide();
					}
			}
		}
		return;
	}
	if (Selection.getNumUnits()>0)
	{
		if (!infoonly && Selection.getUnit(0).getOwner()==Selection.getOwner())
			CmdPanel->show();
		if (Selection.getNumUnits()==1)
		{
			UnitInfo->setUnit(&Selection.getUnit(0));
			UnitInfo->Show();
		} else {
			GrpInfo->setGroup(&Selection);
			GrpInfo->Show();
		}
		return;
	}
}

bool HUD::HandleCmdButtons(const EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	std::string cmd = "";
	for (int i = 0; i<10; i++)
	{
		if (WE.window==CmdBtn[i])
		{
			cmd=Commands[i];
			break;
		}
	}
	if (cmd!="")
		OnCommand(cmd);
	return true;
}

bool HUD::HandleBldButtons(const EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	for (int i = 0; i<10; i++)
	{
		if (WE.window==BuildBtn[i])
		{
			World::getScenario().getPlayer(0).getSelection().getBuilding()->Manufacture(Classes[i]);
			return true;
		}
	}
	return false;
}

bool HUD::HandleGrpButtons(const EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	std::string cmd = "";
	for (int i = 0; i<10; i++)
	{
		if (WE.window==GrpBtn[i])
		{
			CGroup &Selection = World::getScenario().getPlayer(0).getSelection();
			CGroup &Group = World::getScenario().getPlayer(0).getGroup(i);
			Selection.Assign(Group);
			return true;;
		}
	}
	return false;
}

bool HUD::HandleMenuButton(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	if (WE.window == MenuBtn)
	{
		PauseMenu->show();
		Hud->setEnabled(false);
		Listener->onHUDMenu(true);
		return true;
	}
	if (WE.window == GotoMenuBtn)
	{
		CGameSceneManager::getSingleton().GotoScene(L"MainMenuScene");
		return true;
	}
	if (WE.window == ResumeBtn)
	{
		PauseMenu->hide();
		Hud->setEnabled(true);
		Listener->onHUDMenu(false);
		return true;
	}
	return false;
}

void HUD::OnCommand(const std::string &cmd)
{
	if (CmdPanel->isVisible())
	{
		bool breakable = false;
		if (cmd=="move")		{	Listener->onHUDCommand(cmdMOVE); breakable = true; }
		else if (cmd=="attack")	{	Listener->onHUDCommand(cmdATTACK); breakable = true; }
		else if (cmd=="patrol")	{	Listener->onHUDCommand(cmdPATROL); breakable = true; }
		else if (cmd=="hold")		Listener->onHUDCommand(cmdHOLDPOSITION);
		else if (cmd=="spec")		Listener->onHUDCommand(cmdSPECIAL);
		else if (cmd=="stop")		Listener->onHUDCommand(cmdSTOP);
		if (breakable)
		{
			CancelPanel->show();
			CmdPanel->hide();
		}
	} else {
		if (cmd=="stop") {
			Listener->onHUDCancel();
			UpdateSelection();
		}
	}
}
