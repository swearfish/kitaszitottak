/*
	game/universe/classes/doodad.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/


#include "afx.h"

#include "../scenario.h"

CFlagClass::CFlagClass()
: CClass(otFlag)
{
	Mesh="flag.mesh";
	Size=6;
}

CObject *CFlagClass::CreateObject() const
{
	CObject *ret = CClass::CreateObject();
	ret->setDirection(3.14*2);
	return ret;
}

CDoodadClass::CDoodadClass(const std::string &M, int S, bool Anim)
: CClass(otTerrain)
{
	Mesh=M;
	Size=S;
	Animated = Anim;
}