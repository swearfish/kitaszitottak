/*
	game/universe/classes/rebelunits.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"

#include "../scenario.h"
#include "../units.h"

CHeroClass::CHeroClass()
: CUnitClass(L"tábornok",	// rang
			 "hero",		// portré
			 120,			// HP
			 3,				// Páncél
			 2*PlasmaDamage, // Sebzés
			 1,				// MinAttackRange
			 30,			// MaxAttackRange
			 30,			// SightRange
			 15,			// Speed
			 6,				// AttackSpeed
			 0,				// Építési idõ
			 1,				// Controls
			 0,				// Költség
			 8,				// Tech
			 cmdMOVE | cmdATTACK | cmdSTOP | cmdHOLDPOSITION | cmdPATROL,
			 false,true,aiATTACK_EVERYTHING,"","")
{
	Name=L"Kovács Sándor";
	Mesh="hero.mesh";
	Side=sREBELS;
	Size=2;
	Organic=true;
}

void CHeroClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	World::getScenario().StartBullet(vec2(v.x,v.y),&Target,"plazma.mesh","plasma",2*PlasmaDamage,
		EnergySpeed,0.2f);
}

CSmallMechClass::CSmallMechClass()
: CUnitClass(L"hadnagy",	// rang
			 "mecha",		// portré
			 75,			// HP
			 2,				// Páncél
			 2*LaserDamage, // Sebzés
			 0,				// MinAttackRange
			 25,			// MaxAttackRange
			 30,			// SightRange
			 20,			// Speed
			 3,				// AttackSpeed
			 5,				// Építési idõ
			 1,				// Controls
			 80,			// Költség
			 1,				// Tech
			 cmdMOVE | cmdATTACK | cmdSTOP | cmdHOLDPOSITION | cmdPATROL,
			 false,false,aiATTACK_EVERYTHING,"","")
{
	Name=L"Szöcske";
	Mesh="mech1a.mesh";
	Side=sREBELS;
	Size=2;
}

void CSmallMechClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	vec2 f=vec2(sin(dir),cos(dir));
	World::getScenario().StartBullet(vec2(v.x+f.x,v.y+f.y),&Target,"laser.mesh","laser", LaserDamage,
		EnergySpeed,0.1f);
	World::getScenario().StartBullet(vec2(v.x-f.x,v.y-f.y),&Target,"laser.mesh","", LaserDamage,
		EnergySpeed,0.1f);
}

CBigMechClass::CBigMechClass()
: CUnitClass(L"százados",	// rang
			 "mechb",		// portré
			 125,			// HP
			 5,				// Páncél
			 2*PlasmaDamage+LaserDamage, // Sebzés
			 0,				// MinAttackRange
			 25,			// MaxAttackRange
			 25,			// SightRange
			 10,			// Speed
			 5,				// AttackSpeed
			 15,			// Építési idõ
			 3,				// Controls
			 180,			// Költség
			 2,				// Tech
			 cmdMOVE | cmdATTACK | cmdSTOP | cmdHOLDPOSITION | cmdPATROL,
			 true,false,aiATTACK_EVERYTHING,"","")
{
	Name=L"Árvíztûrõ";
	Mesh="mech2.mesh";
	Side=sREBELS;
	Size=4;
}

void CBigMechClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	vec2 f=vec2(sin(dir),cos(dir));
	World::getScenario().StartBullet(vec2(v.x+f.x,v.y+f.y),&Target,"plazma.mesh","", 
		PlasmaDamage, EnergySpeed,0.2f);
	World::getScenario().StartBullet(vec2(v.x-f.x,v.y-f.y),&Target,"plazma.mesh","",
		PlasmaDamage, EnergySpeed,0.2f);
	World::getScenario().StartBullet(v,&Target,"laser.mesh","laser",LaserDamage,
		EnergySpeed,0.1f);
}

CTankClass::CTankClass()
: CUnitClass(L"ezredes",	// rang
			 "tank",		// portré
			 175,			// HP
			 8,				// Páncél
			 4*PlasmaDamage, // Sebzés
			 20,			// MinAttackRange
			 35,			// MaxAttackRange
			 35,			// SightRange
			 8,				// Speed
			 20,			// AttackSpeed
			 30,			// Építési idõ
			 5,				// Controls
			 300,			// Költség
			 3,				// Tech
			 cmdMOVE | cmdATTACK | cmdSTOP | cmdHOLDPOSITION | cmdPATROL,
			 true,false,aiATTACK_EVERYTHING,"","")
{
	Name=L"Ostrom tank";
	Mesh="tank.mesh";
	Side=sREBELS;
	Size=6;
	Animated=false;
}

void CTankClass::Fire(const vec2 &v, float dir, CUnitObject &Target)
{
	World::getScenario().StartBullet(v,&Target,"plazma.mesh","plasma",4*PlasmaDamage,
		EnergySpeed,0.4f);
}