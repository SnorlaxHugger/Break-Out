#pragma once


struct Player {
	AEVec2 position;
	f32 radius;

	// Function to calculate diameter
	f32 diameter() const {
		return radius * 2;
	}
};

void InitPlayer();
void DrawPlayerPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms);
void PlayerControl();