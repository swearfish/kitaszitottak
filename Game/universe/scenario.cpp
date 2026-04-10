/*
	game/universe/scenario.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"

#include "scenario.h"
#include <vector>

using namespace std;

CScenario::CScenario()
{
	Map = new CMap("map\\height.map");
	for (int i=0; i<MaxNumPlayers; i++)
	{
		Players[i].Init(i+1);
		PlayersAI[i]=new CPlayerAI(&Players[i]);
	}
	Players[1].setControlsMax(350);
	Players[1].setEnergy(10000);

	Cnt=0.0f;
}

CScenario::~CScenario()
{
	for (int i=0; i<MaxNumPlayers; i++)
		delete PlayersAI[i];
	for (unsigned i=0; i<Objects.size(); i++)
		delete Objects[i];
	Objects.clear();
	Flags.clear();
	delete Map;
}

vec2 CScenario::Load(FILE *f)
{
	FILE *err = fopen("map\\map.err","wt");
	int line=0;
	vec2 startpos;
	while (!feof(f))
	{
		char buf[256];
		fgets(buf,256,f);
		line++;
		if (strlen(buf)>1 && buf[0]!=';')
		{
			int classid,x,y,owner,dir;
			sscanf(buf,"%d,%d,%d",&classid,&x,&y);
			CClass *c=World::getClass(classid);
			if (!c)
				continue;
			CObject *u = World::getScenario().LocateNearbyObject(vec2(x,y),c->getSize());
			if (!u)
			{
				CObject *o=World::getScenario().CreateObject(c);
				o->beginUpdate();
				switch (c->getType())
				{
				case otTerrain:
					sscanf(buf,"%d,%d,%d,%d",&classid,&x,&y,&dir);
					o->setDirection(float(dir)*3.14/180);
					break;
				case otFlag:
					sscanf(buf,"%d,%d,%d,%d",&classid,&x,&y,&owner);
					if (owner>=1)
						o->setOwner(&World::getScenario().getPlayer(owner-1));
					else o->setOwner(NULL);
					break;
				case otUnit:
					if (classid==UNIT_GENERAL)
						startpos=vec2(x,y);
					sscanf(buf,"%d,%d,%d,%d,%d",&classid,&x,&y,&dir,&owner);
					o->setDirection(float(dir)*3.14/180);
					if (owner>=1)
						o->setOwner(&World::getScenario().getPlayer(owner-1));
					else o->setOwner(NULL);
					break;
				case otBuilding:
					sscanf(buf,"%d,%d,%d,%d,%d",&classid,&x,&y,&owner,&dir);
					if (classid!=STRUCT_POWERPLANT)
						((CBuildingObject *)o)->setTechLevel(dir);
					else ((CBuildingObject *)o)->setTechLevel(0);
					if (owner>=1)
						o->setOwner(&World::getScenario().getPlayer(owner-1));
					else o->setOwner(NULL);
					break;
				}
				if (!o->setPos(vec2(x,y)))
					fprintf(err,"HIBA(%d sor): objektumot nem sikerült pozícionálni\n",line);
				o->endUpdate();
			} else {
					fprintf(err,"HIBA(%d sor): objektumot nem sikerült pozícionálni\n",line);
			}
		}
	}
	fclose(err);
	PlayersAI[1]->Init();
	return startpos;
}

bool CScenario::Save(FILE *F)
{
	return false;
}

void CScenario::setGroupListener(CGroupListener *l)	
{	
	GrpListener = l;		
	if (GrpListener)
	{
		for (int i=0; i<MaxNumPlayers; i++)
		{
			Players[i].getSelection().setListener(l);
			for (int j=0; j<10; j++)
				Players[i].getGroup(j).setListener(l);
		}
	}
}


CObject *CScenario::CreateObject(const CClass *Class)
{
	CObject *Result = Class->CreateObject();
	if (Result)
	{
		Objects.push_back(Result);
		if (Class->getType()==otFlag)
			Flags.push_back(Result);
		Result->bindListener(ObjListener);
		if (ObjListener)
			ObjListener->onCreate(Result);
	}
	return Result;
}

void CScenario::StartBullet(const vec2 &pos, CUnitObject *t, const std::string &tex, 
							const std::string &snd, int dmg, int s, float si)
{
	BULLET b;
	b.Target=t;
	b.pos=pos;
	b.tex=tex;
	b.size=si;
	b.speed=s;
	b.Damage=dmg;
	b.Custom=NULL;
	b.life=1000.0f;
	RefreshBullet(b);
	if (ObjListener)
		ObjListener->onBulletCreate(&b,snd);
	Bullets.push_back(b);
}

void CScenario::RefreshBullet(BULLET &b)
{
	if (!b.Target)
		return;
	b.dx=(b.Target->getPos().x-b.pos.x);
	b.dy=(b.Target->getPos().y-b.pos.y);
	float d = sqrt(abs(b.dx*b.dx)+abs(b.dy*b.dy));
	b.dx=b.dx/d*b.speed;
	b.dy=b.dy/d*b.speed;
	b.dir=atan((-b.dy)/b.dx);
	if (b.dx<0.0f) b.dir+=3.14;
	b.life=min(d/b.speed,b.life);
}

bool CScenario::MoveBullet(BULLET &b, float t)
{
	b.pos.x+=b.dx*t;
	b.pos.y+=b.dy*t;
	b.life-=t;
	if (b.life<=0.0f)
	{
		if (b.Target)
			b.Target->Hit(b.Damage);
		if (ObjListener)
			ObjListener->onBulletDestroy(&b);
		return false;
	} 
	if (ObjListener)
		ObjListener->onBulletUpdate(&b);
	return true;
}

void CScenario::FrameMove(float t)
{
	for (size_t i=0; i<Objects.size(); i++)
	{
		Objects[i]->n_Range=0;
		Objects[i]->n_Env=0;
	}
	for (int i=0; i<=MaxNumPlayers; i++)
		n_Flags[i]=0;
	if (Objects.size()>0)
	for (size_t i=0; i<Objects.size()-1; i++)
	{
		CObject *ui=Objects[i];
		CClass &iclass = ui->getClass();
		vec2 ipos = ui->getPos();
		bool iunit=iclass.getType()==otUnit || iclass.getType()==otFlag;
		if (iclass.getType()==otFlag && ui->getOwner())
			n_Flags[ui->getOwner()->getID()]++;
		float isize=iclass.getSize()/2.0f;
		for (size_t j=i+1; j<Objects.size(); j++)
		{
			CObject *uj = Objects[j];
			CClass &jclass = uj->getClass();
			bool junit=jclass.getType()==otUnit || jclass.getType()==otFlag;
			float jsize=jclass.getSize()/2.0f;
			vec2 jpos = uj->getPos();
			float dx=abs(jpos.x-ipos.x);
			float dy=abs(jpos.y-ipos.y);
			float sd=isize + jsize + 5.0f;
			float dist=sqrt(dx*dx+dy*dy);
			if (dist<=sd)
			{
				if (uj!=ui->getExcludeObject() && ui->n_Env<MaxNearbyObjects)
					ui->Env[ui->n_Env++]=uj;
				if (ui!=uj->getExcludeObject() && uj->n_Env<MaxNearbyObjects)
					uj->Env[uj->n_Env++]=ui;
			}
			if (iunit && junit && uj->getState()!=usDEAD && ui->getState()!=usDEAD)
			{
				if (ui->n_Range<MaxNearbyObjects)
				{
					sd = ((CUnitClass &)iclass).getSightRange();	
					if (dist<=sd)
						ui->InRange[ui->n_Range++]=uj;
				}
				if (uj->n_Range<MaxNearbyObjects)
				{
					sd = ((CUnitClass &)jclass).getSightRange();
					if (dist<=sd)
						uj->InRange[uj->n_Range++]=ui;
				}
			}
		}
	}
	std::vector<size_t> deaths;
	for (size_t i=0; i<Objects.size(); i++)
	{
		CObject *o=Objects[i];
		if (!o->FrameMove(t))
			deaths.push_back(i);
	}
	Cnt+=t;
	bool refresh;
	if (Cnt>=0.25f)
	{
		Players[1].setEnergy(Players[1].getEnergy()+10.0f);
		refresh=true;
		Cnt=0.0f;
	} else refresh=false;
	for (size_t i=0; i<Bullets.size(); )
	{
		if (!MoveBullet(Bullets[i],t))
			Bullets.erase(Bullets.begin()+i);
		else {
			if (refresh)
				RefreshBullet(Bullets[i]);
			i++;
		}
	}
	PlayersAI[1]->Loop(t);
	for (size_t i=0; i<deaths.size(); i++)
	{
		CObject *o=Objects[deaths[i]];
		{
			for (BulletArray::iterator bit=Bullets.end(); bit!=Bullets.begin(); )
			{
				--bit;
				if ((*bit).Target==o)
					(*bit).Target=NULL;
			}
			delete (o);
			Objects.erase(Objects.begin()+deaths[i]);
		}
	}
}

CObject *CScenario::LocateNearbyObject(const vec2 &v, float range, CObject *exclude)
{
	for (ObjectArray::iterator it=Objects.begin(); it!=Objects.end(); ++it)
		if (*it!=exclude)
		{
			CObject *u = *it;
			float dx=abs(u->getPos().x-v.x);
			float dy=abs(u->getPos().y-v.y);
			float sd=range + u->getClass().getSize()/2;
			if (dx<=sd && dy<=sd)
				if (sqrt(dx*dx+dy*dy)<=sd)
					return u;
		}
	return NULL;
}

int CScenario::GetFirePowerAtLocation(const vec2 &v, float range, CPlayer *Army)
{
	int Result = 0;
	for (ObjectArray::iterator it=Objects.begin(); it!=Objects.end(); ++it)
	{
		CObject *u = *it;
		if (u->getOwner()==Army && u->getClass().getType()==otUnit)
		{
			float dx=abs(u->getPos().x-v.x);
			float dy=abs(u->getPos().y-v.y);
			float sd=range + u->getClass().getSize()/2 + 0.1f;
			if (dx<=sd && dy<=sd)
				if (sqrt(dx*dx+dy*dy)<=sd)
					Result+=((CUnitClass &)u->getClass()).getDamage();
		}
	}
	return Result;
}

void CScenario::CaptureFlag(CObject &Flag, CPlayer *Own)
{
	if (Flag.getOwner()==Own)
		return;
	for (ObjectArray::iterator it=Objects.begin(); it!=Objects.end(); ++it)
	{
		CObject *u = *it;
		if (u->getClass().getType()==otBuilding || 
			(u->getClass().getType()==otUnit && u->getOwner()==NULL))
		{
			float dx=abs(u->getPos().x-Flag.getPos().x);
			float dy=abs(u->getPos().y-Flag.getPos().y);
			float sd=FlagRange + u->getClass().getSize()/2 + 0.1f;
			if (dx<=sd && dy<=sd)
				if (sqrt(dx*dx+dy*dy)<=sd)
					u->setOwner(Own);
		}
	}
	Flag.setOwner(Own);
	return;
}

namespace World
{
	typedef vector<CClass *> ClassArray;
	static CScenario *Scenario = NULL;
	static ClassArray Classes;

	void Initialize()
	{
		Scenario=NULL;
		Classes.clear();
		Classes.push_back(new CFlagClass);
		Classes.push_back(new CSmallMechClass);
		Classes.push_back(new CBigMechClass);
		Classes.push_back(new CTankClass);
		Classes.push_back(new CHeroClass);
		Classes.push_back(new CLaserSoldierClass);
		Classes.push_back(new CGunSoldierClass);
		Classes.push_back(new CGatlingClass);
		Classes.push_back(new CComCtrClass);
		Classes.push_back(new CFactoryClass);
		Classes.push_back(new CPowerPlantClass);
		Classes.push_back(new CDoodadClass("heroessquare.mesh",40));
		Classes.push_back(new CDoodadClass("museum.mesh",30));
		Classes.push_back(new CDoodadClass("csarnok.mesh",30));
		Classes.push_back(new CDoodadClass("fal.mesh",4));
		Classes.push_back(new CDoodadClass("torony.mesh",6));
		Classes.push_back(new CDoodadClass("lamp.mesh",4));
		Classes.push_back(new CDoodadClass("house.mesh",10));
		Classes.push_back(new CDoodadClass("house2.mesh",10));
		Classes.push_back(new CDoodadClass("house3.mesh",20));
	}

	void Finalize()
	{
		if (Scenario)
			EndGame();
		for (unsigned i=0; i<Classes.size(); i++)
			delete Classes[i];
		Classes.clear();
	}
	
	bool NewGame(const std::string &map)
	{
		Scenario = new CScenario();
		return false;
	}

	bool LoadGame(const std::string &savename)
	{
		return false;
	}

	bool SaveGame(const std::string &savename)
	{
		return false;
	}

	bool EndGame()
	{
		delete Scenario;
		return true;
	}

	CScenario &getScenario()
	{
		return *Scenario;
	}

	size_t getNumClasses()
	{
		return Classes.size();
	}

	CClass *getClass(size_t ID)
	{
		if (ID>=Classes.size())
			return NULL;
		return Classes[ID];
	}

	CClass *getClass(const wstring &Name)
	{
		for (unsigned i=0; i<Classes.size(); i++)
			if (Classes[i]->getName()==Name)
				return Classes[i];
		return NULL;
	}
};