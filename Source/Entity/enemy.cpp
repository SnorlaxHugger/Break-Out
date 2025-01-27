#include "pch.h"

extern Player player;
Enemy enemy;

float SetRotation(Direction dir) {
	switch (dir) {
	case RIGHT:
		return 0.0f;
	case LEFT:
		return 3.1415926f;
	case UP:
		return 3.1415926f / 2;
	case DOWN:
		return 3 * 3.1415926f / 2;
	default:
		return 0.0f;
	}
}

void InitEnemy() {
	enemy.position.x = 0.0f;
	enemy.position.y = 0.0f;
	enemy.radius = 25.0f;
}

void DrawEnemyPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms) {
	AEGfxSetColorToMultiply(1.f, 0.016f, 0.016f, 1.f); // Red Color
	
	AEMtx33 scale, tran;
	AEMtx33Scale(&scale, enemy.diameter(), enemy.diameter());
	AEMtx33Trans(&tran, enemy.position.x, enemy.position.y);
	AEMtx33Concat(&circleTransforms[1], &tran, &scale);
	
	AEGfxSetTransform(circleTransforms[1].m);
	AEGfxMeshDraw(circleMesh, AE_GFX_MDM_TRIANGLES);
}

void EnemyAutoMovement() {
	// Testing
	//if (AEInputCheckCurr(AEVK_D)) { enemy.position.x += 10.0f; }
}

void SetVisionConeColor(bool isInside) {

	AEGfxSetBlendMode(AE_GFX_BM_BLEND); // Enable blending

	if (isInside) { // Player inside vision cone
		AEGfxSetColorToMultiply(1.f, 0.016f, 0.016f, 0.5f); // Red Color
	}
	else {
		AEGfxSetColorToMultiply(1.0f, 0.9f, 0.3f, 0.5f); // Translucent Yellowish Light Color
	}
}

void DrawVisionCone(Direction dir, AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms) {
	Enemy visionCone;
	visionCone.position.x = enemy.position.x;
	visionCone.position.y = enemy.position.y;
	visionCone.radius = 100.0f;

	bool isInside = IsPlayerInVisionCone(player, visionCone, dir, 0.3f);
	SetVisionConeColor(isInside);

	AEMtx33 scale, tran, rotate;
	AEMtx33Scale(&scale, visionCone.diameter(), visionCone.diameter());
	AEMtx33Trans(&tran, visionCone.position.x, visionCone.position.y);
	AEMtx33Rot(&rotate, SetRotation(dir)); // Rotate to face directly LEFT, RIGHT, UP, DOWN

	AEMtx33Concat(&visionConeTransforms[0], &rotate, &scale);
	AEMtx33Concat(&visionConeTransforms[0], &tran, &visionConeTransforms[0]);
	
	AEGfxSetTransform(visionConeTransforms[0].m);
	AEGfxMeshDraw(visionConeMesh, AE_GFX_MDM_TRIANGLES);

}