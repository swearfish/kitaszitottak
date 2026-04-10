/*
	game/gamescene/entities.cpp

	Copyright (c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"
#include "../scenemgr.h"
#include "../universe/scenario.h"
#include "../gamescene.h"

using namespace Ogre;

const char *PlayerColor[5] = {"WhiteFlag", "RedFlag", "BlueFlag", "GreenFlag", "YellowFlag"};

void GameScene::onBulletCreate(BULLET *Sender, const std::string &snd)
{
	WorldBullet *we = new WorldBullet;
	Sender->Custom = we;
	we->bullet=Sender;
	char str[255];
	sprintf(str,"Bullet Node #%d",bulletID);
	we->node = SceneMgr->getRootSceneNode()->createChildSceneNode(str);
	sprintf(str,"Bullet Entity #%d",bulletID);
	we->ent = SceneMgr->createEntity(str,Sender->tex);
	we->ent->setCastShadows(false);
	we->ent->setUserObject(we);
	we->node->attachObject(we->ent);
	if (snd!="")
		//SoundEngine::getSingleton().PlayAndForget(snd,Vector3(Sender->pos.x*FACTOR,0,Sender->pos.y*FACTOR),30.0f,10000.0f);
		//SoundEngine::getSingleton().PlayAndForget(snd,Vector3(Sender->pos.x*FACTOR,0,Sender->pos.y*FACTOR),10.0f,1000.0f);
		SoundEngine::getSingleton().PlayAndForget(snd,Vector3(Sender->pos.x*FACTOR,0,Sender->pos.y*FACTOR),
		SoundEngine::getSingleton().bulletmin,SoundEngine::getSingleton().bulletmax);

	bulletID++;
}

void GameScene::onBulletUpdate(BULLET *Sender)
{
	WorldBullet *we = (WorldBullet *)Sender->Custom;
	we->node->resetToInitialState();
	we->node->rotate(Vector3(0.0,1.0,0.0),Radian(Sender->dir));
	float si=Sender->size*(FACTOR/16.0f)/6.25f;
	we->node->setScale(si*10,si,si*10);
	vec2 v = Sender->pos;
	int x=(int)v.x;
	int y=(int)v.y;

/*	Ray MapRay(Vector3(v.x*FACTOR+FACTOR/2,1000.0f,v.y*FACTOR+FACTOR/2),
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
	IntersPos.y += 2.0f;*/
	we->node->setPosition(Vector3(v.x*FACTOR+FACTOR/2,1.0f,v.y*FACTOR+FACTOR/2));//IntersPos);
	//we->node->setPosition(Vector3(v.x*FACTOR+FACTOR/2,World::getScenario().getMap().getField(x,y).Height+2.0f,v.y*FACTOR+FACTOR/2));
}

void GameScene::onBulletDestroy(BULLET *Sender)
{
	WorldBullet *we = (WorldBullet *)Sender->Custom;
	SceneMgr->getRootSceneNode()->removeAndDestroyChild(we->node->getName());
	SceneMgr->removeEntity(we->ent);
	delete we;
	Sender->Custom=NULL;
}

void GameScene::onCreate(CObject *Sender)
{
	WorldEntity *we = new WorldEntity;
	we->object=Sender;
	we->Selected=false;
	Sender->setVisualData(we);
	char str[255];
	we->objectid=objectID;
	sprintf(str,"Object Node #%d",objectID);
	we->node = SceneMgr->getRootSceneNode()->createChildSceneNode(str);
	sprintf(str,"Object BBox #%d",objectID);
	we->bbox = SceneMgr->createEntity(str,"bbox.mesh");
	we->bbox->setCastShadows(false);
	we->node->attachObject(we->bbox);
	we->bbox->setVisible(false);
	sprintf(str,"Object Entity #%d",objectID);
	we->ent = SceneMgr->createEntity(str,Sender->getClass().getMesh());
	we->ent->setCastShadows(true);
	/*if (Sender->getClass().getType()!=otTerrain)
		we->ent->getSubEntity(1)->setMaterialName("WhiteFlag");
	if (we->ent->getNumSubEntities()>=3)
	{
		we->ent->getSubEntity(2)->setVisible(false);
		sprintf(str,"Object Light Cone #%d",objectID);
		we->cone = SceneMgr->createEntity(str,Sender->getClass().getMesh());
		we->cone->getSubEntity(0)->setVisible(false);
		we->cone->getSubEntity(1)->setVisible(false);
		we->cone->setCastShadows(false);
		we->node->attachObject(we->cone);
	} else we->cone=NULL;
	*/
	we->cone=NULL;
	int i,j;
	for(i=we->ent->getNumSubEntities()-1; i>=0; --i)
	{
		j = we->ent->getSubEntity(i)->getMaterialName().length();
		if(j>=4 && we->ent->getSubEntity(i)->getMaterialName().compare(j-4,4,"feny",0,4)==0)	
		{
			we->ent->getSubEntity(i)->setVisible(false);
			sprintf(str,"Object Light Cone #%d",objectID);
			we->cone = SceneMgr->createEntity(str,Sender->getClass().getMesh());
			for(j=0; j<we->ent->getNumSubEntities(); ++j)
				if(j!=i)
					we->cone->getSubEntity(j)->setVisible(false);
			we->cone->setCastShadows(false);
			we->node->attachObject(we->cone);
			break;
		}
	}
	if (&Sender->getClass()==World::getClass(DOODAD_HOSOKTERE))
	{
		sprintf(str,"Object Effect #%d",objectID);
		we->effect = ParticleSystemManager::getSingleton().createSystem(str, "shield");
		we->node->attachObject(we->effect);
	} else if (&Sender->getClass()==World::getClass(DOODAD_HOUSE2))
	{
		sprintf(str,"Object Effect #%d",objectID);
		we->effect = ParticleSystemManager::getSingleton().createSystem(str, "fire");
		we->node->attachObject(we->effect);
	} else we->effect=NULL;
	we->ent->setUserObject(we);
	we->node->attachObject(we->ent);
	if (Sender->getClass().isAnimated())
	{
		we->mAnimationState = we->ent->getAnimationState( "Idle" );
		we->mAnimationState->setLoop( true );
		we->mAnimationState->setEnabled( true );
	}
	objectID++;
	Hud->getMMap()->AddUnit(Sender);
}

void GameScene::onDestroy(CObject *Sender)
{
	if (&Sender->getClass()==World::getClass(UNIT_GENERAL))
	{
		//LÚZER 
		PleaseKillMe = true;
	}
	Hud->getMMap()->DeleteUnit(Sender);
	WorldEntity *we = (WorldEntity *)Sender->getVisualData();
	SceneMgr->getRootSceneNode()->removeAndDestroyChild(we->node->getName());
	SceneMgr->removeEntity(we->ent);
	if (we->effect)
		ParticleSystemManager::getSingleton().destroySystem(we->effect);
	if (we->cone)
		SceneMgr->removeEntity(we->cone);
	if (we->bbox)
		SceneMgr->removeEntity(we->bbox);
	//SceneMgr->getRootSceneNode()->removeAndDestroyChild(we->node->getName());
	delete we;
	Sender->setVisualData(NULL);
}

void GameScene::onStatusChanged(CObject *Sender)
{
	WorldEntity *we = (WorldEntity *)Sender->getVisualData();
	vec2 v = Sender->getPos();
	int x=(int)v.x;
	int y=(int)v.y;

	if (we->Selected)
		RangeMark->setVisible(false);

	we->node->resetToInitialState();
	we->node->rotate(Vector3(0.0,1.0,0.0),Radian(Sender->getDirection()));
	float si=Sender->getClass().getSize()*(FACTOR/16.0f)/6.25f;
	we->node->setScale(si,si,si);

/*	Ray MapRay(Vector3(v.x*FACTOR+FACTOR/2, 1000.0f, v.y*FACTOR+FACTOR/2),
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
		IntersPos = Vector3(MapRay.getOrigin().x, 0, MapRay.getOrigin().y);*/

	if (Sender->getClass().getType()==otUnit)
	{
		if (((CUnitObject *)Sender)->getState()==usDEAD)
		{
			float t=((CUnitObject *)Sender)->getTimeDead();
			if (t<1.0f)
			{
				we->ent->setCastShadows(false);
				//IntersPos.y += t*8.0f-8.0f;
				we->node->setPosition(Vector3(v.x*FACTOR+FACTOR/2,t*8.0f-7.99f,v.y*FACTOR+FACTOR/2));
				/*we->node->setPosition( Vector3(
					v.x*FACTOR+FACTOR/2,
					World::getScenario().getMap().getField(x,y).Height+t*8.0f-8.0f,
					v.y*FACTOR+FACTOR/2)
				);*/
				Hud->getMMap()->UpdateUnit(Sender);

				return;
			}
		}
	}
	//IntersPos.y+=0.1f;
	we->node->setPosition(Vector3(v.x*FACTOR+FACTOR/2,0.01f,v.y*FACTOR+FACTOR/2));
	//we->node->setPosition(Vector3(v.x*FACTOR+FACTOR/2,World::getScenario().getMap().getField(x,y).Height,v.y*FACTOR+FACTOR/2));
	Hud->getMMap()->UpdateUnit(Sender);
}

void GameScene::onStateChanged(CObject *Sender)
{
	WorldEntity *we = (WorldEntity *)Sender->getVisualData();
	if (Sender->getState()==usDEAD && Sender->getClass().getType()==otUnit)
	{
		if (we->cone)
			we->cone->setVisible(false);
		if (((CUnitClass &)Sender->getClass()).mustExplode() && !we->effect)
		{
			char s[128];
			sprintf(s,"Object Effect #%d",we->objectid);
			we->effect = ParticleSystemManager::getSingleton().createSystem(s, "explode");
			we->node->attachObject(we->effect);
			//SoundEngine::getSingleton().PlayAndForget("explosion",we->node->getPosition(),20.0f,1500.0f);
			//SoundEngine::getSingleton().PlayAndForget("explosion",we->node->getPosition(),100.0f,10000.0f);
			SoundEngine::getSingleton().PlayAndForget("explosion",we->node->getPosition(),
			SoundEngine::getSingleton().expmin,SoundEngine::getSingleton().expmax);
		}
	}
	if (!Sender->getClass().isAnimated())
		return;
	we->mAnimationState->setEnabled( false );
	//delete we->mAnimationState;
	switch (Sender->getState())
	{
	case usIDLE:
		we->mAnimationState = we->ent->getAnimationState( "Idle" );
		we->mAnimationState->setLoop( true );
		we->mAnimationState->setEnabled( true );
		break;
	case usWALKING:
		we->mAnimationState = we->ent->getAnimationState( "Walk" );
		we->mAnimationState->setLoop( true );
		we->mAnimationState->setEnabled( true );
		break;
	case usATTACKING:
		we->mAnimationState = we->ent->getAnimationState( "Attack" );
		we->mAnimationState->setLoop( true );
		we->mAnimationState->setEnabled( true );
		break;
	case usDEAD:
		we->mAnimationState = we->ent->getAnimationState( "Die" );
		we->mAnimationState->setLoop( false );
		we->mAnimationState->setEnabled( true );
		break;
	case usDOOROPENING:
		we->mAnimationState = we->ent->getAnimationState( "DoorOpen" );
		we->mAnimationState->setTimePosition(0.0f);
		we->mAnimationState->setLoop( false );
		we->mAnimationState->setEnabled( true );
		break;
	case usDOOROPEN:
		we->mAnimationState = we->ent->getAnimationState( "DoorOpen" );
		we->mAnimationState->setLoop( false );
		we->mAnimationState->setEnabled( true );
		we->mAnimationState->setTimePosition(we->mAnimationState->getLength());
		break;
	case usDOORCLOSING:
		we->mAnimationState = we->ent->getAnimationState( "DoorClose" );
		we->mAnimationState->setTimePosition(0.0f);
		we->mAnimationState->setLoop( false );
		we->mAnimationState->setEnabled( true );
		break;
	}
}

void GameScene::onOwnerChanged(CObject *Sender, CPlayer *PrevOwner)
{
	if (Sender->getClass().getType()==otTerrain)
		return;
	WorldEntity *we = (WorldEntity *)Sender->getVisualData();
	if (Sender->getClass().getType()==otFlag)
	{
		if (PrevOwner && PrevOwner->getID()==1)
		{
			Hud->setMessage(L"Elvesztettünk egy területet!");
			LastEvent.pos=Sender->getPos();
			Hud->getMinimap()->AddPing(LastEvent.pos,5.0f);
			LastEvent.time=5.0f;
		}
		if (Sender->getOwner() && Sender->getOwner()->getID()==1)
		{
			Hud->setMessage(L"Területet foglaltunk...");
			LastEvent.pos=Sender->getPos();
			Hud->getMinimap()->AddPing(LastEvent.pos,5.0f);
			LastEvent.time=5.0f;
		}
	}
	int id;
	if (Sender->getOwner()==NULL)
		id = 0;
	else id = Sender->getOwner()->getID();
	we->ent->getSubEntity(1)->setMaterialName(PlayerColor[id]);
	Hud->getMMap()->UpdateUnitColor(Sender);
}

void GameScene::onFrameMove(CObject *Sender, float t)
{
	WorldEntity *we = (WorldEntity *)Sender->getVisualData();
	if (Sender->getClass().isAnimated())
		we->mAnimationState->addTime(t);
}
