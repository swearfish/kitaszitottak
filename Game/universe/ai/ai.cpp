/*
	game/universe/ai/ai.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"

#include <string>
#include <vector>

#include "../scenario.h"

CPlayerAI::CPlayerAI(CPlayer *m)
{
	Me=m;
	inited=false;
}

CPlayerAI::~CPlayerAI()
{
	Finalize();
}

void CPlayerAI::Init()
{
	std::vector<CBuildingObject *> Buildings;
	Zones.clear();
	CScenario &S = World::getScenario();
	for (size_t i=0; i<S.getNumObjects(); i++)
	{
		CObject &o = S.getObject(i);
		if (o.getClass().getType()==otBuilding)
			Buildings.push_back(&((CBuildingObject &)o));
	}
	for (size_t i=0; i<S.getNumObjects(); i++)
	{
		CObject &o = S.getObject(i);
		if (o.getClass().getType()==otFlag)
		{
			ZONE z;
			z.Flag=&o;
			o.bindListener(this);
			z.upper.x=o.getPos().x-FlagRange;
			z.upper.y=o.getPos().y-FlagRange;
			z.lower.x=o.getPos().x+FlagRange;
			z.lower.y=o.getPos().y+FlagRange;
			z.Energy=0;
			z.Factory=NULL;
			for (size_t j=0; j<Buildings.size(); j++)
			{
				float dx=Buildings[j]->getPos().x-o.getPos().x; dx=abs(dx*dx);
				float dy=Buildings[j]->getPos().y-o.getPos().y; dy=abs(dy*dy);
				if (sqrt(dx+dy)<=FlagRange)
				{
					if (Buildings[j]->getTechLevel()>0 && !z.Factory)
					{
						z.Factory=Buildings[j];
						z.Factory->bindListener(this);
					}
					z.Energy+=((CBuildingClass &)Buildings[j]->getClass()).getEnergyProduction();
				};
			}
			z.Attacks=0;
			float dx = o.getPos().x; dx=dx*dx;
			float dy = o.getPos().y; dy=dy*dy;
			z.Dist=sqrt(dx+dy);
			z.Priority=1000+z.Energy-int(z.Dist/2);
			if (z.Factory)
				z.Priority+=z.Factory->getTechLevel()*120;
			z.Defenders=new CGroup();
			z.Defenders->setListener(this);
			z.Defenders->setOwner(Me);
			z.Attacks=0;
			z.Construct=0.0f;
			z.pos=z.Flag->getPos();
			Zones.push_back(z);
		}
	}
	EnemyZone = new size_t[Zones.size()];
	ReadySquadron = new size_t[Zones.size()];
	StrikeforcePower=4*LaserDamage+8*GunDamage;
	TimeSinceLastCheckup=0.0f;
	TimeSinceLastAttack=0.0f;
	Attacks = 0;
	inited=true;
}

void CPlayerAI::Finalize()
{
	if (!inited)
		return;
	inited=false;
	delete[] EnemyZone;
	delete[] ReadySquadron;
	for (size_t i=0; i<Zones.size(); i++)
	{
		delete Zones[i].Defenders;
		Zones[i].Flag->unbindListener(this);
		if (Zones[i].Factory)
			Zones[i].Factory->unbindListener(this);
	}
}

void CPlayerAI::Checkup(float t)
{
	size_t n_enemies = 0, n_squadrons = 0;
	CUnitClass *GuardClass;
	size_t r_guards,r_executors;
	float Pause;
	if (Attacks<8)
		Pause=110.0f-Attacks*10.0f;
	else Pause=30.0f;
	switch (Attacks>>1)
	{
	case 0:
		r_guards=4;
		r_executors=0;
		break;
	case 1:
		r_guards=4;
		r_executors=2;
		break;
	case 2:
		r_guards=4;
		r_executors=4;
		break;
	case 3:
		r_guards=6;
		r_executors=4;
		break;
	case 4:
		r_guards=6;
		r_executors=6;
		break;
	default:
		r_guards=4;
		r_executors=8;
	}
	size_t r_units=r_guards+r_executors;
	if (Attacks>7)
		GuardClass = (CUnitClass *)World::getClass(UNIT_BIGMECH);
	else GuardClass = (CUnitClass *)World::getClass(UNIT_SOLDIER);
	CUnitClass *ExecutorClass = (CUnitClass *)World::getClass(UNIT_RAMBO);
	bool TotalStrike=Me->getControlsUsed()>Me->getControlsMax()-10;
	for (size_t i=0; i<Zones.size(); i++)
	{
		ZONE &z = Zones[i];
		if (z.Flag->getOwner()!=Me)
		{
			z.Power=World::getScenario().GetFirePowerAtLocation(z.Flag->getPos(),FlagRange,z.Flag->getOwner());
			z.Value=max(z.Priority-z.Power*10+z.Attacks*25,1);
			if (z.Defenders->getNumUnits()<4)
				EnemyZone[n_enemies++]=i;
		} else {
			if (z.Defenders->getNumUnits()>=r_units || TotalStrike)
				ReadySquadron[n_squadrons++]=i;
			if (z.Factory && z.Construct<=0.0f)
			{
				CUnitClass *Task = NULL;
				if (z.Defenders->getNumUnits()<r_units)
				{
					size_t nGuards = 0, nExecutors = 0;
					for (size_t i=0; i<z.Defenders->getNumUnits(); i++)
						if (&z.Defenders->getUnit(i).getClass()==GuardClass)
							nGuards++; else
						if (&z.Defenders->getUnit(i).getClass()==ExecutorClass)
							nExecutors++; 
					if (nExecutors<r_executors && nGuards<r_guards) 
					{
						if (rand()%2)
							Task=GuardClass;
						else Task=ExecutorClass;
					} else
					if (nGuards<r_guards)
						Task=GuardClass;
					else Task=ExecutorClass;
				} 
				z.Construct=30.0f;
				if (z.Factory->getTask()!=Task)
					z.Factory->Manufacture(Task);
			} else z.Construct-=t;
		}
	}
	if (n_enemies>0 && n_squadrons>0 && TimeSinceLastAttack >= 30.0f)
	{
		for (size_t i=0; i<n_enemies-1; i++)
			for (size_t j=i+1; j<n_enemies; j++)
				if (Zones[EnemyZone[i]].Value<Zones[EnemyZone[j]].Value)
				{
					size_t tmp=EnemyZone[i];
					EnemyZone[i]=EnemyZone[j];
					EnemyZone[j]=tmp;
				}
		size_t n=1;
		int val = Zones[EnemyZone[0]].Value;
		for (size_t i=1; i<n_enemies; i++)
			if (val==Zones[EnemyZone[i]].Value)
				n=i+1;
			else break;
		n=EnemyZone[rand()%n];
		float dx=abs(Zones[ReadySquadron[0]].pos.x-Zones[n].pos.x); dx=dx*dx;
		float dy=abs(Zones[ReadySquadron[0]].pos.y-Zones[n].pos.y); dy=dy*dy;
		float md=dx+dy;
		size_t s=ReadySquadron[0];
		for (size_t i=1; i<n_squadrons; i++)
		{
			dx=abs(Zones[ReadySquadron[i]].pos.x-Zones[n].pos.x); dx=dx*dx;
			dy=abs(Zones[ReadySquadron[i]].pos.y-Zones[n].pos.y); dy=dy*dy;
			if (dx+dy<md)
			{
				s=ReadySquadron[i];
				md=dx+dy;
			}
		}
		if (Zones[n].Power<=60 || Zones[n].Flag->getOwner()==NULL || TimeSinceLastAttack >= Pause)
		{
			if (Zones[n].Flag->getOwner()!=NULL)
				Attacks++;
			Zones[s].Defenders->COMMAND(cmdATTACK,Zones[n].Flag->getPos());
			Zones[n].Defenders->Assign(*Zones[s].Defenders);
			Zones[s].Defenders->Clear();
			TimeSinceLastAttack=0.0f;
		}
	} 
}

void CPlayerAI::Loop(float t)
{
	TimeSinceLastCheckup+=t;
	TimeSinceLastAttack+=t;
	if (TimeSinceLastCheckup>=5.0f)
	{
		Checkup(TimeSinceLastCheckup);
		TimeSinceLastCheckup=0.0f;
	}
}

void CPlayerAI::onOwnerChanged(CObject *Sender, CPlayer *PrevOwner)
{
	if (Sender->getClass().getType()!=otFlag)
		return;
	if (PrevOwner==Me)
		Attacks++;
	for (size_t i=0; i<Zones.size(); i++)
		if (Zones[i].Flag==Sender)
		{
			Zones[i].Attacks++;
			return;
		}
}

void CPlayerAI::onConstructed(CBuildingObject *Sender, CClass &C, CUnitObject *u)
{
	if (Sender->getOwner()!=Me)
		return;
	if (!u)
		return;
	u->setOwner(Me);
	for (size_t i=0; i<Zones.size(); i++)
		if (Zones[i].Factory==Sender)
		{
			Zones[i].Defenders->AddUnit(u);
			Zones[i].Construct=0.0f;
			if (Zones[i].Defenders->getNumUnits()==12)
				Zones[i].Defenders->COMMAND(cmdATTACK,Zones[i].Flag->getPos());
			return;
		}
	Sender->Manufacture(NULL);
}

