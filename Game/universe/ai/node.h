/*
	game/universe/ai/node.h

	(c) 2006. Swearfish Studios
	Written by Akos Nagy

	* "Portions Copyright (C) Steve Rabin, 2000"
*/

#ifndef __AI_NODE_H__
#define __AI_NODE_H__

#include "../defs.h"

class PathNode
{
public:
   bool dirty;
   ivec2 location;			// location of node (some location representation)
   PathNode* parent;            // parent node (zero pointer represents starting node)
   float cost;              // cost to get to this node
   bool walk;
}; 

class NodeHashTable
{
private:
	typedef std::vector<PathNode *> NodeVec;
	NodeVec Nodes;

public:
	~NodeHashTable();
	PathNode *GetNode(const ivec2 &hash);
};

#endif