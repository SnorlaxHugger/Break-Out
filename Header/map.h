#ifndef MAP_H
#define MAP_H

#include "pch.h"

// Map dimensions
const int MAP_WIDTH = 32;  // Adjust as needed
const int MAP_HEIGHT = 18; // Adjust as needed
extern const int TILE_SIZE = 50;  // Adjust as needed

// Texture variables (declare as extern so they can be used in other files)
extern AEGfxTexture* wallTex;
extern AEGfxTexture* floorTex;
//extern AEGfxTexture* ochestTex;
//extern AEGfxTexture* boxTex;
extern AEGfxTexture* ventTex;
extern AEGfxTexture* firstkeyTex;
extern AEGfxTexture* seckeyTex;
extern AEGfxTexture* doorTex;
extern AEGfxTexture* exitTex;
extern AEGfxTexture* camTex;

extern AEGfxVertexList* texMesh; 

// Map class definition
class Map {
public:
    char map[MAP_HEIGHT][MAP_WIDTH]; // 2D array representing the map

    // Constructor
    Map(const std::string& mapFilename);
    
    // Load the map from a file
    void loadMap(const std::string& filename);

    // Display the map in the console (for debugging)
    void displayMap() const;
};

// Global variable for the current map
extern Map* currentMap;

// Function declarations
void LoadTextures();
void InitializeMesh();
void RenderMap(AEVec2 spotlightXY, f32 spotlight_radius);
void LoadNewMap(const std::string& mapFilename);

void UnloadTextures();
void FreeMesh();

#endif // MAP_H
