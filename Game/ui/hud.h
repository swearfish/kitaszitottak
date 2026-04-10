/*
	game/ui/hud.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __HUD_H__
#define __HUD_H__

#include "hud/unitinfo.h"
#include "minimap.h"

class CCmdListener
{
public:
	virtual void onHUDCommand(UNIT_COMMAND Cmd)	{}
	virtual void onHUDConstruct(CClass &Task)		{}
	virtual void onHUDCancel()						{}
	virtual void onHUDMenu(bool pause)				{}
};

class HUD 
{
private:
	CEGUI::Window *Hud, *CmdPanel, *BuildPanel, *CancelPanel;
	CEGUI::Imageset* iPanel, *iCmdBtn, *iBar, *iMenu;
	CEGUI::StaticImage *Panel, *Bar;
	CEGUI::StaticText *Capacity, *Energy, *Msg, *PauseMenu;
	CEGUI::PushButton *CmdBtn[10], *GrpBtn[10], *BuildBtn[9], *MenuBtn, 
		*GotoMenuBtn, *ResumeBtn;
	CUnitClass *Classes[9];
	GROUP_STATE PrevStates[10];
	CUnitInfo *UnitInfo;
	CBuildingInfo *StructInfo;
	CGroupInfo *GrpInfo;
	CCmdListener *Listener;
	Minimap* MMap;
	float Cnt;
	void Load();
public:
	HUD(CCmdListener *L);
	~HUD();

	void UpdateSelection(bool infoonly = false);
	void Timer(float t);
	void setMessage(const std::wstring &s);
	void hideMessage();

	Minimap *getMinimap()	{	return MMap;		}

	bool HandleCmdButtons(const CEGUI::EventArgs &E);
	bool HandleBldButtons(const CEGUI::EventArgs &E);
	bool HandleGrpButtons(const CEGUI::EventArgs &E);
	bool HandleMenuButton(const CEGUI::EventArgs &E);
	void OnCommand(const std::string &Cmd);
	Minimap* getMMap(){return MMap;}
};

#endif