#include "pch.h"

Entity* player;

void InitPlayer(Entity_Manager* entity_manager) {
	//entity_manager->readFromFile();

	// Check if there is an entity with ID 1
	Entity* existingPlayer = entity_manager->getEntityById(1);
	if (existingPlayer != nullptr && existingPlayer->isPlayer) {
		player = existingPlayer;
	}
	else {
		// If no player entity is found, add a new player entity
		int playerID = entity_manager->add(1, true, { 100.f, 100.f }, 25.f, 0.f);
		player = entity_manager->getEntityById(playerID);
	}
}

void DrawPlayerPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms) {
	if (player->isPlayer) {
		AEGfxSetColorToMultiply(0.016f, 0.016f, 0.988f, 1.0f); // Blue Color

		AEMtx33 scale, tran;
		AEMtx33Scale(&scale, player->diameter(), player->diameter());
		AEMtx33Trans(&tran, player->pos.x, player->pos.y);
		AEMtx33Concat(&circleTransforms[0], &tran, &scale);

		AEGfxSetTransform(circleTransforms[0].m);
		AEGfxMeshDraw(circleMesh, AE_GFX_MDM_TRIANGLES);
	}
}


void PlayerControl() {
	f32 speedDelta = 200.f;
	f32 dt = (f32)AEFrameRateControllerGetFrameTime();
	// Calculate potential movement in each direction
	f32 deltaX = 0.f;
	f32 deltaY = 0.f;

	if (player->isPlayer) {
		if (AEInputCheckCurr(AEVK_W)) { player->pos.y += speedDelta * dt; }
		if (AEInputCheckCurr(AEVK_A)) { player->pos.x -= speedDelta * dt; }
		if (AEInputCheckCurr(AEVK_S)) { player->pos.y -= speedDelta * dt; }
		if (AEInputCheckCurr(AEVK_D)) { player->pos.x += speedDelta * dt; }
	}

	// Check for collisions before moving
    if (CanMove(*player, map, deltaX, deltaY)) {
        // No collision, update player position
        player->position.x += deltaX;
        player->position.y += deltaY;

        // Debug: Print the player's new position
        std::cout << "Player moved to (" << player->position.x << ", " << player->position.y << ")" << std::endl;
    }
    else {
        std::cout << "Collision detected, movement blocked" << std::endl;
    }
}
