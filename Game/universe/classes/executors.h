/*
	game/universe/classes/executors.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __EXECUTORS_H__
#define __EXECUTORS_H__

class CLaserSoldierClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CLaserSoldierClass();
};

class CGunSoldierClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CGunSoldierClass();
};

class CGatlingClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CGatlingClass();
};

#endif