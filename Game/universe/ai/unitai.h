/*
	game/universe/ai/unitai.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __UNITAI_H__
#define __UNITAI_H__

class UNIT_AI_DATA
{
private:
	UNIT_AI_DATA *Next;
	bool Queued;
protected:
	CUnitObject &Obj;
	CUnitClass &Class;

	UNIT_AI_DATA(CUnitObject &Obj, bool Queue = true);
	void Nest(UNIT_AI_DATA *NestedTask);
public:
	virtual ~UNIT_AI_DATA();

	static CObject *LookForFreshMeat(CUnitObject &Obj, bool InRangeOnly = false, bool Flags = false);

	UNIT_AI_DATA *getNext()	{	return Next;	}

	virtual bool onLoop(float t) = 0;
	virtual void onAttacked(CUnitObject &Attacker) {};
};

class AI_DATA_GOTO: public UNIT_AI_DATA
{
private:
	vec2 pos;
protected:
public:
	AI_DATA_GOTO(CUnitObject &Obj, const vec2 &v, bool Queue = true);

	bool onLoop(float t);
	
	vec2 getPos()				{	return pos;	}
	void setPos(const vec2 &v)	{	pos=v;		}
};

class AI_DATA_MOVE: public UNIT_AI_DATA
{
private:
	vec2 pos;
	ivec2 *path;
	int *d_path;
	int n_path, c_path, tries;
	ivec2 prevpos;
	NodeHashTable *Nodes;
	AI_DATA_GOTO gd;
	float cnt,range;
protected:
	float GetNodeHeuristic(const vec2 &v, const vec2 &goal);
	bool ThroughWalkable(const ivec2 &v, float range);
	bool FindPath();
public:
	AI_DATA_MOVE(CUnitObject &Obj, const vec2 &v, bool Queue = true, float range = 1.0f);
	~AI_DATA_MOVE();

	bool onLoop(float t);

	vec2 getPos()				{	return pos;	}
	bool setPos(const vec2 &v);
};

class AI_DATA_FOLLOW: public UNIT_AI_DATA, public CObjectListener
{
private:
	CObject *target;
	AI_DATA_MOVE md;
	int cnt;
protected:
public:
	AI_DATA_FOLLOW(CUnitObject &Obj, CObject *T, bool Queue = true);
	~AI_DATA_FOLLOW();

	bool isTargetAlive()		{	return target!=NULL;	}
	bool onLoop(float t);

	void onStatusChanged(CObject *Sender);
	void onDie(CObject *Sender);
	void onDestroy(CObject *Sender);
};

class AI_DATA_ATTACK: public UNIT_AI_DATA, public CObjectListener
{
private:
	CUnitObject *target;
	AI_DATA_FOLLOW *fd;
	int cnt;
	bool needrecheck, canshoot;
protected:
public:
	AI_DATA_ATTACK(CUnitObject &Obj, CUnitObject *T, bool Queue = true);
	~AI_DATA_ATTACK();

	bool onLoop(float t);
	void onStatusChanged(CObject *Sender);
	void onDie(CObject *Sender);
	void onDestroy(CObject *Sender);
};

class AI_DATA_ANGRYMOVE: public AI_DATA_MOVE
{
private:
	float cnt;
public:
	AI_DATA_ANGRYMOVE(CUnitObject &Obj, const vec2 &t, bool Queue = true);

	bool onLoop(float t);
	void onAttacked(CUnitObject &Attacker);
};

class AI_DATA_PATROL: public AI_DATA_ANGRYMOVE
{
private:
	vec2 v1,v2;
public:
	AI_DATA_PATROL(CUnitObject &Obj, const vec2 &t, bool Queue = true);

	bool onLoop(float t);
};

class AI_DATA_GUARD: public UNIT_AI_DATA
{
private:
	float Cnt;
public:
	AI_DATA_GUARD(CUnitObject &Obj, bool Queue = true);

	bool onLoop(float t);
};

#endif