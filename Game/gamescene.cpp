/*
	game/gamescene.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "scenemgr.h"
#include "universe/scenario.h"
#include "gamescene.h"
#include "menu/options.h"
#include "menu/endscene.h"

using namespace Ogre;

void GameScene::OnEnter()
{
	CEGUI::MouseCursor::getSingleton().show();
	SoundEngine::getSingleton().PlayMusic(true);
	
	gamespeed = ((OptionsScene*)CGameSceneManager::getSingleton().getScene(L"OptionsScene"))->getGameSpeed();
	scrollspeed = ((OptionsScene*)CGameSceneManager::getSingleton().getScene(L"OptionsScene"))->getScrollSpeed();
    //SceneMgr->setSkyDome(true, "Examples/CloudySky", 5, 8);
	SceneMgr->setAmbientLight(ColourValue(0.2, 0.2, 0.2));
	//SceneMgr->setShadowTechnique( SHADOWTYPE_STENCIL_ADDITIVE );
	//SceneMgr->setShadowTechnique( SHADOWTYPE_STENCIL_MODULATIVE );
	//SceneMgr->setShadowTechnique( SHADOWTYPE_TEXTURE_MODULATIVE );
	//SceneMgr->setShadowTextureSize(512);
	SceneMgr->setShadowTextureSize( 1024 );
	SceneMgr->setShadowFarDistance(500);
	SceneMgr->setShadowDirLightTextureOffset(0.7);
	
    //SceneMgr->setSkyDome(true, "SkyBox", 5, 8);
	Light *light = SceneMgr->createLight( "Sun" );
	light->setType( Light::LT_DIRECTIONAL );
	light->setDirection(-0.75,-0.6,-0.75);
	light->setCastShadows(true);
	//light->setPosition( Vector3(80, 270, -190) );
	light->setDiffuseColour( 0.3, 0.3, 0.3 );
	light->setSpecularColour( 1.0, 1.0, 1.0 ); 

	mRaySceneQuery = SceneMgr->createRayQuery( Ray( ) );
	mRayTerrainQuery = SceneMgr->createRayQuery( Ray( ) );
	myCamera = SceneMgr->getCamera("PlayerCam");

	objectID = 0;
	bulletID = 0;
	World::Initialize();
	World::NewGame("");
	World::getScenario().setObjectListener(this);
	World::getScenario().setGroupListener(this);

	/*for (int x=0; x<767; x++)
		for (int y=0; y<767; y++)
		{
			FIELD &f = World::getScenario().getMap().getField(x,y);
			
			Ray MapRay(Vector3(x*FACTOR+FACTOR/2, 1000.0f, y*FACTOR+FACTOR/2),
				Vector3::NEGATIVE_UNIT_Y);
			mRayTerrainQuery->setSortByDistance(false,1);
			mRayTerrainQuery->setQueryMask(0);
			mRayTerrainQuery->setRay(MapRay);
			RaySceneQueryResult &result = mRayTerrainQuery->execute();
			RaySceneQueryResult::iterator itr = result.begin();
		Vector3 IntersPos;
			if (itr != result.end() && itr->worldFragment)
				IntersPos = itr->worldFragment->singleIntersection;
			else
				IntersPos = Vector3(MapRay.getOrigin().x, 0, MapRay.getOrigin().y);
			if (IntersPos.y>=1.0f)
				f.Height=IntersPos.y;
			else f.Height=0.0f;
		}
	World::getScenario().getMap().Save("map.dat");*/
	Hud = new HUD(this);

	srand(GetTickCount());

	vec2 startpos;
	FILE *f = fopen("map\\demo.map","rt");
	if (f)
	{
		startpos = World::getScenario().Load(f);
		fclose(f);
	}
	
	World::getScenario().getPlayer(0).setEnergy(100);

	CenterView(startpos);

	Entity *ent = SceneMgr->createEntity( "Selection", "selection.mesh" );
	SelectionMark = SceneMgr->getRootSceneNode()->createChildSceneNode("Selection");
	SelectionMark->attachObject(ent);
	SelectionMark->setPosition(Vector3(20*FACTOR,10,20*FACTOR));
	SelectionMark->setScale(1.0,0.05,1.0);
	SelectionMark->setVisible(false);
	ent->setCastShadows(false);

	ent = SceneMgr->createEntity( "Range", "range.mesh" );
	RangeMark = SceneMgr->getRootSceneNode()->createChildSceneNode("Range");
	RangeMark->attachObject(ent);
	RangeMark->setPosition(Vector3(20*FACTOR,10,20*FACTOR));
	RangeMark->setScale(1.0,0.05,1.0);
	RangeMark->setVisible(false);
	ent->setCastShadows(false);

	Hud->UpdateSelection();

	CommandingMode = LassoMode = MinimapMode = false;
	Shift = Control = false;

	SoundEngine::getSingleton().ClearPlayList();
	SoundEngine::getSingleton().AddtoPlayList("sound\\music\\ingame1.ogg");
	SoundEngine::getSingleton().AddtoPlayList("sound\\music\\ingame2.ogg");
	SoundEngine::getSingleton().AddtoPlayList("sound\\music\\ingame3.ogg");
	SoundEngine::getSingleton().AddtoPlayList("sound\\music\\ingame4.ogg");
	SoundEngine::getSingleton().AddtoPlayList("sound\\music\\ingame5.ogg");
	SoundEngine::getSingleton().PlayMusic(true);
	PleaseKillMe = false;
	Paused=false;
}

void GameScene::OnLeave()
{
	//SceneMgr->setSkyDome(false, "SkyBox");
	SceneMgr->removeLight("Sun");
	SceneMgr->removeEntity("Range");
	SceneMgr->removeEntity("Selection");
	SceneMgr->getRootSceneNode()->removeAndDestroyChild(RangeMark->getName());
	SceneMgr->getRootSceneNode()->removeAndDestroyChild(SelectionMark->getName());
	World::Finalize();
	delete Hud;
	delete mRaySceneQuery;
	delete mRayTerrainQuery;
	SoundEngine::getSingleton().ClearPlayList();
	SoundEngine::getSingleton().AddtoPlayList("sound\\kitaszitott.ogg");
}

void GameScene::OnRender(const FrameEvent& evt)
{
	if (Paused) return;
	//mAnimationState->addTime(evt.timeSinceLastFrame);
	CEGUI::Point p = GUI::getRoot()->screenToWindow(CEGUI::MouseCursor::getSingleton().getPosition());
	
	int x=0.0f,y=0.0f;
	if (p.d_x<0.01f) x=-1;
	if (p.d_y<0.01f) y=-1;
	if (p.d_x>0.99f) x=1; 
	if (p.d_y>0.99f) y=1;
	if (x || y)
		ScrollBy(vec2(x*evt.timeSinceLastFrame*scrollspeed*30.0f,y*evt.timeSinceLastFrame*scrollspeed*30.0f));
	float t = min(evt.timeSinceLastFrame*gamespeed,0.1f);
	World::getScenario().FrameMove(t*gamespeed);
	Hud->Timer(evt.timeSinceLastFrame);
	if (LastEvent.time>0.0f)
	{
		LastEvent.time-=evt.timeSinceLastFrame;
		if (LastEvent.time<=0)
			Hud->hideMessage();
	}
	if(PleaseKillMe)
	{
		((EndScene*)CGameSceneManager::getSingleton().getScene(L"EndScene"))->setWin(false);
		CGameSceneManager::getSingleton().GotoScene(L"EndScene");;
	} else
	if(World::getScenario().getNumFlags(2)<=0)
	{
		((EndScene*)CGameSceneManager::getSingleton().getScene(L"EndScene"))->setWin(true);
		CGameSceneManager::getSingleton().GotoScene(L"EndScene");;
	}
}

void GameScene::CameraCheck()
{
	Vector3 Loc = myCamera->getPosition();
	if (Loc.x<31.0f*FACTOR) Loc.x=31.0f*FACTOR;
	if (Loc.x>746.0f*FACTOR) Loc.x=746.0f*FACTOR;
	if (Loc.z<58.0f+35.0f*FACTOR) Loc.z=58.0f+35.0f*FACTOR;
	if (Loc.z>58.0f+720.0f*FACTOR) Loc.z=58.0f+720.0f*FACTOR;
	myCamera->setPosition(Loc);
	myCamera->lookAt(Vector3(Loc.x,25,Loc.z-40.0f));
	Hud->getMMap()->UpdateCamera();
	/*x,120,40+y
	x,25,y

	0,-95,-40
	myCamera*/
	/*Loc.y-=50;
	Loc.z-=40;*/
	Loc.y += SoundEngine::getSingleton().adjusty;
	Loc.z += SoundEngine::getSingleton().adjustz;
//	SoundEngine::getSingleton().setListener(Loc,Vector3(0,0,0),Vector3(0,0,-1),Vector3(0,1,0));
	SoundEngine::getSingleton().setListener(Loc,Vector3(0,0,0),myCamera->getDirection(),myCamera->getUp());
}

void GameScene::CenterView(const vec2 &v)
{
	myCamera->setPosition(Vector3(v.x*FACTOR,120,40.0f+v.y*FACTOR));
	myCamera->lookAt(Vector3(v.x*FACTOR,25,v.y*FACTOR));
	CameraCheck();
	Hud->getMMap()->UpdateCamera();
}

void GameScene::ScrollBy(const vec2 &v)
{
	myCamera->move(Vector3(v.x*5.0f,0.0f,v.y*5.0f));
	CameraCheck();
	Hud->getMMap()->UpdateCamera();
}

void GameScene::onGroupUnitAdded(CGroup *Sender, CUnitObject *Unit)
{
	if (Sender==&World::getScenario().getPlayer(0).getSelection())
	{
		WorldEntity *we = (WorldEntity *)Unit->getVisualData();
		we->bbox->setVisible(true);
		we->Selected=true;
		Hud->UpdateSelection();
	}
}

void GameScene::onGroupUnitRemoved(CGroup *Sender, CUnitObject *Unit)
{
	if (Sender==&World::getScenario().getPlayer(0).getSelection())
	{
		WorldEntity *we = (WorldEntity *)Unit->getVisualData();
		we->bbox->setVisible(false);
		we->Selected=false;
		Hud->UpdateSelection();
	}
}

void GameScene::onGroupBuildingSet(CGroup *Sender, CBuildingObject *Building)
{
	if (Sender==&World::getScenario().getPlayer(0).getSelection())
	{
		WorldEntity *we = (WorldEntity *)Building->getVisualData();
		we->bbox->setVisible(true);
		Hud->UpdateSelection();
	}
}

void GameScene::onGroupBuildingUnset(CGroup *Sender, CBuildingObject *Building)
{
	if (Sender==&World::getScenario().getPlayer(0).getSelection())
	{
		WorldEntity *we = (WorldEntity *)Building->getVisualData();
		we->bbox->setVisible(false);
		Hud->UpdateSelection();
	}
}

void GameScene::onGroupNeedsUpdate(CGroup *Sender, CObject *Obj)
{
	Hud->UpdateSelection(true);
}

void GameScene::onConstructed(CBuildingObject *Sender, CClass &C, CUnitObject *u)
{
	if (Sender->getOwner()->getID()!=1)
		return;
	if (LastEvent.time<=0.0f)
	{
		Hud->setMessage(C.getName()+L" elkészült");
		LastEvent.pos=Sender->getPos();
		LastEvent.time=5.0f;
	}
	Hud->getMinimap()->AddPing(Sender->getPos(),5.0f);
}

void GameScene::onUnderAttack(CUnitObject *Sender)
{
	if (Sender->getOwner()==&World::getScenario().getPlayer(0))
		return;
	Hud->setMessage(L"A seregedet megtámadták!");
	LastEvent.pos=Sender->getPos();
	LastEvent.time=5.0f;
	Hud->getMinimap()->AddPing(Sender->getPos(),5.0f);
}

void GameScene::onHUDCommand(UNIT_COMMAND Cmd)
{
	CommandingMode=false;
	switch (Cmd)
	{
	case cmdMOVE:
	case cmdATTACK:
	case cmdPATROL:
		CommandingMode=true;
		GUI::setCursor(true);
		Command=Cmd;
		break;
	case cmdSTOP:
	case cmdHOLDPOSITION:
	case cmdSPECIAL:
		World::getScenario().getPlayer(0).getSelection().COMMAND(cmdSTOP);
		World::getScenario().getPlayer(0).getSelection().COMMAND(Cmd);
		break;
	}
}

void GameScene::onHUDCancel()
{
	CommandingMode=false;
}

void GameScene::onHUDMenu(bool pause)
{
	Paused=pause;
}