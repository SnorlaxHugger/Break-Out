//---------------------------------------------------------
// map.h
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

#ifndef MAP_H
#define MAP_H

#include "pch.h"

// Map dimensions
const int MAP_WIDTH = 32;  // Adjust as needed
const int MAP_HEIGHT = 18; // Adjust as needed
const int TILE_SIZE = 50;  // Adjust as needed

// Texture variables (declare as extern so they can be used in other files)
extern AEGfxTexture* wallTex;
extern AEGfxTexture* floorTex;
extern AEGfxTexture* chestTex;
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
