/*
	game/universe/units.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/
#include "afx.h"

#include "scenario.h"

#include <math.h>

CClass::CClass(OBJECT_TYPE T)
:Type(T), Animated(true)
{
}

CObject *CClass::CreateObject() const
{
	return new CObject((CClass &)*this);	
}

CObject::CObject(CClass &C)
: Class(C), Owner(NULL), myFIELD(NULL), Pos(0,0), Dir(3.14f/2.0f), AiData(NULL), VisualData(NULL),
  BeingUpdated(false), State(usIDLE), ExcludeObject(NULL), /*Ch(0.0f), */n_Env(0), n_Range(0)
{
	memset(Env,0,10*sizeof(int));
	memset(InRange,0,10*sizeof(int));
}

CObject::~CObject()
{
	CObjectListener **arr = new CObjectListener*[Listener.size()];
	int i=0;
	for (ListenerArray::iterator it = Listener.end(); it != Listener.begin(); i++)
		arr[i]=(*(--it));
	for (int j=0; j<i; j++)
		arr[j]->onDestroy(this);
	delete[] arr;
}

bool CObject::setPos(const vec2 &v)
{	
		//CObject *o =World::getScenario().LocateNearbyObject(v,getClass().getSize()/2.0f,this);
		//if (o!=NULL && o!=ExcludeObject)
		//	return false;
	float size=getClass().getSize()/2.0f;
	for (int i=0; i<n_Env; i++)
	{
		CObject *u=Env[i];
		float dx=abs(u->getPos().x-v.x);
		float dy=abs(u->getPos().y-v.y);
		float sd=size + u->getClass().getSize()/2;
		float dist=sqrt(dx*dx+dy*dy);
		if (dist<=sd)
			return false;
	}
	//if (Pos.getivec2()!=v.getivec2())
	{
/*		CMap & Map = World::getScenario().getMap();
		int si = (getClass().getSize()>>1);
		for (int x=int(v.x)-si; x<int(v.x)+si; x++)
			for (int y=int(v.y)-si; y<int(v.y)+si; y++)
				if (!Map.ThroughWalkable(x,y))
					return false;*/
		if (!World::getScenario().getMap().ThroughWalkable(int(v.x),int(v.y)))
			return false;
	}
	Pos=v;	
	Update();	
	return true;
}

void CObject::Update()
{
	if (BeingUpdated) 
		return;
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
		(*it)->onStatusChanged(this);	
}

void CObject::Kill()
{
	if (getOwner() && getClass().getType()==otUnit)
		getOwner()->setControlsUsed(getOwner()->getControlsUsed()-((CUnitClass &)getClass()).getControlsUsed());
	CObjectListener **a = new CObjectListener*[Listener.size()];
	size_t n=0;
	CObject *ex = getExcludeObject();
	if (ex && ex->getClass().getType()==otBuilding)
		((CBuildingObject *)ex)->setPrevBuilt(NULL);
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
		a[n++]=*it;
	for (size_t i=0; i<n; i++)
		a[i]->onDie(this);
	delete[] a;
}

bool CObject::FrameMove(float t)
{
	if (!Class.isAnimated())
		return true;
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
		(*it)->onFrameMove(this,t);
	//if (Ch>0.0f)
	//	Ch-=t;
	return true;
}

void CObject::sendStateSignal()
{
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
		(*it)->onStateChanged(this);
}

void CObject::setState(UNIT_STATE s)
{
	if (State==s)
		return;
	State=s;
	sendStateSignal();
}

void CObject::setOwner(CPlayer *o)
{
	//if (Ch>0.0f)
	//	return;
	CPlayer *Prev = Owner;
	Owner=o; 
	//if (o!=NULL)
	//	Ch=3.0f;
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
		(*it)->onOwnerChanged(this,Prev);
}

void CObject::bindListener(CObjectListener *l)
{
	Listener.push_back(l);
}

void CObject::unbindListener(CObjectListener *l)
{
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
	{
		if (*it == l)
		{
			Listener.erase(it);
			return;
		}
	}
}

CSelectableClass::CSelectableClass(OBJECT_TYPE T, const std::string &P)
:CClass(T), Portrait(P)
{
}

CUnitClass::CUnitClass(const std::wstring &rank, const std::string &portrait, int hp, int armor, 
					   int dmg, int minattackrange, int maxattackrange, int sightrange, int speed, 
					   int aspd, int btime, int cused, int cost, int tech, unsigned cmds, 
					   bool explode, bool cancapture, AIMODE aimode, 
					   const std::string &spectext, const std::string &specicon)
					   : CSelectableClass(otUnit,portrait),
						 Rank(rank), HP(hp), Armor(armor), Damage(dmg),
					     MinAttackRange(minattackrange), MaxAttackRange(maxattackrange),
						 SightRange(sightrange), Speed(speed), AttackSpeed(aspd), 
						 BuildTime(btime), ControlsUsed(cused), Cost(cost), TechLevel(tech), 
						 Commands(cmds), Explode(explode), CanCapture(cancapture), 
						 AiMode(aimode), SpecialText(spectext), SpecialIcon(specicon), 
						 Organic(false)
{

}
	
CObject *CUnitClass::CreateObject() const
{
	return new CUnitObject((CUnitClass &)*this);
}

void CUnitClass::Stop(CObject &Obj)
{
	while (Obj.getAiData())
		delete ((UNIT_AI_DATA *)Obj.getAiData());
}

void CUnitClass::aiApplyCommand(CUnitObject &Obj, UNIT_COMMAND Cmd)
{
	if (((CUnitObject &)Obj).getState()==usDEAD)
		return;
	switch (Cmd)
	{
	case cmdSTOP:
		Stop(Obj);
		break;
	case cmdHOLDPOSITION:
		new AI_DATA_GUARD(Obj);
		break;
	}
}

void CUnitClass::aiApplyCommand(CUnitObject &Obj, UNIT_COMMAND Cmd, CObject *Param)
{
	if (((CUnitObject &)Obj).getState()==usDEAD)
		return;
	switch (Cmd)
	{
	case cmdMOVE:
		new AI_DATA_FOLLOW(Obj,Param);
		break;
	case cmdATTACK:
		if (Param->getClass().getType()==otUnit)
			new AI_DATA_ATTACK(Obj,(CUnitObject *)Param);
		break;
	}
}

void CUnitClass::aiApplyCommand(CUnitObject &Obj, UNIT_COMMAND Cmd, const vec2 &v, float r)
{
	if (((CUnitObject &)Obj).getState()==usDEAD)
		return;
	switch (Cmd)
	{
	case cmdMOVE:
		new AI_DATA_MOVE(Obj,v,true,r);
		break;
	case cmdGOTO:
		new AI_DATA_GOTO(Obj,v,true);
		break;
	case cmdATTACK:
		new AI_DATA_ANGRYMOVE(Obj,v);
		break;
	case cmdPATROL:
		new AI_DATA_PATROL(Obj,v);
		break;
	}
}

void CUnitClass::aiLoopCommand(CUnitObject &Obj, float t)
{
	if (Obj.getState()==usDEAD)
		return;
	UNIT_AI_DATA *d = (UNIT_AI_DATA *)Obj.getAiData();
	if (d) 
	{
		if (!d->onLoop(t))
		{
			delete d;
			Obj.setState(usIDLE);
		}
	} else {
		Obj.setState(usIDLE);
		Obj.Cnt+=t;
		if (AiMode==aiATTACK_EVERYTHING && Obj.Cnt>=0.5f && Obj.getOwner()!=NULL)
		{
			Obj.Cnt=0.0f;
			CObject *o = UNIT_AI_DATA::LookForFreshMeat(Obj,false,
				((CUnitClass &)Obj.getClass()).canCapture());
			if (o)
			{
				if (o->getClass().getType()==otUnit)
					aiApplyCommand(Obj,cmdATTACK,o);
				else aiApplyCommand(Obj,cmdMOVE,o);
			}
		}
	}
}

void CUnitClass::aiBeingAttacked(CUnitObject &Obj, CUnitObject &Attacker)
{
	if (Obj.getState()==usDEAD || Obj.getOwner()==Attacker.getOwner())
		return;
	UNIT_AI_DATA *d = (UNIT_AI_DATA *)Obj.getAiData();
	if (d) 
		d->onAttacked(Attacker);
	else aiApplyCommand(Obj,cmdATTACK,&Attacker);
	if (Obj.getTimeSinceLastAttack()>30.0f)
		Obj.ReportAttack();
}

CUnitObject::CUnitObject(CUnitClass &c)
: CObject(c), Reload(0), HPC(0.0f), Cnt(0.0f), TimeSinceLastAttack(0.0f)
{
	HP=c.getHP();
}

CUnitObject::~CUnitObject()
{
	COMMAND(cmdSTOP);
}

void CUnitObject::setOwner(CPlayer *o)
{
	if (o!=getOwner())
	{
		if (getOwner())
			getOwner()->addControls(-((CUnitClass &)getClass()).getControlsUsed());
		CObject::setOwner(o);
		if (o)
			o->addControls(((CUnitClass &)getClass()).getControlsUsed());
	}
}

void CUnitObject::Hit(int Damage)
{
	if (getState()==usDEAD)
		return;
	int dmg=max(1,Damage-((CUnitClass &)getClass()).getArmor());
	int hp=max(0,getHP()-dmg);
	setHP(hp);
	if (hp<=0)
	{
		COMMAND(cmdSTOP);
		setState(usDEAD);
		TimeDead=3.0f;
		Kill();
	}
}

void CUnitObject::Shoot(CUnitObject &Target)
{
	if (Target.getState()==usDEAD || Reload>0)
		return;
	((CUnitClass &)Target.getClass()).aiBeingAttacked(Target,*this);
	((CUnitClass &)getClass()).Fire(getPos(),getDirection(),Target);
	Target.TimeSinceLastAttack=0.0f;
	Target.AttackReportedToGroup=false;
	Target.sendStateSignal();
	//Target.Hit(((CUnitClass &)getClass()).getDamage());
	Reload=((CUnitClass &)getClass()).getAttackSpeed()/10.0f;
}

void CUnitObject::ReportAttack()
{
	for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
		(*it)->onUnderAttack(this);
}

bool CUnitObject::FrameMove(float t)
{
	CObject::FrameMove(t);
	TimeSinceLastAttack+=t;
	if (TimeSinceLastAttack>=2.0f && !AttackReportedToGroup) 
	{
		AttackReportedToGroup=true;
		sendStateSignal();
	}
	Reload-=t;
	if (getState()==usDEAD)
	{
		TimeDead-=t;
		Update();
		if (TimeDead<=0.0f)
			return false;
	} else {
		((CUnitClass &)getClass()).aiLoopCommand(*this,t);	
		if (((CUnitClass &)getClass()).isOrganic())
		{
			HPC+=t;
			if (HPC>=2.0f)
			{
				setHP(getHP()+1);
				HPC-=2.0f;
			}
		}
	}
	return true;
}

CBuildingClass::CBuildingClass(const std::string &Portrait, int EP)
: CSelectableClass(otBuilding, Portrait), EnergyProduced(EP)
{

}

CObject *CBuildingClass::CreateObject() const
{
	return new CBuildingObject((CBuildingClass &)*this);
}

CBuildingObject::CBuildingObject(CBuildingClass &c)
: CObject(c),
  Task(NULL), NextTask(NULL), PrevBuilt(NULL), Progress(0.0f), Cnt(0.0f), npos(-15.0f), TechLevel(0)
{
	setDirection(3.14f/2.0f);
}

void CBuildingObject::setOwner(CPlayer *o)
{
	Manufacture(NULL);
	CObject::setOwner(o);
}

void CBuildingObject::Manufacture(CUnitClass *C)
{
	if (C)
	{
		if (C->getTechLevel()>getTechLevel())
		{
			Manufacture(NULL);
			return;
		}
		CostPerSec=C->getCost()/C->getBuildTime();
	}
	NextTask = C;
	Progress = 0.0f;
	Cnt = 0.0f;
	Update();
	OnHold=false;
}

bool CBuildingObject::FrameMove(float t)
{
	CObject::FrameMove(t);
	Cnt+=t;
	switch (getState())
	{
	case usIDLE:
		Task=NextTask;
		if (Task)
		{
			if (Cnt>=1.0f)
			{
				if (getOwner()->getEnergy()>=CostPerSec &&
					getOwner()->getControlsUsed()+Task->getControlsUsed()<=
						getOwner()->getControlsMax())
				{
					OnHold=false;
					getOwner()->setEnergy(getOwner()->getEnergy()-CostPerSec);
				} else OnHold=true;
				Cnt-=1.0f;
			}
			if (!OnHold)
			{
				Progress+=t;
				if (Progress>=Task->getBuildTime())
				{
					Progress=0.0f;
					Cnt=0.0f;
					((CBuildingClass &)getClass()).OnComplete(*this, *Task);
					setState(usDOOROPENING);
					for (ListenerArray::iterator it = Listener.begin(); it != Listener.end(); ++it)
						(*it)->onConstructed(this,*Task,PrevBuilt);
				}
			}
			Update();
		} else if (Cnt>=1.0f)
		{
			Cnt-=1.0f;
			if (getOwner())
				getOwner()->setEnergy(getOwner()->getEnergy()+
					((CBuildingClass &)getClass()).getEnergyProduction());
		}
		break;
	case usDOOROPENING:
		if (Cnt>=1.0f)
		{
			Cnt=0.0f;
			setState(usDOOROPEN);
		}
		break;
	case usDOOROPEN:
		if (!PrevBuilt)
			setState(usDOORCLOSING);
		if (Cnt>=0.25f && PrevBuilt)
		{
			Cnt=0.0f;
			vec2 v1 = getPos();
			vec2 v2 = PrevBuilt->getPos();
			float dx=abs(v1.x-v2.x); dx=dx*dx;
			float dy=abs(v1.y-v2.y); dy=dy*dy;
			if (sqrt(dx+dy)>=getClass().getSize()/2+PrevBuilt->getClass().getSize()/2+2.0f)
			{
				setState(usDOORCLOSING);
				npos+=5.0f;
				if (npos>=15.0f)
					npos=-15.0f;
				PrevBuilt->COMMAND(cmdSTOP);
				PrevBuilt->COMMAND(cmdMOVE,vec2(v1.x+npos, 
					v1.y+getClass().getSize()+15.0f),10.0f);
				PrevBuilt->setExcludeObject(NULL);
				PrevBuilt->setOwner(getOwner());
				PrevBuilt = NULL;
			} else if (!PrevBuilt->getAiData())
				PrevBuilt->COMMAND(cmdGOTO,vec2(getPos().x,getPos().y+getClass().getSize()/2+10.0f),1.0f);
		}
		break;
	case usDOORCLOSING:
		if (Cnt>=2.0f)
		{
			Cnt=0.0f;
			setState(usIDLE);
		}
		break;
	}
	return true;
}