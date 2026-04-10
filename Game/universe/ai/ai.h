/*
	game/universe/ai/ai.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __AI_H__
#define __AI_H__

struct ZONE
{
	vec2 upper, lower, pos;
	CObject *Flag;
	CBuildingObject *Factory;
	CGroup *Defenders;
	int Attacks, Priority, Energy, Power, Value;
	float Dist;
	float Construct;
};

class CPlayerAI: public CObjectListener, public CGroupListener
{
private:
	bool inited;
	CPlayer *Me;
	std::vector<ZONE> Zones;
	size_t *EnemyZone, *ReadySquadron;
	int StrikeforcePower, Attacks;
	float TimeSinceLastCheckup, TimeSinceLastAttack;
public:
	CPlayerAI(CPlayer *Me);
	~CPlayerAI();
	void Init();
	void Finalize();
	void Checkup(float t);
	void Loop(float t);

	void onOwnerChanged(CObject *Sender, CPlayer *PrevOwner);
	void onConstructed(CBuildingObject *Sender, CClass &C, CUnitObject *u);
};

#endif
