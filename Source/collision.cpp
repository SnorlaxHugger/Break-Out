#include "pch.h"

// Calculate the offset to render from the bottom left corner
double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.00;
double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.00;

// Check if the player can move without colliding with walls or obstacles
bool CanMove(const Map* map, float deltaX, float deltaY) {
    float newPosX = static_cast<float>(player->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(player->pos.y) - static_cast<float>(offsetY) + deltaY;

    int playerTileX = static_cast<int>(newPosX / TILE_SIZE);
    // Invert the Y-coordinate to match the inverted rendering
    int playerTileY = MAP_HEIGHT - 1 - static_cast<int>(newPosY / TILE_SIZE);
    char cell = map->map[playerTileX][playerTileY];

    if (playerTileX < 0 || playerTileX >= MAP_WIDTH || playerTileY < 0 || playerTileY >= MAP_HEIGHT) {
        return false; // Out of bounds
    }

    if (cell == '#' || cell == 'C' || cell == 'B') {
        //return false; // Can't move into a wall
    }


    if (currentLevel == 1 && cell == 'D') {
        if (!greenDoor.isOpen && ((playerTileY > 14 && playerTileY < 16) && playerTileX == 2)) //specified location for specific door

        {
            return false; //Can't move through door when door is closed
        }
        if (!redDoor.isOpen && ((playerTileY > 5 && playerTileY < 7) && playerTileX == 28))

        {
            return false; //Can't move through door when door is closed
        }
    }
   
    // Check if the player is near a door and if the door is open
    if (currentLevel == 2 && cell == 'D') {

        if (!yellowDoor.isOpen && ((playerTileX < 22 && playerTileX > 20) && playerTileY == 1))

        {
            return false; //Can't move through door when door is closed
        }

        if (!orangeDoor.isOpen && ((playerTileX < 25 && playerTileX > 23) && playerTileY == 9))

        {
            return false; //Can't move through door when door is closed
        }

        if (!blueDoor.isOpen && ((playerTileX < 21 && playerTileX > 19) && playerTileY == 14))

        {
            return false; //Can't move through door when door is closed
        }
    }

    if (cell == 'E' && currentLevel == 1) {
        LoadNewMap("Assets/Maps/map2.txt");
        currentLevel = 2;
    }
    else if (cell == 'E' && currentLevel == 2) {
        LoadNewMap("Assets/Maps/map3.txt");
        currentLevel = 3;
    }

    return true;
}

bool CanEnemyMove(const Map* map, float deltaX, float deltaY, Entity* enemy) {
    float newPosX = static_cast<float>(enemy->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(enemy->pos.y) - static_cast<float>(offsetY) + deltaY;

    int TileX = static_cast<int>(newPosX / TILE_SIZE);
    // Invert the Y-coordinate to match the inverted rendering
    int TileY = MAP_HEIGHT - 1 - static_cast<int>(newPosY / TILE_SIZE);
    char cell = map->map[TileY][TileX];

    if (TileX < 0 || TileX >= MAP_WIDTH || TileY < 0 || TileY >= MAP_HEIGHT) {
        return false; // Out of bounds
    }

    if (cell == '#' || cell == 'C' || cell == 'B') {
        return false; // Can't move into a wall
    }

    if (cell == 'D' && redDoor.isOpen == false ||
        cell == 'D' && greenDoor.isOpen == false ||
        cell == 'D' && blueDoor.isOpen == false ||
        cell == 'D' && orangeDoor.isOpen == false ||
        cell == 'D' && yellowDoor.isOpen == false)
    {
        return false; //Can't move through door when door is closed
    }

    return true;
}
