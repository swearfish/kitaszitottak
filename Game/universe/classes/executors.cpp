/*
	game/universe/classes/executors.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"

#include "../scenario.h"
#include "../units.h"

CLaserSoldierClass::CLaserSoldierClass()
: CUnitClass(L"hadnagy",	// rang
			 "soldier",		// portré
			 50,			// HP
			 1,				// Páncél
			 LaserDamage,	// Sebzés
			 0,				// MinAttackRange
			 25,			// MaxAttackRange
			 35,			// SightRange
			 15,			// Speed
			 1,				// AttackSpeed
			 2,				// Építési idõ
			 1,				// Controls
			 35,			// Költség
			 1,				// Tech
			 cmdMOVE | cmdATTACK | cmdSTOP | cmdHOLDPOSITION | cmdPATROL,
			 false,true,aiATTACK_EVERYTHING,"","")
{
	Name=L"Járõr";
	Mesh="katona.mesh";
	Side=sEXECUTORS;
	Size=2;
	Organic=true;
}

void CLaserSoldierClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	World::getScenario().StartBullet(vec2(v.x,v.y),&Target,"laser.mesh","laser",LaserDamage,
		EnergySpeed,0.1f);
}

CGunSoldierClass::CGunSoldierClass()
: CUnitClass(L"ezredes",	// rang
			 "rambo",		// portré
			 75,			// HP
			 2,				// Páncél
			 GunDamage,		// Sebzés
			 0,				// MinAttackRange
			 25,			// MaxAttackRange
			 35,			// SightRange
			 15,			// Speed
			 3,				// AttackSpeed
			 5,				// Építési idõ
			 2,				// Controls
			 80,			// Költség
			 2,				// Tech
			 cmdMOVE | cmdATTACK | cmdSTOP | cmdHOLDPOSITION | cmdPATROL,
			 false,true,aiATTACK_EVERYTHING,"","")
{
	Name=L"Végrehajtó";
	Mesh="katona2.mesh";
	Side=sEXECUTORS;
	Size=2;
	Organic=true;
}

void CGunSoldierClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	World::getScenario().StartBullet(vec2(v.x,v.y),&Target,"golyo.mesh","machinegun",GunDamage,
		AmmoSpeed,0.05f);
}

CGatlingClass::CGatlingClass()
: CUnitClass(L"hadnagy",	// rang
			 "gatling",		// portré
			 275,			// HP
			 8,				// Páncél
			 6*PlasmaDamage,// Sebzés
			 1,				// MinAttackRange
			 35,			// MaxAttackRange
			 35,			// SightRange
			 0,				// Speed
			 6,				// AttackSpeed
			 0,				// Építési idõ
			 3,				// Controls
			 15,			// Költség
			 4,				// Tech
			 cmdATTACK | cmdSTOP,
			 true,false,aiATTACK_EVERYTHING,"","")
{
	Name=L"Plazma löveg";
	Mesh="gatling.mesh";
	Side=sEXECUTORS;
	Size=8;
	Animated=false;
}

void CGatlingClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	vec2 f=vec2(sin(dir),cos(dir));
	World::getScenario().StartBullet(vec2(v.x+f.x,v.y+f.y),&Target,"plazma.mesh","",
		3*PlasmaDamage, EnergySpeed,0.3f);
	World::getScenario().StartBullet(vec2(v.x-f.x,v.y-f.y),&Target,"plazma.mesh","plasma",
		3*PlasmaDamage, EnergySpeed,0.3f);
}