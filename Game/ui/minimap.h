/*
	game/ui/minimap.h

	(c) 2006. Swearfish Studios
	Written by Balint Farago
*/

#ifndef __MINIMAP_H__
#define __MINIMAP_H__

#include "../universe/scenario.h"
#include "../universe/units.h"

using namespace Ogre;

class Minimap;

class  MyResLoader : public ManualResourceLoader
{
private:
	Minimap *parent;
public:
	MyResLoader(Minimap* creator) {parent=creator;}
	virtual ~MyResLoader() {}
		/** Called when a resource wishes to load.
		@param resource The resource which wishes to load
		*/
	virtual void loadResource(Resource* resource);
	//void setparent
};

class Minimap
{
private:
	Root* root;
	SceneManager* smgr;
	MyResLoader *resloader;
	Camera* myCam;
	TexturePtr texture;
	ivec2 campos;
    CEGUI::StaticImage* imgwin;
	CEGUI::Imageset* rttImageSet;
	struct UnitPos{
		ivec2 pos;
		CObject* unit;
		uint32 col;
		int size;
		UnitPos(ivec2 p, CObject* u, uint32 c, int s):pos(p),unit(u),col(c),size(s){}
	};
	struct PingPos{
		vec2 pos;
		float size;
		float time;
		float maxtime;
		float lasttime;
		int phase;
		PingPos(vec2 p, float s, float t):pos(p),size(s),time(0),maxtime(t),lasttime(0),phase(0){}
	};
	typedef std::vector<UnitPos*> TUnitarr;
	typedef std::vector<PingPos*> TPingarr;
	TUnitarr Unitarr;
	TPingarr Pingarr;
	void UpdateTexture();
	ivec2 UnitPosToMinimap(const vec2& upos);
	bool NeedUpdate;
	friend MyResLoader;
public:
	Minimap(SceneManager* SceneMgr);
	~Minimap();

	void Update(float t);
	void UpdateCamera();
	void AddUnit(CObject *Sender);
	void DeleteUnit(CObject *Sender);
	void UpdateUnit(CObject *Sender);
	void UpdateUnitColor(CObject *Sender);
	void AddPing(const vec2& pos, float time);
	void AddPing(const Vector3& pos, float time);
	Vector3 OnMouseDown(float x, float y);

	//a minimapon megadott pozíciót pályapozícióvá konvertálja (az x és y 0-tól 1-ig megy)
	vec2 MapPosition(const vec2& minimappos);
	CEGUI::StaticImage* getWindow(){return imgwin;}

};

#endif