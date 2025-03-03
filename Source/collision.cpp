#include "pch.h"

// Calculate the offset to render from the bottom left corner
double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.0;
double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.0;

// Check if the player collides with a wall or obstacle in the direction of movement
//bool CheckCollision(const Player* player, const Map* map, float deltaX, float deltaY) {
//    float newPosX = player->position.x + deltaX - offsetX;
//    float newPosY = player->position.y + deltaY - offsetY;
//
//    // Convert the new position to tile coordinates, accounting for player radius
//    int tileXLeft = static_cast<int>(std::floor((newPosX - player->radius) / TILE_SIZE));
//    int tileXRight = static_cast<int>(std::floor((newPosX + player->radius) / TILE_SIZE));
//    int tileYBottom = static_cast<int>(std::floor((newPosY - player->radius) / TILE_SIZE));
//    int tileYTop = static_cast<int>(std::floor((newPosY + player->radius) / TILE_SIZE));
//
//    // Debug: Print the player's tile bounds
//    std::cout << "Player tile bounds: X=[" << tileXLeft << ", " << tileXRight << "], Y=[" << tileYBottom << ", " << tileYTop << "]" << std::endl;
//
//    // Check if any of the tiles in the player's bounding box are impassable
//    for (int y = tileYBottom; y <= tileYTop; ++y) {
//        for (int x = tileXLeft; x <= tileXRight; ++x) {
//            // Check if the tile is out of bounds
//            if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
//                std::cout << "Collision: Out of bounds at (" << x << ", " << y << ")" << std::endl;
//                return true; // Out of bounds means collision
//            }
//
//            // Check the tile 
//            char tile = map->map[y][x];
//
//            if (tile == '#' || tile == 'D') { // Impassable tiles
//                std::cout << "Collision: Impassable tile '" << tile << "' at (" << x << ", " << y << ")" << std::endl;
//                return true; // Collision detected
//            }
//
//            if (tile == 'E') { // Exit
//                std::cout << "Collision: Exit '" << tile << "' at (" << x << ", " << y << ")" << std::endl;
//               
//                // Load the next map
//                LoadNewMap("Assets/Maps/map2.txt");
//                return true;
//
//            }
//        }
//    }
//
//    return false; // No collision
//}

//class Generics
//{
//public:
//    int LEVELFLAG = 0;
//
//    static Generics& GetInstance()
//    {
//        static Generics instance;
//        return instance;
//    }
//};


// Check if the player can move without colliding with walls or obstacles
bool CanMove(const Player& player, const Map* map, float deltaX, float deltaY) {
    float newPosX = static_cast<float>(player.position.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(player.position.y) - static_cast<float>(offsetY) + deltaY;

    int playerTileX = static_cast<int>(newPosX / TILE_SIZE);
    int playerTileY = static_cast<int>(newPosY / TILE_SIZE);

    if (playerTileX < 0 || playerTileX >= MAP_WIDTH || playerTileY < 0 || playerTileY >= MAP_HEIGHT) {
        return false; // Out of bounds
    }

    if (map->map[playerTileY][playerTileX] == '#' || map->map[playerTileY][playerTileX] == 'C' || map->map[playerTileY][playerTileX] == 'B') {
       // return false; // Can't move into a wall
    }

    if (map->map[playerTileY][playerTileX] == 'E') {
        LoadNewMap("Assets/Maps/map2.txt");

        /*Generics& lvl = Generics::GetInstance();
        lvl.LEVELFLAG;*/
    }

    return true;
}


