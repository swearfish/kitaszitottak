/*
	game/ui/hud/unitinfo.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "../ui.h"
#include "../../universe/scenario.h"
#include "unitinfo.h"

using namespace CEGUI;

const float panelw = 166.0f;
const float panelh = 266.0f;

CUnitInfo::CUnitInfo(CEGUI::Window *R, CEGUI::Imageset* F)
{
	Faces=F;

	Root=R;
	Panel = WindowManager::getSingleton().createWindow("DefaultWindow", "UnitInfoBox/Panel");
	Panel->setPosition(Point(ABSPOSX(841.0f),ABSPOSY(221.0f)));
	Panel->setSize(Size(ABSPOSX(panelw),ABSPOSY(panelh)));
	Root->addChildWindow( Panel );

	Face = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "UnitInfoBox/Face");
	Face->setSize(Size(RELPOS(40.0f,panelw),RELPOS(40.0f,panelh)));
	Face->setPosition(Point(RELPOS(5.0f,panelw),RELPOS(5.0f,panelh)));
	Panel->addChildWindow( Face );
	Face->setBackgroundEnabled(false);
	Face->setFrameEnabled(false);

	HP = (ProgressBar *)WindowManager::getSingleton().createWindow("TaharezLook/ProgressBar","UnitInfoBox/HP");
	Panel->addChildWindow( HP );
	HP->setSize(Size(RELPOS(100.0f,panelw),RELPOS(10.0f,panelh)));
	HP->setPosition(Point(RELPOS(50.0f,panelw),RELPOS(10.0f,panelh)));
	HP->setStepSize(0.01f);
	
	HPText = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","UnitInfoBox/HPText");
	Panel->addChildWindow(HPText);
	HPText->setSize(Size(RELPOS(100.0f,panelw),RELPOS(25.0f,panelh)));
	HPText->setPosition(Point(RELPOS(100.0f,panelw),RELPOS(20.0f,panelh)));
	HPText->setBackgroundEnabled(false);
	HPText->setFrameEnabled(false);
	HPText->setFont(GUI::getMiniFont());

	Name = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","UnitInfoBox/Name");
	Panel->addChildWindow(Name);
	Name->setSize(Size(RELPOS(150.0f,panelw),RELPOS(30.0f,panelh)));
	Name->setPosition(Point(RELPOS(0.5f,panelw),RELPOS(50.0f,panelh)));
	Name->setBackgroundEnabled(false);
	Name->setFrameEnabled(false);

	Rank = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","UnitInfoBox/Rank");
	Panel->addChildWindow(Rank);
	Rank->setSize(Size(RELPOS(150.0f,panelw),RELPOS(22.0f,panelh)));
	Rank->setPosition(Point(RELPOS(0.5f,panelw),RELPOS(80.0f,panelh)));
	Rank->setBackgroundEnabled(false);
	Rank->setFrameEnabled(false);
	Rank->setFont(GUI::getMiniFont());

	Info = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","UnitInfoBox/Info");
	Panel->addChildWindow(Info);
	Info->setSize(Size(RELPOS(150.0f,panelw),RELPOS(125.0f,panelh)));
	Info->setPosition(Point(RELPOS(5.0f,panelw),RELPOS(115.0f,panelh)));
	Info->setBackgroundEnabled(false);
	Info->setFrameEnabled(false);
	Info->setFont(GUI::getMiniFont());
}

CUnitInfo::~CUnitInfo()
{
	WindowManager::getSingleton().destroyWindow(Panel);
}

void CUnitInfo::setUnit(CUnitObject *Unit)
{
	const CUnitClass &C = ((CUnitClass &)Unit->getClass());
	char s[256];
	UNICODE_to_UTF8(s,128,Unit->getClass().getName().c_str(),Unit->getClass().getName().length());
	Name->setText((CEGUI::utf8*)s);

	float p=float(Unit->getHP())/C.getHP();

	HP->setProgress(p);

	sprintf(s,"%d/%d",Unit->getHP(),C.getHP());
	HPText->setText((CEGUI::utf8*)s);
	if (p<0.25f)
		HPText->setTextColours(colour(redr,redg,redb));
	else if (p<0.50f)
		HPText->setTextColours(colour(yellowr,yellowg,yellowb));
	else HPText->setTextColours(colour(1.0f,1.0f,1.0f));

	Face->setImage(&Faces->getImage( C.getPortrait()));

	UNICODE_to_UTF8(s,256,C.getRank().c_str(),C.getRank().length());
	Rank->setText((CEGUI::utf8*)s);
	wchar_t ws[256];
	swprintf(ws,256,L"Szint:\t %d\nPáncél:\t %d\nTûzerõ:\t %d\nSebesség: %d\nLõtáv:\t %d\nLátótáv:\t %d",
		C.getTechLevel(),C.getArmor(),C.getDamage(),C.getSpeed(), C.getMaxAttackRange(),
		C.getSightRange());
	UNICODE_to_UTF8(s,256,ws,wcslen(ws));
	Info->setText((CEGUI::utf8*)s);
}

void CUnitInfo::Show()
{
	Panel->show();
}

void CUnitInfo::Hide()
{
	Panel->hide();
}

CBuildingInfo::CBuildingInfo(CEGUI::Window *R, CEGUI::Imageset* F)
{
	Faces=F;

	Root=R;
	Panel = WindowManager::getSingleton().createWindow("DefaultWindow", "BuildingInfoBox/Panel");
	Panel->setPosition(Point(ABSPOSX(841.0f),ABSPOSY(221.0f)));
	Panel->setSize(Size(ABSPOSX(panelw),ABSPOSY(panelh)));
	Root->addChildWindow( Panel );

	Face = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "BuildingInfoBox/Face");
	Face->setSize(Size(RELPOS(40.0f,panelw),RELPOS(40.0f,panelh)));
	Face->setPosition(Point(RELPOS(5.0f,panelw),RELPOS(5.0f,panelh)));
	Panel->addChildWindow( Face );
	Face->setBackgroundEnabled(false);
	Face->setFrameEnabled(false);

	Name = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","BuildingInfoBox/Name");
	Panel->addChildWindow(Name);
	Name->setSize(Size(RELPOS(150.0f,panelw),RELPOS(30.0f,panelh)));
	Name->setPosition(Point(RELPOS(0.5f,panelw),RELPOS(50.0f,panelh)));
	Name->setBackgroundEnabled(false);
	Name->setFrameEnabled(false);

	Level = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","BuildingInfoBox/Level");
	Panel->addChildWindow(Level);
	Level->setSize(Size(RELPOS(150.0f,panelw),RELPOS(22.0f,panelh)));
	Level->setPosition(Point(RELPOS(0.5f,panelw),RELPOS(80.0f,panelh)));
	Level->setBackgroundEnabled(false);
	Level->setFrameEnabled(false);
	Level->setFont(GUI::getMiniFont());

	TaskFace = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage", "BuildingInfoBox/TaskFace");
	TaskFace->setSize(Size(RELPOS(40.0f,panelw),RELPOS(40.0f,panelh)));
	TaskFace->setPosition(Point(RELPOS(5.0f,panelw),RELPOS(120.0f,panelh)));
	Panel->addChildWindow( TaskFace );
	TaskFace->setBackgroundEnabled(false);
	TaskFace->setFrameEnabled(false);

	Task = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText","BuildingInfoBox/Info");
	Panel->addChildWindow(Task);
	Task->setSize(Size(RELPOS(100.0f,panelw),RELPOS(80.0f,panelh)));
	Task->setPosition(Point(RELPOS(55.0f,panelw),RELPOS(100.0f,panelh)));
	Task->setBackgroundEnabled(false);
	Task->setFrameEnabled(false);
	Task->setFont(GUI::getMiniFont());

	Progress = (ProgressBar *)WindowManager::getSingleton().createWindow("TaharezLook/ProgressBar","BuildingInfoBox/Progress");
	Panel->addChildWindow( Progress );
	Progress->setSize(Size(RELPOS(150.0f,panelw),RELPOS(10.0f,panelh)));
	Progress->setPosition(Point(RELPOS(5.0f,panelw),RELPOS(200.0f,panelh)));
	Progress->setStepSize(0.01f);
}

CBuildingInfo::~CBuildingInfo()
{
	WindowManager::getSingleton().destroyWindow(Panel);
}

void CBuildingInfo::setBuilding(CBuildingObject *Unit)
{
	const CBuildingClass &C = ((CBuildingClass &)Unit->getClass());
	char s[256];
	wchar_t ws[258];
	UNICODE_to_UTF8(s,128,C.getName().c_str(),C.getName().length());
	Name->setText((CEGUI::utf8*)s);
	
	swprintf(ws,256,L"Tech. szint: %d",Unit->getTechLevel());
	UNICODE_to_UTF8(s,128,ws,wcslen(ws));
	Level->setText((CEGUI::utf8*)s);

	Face->setImage(&Faces->getImage(((CBuildingClass &)Unit->getClass()).getPortrait()));
	
	if (Unit->getTask())
	{
		float p=Unit->getProgress()/float(Unit->getTask()->getBuildTime());
		Progress->setProgress(p);
		Progress->setVisible(true);

		TaskFace->setImage(&Faces->getImage(Unit->getTask()->getPortrait()));
		TaskFace->setVisible(true);

		if (Unit->getState()==usIDLE)
			swprintf(ws,256,L"%s\ngyártása\n(%.0f%%)",Unit->getTask()->getName().c_str(),p*100.0f);
		else swprintf(ws,256,L"%s\nelkészült",Unit->getTask()->getName().c_str());
		UNICODE_to_UTF8(s,256,ws,wcslen(ws));
		Task->setText((CEGUI::utf8*)s);
	} else {
		TaskFace->setVisible(false);
		Progress->setVisible(false);
		swprintf(ws,256,L"%d E / perc",C.getEnergyProduction()*60);
		UNICODE_to_UTF8(s,256,ws,wcslen(ws));
		Task->setText((CEGUI::utf8*)s);
	}
}

void CBuildingInfo::Show()
{
	Panel->show();
}

void CBuildingInfo::Hide()
{
	Panel->hide();
}

CGroupInfo::CGroupInfo(CEGUI::Window *R, CEGUI::Imageset *F)
{
	Faces=F;
	Root=R;

	Panel = WindowManager::getSingleton().createWindow("DefaultWindow", "GroupInfoBox/Panel");
	Panel->setPosition(Point(ABSPOSX(841.0f),ABSPOSY(221.0f)));
	Panel->setSize(Size(ABSPOSX(panelw),ABSPOSY(panelh)));
	Root->addChildWindow( Panel );

	for (int i=0; i<MaxUnitsInGroup; i++)
	{
		float x=(i%3)*55.0f;
		float y=(i/3)*66.0f;
		Face[i] = (StaticImage*)WindowManager::getSingleton().createWindow("TaharezLook/StaticImage");
		Face[i]->setSize(Size(RELPOS(40.0f,panelw),RELPOS(40.0f,panelh)));
		Face[i]->setPosition(Point(RELPOS(2.5f+x,panelw),RELPOS(5.0f+y,panelh)));
		Panel->addChildWindow( Face[i] );
		Face[i]->setBackgroundEnabled(false);
		Face[i]->setFrameEnabled(false);
		Face[i]->subscribeEvent(
			Window::EventMouseClick, 
			Event::Subscriber(&CGroupInfo::HandleClick, this));

		HP[i] = (StaticText *)WindowManager::getSingleton().createWindow("TaharezLook/StaticText");
		Panel->addChildWindow(HP[i]);
		HP[i]->setSize(Size(RELPOS(40.0f,panelw),RELPOS(25.0f,panelh)));
		HP[i]->setPosition(Point(RELPOS(2.5f+x,panelw),RELPOS(y+42.0f,panelh)));
		HP[i]->setBackgroundEnabled(false);
		HP[i]->setFrameEnabled(false);
		HP[i]->setFont(GUI::getMiniFont());
		HP[i]->setHorizontalFormatting(StaticText::HorzCentred);
	}

}

CGroupInfo::~CGroupInfo()
{
	WindowManager::getSingleton().destroyWindow(Panel);
}

void CGroupInfo::setGroup(CGroup *G)
{
	Grp=G;
	for (size_t i=0; i<Grp->getNumUnits(); i++)
	{
		CUnitObject &C = Grp->getUnit(i);
		CUnitClass &Cl = ((CUnitClass &)C.getClass());
		char s[256];
		sprintf(s,"%d",((CUnitObject &)C).getHP());
		HP[i]->setText((CEGUI::utf8*)s);
		HP[i]->show();
		int p=((CUnitObject &)C).getHP()*100/((CUnitClass &)C.getClass()).getHP();
		if (p<25)
			HP[i]->setTextColours(colour(redr,redg,redb));
		else if (p<50)
			HP[i]->setTextColours(colour(yellowr,yellowg,yellowb));
		else HP[i]->setTextColours(colour(1.0f,1.0f,1.0f));

		wchar_t ws[256];
		swprintf(ws,256,L"%s\nHP: %d/%d\nPáncél: %d\nTûzerõ: %d",
			Cl.getName().c_str(), C.getHP(), Cl.getHP(), Cl.getArmor(),Cl.getDamage());
		UNICODE_to_UTF8(s,256,ws,wcslen(ws));

		Face[i]->setTooltipText((CEGUI::utf8 *)s);
		Face[i]->setImage(&Faces->getImage( ((CUnitClass &)C.getClass()).getPortrait()));
		Face[i]->show();
	}
	for (size_t i=Grp->getNumUnits(); i<MaxUnitsInGroup; i++)
	{
		HP[i]->hide();
		Face[i]->hide();
	}
}

void CGroupInfo::Show()
{
	Panel->show();
}

void CGroupInfo::Hide()
{
	Panel->hide();
}

bool CGroupInfo::HandleClick(const CEGUI::EventArgs &E)
{
	const WindowEventArgs &WE = (const WindowEventArgs &)E;
	for (size_t i = 0; i<Grp->getNumUnits(); i++)
	{
		if (WE.window==Face[i])
		{
			CGroup *G = Grp;
			CUnitObject &U = G->getUnit(i);
			G->SelectNothing();
			G->AddUnit(&U);
			break;
		}
	}
	return true;
}