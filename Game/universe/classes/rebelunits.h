/*
	game/universe/classes/rebelunits.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __REBELUNITS_H__
#define __REBELUNITS_H__

class CHeroClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CHeroClass();
};

class CSmallMechClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CSmallMechClass();
};

class CBigMechClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CBigMechClass();
};

class CTankClass: public CUnitClass
{
protected:
	void Fire(const vec2 &v, float dir, CUnitObject &Target);
public:
	CTankClass();
};

#endif