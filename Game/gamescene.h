/*
	game/gamescene.h

	Copyright (c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __GAMESCENE_H__
#define __GAMESCENE_H__

#include "ui/ui.h"
#include "ui/hud.h"
#include "ui/minimap.h"
#include "soundengine.h"

const long WORLDENTITY = 0xBADB007;
const long WORLDBULLET = 0xBADB075;

const float FACTOR = 4.0f/3.0f;

class WorldEntity: public UserDefinedObject
{
public:
	int objectid;
	CObject *object;
	SceneNode *node;
	Entity *ent, *cone, *bbox;
	ParticleSystem *effect;
	bool Selected;
	AnimationState *mAnimationState;
	long getTypeID (void) const {	return WORLDENTITY;	}
};

class WorldBullet: public UserDefinedObject
{
public:
	BULLET *bullet;
	SceneNode *node;
	Entity *ent;
	long getTypeID (void) const {	return WORLDBULLET;	}
};

struct EVENT
{
	vec2 pos;
	float time;
	EVENT()	{	time=0.0f;	}
};

class GameScene: public CGameScene, 
	public CObjectListener, public CGroupListener, public CCmdListener
{
private:
	unsigned objectID, bulletID;
	HUD *Hud;
	RaySceneQuery *mRaySceneQuery, *mRayTerrainQuery;
	Camera *myCamera;
	
	bool CommandingMode, LassoMode, Shift, Control, MinimapMode, Paused;
	UNIT_COMMAND Command;

	EVENT LastEvent;

	SceneNode *SelectionMark, *RangeMark;
	vec2 SelStart, SelMouse, SelUpper, SelLower;

	float gamespeed, scrollspeed;
	bool PleaseKillMe;
public:
	GameScene(SceneManager *SceneMan):CGameScene(SceneMan)	{gamespeed = 1.0f; scrollspeed = 1.0f;}
	void OnEnter();
	void OnLeave();
	void OnRender(const FrameEvent& evt);
	void OnMouseDown(int Btn);
	void OnMouseUp(int Btn);
	void OnMouseMove(float X, float Y, float dx, float dy);
	void OnKeyDown(int Code);
	void OnKeyUp(int Code);
	void OnKeyPress(int Code, char Char, bool Alt, bool Ctrl, bool Shift);

	void CameraCheck();
	void CenterView(const vec2 &pos);
	void ScrollBy(const vec2 &pos);
	void Update();

	void onGroupUnitAdded(CGroup *Sender, CUnitObject *Unit);
	void onGroupUnitRemoved(CGroup *Sender, CUnitObject *Unit);
	void onGroupBuildingSet(CGroup *Sender, CBuildingObject *Building);
	void onGroupBuildingUnset(CGroup *Sender, CBuildingObject *Building);
	void onGroupNeedsUpdate(CGroup *Sender, CObject *Obj);

	void onBulletCreate(BULLET *B, const std::string &snd);
	void onBulletDestroy(BULLET *B);
	void onBulletUpdate(BULLET *B);
	void onCreate(CObject *Sender);
	void onDestroy(CObject *Sender);
	void onStatusChanged(CObject *Sender);
	void onStateChanged(CObject *Sender);
	void onOwnerChanged(CObject *Sender, CPlayer *PrevOwner);
	void onFrameMove(CObject *Sender, float t);
	void onCommand(CObject *Sender, UNIT_COMMAND Cmd, bool ai) {};

	void onConstructed(CBuildingObject *Sender, CClass &C, CUnitObject *Obj);
	void onUnderAttack(CUnitObject *Sender);

	void onHUDCommand(UNIT_COMMAND Cmd);
	void onHUDCancel();
	void onHUDMenu(bool pause);
};

#endif