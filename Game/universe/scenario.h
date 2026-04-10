/*
	game/universe/scenario.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __SCENARIO_H__
#define __SCENARIO_H__

#include <string>
#include <vector>

struct BULLET;

#include "defs.h"
#include "ai/node.h"
#include "map.h"
#include "players.h"
#include "ai/ai.h"

const int FLAG = 0;
const int UNIT_SMALLMECH = 1;
const int UNIT_BIGMECH = 2;
const int UNIT_TANK = 3;
const int UNIT_GENERAL = 4;
const int UNIT_SOLDIER = 5;
const int UNIT_RAMBO = 6;
const int UNIT_GATLING = 7;
const int STRUCT_COMCTR = 8;
const int STRUCT_FACTORY = 9;
const int STRUCT_POWERPLANT = 10;
const int DOODAD_HOSOKTERE = 11;
const int DOODAD_SZEPMUVESZETI = 12;
const int DOODAD_NEMZETIGALERIA = 13;
const int DOODAD_WALL = 14;
const int DOODAD_GUARDTOWER = 15;
const int DOODAD_LAMP = 16;
const int DOODAD_HOUSE1 = 17;
const int DOODAD_HOUSE2 = 18;
const int DOODAD_HOUSE3 = 19;

const int MaxNumPlayers = 3;

const float FlagRange = 50.0f;

struct BULLET
{
	CUnitObject *Target;
	vec2 pos;
	float dir, dx, dy, life, size, speed;
	std::string tex;
	int Damage;
	void *Custom;
};

class CScenario
{
public:
	typedef std::vector<BULLET> BulletArray;
private:
	std::wstring Description, Author;
	ObjectArray Objects, Flags;
	BulletArray Bullets;
	CMap *Map;
	CObjectListener *ObjListener;
	CGroupListener *GrpListener;
	CPlayer Players[MaxNumPlayers];
	CPlayerAI *PlayersAI[MaxNumPlayers];
	int n_Flags[MaxNumPlayers+1];

	float Cnt;
	void RefreshBullet(BULLET &b);
	bool MoveBullet(BULLET &b, float t);
public:
	CScenario();
	~CScenario();

	int getNumFlags(int PID)	{	return n_Flags[PID];	}

	vec2 Load(FILE *F);
	bool Save(FILE *F);

	void StartBullet(const vec2 &pos, CUnitObject *t, const std::string &tex, 
		const std::string &snd, int dmg, int speed, float size);
	
	CMap &getMap() const		{	return *Map;			}
	size_t getNumObjects()		{	return Objects.size();	}
	CObject &getObject(size_t i){	return *Objects[i];		}
	CPlayer &getPlayer(int id)	{	return Players[id];		}

	CObject *LocateNearbyObject(const vec2 &v, float range, CObject *Exclude = NULL);
	int GetFirePowerAtLocation(const vec2 &v, float range, CPlayer *Army);
	void CaptureFlag(CObject &Flag, CPlayer *Own);

	void setObjectListener(CObjectListener *l)	{	ObjListener = l;		}
	CObjectListener *getObjectListener() const	{	return ObjListener;		}
	void setGroupListener(CGroupListener *l);
	CGroupListener *getGroupListener() const	{	return GrpListener;		}

	CObject *CreateObject(const CClass *Class);

	void FrameMove(float t);
};

namespace World {
	void Initialize();
	void Finalize();

	bool NewGame(const std::string &map);
	bool LoadGame(const std::string &savename);
	bool SaveGame(const std::string &savename);
	bool EndGame();

	CScenario &getScenario();
	size_t getNumClasses();
	CClass *getClass(size_t id);
	CClass *getClass(const std::wstring &name);
};

#endif