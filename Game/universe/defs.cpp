/*
	game/universe/defs.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy
*/

#include "afx.h"

#include "defs.h"

bool operator == (const ivec2 &a, const ivec2 &b)	{	return (a.x==b.x && a.y==b.y);	}
bool operator != (const ivec2 &a, const ivec2 &b)	{	return (a.x!=b.x || a.y!=b.y);	}
bool operator < (const ivec2 &a, const ivec2 &b)	{	return (a.len()<b.len());		}
bool operator > (const ivec2 &a, const ivec2 &b)	{	return (a.len()>b.len());		}


bool operator == (const vec2 &a, const vec2 &b)
{
	return (abs(a.x-b.x)<1.0f && abs(a.y-b.y)<1.0f);
}
