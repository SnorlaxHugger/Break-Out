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



void InitPlayer(Player* player);
void DrawPlayerPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms, Player* player);
void PlayerControl(Player* player, const Map* map);