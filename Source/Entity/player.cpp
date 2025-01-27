#include "pch.h"

void InitPlayer(Player* player) {
	player->position.x = 50.0f;
	player->position.y = 50.0f;
	player->radius = 25.0f;
}

void DrawPlayerPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms, Player* player) {
	AEGfxSetColorToMultiply(0.016f, 0.016f, 0.988f, 1.0f); // Blue Color
	
	AEMtx33 scale, tran;
	AEMtx33Scale(&scale, player->diameter(), player->diameter());
	AEMtx33Trans(&tran, player->position.x, player->position.y);
	AEMtx33Concat(&circleTransforms[0], &tran, &scale);
	
	AEGfxSetTransform(circleTransforms[0].m);
	AEGfxMeshDraw(circleMesh, AE_GFX_MDM_TRIANGLES);
}

void PlayerControl(Player* player) {
	f32 speedDelta = 200.f;
	f32 dt = (f32)AEFrameRateControllerGetFrameTime();
	if (AEInputCheckCurr(AEVK_W)) { player->position.y += speedDelta * dt; }
	if (AEInputCheckCurr(AEVK_A)) { player->position.x -= speedDelta * dt; }
	if (AEInputCheckCurr(AEVK_S)) { player->position.y -= speedDelta * dt; }
	if (AEInputCheckCurr(AEVK_D)) { player->position.x += speedDelta * dt; }
}