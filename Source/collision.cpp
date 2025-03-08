#include "pch.h"

// Calculate the offset to render from the bottom left corner
double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.0;
double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.0;

// Check if the player can move without colliding with walls or obstacles
bool CanMove(const Map* map, float deltaX, float deltaY) {
    float newPosX = static_cast<float>(player->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(player->pos.y) - static_cast<float>(offsetY) + deltaY;

    int playerTileX = static_cast<int>(newPosX / TILE_SIZE);
    // Invert the Y-coordinate to match the inverted rendering
    int playerTileY = MAP_HEIGHT - 1 - static_cast<int>(newPosY / TILE_SIZE);

    if (playerTileX < 0 || playerTileX >= MAP_WIDTH || playerTileY < 0 || playerTileY >= MAP_HEIGHT) {
        return false; // Out of bounds
    }

    if (map->map[playerTileY][playerTileX] == '#' || map->map[playerTileY][playerTileX] == 'C' || map->map[playerTileY][playerTileX] == 'B') {
        //return false; // Can't move into a wall
    }

    if (map->map[playerTileY][playerTileX] == 'D' && redDoor.isOpen == false ||
        map->map[playerTileY][playerTileX] == 'D' && greenDoor.isOpen == false ||
        map->map[playerTileY][playerTileX] == 'D' && blueDoor.isOpen == false ||
        map->map[playerTileY][playerTileX] == 'D' && orangeDoor.isOpen == false ||
        map->map[playerTileY][playerTileX] == 'D' && yellowDoor.isOpen == false)
    {
        return false; //Can't move through door when door is closed
    }

    if (map->map[playerTileY][playerTileX] == 'E') {
        LoadNewMap("Assets/Maps/map2.txt");
        currentLevel = 2;
    }

    return true;
}

bool CanEnemyMove(const Map* map, float deltaX, float deltaY, Entity* enemy) {
    float newPosX = static_cast<float>(enemy->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(enemy->pos.y) - static_cast<float>(offsetY) + deltaY;

    int TileX = static_cast<int>(newPosX / TILE_SIZE);
    // Invert the Y-coordinate to match the inverted rendering
    int TileY = MAP_HEIGHT - 1 - static_cast<int>(newPosY / TILE_SIZE);

    if (TileX < 0 || TileX >= MAP_WIDTH || TileY < 0 || TileY >= MAP_HEIGHT) {
        return false; // Out of bounds
    }

    if (map->map[TileY][TileX] == '#' || map->map[TileY][TileX] == 'C' || map->map[TileY][TileX] == 'B') {
        return false; // Can't move into a wall
    }

    if (map->map[TileY][TileX] == 'D' && redDoor.isOpen == false ||
        map->map[TileY][TileX] == 'D' && greenDoor.isOpen == false ||
        map->map[TileY][TileX] == 'D' && blueDoor.isOpen == false ||
        map->map[TileY][TileX] == 'D' && orangeDoor.isOpen == false ||
        map->map[TileY][TileX] == 'D' && yellowDoor.isOpen == false)
    {
        return false; //Can't move through door when door is closed
    }

    return true;
}
