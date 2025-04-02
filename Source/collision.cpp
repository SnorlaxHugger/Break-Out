//---------------------------------------------------------
// collision.cpp
// Code for game collisions
// 
//  Author: Brian Lim ( lim.c@digipen.edu )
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

// Calculate the offset to render from the bottom left corner
double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.00;
double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.00;

bool CanMove(const Map* map, float deltaX, float deltaY, Graph* graph, Entity_Manager* entity_manager, bool god) {
    // Calculate the new position of the player's center
    float newPosX = static_cast<float>(player->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(player->pos.y) - static_cast<float>(offsetY) + deltaY;

    // Calculate the player's bounding box based on their radius
    float playerLeft = newPosX - player->radius;
    float playerRight = newPosX + player->radius;
    float playerTop = newPosY - player->radius;
    float playerBottom = newPosY + player->radius;

    // Convert the bounding box to tile coordinates
    int leftTile = static_cast<int>(playerLeft / TILE_SIZE);
    int rightTile = static_cast<int>(playerRight / TILE_SIZE);
    int topTile = static_cast<int>(playerTop / TILE_SIZE);
    int bottomTile = static_cast<int>(playerBottom / TILE_SIZE);

    // Check all tiles within the player's bounding box
    for (int y = topTile; y <= bottomTile; y++) {
        for (int x = leftTile; x <= rightTile; x++) {
            // Check if the tile is out of bounds
            if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
                return false; // Out of bounds
            }
            // Invert the Y-coordinate to match the map's coordinate system
            int invertedY = MAP_HEIGHT - 1 - y;

            // Get the cell at the current tile
            char cell = map->map[invertedY][x];

            // Check for collisions with walls or obstacles
            if (cell == '#' || cell == 'C' ) {
                if (god) return true;
                else return false;
                //return false; // Can't move into a wall   
            }

            if (cell == 'B' || cell == 'V')
            {
                return true;
            }
            // Check for level transitions
            if (cell == 'E') {
                if (currentLevel == 1) {
                    LoadNewMap("Assets/Maps/map2.txt");
                    currentLevel = 2;

                    AEVec2 playerPos = { 0,0 };
                    if (entity_manager->getplayer() != nullptr)
                        playerPos = entity_manager->getplayer()->pos;

                    graph->readFromFile();
                    entity_manager->readFromFile();
                    InitPlayer(entity_manager);
                    entity_manager->getplayer()->pos = playerPos;
                }
                else if (currentLevel == 2) {
                    LoadNewMap("Assets/Maps/map3.txt");
                    currentLevel = 3;

                    AEVec2 playerPos = { 0,0 };
                    if (entity_manager->getplayer() != nullptr)
                        playerPos = entity_manager->getplayer()->pos;

                    graph->readFromFile();
                    entity_manager->readFromFile();
                    InitPlayer(entity_manager);
                    entity_manager->getplayer()->pos = playerPos;
                }
                else if (currentLevel == 3) {
                    hasGameEnded = true;
                }
            }

            // Check for closed doors (level 1)
            if (currentLevel == 1 && cell == 'D') {
                if (!greenDoor.isOpen && ((invertedY > 14 && invertedY < 16) && x == 2)) {
                    return false; // Can't move through green door when closed
                }
                if (!redDoor.isOpen && ((invertedY > 5 && invertedY < 7) && x == 28)) {
                    return false; // Can't move through red door when closed
                }
            }

            // Check for closed doors (level 2)
            if (currentLevel == 2 && cell == 'D') {
                if (!yellowDoor.isOpen && ((x < 22 && x > 20) && invertedY == 1)) {
                    return false; // Can't move through yellow door when closed
                }
                if (!orangeDoor.isOpen && ((x < 25 && x > 23) && invertedY == 9)) {
                    return false; // Can't move through orange door when closed
                }
                if (!blueDoor.isOpen && ((x < 21 && x > 19) && invertedY == 14)) {
                    return false; // Can't move through blue door when closed
                }
            }

            // Check for closed doors (level 3)
            if (currentLevel == 3 && cell == 'D') {
                if (!brownDoor.isOpen && ((invertedY > 7 && invertedY < 9) && x == 7)) {
                    return false; // Can't move through brown door when closed
                }
                if (!whiteDoor.isOpen && ((invertedY > 1 && invertedY < 3) && x == 17)) {
                    return false; // Can't move through white door when closed
                }
                if (!purpleDoor.isOpen && ((x < 29 && x > 27) && invertedY == 1)) {
                    return false; // Can't move through purple door when closed
                }
                if (!cyanDoor.isOpen && ((x < 7 && x > 5) && invertedY == 3)) {
                    return false; // Can't move through cyan door when closed
                }
                if (!greyDoor.isOpen && ((x < 26 && x > 24) && invertedY == 16)) {
                    return false; // Can't move through grey door when closed
                }


            }
        }
    }

    return true; // No collisions detected
}

bool CanEnemyMove(const Map* map, float deltaX, float deltaY, Entity* enemy) {
    // Calculate the new position of the enemy's center
    float newPosX = static_cast<float>(enemy->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(enemy->pos.y) - static_cast<float>(offsetY) + deltaY;

    // Calculate the enemy's bounding box based on their radius
    float enemyLeft = newPosX - enemy->radius;
    float enemyRight = newPosX + enemy->radius;
    float enemyTop = newPosY - enemy->radius;
    float enemyBottom = newPosY + enemy->radius;

    // Convert the bounding box to tile coordinates
    int leftTile = static_cast<int>(enemyLeft / TILE_SIZE);
    int rightTile = static_cast<int>(enemyRight / TILE_SIZE);
    int topTile = static_cast<int>(enemyTop / TILE_SIZE);
    int bottomTile = static_cast<int>(enemyBottom / TILE_SIZE);

    // Check all tiles within the enemy's bounding box
    for (int y = topTile; y <= bottomTile; y++) {
        for (int x = leftTile; x <= rightTile; x++) {

            if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
                return false; // Out of bounds
            }

            // Invert the Y-coordinate to match the map's coordinate system
            int invertedY = MAP_HEIGHT - 1 - y;

            // Get the cell at the current tile
            char cell = map->map[invertedY][x];

            if (cell == '#' || cell == 'C' || cell == 'B' || cell == 'V' || cell == 'D') {
                return false; // Can't move into a wall or obstacle
            }

            if (cell == 'D' && redDoor.isOpen == false ||
                cell == 'D' && greenDoor.isOpen == false ||
                cell == 'D' && blueDoor.isOpen == false ||
                cell == 'D' && orangeDoor.isOpen == false ||
                cell == 'D' && yellowDoor.isOpen == false)
            {
                return false; //Can't move through door when door is closed
            }
        }
    }

    return true; // No collisions detected
}
