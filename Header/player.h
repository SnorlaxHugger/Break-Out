#pragma once
#include "pch.h"
#include "map.h"

struct Player {
	AEVec2 position;
	f32 radius;

	// Function to calculate diameter
	f32 diameter() const {
		return radius * 2;
	}
};

class Entity_Manager;
class Entity;
class Graph;

void InitPlayer(Entity_Manager* entity_manager);
void DrawPlayerPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms);
void PlayerControl(const Map* map, Entity_Manager* entitymanager, Graph* graph);

extern Entity* player; // Declare the global player pointer
