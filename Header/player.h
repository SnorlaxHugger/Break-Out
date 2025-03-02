#pragma once


struct Player {
	AEVec2 position;
	f32 radius;

	// Function to calculate diameter
	f32 diameter() const {
		return radius * 2;
	}
};

//extern Player radius;

void InitPlayer(Player* player);
void DrawPlayerPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms, Player* player);
void PlayerControl(Player* player);