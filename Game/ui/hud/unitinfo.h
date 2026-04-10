/*
	game/ui/hud/unitinfo.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __HUD_UNITINFO_H__
#define __HUD_UNITINFO_H__

const float yellowr = 1.0;
const float yellowg = 0.9;
const float yellowb = 0.3;

const float redr = 1.0;
const float redg = 0.5;
const float redb = 0.3;

class CUnitInfo
{
private:
	CEGUI::Window *Root, *Panel;
	CEGUI::ProgressBar *HP;
	CEGUI::StaticText *Name, *Rank, *Info, *HPText;
	CEGUI::StaticImage *Face;
	CEGUI::Imageset* Faces;
public:
	CUnitInfo(CEGUI::Window *Root, CEGUI::Imageset* Faces);
	~CUnitInfo();

	void setUnit(CUnitObject *Unit);
	void Show();
	void Hide();
};

class CBuildingInfo
{
private:
	CEGUI::Window *Root, *Panel;
	CEGUI::ProgressBar *Progress;
	CEGUI::StaticText *Name, *Level, *Task;
	CEGUI::StaticImage *Face, *TaskFace;
	CEGUI::Imageset* Faces;
public:
	CBuildingInfo(CEGUI::Window *Root, CEGUI::Imageset* Faces);
	~CBuildingInfo();

	void setBuilding(CBuildingObject *Unit);
	void Show();
	void Hide();
};

class CGroupInfo
{
private:
	CEGUI::Window *Root, *Panel;
	CEGUI::Imageset* Faces;
	CEGUI::Font *Fnt;
	CEGUI::StaticImage *Face[MaxUnitsInGroup];
	CEGUI::StaticText *HP[MaxUnitsInGroup];
	CGroup* Grp;
public:
	CGroupInfo(CEGUI::Window *Root, CEGUI::Imageset* Faces);
	~CGroupInfo();

	void setGroup(CGroup *Grp);
	void Show();
	void Hide();

	bool HandleClick(const CEGUI::EventArgs &E);
};

#endif