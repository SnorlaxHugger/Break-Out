//---------------------------------------------------------
// map.cpp
// Code for map loading, free, hanlding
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

// Define and initialize the global variable here
Map* currentMap = nullptr;

// Texture variables
AEGfxTexture* wallTex = nullptr;
AEGfxTexture* floorTex = nullptr;
AEGfxTexture* chestTex = nullptr;
//AEGfxTexture* cchestTex = nullptr;
//AEGfxTexture* boxTex = nullptr;
AEGfxTexture* ventTex = nullptr;
AEGfxTexture* firstkeyTex = nullptr;
AEGfxTexture* seckeyTex = nullptr;
AEGfxTexture* doorTex = nullptr;
AEGfxTexture* exitTex = nullptr;
AEGfxTexture* camTex = nullptr;
AEGfxVertexList* texMesh = nullptr;

// Constructor to load the map from a file
Map::Map(const std::string& mapFilename) {
    loadMap(mapFilename);
}

// Load the map from a file
void Map::loadMap(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error: Unable to open map file " << filename << "!" << std::endl;
        exit(1);  // Exit if there's an error opening the file
    }

    std::string line;
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        if (!std::getline(file, line)) {
            std::cerr << "Error: Map file has fewer than " << MAP_HEIGHT << " lines!" << std::endl;
            exit(1);
        }

        // Debug: Print the line and its length
        //std::cout << "Line " << i << " (" << line.length() << " chars): " << line << std::endl;

        // Ensure the line has exactly MAP_WIDTH characters
        if (line.length() < MAP_WIDTH) {  
            std::cerr << "Warning: Line " << i << " is too short. Padding with spaces." << std::endl;
            line.append(MAP_WIDTH - line.length(), ' '); // Pad with spaces if the line is too short
        }
        else if (line.length() > MAP_WIDTH) {
            std::cerr << "Warning: Line " << i << " is too long. Truncating." << std::endl;
            line = line.substr(0, MAP_WIDTH); // Truncate if the line is too long
        }

        for (int j = 0; j < MAP_WIDTH; ++j) {
            map[i][j] = line[j];  // Load each character into the map array
        }
    }

    file.close();
}

// Display the map (for debugging or rendering purposes)
void Map::displayMap() const {
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            std::cout << map[i][j];  // Print each character in the map
        }
        std::cout << std::endl;
    }
}

// Load textures corresponding to each map symbol
void LoadTextures() {
    wallTex = AEGfxTextureLoad("Assets/Textures/cobble_wall.png");   // For #
    chestTex = AEGfxTextureLoad("Assets/Textures/closed_chest.png"); // For B
    camTex = AEGfxTextureLoad("Assets/Textures/cam.png");            // For C
    ventTex = AEGfxTextureLoad("Assets/Textures/vent.png");          // For V
    firstkeyTex = AEGfxTextureLoad("Assets/Textures/key_grey.png");  // For F
    seckeyTex = AEGfxTextureLoad("Assets/Textures/key_green.png");   // For S
    doorTex = AEGfxTextureLoad("Assets/Textures/door.png");          // For D
    exitTex = AEGfxTextureLoad("Assets/Textures/exit.png");          // For E
    floorTex = AEGfxTextureLoad("Assets/Textures/floor.png");        // For whitespace
}

// Unload textures to prevent memory leaks
void UnloadTextures() {
    if (wallTex) { AEGfxTextureUnload(wallTex); wallTex = nullptr; }
    if (floorTex) { AEGfxTextureUnload(floorTex); floorTex = nullptr; }
    if (chestTex) { AEGfxTextureUnload(chestTex); chestTex = nullptr; }
    if (ventTex) { AEGfxTextureUnload(ventTex); ventTex = nullptr; }
    if (firstkeyTex) { AEGfxTextureUnload(firstkeyTex); firstkeyTex = nullptr; }
    if (seckeyTex) { AEGfxTextureUnload(seckeyTex); seckeyTex = nullptr; }
    if (doorTex) { AEGfxTextureUnload(doorTex); doorTex = nullptr; }
    if (exitTex) { AEGfxTextureUnload(exitTex); exitTex = nullptr; }
    if (camTex) { AEGfxTextureUnload(camTex); camTex = nullptr; }
}


// Initialize the mesh for rendering
void InitializeMesh() {
    AEGfxMeshStart();
    AEGfxTriAdd(
        -0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

    AEGfxTriAdd(
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
    texMesh = AEGfxMeshEnd();

    if (!texMesh) {
        std::cerr << "ERROR: texMesh is NULL!" << std::endl;
        return;
    }
}

// Free the mesh to prevent memory leaks
void FreeMesh() {
    if (texMesh) {
        AEGfxMeshFree(texMesh);
        texMesh = nullptr;
    }
}

// Render the map with textures
void RenderMap(AEVec2 spotlightXY, f32 spotlight_radius) {
    // Calculate the offset to render from the bottom left corner
    double offsetX = -static_cast<double>(MAP_WIDTH * TILE_SIZE) / 2.06;
    double offsetY = -static_cast<double>(MAP_HEIGHT * TILE_SIZE) / 2.11;

    // Iterate through each tile in the map
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            char symbol = currentMap->map[y][x];  // Get the map symbol at the current tile position

            // Invert the Y-coordinate to fix the rendering issue
            int invertedY = MAP_HEIGHT - 1 - y;

            f32 posX = static_cast<f32>(x) * TILE_SIZE + static_cast<f32>(offsetX);  // Convert to pixel position with offset
            f32 posY = static_cast<f32>(invertedY) * TILE_SIZE + static_cast<f32>(offsetY);

           
            // Set rendering mode to texture
            AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

            // Choose the appropriate texture based on the symbol in the map
            AEGfxTexture* texToDraw = nullptr;
            switch (symbol) {
            case '#': texToDraw = wallTex; break;  // Wall
            case 'C': texToDraw = camTex; break; // Camera
            case 'V': texToDraw = ventTex; break;  // Vent
            case 'F': texToDraw = firstkeyTex; break; // Door key
            case 'S': texToDraw = seckeyTex; break; // Screwdriver 
            case 'D': texToDraw = doorTex; break;  // Door
            case 'E': texToDraw = exitTex; break;  // Exit
            case 'B': texToDraw = chestTex; break;  // Chest
            case ' ': texToDraw = floorTex; break; // Floor
            case '0': texToDraw = floorTex; break; // Floor
            }

            // Check if the texture is valid
            if (!texToDraw) {
                //std::cerr << "WARNING: texToDraw is NULL for tile at (" << x << ", " << y << ")" << std::endl;
                continue;  // Skip rendering this tile
            }

            handleSpotlight(texMesh, texToDraw, spotlightXY, spotlight_radius, posX, posY);
        }
    }
}

// Load a new map (called from game.cpp when transitioning maps)
void LoadNewMap(const std::string& mapFilename) {
    // Clean up the current map and resources
    if (currentMap) {
        delete currentMap;
        currentMap = nullptr;
    }

    // Unload textures and free the mesh
    UnloadTextures();
    FreeMesh();

    // Create and load the new map
    currentMap = new Map(mapFilename);
    //currentMap->displayMap();  // Optionally display the map for debugging

    // Load textures and initialize the mesh for the new map
    LoadTextures();
    InitializeMesh();
}

