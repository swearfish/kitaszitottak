/*
	game/universe/units.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __UNITS_H__
#define __UNITS_H__

#include <string>

#include "defs.h"

class CObject;

const int LaserDamage = 3;
const int GunDamage = 9;
const int AmmoSpeed = 45;
const int EnergySpeed = 35;
const int PlasmaDamage = 10;

const int MaxNearbyObjects = 30;

// Objektum típusok
enum OBJECT_TYPE {
	otTerrain,		// Tereptárgy
	otFlag,			// Zászló
	otBuilding,		// Épület
	otUnit			// Egység
};

enum UNIT_COMMAND {
	cmdMOVE			= 0x0001,
	cmdSTOP			= 0x0002,
	cmdATTACK		= 0x0004,
	cmdPATROL		= 0x0008,
	cmdHOLDPOSITION = 0x0010,
	cmdSPECIAL		= 0x0020,
	cmdGOTO			= 0x0040,
	cmdFOLLOW		= 0x0080
};

enum UNIT_STATE {
	usIDLE, usWALKING, usATTACKING, usSPECIAL, usDEAD,
	usDOOROPENING, usDOOROPEN, usDOORCLOSING
};

enum AIMODE {
	aiATTACK_EVERYTHING,
	aiSHOOT_BACK,
	aiESCAPE
};

class CUnitObject;
class CBuildingObject;

// Objektum típusa
// Pl. AT-AT lépegetõ. 
class CClass
{
private:
	OBJECT_TYPE Type;
protected:
	std::wstring Name;
	std::string Mesh;
	SIDE Side;
	int Size;
	bool Animated;
	CClass(OBJECT_TYPE Type);
public:
	const std::wstring& getName() const		{	return Name;				}
	const std::string& getMesh() const		{	return Mesh;				}
	bool isAnimated()						{	return Animated;			}
	OBJECT_TYPE getType() const				{	return Type;				}
	SIDE getSide() const					{	return Side;				}
	int getSize() const						{	return Size;				}
	virtual CObject *CreateObject() const;
};

class CObjectListener
{
public:
	virtual void onBulletCreate(BULLET *B, const std::string &sound) {};
	virtual void onBulletDestroy(BULLET *B) {};
	virtual void onBulletUpdate(BULLET *B) {};
	
	virtual void onCreate(CObject *Sender) {};
	virtual void onDie(CObject *Sender) {};
	virtual void onDestroy(CObject *Sender) {};
	
	virtual void onCommand(CObject *Sender, UNIT_COMMAND Cmd, bool aiCommand) {};

	virtual void onConstructed(CBuildingObject *Sender, CClass &C, CUnitObject *u) {}
	virtual void onUnderAttack(CUnitObject *Sender) {}
	
	virtual void onStatusChanged(CObject *Sender) {};
	virtual void onStateChanged(CObject *Sender) {};
	virtual void onOwnerChanged(CObject *Sender, CPlayer *PrevOwner) {};
	virtual void onFrameMove(CObject *Sender, float t) {};
};

typedef std::vector<CObject *> ObjectArray;

// Fizikai objektum
class CObject
{
private:
	CPlayer *Owner;
	float Dir/*, Ch*/;
	bool BeingUpdated;
	CClass &Class;
	typedef std::vector<CObjectListener *> ListenerArray;
	UNIT_STATE State;
	CObject *ExcludeObject;
	friend class CClass;
protected:
	ListenerArray Listener;
	FIELD *myFIELD;
	vec2 Pos;
	CObject(CClass &Class);
	void *AiData, *VisualData;
	void Update();
	void Kill();
public:
	CObject *Env[MaxNearbyObjects], *InRange[MaxNearbyObjects];
	int n_Env, n_Range;
	virtual ~CObject();

	CObject *getExcludeObject()			{	return ExcludeObject;		}
	void setExcludeObject(CObject *o)	{	ExcludeObject = o;			}
	
	void beginUpdate()				{	BeingUpdated=true;				}
	void endUpdate()				{	BeingUpdated=false;	Update();	}

	CPlayer *getOwner() const		{	return Owner;		}
	virtual void setOwner(CPlayer *o);
	vec2 getPos() const				{	return Pos;			}
	bool setPos(const vec2 &v);
	float getDirection() const		{	return Dir;			}
	void setDirection(float d)		{	Dir=d; Update();	}
	CClass &getClass() const		{	return Class;		}
	void sendStateSignal();
	void setState(UNIT_STATE s);
	UNIT_STATE getState() const		{	return State;		}

	void *getAiData() const			{	return AiData;		}
	void *getVisualData() const		{	return VisualData;	}
	void setAiData(void *d)			{	AiData=d;			}
	void setVisualData(void *d)		{	VisualData=d;		}

	void bindListener(CObjectListener *l);
	void unbindListener(CObjectListener *l);

	virtual bool FrameMove(float t);
};

class CSelectableClass: public CClass
{
protected:
	std::string Portrait;
	CSelectableClass(OBJECT_TYPE Type, const std::string &Portrait);
public:
	const std::string& getPortrait() const		{	return Portrait;	}
};

class CUnitClass;
class CUnitObject;

#include "ai/unitai.h"

class CUnitClass: public CSelectableClass
{
protected:
	std::wstring Rank;
	std::string SpecialText, SpecialIcon;
	int HP, Armor, Damage, MinAttackRange, MaxAttackRange, SightRange, Speed, AttackSpeed,
		BuildTime, ControlsUsed, Cost, TechLevel;
	unsigned Commands;
	bool Explode, CanCapture, Organic;
	AIMODE AiMode;
	void Stop(CObject &Obj);
public:
	CUnitClass(const std::wstring &Rank, const std::string &Portrait, int HP, int Armor, int Damage,
		int MinAttackRange, int MaxAttackRange, int SightRange, int Speed, int AttackSpeed, int BuildTime,
		int ControlsUsed, int Cost, int TechLevel, unsigned Commands, bool Explode, 
		bool CanCapture, AIMODE AiMode,
		const std::string &SpecialText, const std::string &SpecialIcon);
	CObject *CreateObject() const;

	virtual void Fire(const vec2 &v, float dir, CUnitObject &Target) {};

	const std::wstring& getRank() const			{	return Rank;		}
	const std::string& getSpecialText() const	{	return SpecialText;	}
	const std::string& getSpecialIcon() const	{	return SpecialIcon;	}
	int getHP() const				{	return HP;				}
	int getArmor() const			{	return Armor;			}
	int getDamage() const			{	return Damage;			}
	int getMinAttackRange() const	{	return MinAttackRange;	}
	int getMaxAttackRange() const	{	return MaxAttackRange;	}
	int getSightRange() const		{	return SightRange;		}
	int getSpeed() const			{	return Speed;			}
	int getAttackSpeed() const		{	return AttackSpeed;		}
	int getBuildTime() const		{	return BuildTime;		}
	int getControlsUsed() const		{	return ControlsUsed;	}
	int getCost() const				{	return Cost;			}
	int getTechLevel() const		{	return TechLevel;		}
	unsigned getCommands() const	{	return Commands;		}
	bool mustExplode() const		{	return Explode;			}
	bool canCapture() const			{	return CanCapture;		}
	bool isOrganic() const			{	return Organic;			}
	AIMODE getAiMode() const		{	return AiMode;			}
	
	void aiApplyCommand(CUnitObject &Obj, UNIT_COMMAND Cmd);
	void aiApplyCommand(CUnitObject &Obj, UNIT_COMMAND Cmd, CObject *Param);
	void aiApplyCommand(CUnitObject &Obj, UNIT_COMMAND Cmd, const vec2 &v, float range = 1.0f);
	void aiLoopCommand(CUnitObject &Obj, float t);
	void aiBeingAttacked(CUnitObject &Obj, CUnitObject &Attacker);
};

class CUnitObject: public CObject
{
protected:
	int HP;
	float Cnt, HPC;
	float TimeDead, Reload, TimeSinceLastAttack;
	bool AttackReportedToGroup;
	CUnitObject(CUnitClass &);
	friend class CUnitClass;
public:
	~CUnitObject();
	
	void setOwner(CPlayer *o);
	void setHP(int h)				{	HP=min(h,((CUnitClass &)getClass()).getHP()); Update();			}
	int getHP() const				{	return HP;				}
	void Hit(int Damage);
	void Shoot(CUnitObject &Target);
	float getTimeDead()				{	return TimeDead;			}
	float getTimeSinceLastAttack()	{	return TimeSinceLastAttack;	}
	void ReportAttack();
	
	bool FrameMove(float t);

	inline void COMMAND(UNIT_COMMAND Cmd)					
		{	((CUnitClass &)getClass()).aiApplyCommand(*this,Cmd);		}
	inline void COMMAND(UNIT_COMMAND Cmd, const vec2 &v, float r)	
		{	((CUnitClass &)getClass()).aiApplyCommand(*this,Cmd,v,r);	}
	inline void COMMAND(UNIT_COMMAND Cmd, CObject *t)			
		{	((CUnitClass &)getClass()).aiApplyCommand(*this,Cmd,t);		}
};

class CBuildingClass: public CSelectableClass
{
private:
	int EnergyProduced;
public:
	CBuildingClass(const std::string &Portrait, int EnergyProduced);
	CObject *CreateObject() const;

	int getEnergyProduction() const	{	return EnergyProduced;	}

	virtual void OnComplete(CBuildingObject &Obj, CUnitClass &Task) {};
};

class CBuildingObject: public CObject
{
protected:
	CUnitClass *Task, *NextTask;
	CUnitObject *PrevBuilt;
	float Progress, CostPerSec;
	float npos;
	float Cnt;
	int TechLevel;
	bool OnHold;
	CBuildingObject(CBuildingClass &);
	friend class CBuildingClass;
public:
	void setPrevBuilt(CUnitObject *o) {	PrevBuilt = o;		}

	void setOwner(CPlayer *o);

	CUnitClass *getTask() const		{	return Task;		}
	float getProgress() const		{	return Progress;	}
	int getTechLevel()	const		{	return TechLevel;	}
	void setTechLevel(int t)		{	TechLevel = t;		}
	void Manufacture(CUnitClass *T);

	bool FrameMove(float t);
};

#include "classes/buildings.h"
#include "classes/rebelunits.h"
#include "classes/executors.h"
#include "classes/doodad.h"

#endif