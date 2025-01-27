#pragma once

struct Enemy {
	AEVec2 position;
	f32 radius;

	// Function to calculate diameter
	f32 diameter() const {
		return radius * 2;
	}
};

typedef enum {
	RIGHT,
	LEFT,
	UP,
	DOWN
} Direction;

float SetRotation(Direction dir);
void InitEnemy();
void DrawEnemyPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms);
void EnemyAutoMovement();
void SetVisionConeColor(bool isInside);
void DrawVisionCone(Direction dir, AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Player* player);
