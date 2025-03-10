#include "pch.h"

// Calculate the offset to render from the bottom left corner
double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.0;
double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.0;

// Check if the player collides with a wall or obstacle in the direction of movement
bool CheckCollision(const Map* map, float deltaX, float deltaY) {
    float newPosX = player->pos.x + deltaX - static_cast<f32>(offsetX);
    float newPosY = player->pos.y + deltaY - static_cast<f32>(offsetY);

    // Convert the new position to tile coordinates, accounting for player radius
    int tileXLeft = static_cast<int>(std::floor((newPosX - player->radius) / TILE_SIZE));
    int tileXRight = static_cast<int>(std::floor((newPosX + player->radius) / TILE_SIZE));
    int tileYBottom = static_cast<int>(std::floor((newPosY - player->radius) / TILE_SIZE));
    int tileYTop = static_cast<int>(std::floor((newPosY + player->radius) / TILE_SIZE));

    // Debug: Print the player's tile bounds
    std::cout << "Player tile bounds: X=[" << tileXLeft << ", " << tileXRight << "], Y=[" << tileYBottom << ", " << tileYTop << "]" << std::endl;

    // Check if any of the tiles in the player's bounding box are impassable
    for (int y = tileYBottom; y <= tileYTop; ++y) {
        for (int x = tileXLeft; x <= tileXRight; ++x) {
            // Check if the tile is out of bounds
            if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
                std::cout << "Collision: Out of bounds at (" << x << ", " << y << ")" << std::endl;
                return true; // Out of bounds means collision
            }

            // Check the tile 
            char tile = map->map[y][x];

            if (tile == '#' || tile == 'D') { // Impassable tiles
                std::cout << "Collision: Impassable tile '" << tile << "' at (" << x << ", " << y << ")" << std::endl;
                return true; // Collision detected
            }

            if (tile == 'E') { // Exit
                std::cout << "Collision: Exit '" << tile << "' at (" << x << ", " << y << ")" << std::endl;
               
                // Load the next map
                LoadNewMap("Assets/Maps/map2.txt");
                return true;

            }
        }
    }

    return false; // No collision
}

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
bool CanMove(const Map* map, float deltaX, float deltaY) {
    float newPosX = static_cast<float>(player->pos.x) - static_cast<float>(offsetX) + deltaX;
    float newPosY = static_cast<float>(player->pos.y) - static_cast<float>(offsetY) + deltaY;

    int playerTileX = static_cast<int>(newPosX / TILE_SIZE);
    int playerTileY = static_cast<int>(newPosY / TILE_SIZE);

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
            if (cell == '#' || cell == 'C' || cell == 'B') {
<<<<<<< Updated upstream
               // return false; // Can't move into a wall
            }
=======
                // return false; // Can't move into a wall
            }

>>>>>>> Stashed changes
            // Check for level transitions
            if (cell == 'E') {
                if (currentLevel == 1) {
                    LoadNewMap("Assets/Maps/map2.txt");
                    currentLevel = 2;
                }
                else if (currentLevel == 2) {
                    LoadNewMap("Assets/Maps/map3.txt");
                    currentLevel = 3;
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


