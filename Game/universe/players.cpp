/*
	game/universe/players.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "scenario.h"

CGroup::CGroup()
: Building(NULL), Listener(NULL), State(gsIDLE)
{
}

CGroup::~CGroup()
{
	SelectNothing();
}

void CGroup::UpdateState()
{
	GROUP_STATE NewState;
	if (isEmpty())
		NewState=gsIDLE;
	else if (getBuilding())
	{
		if (getBuilding()->getState()!=usIDLE)
			NewState = gsWORKING; 
		else NewState = gsIDLE;
	} else {
		int nWorking = 0, nAttacking = 0;
		for (size_t i=0; i<Units.size(); i++)
		{
			UNIT_STATE us = Units[i]->getState();
			if (us==usATTACKING || Units[i]->getTimeSinceLastAttack()<2.0f)
				nAttacking++;
			else if (us!=usIDLE)
				nWorking++;
		}
		if (nAttacking>0)
			NewState = gsATTACKING;
		else if (nWorking>0)
			NewState = gsWORKING;
		else NewState = gsIDLE;
	}
	if (NewState != State)
	{
		State=NewState;
		Listener->onGroupNotify(this,State);
	}
}

void CGroup::SelectNothing()
{
	if (Building)
		setBuilding(NULL);
	else Clear();
	UpdateState();
}

bool CGroup::isEmpty() const
{
	return (Building==NULL && Units.size()==0);
}

void CGroup::Assign(const CGroup &Group)
{
	if (Group.isEmpty())
		return;
	SelectNothing();
	if (Group.Building)
		setBuilding(Group.getBuilding());
	else {
		for (unsigned i=0; i<Group.Units.size(); i++)
			AddUnit(Group.Units[i]);
	}
	UpdateState();
}

bool CGroup::setBuilding(CBuildingObject *B)
{
	if (Building)
	{
		if (Listener) Listener->onGroupBuildingUnset(this, Building);
		Building->unbindListener(this);
	} else if (getNumUnits()>0) return false;
	Building=B;
	if (B)
		B->bindListener(this);
	if (Listener)
	{
		if (Building)
			Listener->onGroupBuildingSet(this, Building);
		else 
			Listener->onGroupDestroyed(this);
	}
	UpdateState();
	return true;
}

void CGroup::Clear()
{
	if (Building)
		return;
	if (Listener)
	{
		for (unsigned i=0; i<Units.size(); i++)
		{
			Listener->onGroupUnitRemoved(this, Units[i]);
			Units[i]->unbindListener(this);
		}
		Listener->onGroupDestroyed(this);
	}
	Units.clear();
	UpdateState();
}

bool CGroup::AddUnit(CUnitObject *Unit)
{
	if (Building)
		return false;
	if (Unit->getState()==usDEAD)
		return false;
	if (Units.size()>0)
	{
		if (Unit->getOwner()==NULL || Owner!=Unit->getOwner())
			return false;
	}
	if (Units.size()>=MaxUnitsInGroup)
		return false;
	for (UnitArray::iterator it = Units.begin(); it != Units.end(); ++it)
	{
		if (*it == Unit)
			return false;
	}
	Units.push_back(Unit);
	Unit->bindListener(this);
	if (Listener) Listener->onGroupUnitAdded(this, Unit);
	UpdateState();
	return true;
}

bool CGroup::RemoveUnit(CUnitObject *Unit)
{
	if (Building)
		return false;
	for (UnitArray::iterator it = Units.begin(); it != Units.end(); ++it)
	{
		if (*it == Unit)
		{
			(*it)->unbindListener(this);
			Units.erase(it);
			if (Listener) 
			{
				Listener->onGroupUnitRemoved(this, Unit);
				if (Units.size()==0)
					Listener->onGroupDestroyed(this);
			}
			UpdateState();
			return true;
		}
	}
	return false;
}

void CGroup::onDestroy(CObject *Sender)
{
	switch (Sender->getClass().getType())
	{
	case otUnit: RemoveUnit(((CUnitObject *)Sender)); break;
	case otBuilding: setBuilding(NULL);
	}
}

void CGroup::onDie(CObject *Sender)
{
	onDestroy(Sender);
}

void CGroup::onStatusChanged(CObject *Sender)
{
	Listener->onGroupNeedsUpdate(this, Sender);
}

void CGroup::onStateChanged(CObject *Sender)
{
	UpdateState();
}

void CGroup::COMMAND(UNIT_COMMAND Cmd)
{
	for (unsigned i=0; i<Units.size(); i++)
		Units[i]->COMMAND(Cmd);
}

void CGroup::COMMAND(UNIT_COMMAND Cmd, const vec2 &t)
{
	vec2 c(0,0);
	for (unsigned i=1; i<Units.size(); i++)
	{
		vec2 v=Units[i]->getPos();
		c.x+=v.x;
		c.y+=v.y;
	}
	c.x/=Units.size();
	c.y/=Units.size();
	float maxr=0.0f;
	for (unsigned i=1; i<Units.size(); i++)
	{
		vec2 v=Units[i]->getPos();
		v.x-=c.x; v.x=v.x*v.x;
		v.y-=c.y; v.y=v.y*v.y;
		if (v.x+v.y>maxr)
			maxr=v.x+v.y;
	}
	maxr=max(min(sqrt(maxr),25.0f),1.0f);
	for (unsigned i=0; i<Units.size(); i++)
	{
		vec2 r=vec2(rand()%int(maxr)-maxr/2,rand()%int(maxr)-maxr/2);
		Units[i]->COMMAND(Cmd, vec2(t.x+r.x,t.y+r.y), maxr);
	}
}

void CGroup::COMMAND(UNIT_COMMAND Cmd, CObject *t)
{
	for (unsigned i=0; i<Units.size(); i++)
		Units[i]->COMMAND(Cmd,t);
}

void CPlayer::Init(int id)
{
	ID = id;
	ControlsMax=DefaultControlsMax;
	ControlsUsed=0;
	Energy=0;
	Selection.setOwner(this);
	for (int i=0; i<10; i++)
		Groups[i].setOwner(this);
}