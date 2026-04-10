/*
	game/universe/classes/buildings.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __BUILDINGS_H__
#define __BUILDINGS_H__

class CComCtrClass: public CBuildingClass
{
public:
	CComCtrClass();
	void OnComplete(CBuildingObject &Obj, CUnitClass &Task);
};

class CFactoryClass: public CBuildingClass
{
public:
	CFactoryClass();
	void OnComplete(CBuildingObject &Obj, CUnitClass &Task);
};

class CPowerPlantClass: public CBuildingClass
{
public:
	CPowerPlantClass();
};

#endif