/*
	game/universe/map.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"

#include "scenario.h"
#include "map.h"

const char mapmagic[4]= {'S','F','M','A'};

CMap::CMap(int wi, int he)
{
	w=wi;
	h=he;
	Fields=new FIELD [w*h];
	memset(Fields,0,w*h*sizeof(FIELD));
}

CMap::CMap(const std::string& Filename)
{
	Fields = NULL;
	if(!Load(Filename))
	{
		w = h = 768;
		Fields=new FIELD [w*h];
		memset(Fields,0,w*h*sizeof(FIELD));
	}
}

CMap::~CMap()
{
	delete[] Fields;
}

FIELD &CMap::getField(int x, int y)
{	
	if (x<0 || y<0 || x>=w || y>=w)
	{
		FakeField.Height=10000.0f;
		return FakeField;
	}
	return Fields[y*w+x];		
}

bool CMap::ThroughWalkable(int x, int y)
{
	if (x<0 || y<0 || x>=w || y>=w)
		return false;
	int i=y*w+x;
	// TODO: Távolítsd el a következõ sort, ha a terep heightmap kezelése megfelelõ lesz
	return (Fields[i].Height==0); 
}

bool CMap::Load(const std::string& Filename)
{
	FILE *f = fopen(Filename.c_str(),"rb");
	if(f)
	{
		int tmpw,tmph;
		if(!fread(&tmpw,4,1,f))
			return false;
		if(tmpw!=*(int*)mapmagic)
			return false;
		if(!fread(&tmpw,4,1,f) || !fread(&tmph,4,1,f))
			return false;
		if(Fields)
			delete Fields;
		w=tmpw;
		h=tmph;
		Fields=new FIELD [w*h];
		if(!fread(Fields, sizeof(FIELD)*w*h,1,f))
		{
			delete Fields;
			Fields = NULL;
			return false;
		}
		fclose(f);
	} else
		return false;
	return true;
}

void CMap::Save(const std::string& Filename)
{
	FILE *f	= fopen(Filename.c_str(),"wb");
	if(f)
	{
		fwrite(mapmagic,4,1,f);
		fwrite(&w,4,1,f);
		fwrite(&h,4,1,f);
		fwrite(Fields, sizeof(FIELD)*w*h,1,f);
		fclose(f);
	}
}