/*
	game/universe/ai/unitai.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "../scenario.h"

UNIT_AI_DATA::UNIT_AI_DATA(CUnitObject &O, bool Q)
: Obj(O), Next(NULL), Queued(Q), Class(((CUnitClass &)O.getClass()))
{
	if (Queued)
	{
		UNIT_AI_DATA *d = (UNIT_AI_DATA *)Obj.getAiData();
		if (d)
			d->Next=this;
		else Obj.setAiData(this);
	}
}

UNIT_AI_DATA::~UNIT_AI_DATA()
{
	if (Queued)
		Obj.setAiData(Next);
}

void UNIT_AI_DATA::Nest(UNIT_AI_DATA *NestedTask)
{
	UNIT_AI_DATA *d = (UNIT_AI_DATA *)Obj.getAiData();
	NestedTask->Next=d;
	NestedTask->Queued=true;
	Obj.setAiData(NestedTask);
}

CObject *UNIT_AI_DATA::LookForFreshMeat(CUnitObject &Obj, bool InRange, bool Flags)
{
	CObject *Result = NULL;
	CMap & Map = World::getScenario().getMap();
	int srg;
	srg = ((CUnitClass &)Obj.getClass()).getSightRange();
	if (InRange)
		srg = min(srg,((CUnitClass &)Obj.getClass()).getMaxAttackRange());
	vec2 v = Obj.getPos();
	CScenario &S = World::getScenario();
	for (int i=0; i<Obj.n_Range; i++)
	{
		CObject &u=*Obj.InRange[i];
		bool acceptable = false;
		if (u.getClass().getType()==otUnit && u.getOwner()!=Obj.getOwner() && u.getOwner()!=NULL)
			acceptable=true;
		if (Flags && u.getClass().getType()==otFlag && u.getOwner()!=Obj.getOwner())
			acceptable=true;
		if (acceptable)
		{
			float dx=abs(u.getPos().x-v.x);
			float dy=abs(u.getPos().y-v.y);
			if (sqrt(dx*dx+dy*dy)<=srg)
				if (u.getClass().getType()==otFlag)
					Result=&u;
				else return &u;
		}
	}
	return Result;
}

AI_DATA_GOTO::AI_DATA_GOTO(CUnitObject &Obj, const vec2 &v, bool Q)
: UNIT_AI_DATA(Obj,Q), pos(v)
{
}

bool AI_DATA_GOTO::onLoop(float t)
{
	if (pos.x<0 || pos.y<0)
		return false;
	vec2 p = Obj.getPos();
	float dx=pos.x-p.x;
	float dy=pos.y-p.y;
	float d=sqrt(abs(dx*dx)+abs(dy*dy));
	if (d<=0.5f)
		return false;
	p.x+=dx/d*Class.getSpeed()*t;
	p.y+=dy/d*Class.getSpeed()*t;
	Obj.beginUpdate();
	if (!Obj.setPos(p))
	{
		Obj.setState(usIDLE);
		return false;
	}
	float dir=atan((-dy)/dx);
	if (dx<0) dir+=3.14;
	Obj.setDirection(dir);
	Obj.endUpdate();
	Obj.setState(usWALKING);
	return true;
}

AI_DATA_MOVE::AI_DATA_MOVE(CUnitObject &Obj, const vec2 &v, bool Q, float r)
: UNIT_AI_DATA(Obj,Q), gd(Obj,v,false), cnt(0.0f), range(r), tries(0)
{
	path=NULL;
	Nodes=new NodeHashTable;
	setPos(v);
}

AI_DATA_MOVE::~AI_DATA_MOVE()
{
	if (path)
		delete[] path;
	delete Nodes;
}

float AI_DATA_MOVE::GetNodeHeuristic(const vec2 &v, const vec2 &goal)
{
	float dx = abs(v.x-goal.x); dx*=dx;
	float dy = abs(v.y-goal.y); dy*=dy;
	return sqrt(dx+dy);
}

bool AI_DATA_MOVE::ThroughWalkable(const ivec2 &v, float range)
{
	CMap &Map = World::getScenario().getMap();
	int si = (Class.getSize()>>1);
	for (int x=v.x-si; x<v.x+si; x++)
		for (int y=v.y-si; y<v.y+si; y++)
			if (!Map.ThroughWalkable(x,y))
				return false;
	CScenario &S = World::getScenario();
	CObject * o = S.LocateNearbyObject(v,Class.getSize()/2.0f+range,&Obj);
	if (o!=NULL)
		return false;
	return true;
}

bool AI_DATA_MOVE::FindPath()
{
	if (path)
		delete[] path;

	if ((tries>0 && pos.getivec2()!=prevpos) || tries>3)
	{
		delete Nodes;
		Nodes = new NodeHashTable;
		tries=0;
	}

	tries++;
	prevpos=pos.getivec2();

	ivec2 orig = Obj.getPos().getivec2();
	float dist = GetNodeHeuristic( orig, pos );
	int maxdist = min(int(dist)*2,70);

	PathNode *startloc = Nodes->GetNode(orig);
	startloc->cost=0;
	startloc->walk=true;
	startloc->dirty=true;
	
	path=new ivec2[maxdist+2];
	d_path=new int[maxdist+2];
	path[0]=orig;
	d_path[0]=-1;
	n_path=0;
	int n_steps=maxdist;

	while (n_path<maxdist && n_steps>0)
	{
		n_steps--;
		if( GetNodeHeuristic(path[n_path],pos)<Class.getSize() )
		{
			++n_path;
			delete[] d_path;
			//Célnál vagyunk
			return true;
		}

		ivec2 conn[8];
		ivec2 &v=path[n_path];
		conn[0]=ivec2(v.x-1,v.y  );
		conn[1]=ivec2(v.x-1,v.y-1);
		conn[2]=ivec2(v.x  ,v.y-1);
		conn[3]=ivec2(v.x+1,v.y-1);
		conn[4]=ivec2(v.x+1,v.y  );
		conn[5]=ivec2(v.x+1,v.y+1);
		conn[6]=ivec2(v.x  ,v.y+1);
		conn[7]=ivec2(v.x-1,v.y+1);

		PathNode *min = NULL;
		int fk,k=rand()%8;
		float scanrange = 0.5f;
		for (int i=0; i<8; i++, k++)
		{
			if (k==8)
				k=0;
			PathNode *curr = Nodes->GetNode(conn[k]);
			if (!curr->dirty)
			{
				curr->cost=GetNodeHeuristic(curr->location,pos);
				curr->walk=ThroughWalkable(curr->location,scanrange);
				if (curr->walk)
					if (!min)
					{
						min=curr;
						fk=k;
					} else if (curr->cost<min->cost/* || (curr->cost==min->cost && rand()%2)*/) {
						min=curr;
						fk=k;
					}
			}
		}

		if (min)
		{
			min->dirty=true;
			if (d_path[n_path]!=fk)
			{
				n_path++;
				d_path[n_path]=fk;
			}
			path[n_path]=min->location;
		} else {
			if (n_path==0)
			{
				delete[] d_path;
				//Esélytelen utat találni...
				return false;
			} else {
				//Backtrack
				--n_path;
			}
		}
	}
	delete[] d_path;
	++n_path;
	//Sajna kifutottunk a memóriából, de majd folytatjuk...
	return true;
} 

bool AI_DATA_MOVE::onLoop(float t)
{
	if (Class.getSpeed()==0)
		return false;
/*	if (!path)
	{
		return false;
		vec2 p = Obj.getPos();
		float dx=pos.x-p.x;
		float dy=pos.y-p.y;
		float d=sqrt(abs(dx*dx)+abs(dy*dy));
		if (d<=Class.getSize()/2)
			return false;
		else {
			if (!gd.onLoop(t))
				cnt+=t;
			else cnt=0.0f;
			if (cnt>5.0f)
				return false;
		}
		return true;
	}*/
	if (!gd.onLoop(t))
	{
		if (GetNodeHeuristic(Obj.getPos(),pos)<Class.getSize()+range)
			return false;
		if (GetNodeHeuristic(Obj.getPos(),path[c_path])<Class.getSize()+0.3f)
		{
			cnt=0.0f;
			c_path++;
			if (n_path==c_path)
				setPos(pos);
			else gd.setPos(path[c_path]);
		} else {
			cnt+=t;
			if (cnt>=0.25f)
			{
				cnt=0.0f;
				if (GetNodeHeuristic(Obj.getPos(),pos)<Class.getSize()+range)
					return false;
				setPos(pos);
			}
		}
	} 
	return true;
}

bool AI_DATA_MOVE::setPos(const vec2 &v)
{
	pos=v;
	bool result = FindPath();
/*	for (int i=1; i<n_path; i++)
	{
		CUnitObject *o = (CUnitObject *)Class.CreateObject();
		World::getScenario().getObjectListener()->onCreate(o);
		o->bindListener(World::getScenario().getObjectListener());
		o->setPos(path[i]);
	}*/
	if (n_path>=2)
	{
		c_path=1;
		gd.setPos(path[c_path]);
	} else {
		c_path=0;
		gd.setPos(v);
	}
	return result;
}

AI_DATA_FOLLOW::AI_DATA_FOLLOW(CUnitObject &Obj, CObject *T, bool Q)
: UNIT_AI_DATA(Obj,Q), target(T), md(Obj,T->getPos(),false)
{
	T->bindListener(this);
}

AI_DATA_FOLLOW::~AI_DATA_FOLLOW()
{
	if (target)
		target->unbindListener(this);
}

bool AI_DATA_FOLLOW::onLoop(float t)
{
	if (Class.getSpeed()==0 || !target)
		return false;
	vec2 p1 = Obj.getPos();
	vec2 p2 = target->getPos();
	float dx=p1.x-p2.x;
	float dy=p1.y-p2.y;
	float d=sqrt(abs(dx*dx)+abs(dy*dy));
	if (d>target->getClass().getSize()/2+Class.getSize()/2+3.0f)
	{
		md.onLoop(t);
		return true;
	} else {
		if (target->getClass().getType()==otFlag && Class.canCapture())
			World::getScenario().CaptureFlag(*target,Obj.getOwner());
		return false;
	}
}

void AI_DATA_FOLLOW::onStatusChanged(CObject *Sender)
{
	vec2 p1 = md.getPos();
	vec2 p2 = target->getPos();
	float dx=p1.x-p2.x;
	float dy=p1.y-p2.y;
	float d=sqrt(abs(dx*dx)+abs(dy*dy));
	if (d>=3.0f)
	{
		p1 = Obj.getPos();
		float dx=p2.x-p1.x;
		float dy=p2.y-p1.y;
		float d=sqrt(abs(dx*dx)+abs(dy*dy));
		d/=rand()%3;
		dx/=d;
		dy/=d;
		md.setPos(vec2(p2.x+dx+rand()%3,p2.y+dy+rand()%3));
	}
}

void AI_DATA_FOLLOW::onDestroy(CObject *Sender)
{
	target=NULL;
}

void AI_DATA_FOLLOW::onDie(CObject *Sender)
{
	target->unbindListener(this);
	onDestroy(Sender);
}

AI_DATA_ATTACK::AI_DATA_ATTACK(CUnitObject &Obj, CUnitObject *T, bool Q)
: UNIT_AI_DATA(Obj,Q), target(T), needrecheck(true), canshoot(false)
{
	if (Class.getSpeed()>0)
		fd = new AI_DATA_FOLLOW(Obj,T,false);
	else {
		fd=NULL;
	}
	T->bindListener(this);
}

AI_DATA_ATTACK::~AI_DATA_ATTACK()
{
	if (fd)
		delete fd;
	if (target)
		target->unbindListener(this);
}

bool AI_DATA_ATTACK::onLoop(float t)
{
	if (!target)
		return false;
	if (target==&Obj)
		return false;
	if (fd)
	{
		if (!fd->isTargetAlive())
			return false;
	}
	if (target->getHP()<=0)
		return false;
	if (needrecheck)
	{
		vec2 p1 = Obj.getPos();
		vec2 p2 = target->getPos();
		float dx=p2.x-p1.x;
		float dy=p2.y-p1.y;
		float d=sqrt(abs(dx*dx)+abs(dy*dy));
		float dir=atan((-dy)/dx);
		if (dx<0) dir+=3.14;
		Obj.setDirection(dir);
		if (d<=Class.getMaxAttackRange())
		{
			if (d<Class.getMinAttackRange())
				return false;
			canshoot=true;
		} else canshoot=false;
		needrecheck=false;
	}
	if (canshoot)
	{
		Obj.setState(usATTACKING);
		Obj.Shoot(*target);
		return true;
	} else {
		if (Class.getSpeed()>0)
		{
			needrecheck=true;
			return fd->onLoop(t);
		}
		else return false;
	}
}

void AI_DATA_ATTACK::onStatusChanged(CObject *Sender)
{
	needrecheck=true;
}

void AI_DATA_ATTACK::onDestroy(CObject *Sender)
{
	target=NULL;
}

void AI_DATA_ATTACK::onDie(CObject *Sender)
{
	if (target)
		target->unbindListener(this);
	onDestroy(Sender);
}

AI_DATA_ANGRYMOVE::AI_DATA_ANGRYMOVE(CUnitObject &Obj, const vec2 &t, bool Q)
: AI_DATA_MOVE(Obj,t,Q), cnt(0.0f)
{
}

bool AI_DATA_ANGRYMOVE::onLoop(float t)
{
	if (Class.getSpeed()==0)
		return false;
	cnt+=t;
	if (!AI_DATA_MOVE::onLoop(t))
		return false;
	if (cnt>0.5f)
	{
		cnt=0.0f;
		CObject *Targ = LookForFreshMeat(Obj,false,Class.canCapture());
		if (Targ)
		{
			if (Targ->getClass().getType()==otUnit)
				Nest(new AI_DATA_ATTACK(Obj,(CUnitObject *)Targ,false));
			else Nest(new AI_DATA_FOLLOW(Obj,Targ,false));
		} 
	}
	return true;
}

void AI_DATA_ANGRYMOVE::onAttacked(CUnitObject &Attacker)
{
	Nest(new AI_DATA_ATTACK(Obj,&Attacker,false));
}

AI_DATA_PATROL::AI_DATA_PATROL(CUnitObject &Obj, const vec2 &t, bool Q)
: AI_DATA_ANGRYMOVE(Obj,t,Q), v1(Obj.getPos()), v2(t)
{
}

bool AI_DATA_PATROL::onLoop(float t)
{
	if (Class.getSpeed()==0)
		return false;
	if (!AI_DATA_ANGRYMOVE::onLoop(t))
	{
		setPos(v1);
		vec2 t=v1;
		v1 = v2;
		v2 = t;
	}
	return true;
}

AI_DATA_GUARD::AI_DATA_GUARD(CUnitObject &Obj, bool Q)
: UNIT_AI_DATA(Obj,Q), Cnt(0.0f)
{
}

bool AI_DATA_GUARD::onLoop(float t)
{
	if (Class.getSpeed()==0)
		return false;
	Cnt+=t;
	if (Cnt>=0.5f)
	{
		CUnitObject *o = (CUnitObject *)LookForFreshMeat(Obj,true);
		
		if (o)
		{
			Obj.setState(usATTACKING);
			float dx=o->getPos().x-Obj.getPos().x;
			float dy=o->getPos().y-Obj.getPos().y;
			float dir=atan((-dy)/dx);
			if (dx<0) dir+=3.14;
			Obj.setDirection(dir);
			Obj.Shoot(*o);
		} else Obj.setState(usIDLE);
	}
	return true;
}