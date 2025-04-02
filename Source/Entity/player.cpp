//---------------------------------------------------------
// player.cpp
// Code for player
// 
//  Author: Lee Hwee Min ( l.hweemin@digipen.edu )
// 
//	Collaborators: 
// 
//---------------------------------------------------------
// MIT License
// 
// Copyright © 2025 DigiPen Institute of Technology
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//---------------------------------------------------------

#include "pch.h"

Entity* player;

void InitPlayer(Entity_Manager* entity_manager) {
	// Calculate the offset to render from the bottom left corner
	double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.06;
	double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.11;

	// Check if player exist
	Entity* existingPlayer = entity_manager->getplayer();
	if (existingPlayer != nullptr && existingPlayer->isPlayer) {
		player = existingPlayer;
	}
	else {
		// If no player entity is found, add a new player entity
		int playerID = entity_manager->add(1, true, false, false, { (f32)TILE_SIZE + (f32)offsetX, (MAP_HEIGHT - 2) * (f32)TILE_SIZE + (f32)offsetY }, 10.f, 0.f);
		player = entity_manager->getEntityById(playerID);
	}
}

void PlayerControl(const Map* map, Graph* graph, Entity_Manager* entity_manager, bool god) {
	f32 speedDelta = 200.f;
	f32 dt = (f32)AEFrameRateControllerGetFrameTime();
	// Calculate potential movement in each direction
	f32 deltaX = 0.f;
	f32 deltaY = 0.f;

	if (player->isPlayer) {
		if (AEInputCheckCurr(AEVK_W)) { deltaY += speedDelta * dt; }
		if (AEInputCheckCurr(AEVK_A)) { deltaX -= speedDelta * dt; }
		if (AEInputCheckCurr(AEVK_S)) { deltaY -= speedDelta * dt; }
		if (AEInputCheckCurr(AEVK_D)) { deltaX += speedDelta * dt; }
	}

	// Check for collisions before moving
    if (CanMove(map, deltaX, deltaY, graph, entity_manager, god)) {
        // No collision, update player position
        player->pos.x += deltaX;
        player->pos.y += deltaY;

        // Debug: Print the player's new position
        //std::cout << "Player moved to (" << player->pos.x << ", " << player->pos.y << ")" << std::endl;
    }
    else {
        //std::cout << "Collision detected, movement blocked" << std::endl;
    }
}
