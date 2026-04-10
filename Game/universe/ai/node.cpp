/*
	game/universe/ai/node.cpp

	(c) 2006. Swearfish Studios
	Written by Akos Nagy

	* "Portions Copyright (C) Steve Rabin, 2000"
*/

#include "afx.h"

#include "node.h"

NodeHashTable::~NodeHashTable()
{
	for (NodeVec::iterator it=Nodes.begin(); it!=Nodes.end(); ++it)
		delete (*it);
}

PathNode *NodeHashTable::GetNode(const ivec2 &v)
{
	for (NodeVec::iterator it=Nodes.begin(); it!=Nodes.end(); ++it)
		if ((*it)->location==v)
		{
//			(*it)->dirty=true;
			return (*it);
		}
	PathNode *n = new PathNode;
	n->location=v;
	n->dirty=false;
	Nodes.push_back(n);
	return n;
}