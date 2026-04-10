/*
	game/universe/map.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __MAP_H__
#define __MAP_H__

struct FIELD
{
	float Height;
};

class CMap
{
private:
	int w, h;
	FIELD *Fields;
	FIELD FakeField;
public:
	CMap(int Width, int Height);
	CMap(const std::string& Filename);
	~CMap();

	int getMapWidth()					{	return w;						}
	int getMapHeight()					{	return h;						}
	FIELD &getField(int x, int y);
	bool ThroughWalkable(int x, int y);
	float getHeight(int x, int y)		{	return Fields[y*w+x].Height;	}
	bool Load(const std::string& Filename);
	void Save(const std::string& Filename);
};

#endif
