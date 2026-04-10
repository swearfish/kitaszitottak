/*
	game/universe/defs.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#ifndef __DEFS_H__
#define __DEFS_H__

struct ivec2
{
	int x,y;
	ivec2()					{	x=y=0;						}
	ivec2(const ivec2 &v)	{	x=v.x; y=v.y;				}
	ivec2(int X, int Y)		{	x=X; y=Y;					}
	int len() const			{	return abs(x*x)+abs(y*y);	}
	friend bool operator == (const ivec2 &a, const ivec2 &b);
	friend bool operator != (const ivec2 &a, const ivec2 &b);
	friend bool operator < (const ivec2 &a, const ivec2 &b);
	friend bool operator > (const ivec2 &a, const ivec2 &b);
};

// 2D vektor
struct vec2
{
	float x,y;
	vec2()					{	x=y=0;							}
	vec2(const vec2 &v)		{	x=v.x; y=v.y;					}
	vec2(const ivec2 &v)	{	x=v.x; y=v.y;					}
	vec2(float X, float Y)	{	x=X; y=Y;						}
	friend bool operator == (const vec2 &a, const vec2 &b);
	ivec2 getivec2() const	{	return ivec2(int(x),int(y));	}
};

enum SIDE {
	sNEUTRAL,
	sEXECUTORS,
	sREBELS
};

#endif