/*
	game/universe/players.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __PLAYERS_H__
#define __PLAYERS_H__

#include "defs.h"

class CGroup;
class CPlayer;

#include "units.h"

const int DefaultControlsMax = 100;
const int MaxUnitsInGroup = 12;

enum PLAYER_CONTROLLER
{
	pcNeutral,
	pcLocal,
	pcAI,
	pcNetwork
};

enum PLAYER_COMMAND
{
	AI_CAPTURE_FLAG,
	AI_CAPTURE_A_FACTORY,
	AI_ATTACK_BASE,
	AI_DEFEND_FLAG,
	AI_DEFEND_BASE,
	AI_ARMY_EASY,
	AI_ARMY_MEDIUM,
	AI_ARMY_HARD
};

enum GROUP_STATE {
	gsIDLE, gsWORKING, gsATTACKING
};

class CGroupListener
{
public:
	virtual void onGroupAttacked(CGroup *Sender)	{}
	virtual void onGroupCompleteTask(CGroup *Sender)	{}
	virtual void onGroupDestroyed(CGroup *Sender)	{}
	virtual void onGroupUnitAdded(CGroup *Sender, CUnitObject *Unit)	{}
	virtual void onGroupUnitRemoved(CGroup *Sender, CUnitObject *Unit)	{}
	virtual void onGroupBuildingSet(CGroup *Sender, CBuildingObject *Building)	{}
	virtual void onGroupBuildingUnset(CGroup *Sender, CBuildingObject *Building)	{}
	virtual void onGroupNeedsUpdate(CGroup *Sender, CObject *Obj) {}
	virtual void onGroupNotify(CGroup *Sender, GROUP_STATE State) {}
};

class CGroup: public CObjectListener
{
private:
	CBuildingObject *Building;
	typedef std::vector<CUnitObject *> UnitArray;
	CPlayer *Owner;
	UnitArray Units;
	CGroupListener *Listener;
	GROUP_STATE State;
	void UpdateState();
public:
	CGroup();
	~CGroup();

	void SelectNothing();

	CPlayer *getOwner()	const				{	return Owner;			}
	void setOwner(CPlayer *P)				{	Owner = P;				}
	bool isEmpty() const;
	void Assign(const CGroup &Group);

	CBuildingObject *getBuilding() const	{	return Building;		}	
	bool setBuilding(CBuildingObject *Building);

	size_t getNumUnits() const				{	return Units.size();	}
	CUnitObject &getUnit(size_t id) const	{	return *Units[id];		}
	void Clear();
	bool AddUnit(CUnitObject *Unit);
	bool RemoveUnit(CUnitObject *Unit);
	GROUP_STATE getState()					{	return State;			}

	void setListener(CGroupListener *l)		{	Listener = l;			}
	CGroupListener *getListener() const		{	return Listener;		}
	
	void onDestroy(CObject *Sender);
	void onDie(CObject *Sender);
	void onStatusChanged(CObject *Sender);
	void onStateChanged(CObject *Sender);

	void COMMAND(UNIT_COMMAND Cmd);	
	void COMMAND(UNIT_COMMAND Cmd, const vec2 &v);	
	void COMMAND(UNIT_COMMAND Cmd, CObject *t);	
};

class CPlayer
{
private:
	int ID;
	std::wstring Name;
	PLAYER_CONTROLLER Controller;
	SIDE Side;
	int ControlsUsed, ControlsMax, Energy;
	CGroup Selection;
	CGroup Groups[10];
public:
	void Init(int ID);
	void aiApplyCommand(PLAYER_COMMAND Cmd)									{}
	void aiApplyCommand(PLAYER_COMMAND Cmd, const vec2 &pos, float range)	{}
	void aiApplycommand(PLAYER_COMMAND Cmd, void *param)					{}

	int getID()	const			{	return ID;			}

	CGroup &getSelection()		{	return Selection;	}
	CGroup &getGroup(size_t id)	{	return Groups[id];	}

	int getControlsMax()		{	return ControlsMax;		}
	int getControlsUsed()		{	return ControlsUsed;	}
	void setControlsMax(int m)	{	ControlsMax = m;		}
	void setControlsUsed(int u)	{	ControlsUsed = u;		}
	void addControls(int u)		{	ControlsUsed += u;		}

	int getEnergy()				{	return Energy;			}
	void setEnergy(int a)		{	Energy = a;				}
};

#endif
