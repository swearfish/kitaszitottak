/*
	game/universe/classes/buildings.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/


#include "afx.h"

#include "../scenario.h"

CComCtrClass::CComCtrClass()
: CBuildingClass("main",5)
{
	Name=L"Parancsnokság";
	Mesh="main.mesh";
	Size=40;
}

void CComCtrClass::OnComplete(CBuildingObject &Obj, CUnitClass &Task)
{
	vec2 p = Obj.getPos();
	CUnitObject *unit = (CUnitObject *)World::getScenario().CreateObject(&Task);
	unit->setExcludeObject(&Obj);
	Obj.setPrevBuilt(unit);
	unit->setPos(vec2(p.x,p.y+13.0f));
}

CFactoryClass::CFactoryClass()
: CBuildingClass("factory",3)
{
	Name=L"Gyár";
	Mesh="factory.mesh";
	Size=30;
}

void CFactoryClass::OnComplete(CBuildingObject &Obj, CUnitClass &Task)
{
	vec2 p = Obj.getPos();
	CUnitObject *unit = (CUnitObject *)World::getScenario().CreateObject(&Task);
	unit->setExcludeObject(&Obj);
	Obj.setPrevBuilt(unit);
	unit->setPos(vec2(p.x,p.y+10.0f));
}

CPowerPlantClass::CPowerPlantClass()
: CBuildingClass("power",6)
{
	Name=L"Erõmû";
	Mesh="energia.mesh";
	Size=10;
	Animated=false;
}
