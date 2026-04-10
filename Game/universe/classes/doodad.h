/*
	game/universe/classes/doodad.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __DOODAD_H__
#define __DOODAD_H__

class CFlagClass: public CClass
{
public:
	CFlagClass();
	CObject *CreateObject() const;
};

class CDoodadClass: public CClass
{
public:
	CDoodadClass(const std::string &Mesh, int Size, bool isAnimated = false);
};

#endif