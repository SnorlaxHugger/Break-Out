#include "pch.h"


void InitPlayer(Player* player) {
    // Set the player's initial position to the center of the first tile (1, 1)
    double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.06;
    double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.11;
    player->position.x = (f32)TILE_SIZE + offsetX; // 1 * TILE_SIZE
    player->position.y = (f32)TILE_SIZE + offsetY; // 1 * TILE_SIZE

    // Set the player's collision radius
    player->radius = 15.0f; // radius

    // Debug: Print the player's initial position
    std::cout << "Player initialized at (" << player->position.x << ", " << player->position.y << ")" << std::endl;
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

void PlayerControl(Player* player, const Map* map) {
    f32 speedDelta = 200.f; // Movement speed in pixels per second
    f32 dt = (f32)AEFrameRateControllerGetFrameTime(); // Delta time

    // Calculate potential movement in each direction
    f32 deltaX = 0.f;
    f32 deltaY = 0.f;

    if (AEInputCheckCurr(AEVK_W)) { deltaY = speedDelta * dt; } // Move up
    if (AEInputCheckCurr(AEVK_A)) { deltaX = -speedDelta * dt; } // Move left
    if (AEInputCheckCurr(AEVK_S)) { deltaY = -speedDelta * dt; } // Move down
    if (AEInputCheckCurr(AEVK_D)) { deltaX = speedDelta * dt; } // Move right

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


