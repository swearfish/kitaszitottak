/*
	game/gamescene/input.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "../scenemgr.h"
#include "../universe/scenario.h"
#include "../gamescene.h"

using namespace Ogre;

void GameScene::OnMouseDown(int Btn)
{
	if (Paused) return;
	CEGUI::Point p = GUI::getRoot()->screenToWindow(CEGUI::MouseCursor::getSingleton().getPosition());
	MinimapMode = false;
	if (p.d_y<0.062f || p.d_x>0.8f)
	{
		float x = (824.0f+34.0f)/1024.0f;
		float y = (34.0f)/768.0f;
		if (p.d_x< x || p.d_x>x+(128.0f/1024.0f) ||
			p.d_y< y || p.d_y>y+(128.0f/768.0f))
			return;
		x = (p.d_x-x)/(128.0f/1024.0f);
		y = (p.d_y-y)/(128.0f/768.0f);
		if (Btn == MouseEvent::BUTTON0_MASK)
		{
			MinimapMode = true;
			Vector3 pos = Hud->getMMap()->OnMouseDown(x,y);
			myCamera->setPosition(pos);
			myCamera->lookAt(Vector3(pos.x,25,pos.y-40.0f));
			CameraCheck();
			Hud->getMMap()->UpdateCamera();
		} else if (Btn == MouseEvent::BUTTON1_MASK)
		{
			
			World::getScenario().getPlayer(0).getSelection().COMMAND(cmdMOVE,
				vec2(x*World::getScenario().getMap().getMapWidth(), y*World::getScenario().getMap().getMapHeight()));
		}
		//Hud->getMMap()->OnMouseDown(x,y);
		return;
	}
	if (CommandingMode)
		GUI::setCursor(false);
	Ray mouseRay = myCamera->getCameraToViewportRay( p.d_x, p.d_y );
	mRaySceneQuery->setRay( mouseRay );
	mRaySceneQuery->setSortByDistance( true );

	RaySceneQueryResult &result = mRaySceneQuery->execute();
	RaySceneQueryResult::iterator itr;

	bool FoundUnit = false, CmdProcessed = false, NoLasso=false;

	if (!CommandingMode && Btn==MouseEvent::BUTTON0_MASK)
		World::getScenario().getPlayer(0).getSelection().SelectNothing();

	for ( itr = result.begin( ); itr != result.end(); itr++ )
	{
		if ( itr->worldFragment)
		{
			Vector3 location = itr->worldFragment->singleIntersection;
			switch (Btn)
			{
			case MouseEvent::BUTTON0_MASK:
				if (CommandingMode)
				{
					if (!Shift)
						World::getScenario().getPlayer(0).getSelection().COMMAND(cmdSTOP);
					World::getScenario().getPlayer(0).getSelection().COMMAND(Command,
						vec2(location.x/FACTOR, location.z/FACTOR));
					CommandingMode=false;
					FoundUnit=true;
					Hud->UpdateSelection();	
				} else if (!NoLasso) {
					SelStart = SelMouse = SelUpper = SelLower = vec2(location.x/FACTOR,location.z/FACTOR);
					LassoMode=true;
				}
				break;
			case MouseEvent::BUTTON1_MASK:
				if (CmdProcessed)
					break;
				if (!CommandingMode)
				{
					CGroup &G = World::getScenario().getPlayer(0).getSelection();
					if (G.getNumUnits()>0 && G.getUnit(0).getOwner()==&World::getScenario().getPlayer(0))
					{
						if (!Shift)
							World::getScenario().getPlayer(0).getSelection().COMMAND(cmdSTOP);
						World::getScenario().getPlayer(0).getSelection().COMMAND(cmdMOVE,
							vec2(location.x/FACTOR, location.z/FACTOR));
					}
				} else CommandingMode=false;
				Hud->UpdateSelection();	
				break;
			}
		} 

		if ( itr->movable && !FoundUnit)
		{
			UserDefinedObject *o = itr->movable->getUserObject();
			if (o)
				if (o->getTypeID()==WORLDENTITY)
				{
					WorldEntity *we = (WorldEntity *)o;
					switch (Btn)
					{
					case MouseEvent::BUTTON0_MASK:
						if (!CommandingMode)
						{
							switch (we->object->getClass().getType())
							{
							case otUnit:
								if (!Shift)
									World::getScenario().getPlayer(0).getSelection().SelectNothing();
								World::getScenario().getPlayer(0).getSelection().AddUnit((CUnitObject *)we->object);
								FoundUnit=true;
								break;
							case otBuilding:
								if (!Shift)
									World::getScenario().getPlayer(0).getSelection().SelectNothing();
								World::getScenario().getPlayer(0).getSelection().setBuilding((CBuildingObject *)we->object);
								break;
							}
						} else {
							if (!Shift)
								World::getScenario().getPlayer(0).getSelection().COMMAND(cmdSTOP);
							World::getScenario().getPlayer(0).getSelection().COMMAND(Command,
								we->object);
							CommandingMode=false;
							FoundUnit=true;
							NoLasso=true;
							Hud->UpdateSelection();
							break;
						}
						break;
					case MouseEvent::BUTTON1_MASK:
						CGroup &G = World::getScenario().getPlayer(0).getSelection();
						if (G.getNumUnits()>0 && G.getUnit(0).getOwner()==&World::getScenario().getPlayer(0))
						{
							if (!Shift)
								G.COMMAND(cmdSTOP);
							if (we->object->getClass().getType()!=otUnit || 
								we->object->getOwner()==&World::getScenario().getPlayer(0)) 
								G.COMMAND(cmdMOVE, we->object);
							else G.COMMAND(cmdATTACK, we->object);
							CommandingMode=false;
							CmdProcessed=true;
							FoundUnit=true;
							NoLasso=true;
							Hud->UpdateSelection();
						}
						break;
					}
				}
		}
	}
}

void GameScene::OnMouseUp(int Btn)
{
	if (Paused) return;
	if (LassoMode)
	{
		CGroup &Sel = World::getScenario().getPlayer(0).getSelection();
		CPlayer *Player = &World::getScenario().getPlayer(0);
		for (unsigned i=0; i<World::getScenario().getNumObjects(); i++)
		{
			CObject &c = World::getScenario().getObject(i);
			vec2 v = c.getPos();
			float s=c.getClass().getSize()/2.0f;
			if (c.getClass().getType()==otUnit && c.getOwner()==Player &&
				v.x>=SelUpper.x-s && v.x<=SelLower.x+s &&
				v.y>=SelUpper.y-s*2 && v.y<=SelLower.y+s)
			{
				if (Sel.getBuilding())
					Sel.SelectNothing();
				if (Sel.getNumUnits()==1)
					if (Sel.getUnit(0).getOwner()!=Player)
						Sel.SelectNothing();
				Sel.AddUnit((CUnitObject *)&c);
			}
		}
		Hud->UpdateSelection();
		SelectionMark->setVisible(false);
		LassoMode=false;
	}
	MinimapMode = false;
}

void GameScene::OnMouseMove(float X, float Y, float dx, float dy)
{
	if (Paused) return;
	if (Y<0.062f || X>0.8f)
	{
		if(!MinimapMode)
			return;
		float x = (824.0f+34.0f)/1024.0f;
		float y = (34.0f)/768.0f;
		if (X< x || X>x+(128.0f/1024.0f) ||
			Y< y || Y>y+(128.0f/768.0f))
			return;
		x = (X-x)/(128.0f/1024.0f);
		y = (Y-y)/(128.0f/768.0f);
		Vector3 pos = Hud->getMMap()->OnMouseDown(x,y);
		myCamera->setPosition(pos);
		myCamera->lookAt(Vector3(pos.x,25,pos.y-40.0f));
		CameraCheck();
		Hud->getMMap()->UpdateCamera();
		return;
	}
	bool rangemark = false;
	Ray mouseRay = myCamera->getCameraToViewportRay( X, Y);
	mRaySceneQuery->setRay( mouseRay );
	mRaySceneQuery->setSortByDistance( false );

	RaySceneQueryResult &result = mRaySceneQuery->execute();
	RaySceneQueryResult::iterator itr;

	for ( itr = result.begin( ); itr != result.end(); itr++ )
	{
		if ( itr->worldFragment && LassoMode)
		{
			Vector3 location = itr->worldFragment->singleIntersection;
			SelMouse = vec2(location.x/FACTOR,location.z/FACTOR);
			SelUpper=vec2(min(SelStart.x,SelMouse.x),min(SelStart.y,SelMouse.y));
			SelLower=vec2(max(SelStart.x,SelMouse.x),max(SelStart.y,SelMouse.y));
			SelectionMark->setVisible(true);
			SelectionMark->setPosition(Vector3(SelUpper.x*FACTOR,5.0f,SelUpper.y*FACTOR));
			float sx=(SelLower.x-SelUpper.x)/100.0f*FACTOR;
			float sy=(SelLower.y-SelUpper.y)/100.0f*FACTOR;
			SelectionMark->setScale(Vector3(sx,0.06f,sy));
			break;
		}
		if (itr->movable)
		{
			UserDefinedObject *o = itr->movable->getUserObject();
			if (o)
				if (o->getTypeID()==WORLDENTITY)
				{
					WorldEntity *we = (WorldEntity *)o;
					if (we->object->getClass().getType()==otUnit && we->Selected)
					{
						float range = ((CUnitClass &)we->object->getClass()).getMaxAttackRange();
						range*=(FACTOR/16.0f)/6.25f;
						RangeMark->setPosition(we->object->getPos().x*FACTOR,5.0f,we->object->getPos().y*FACTOR);
						RangeMark->setScale(Vector3(range,0.06f,range));
						rangemark=true;
					} else if (we->object->getClass().getType()==otFlag)
					{
						float range = FlagRange;
						range*=(FACTOR/16.0f)/6.25f;
						RangeMark->setPosition(we->object->getPos().x*FACTOR,5.0f,we->object->getPos().y*FACTOR);
						RangeMark->setScale(Vector3(range,0.06f,range));
						rangemark=true;
					}
				}
		}
	}
	RangeMark->setVisible(rangemark);
}

void GameScene::OnKeyDown(int Code)
{
	if (Paused) return;
	switch (Code)
	{
	case KC_LSHIFT:
	case KC_RSHIFT:
		Shift=true;
		break;
	case KC_LCONTROL:
	case KC_RCONTROL:
		Control=true;
		break;
	}
}

void GameScene::OnKeyUp(int Code)
{
	if (Paused) return;
	switch (Code)
	{
	case KC_LSHIFT:
	case KC_RSHIFT:
		Shift=false;
		break;
	case KC_LCONTROL:
	case KC_RCONTROL:
		Control=false;
		break;
	}
}

void GameScene::OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift)
{
	if (Paused) return;
	if (Code>=KC_1 && Code<=KC_0)
	{
		int gid = Code-KC_1;
		if (Ctrl)
			World::getScenario().getPlayer(0).getGroup(gid).Assign(
				World::getScenario().getPlayer(0).getSelection());
		else World::getScenario().getPlayer(0).getSelection().Assign(
				World::getScenario().getPlayer(0).getGroup(gid));
		return;
	}
	if (!CommandingMode)
	{
		switch (Code)
		{
		case KC_M: Hud->OnCommand("move"); break;
		case KC_S: Hud->OnCommand("stop"); break;
		case KC_A: Hud->OnCommand("attack"); break;
		case KC_P: Hud->OnCommand("patrol"); break;
		case KC_H: Hud->OnCommand("hold"); break;
		}
	} else if (Code==KC_ESCAPE || Code==KC_C) Hud->OnCommand("stop");
	switch (Code)
	{
	case KC_SPACE: 
		if (LastEvent.time>0.0f)
		{
			CenterView(LastEvent.pos);
			break;
		}
	case KC_TAB: {
		CGroup &G = World::getScenario().getPlayer(0).getSelection();
		if (G.getNumUnits()>0)
		{
			vec2 v;
			for (size_t i=0; i<G.getNumUnits(); i++)
			{
				v.x+=G.getUnit(i).getPos().x;
				v.y+=G.getUnit(i).getPos().y;
			}
			v.x/=G.getNumUnits();
			v.y/=G.getNumUnits();
			CenterView(v);
		}
		if (G.getBuilding())
			CenterView(G.getBuilding()->getPos());
		} break;
	}
}