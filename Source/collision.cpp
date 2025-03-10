#include "pch.h"

// Calculate the offset to render from the bottom left corner
double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.00;
double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.00;

bool CanMove(const Map* map, float deltaX, float deltaY, Entity_Manager* entitymanager, Graph* graph) {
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
                return false; // Can't move into a wall
            }

            if (cell == 'B' || cell == 'V')
            {
                return true;
            }

            // Check for level transitions
            if (cell == 'E') {
                if (currentLevel == 1) {
                    AEVec2 playerPos = { 0,0 };
                    if (entitymanager->getplayer() != nullptr)
                        playerPos = entitymanager->getplayer()->pos;

                    LoadNewMap("Assets/Maps/map2.txt");
                    currentLevel = 2;

                    graph->readFromFile();
                    entitymanager->readFromFile();
                    InitPlayer(entitymanager);
                    entitymanager->getplayer()->pos = playerPos;
                }
                else if (currentLevel == 2) {
                    AEVec2 playerPos = { 0,0 };
                    if (entitymanager->getplayer() != nullptr)
                        playerPos = entitymanager->getplayer()->pos;

                    LoadNewMap("Assets/Maps/map3.txt");
                    currentLevel = 3;

                    graph->readFromFile();
                    entitymanager->readFromFile();
                    InitPlayer(entitymanager);
                    entitymanager->getplayer()->pos = playerPos;
                }
            }


            // Check for closed doors (level 1)
            if (currentLevel == 1 && cell == 'D') {
                if (!greenDoor.isOpen && ((y > 14 && y < 16) && x == 2)) {
                    return false; // Can't move through green door when closed
                }
                if (!redDoor.isOpen && ((y > 5 && y < 7) && x == 28)) {
                    return false; // Can't move through red door when closed
                }
            }

            // Check for closed doors (level 2)
            if (currentLevel == 2 && cell == 'D') {
                if (!yellowDoor.isOpen && ((x < 22 && x > 20) && y == 1)) {
                    return false; // Can't move through yellow door when closed
                }
                if (!orangeDoor.isOpen && ((x < 25 && x > 23) && y == 9)) {
                    return false; // Can't move through orange door when closed
                }
                if (!blueDoor.isOpen && ((x < 21 && x > 19) && y == 14)) {
                    return false; // Can't move through blue door when closed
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

            if (cell == '#' || cell == 'C' || cell == 'B' || cell == 'V') {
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
