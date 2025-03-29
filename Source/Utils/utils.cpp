//---------------------------------------------------------
// utils.cpp
// Code for utility functions
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu ) [ 70% ]
// 
//	Collaborators: 
//		Lee Hwee Min ( l.hweemin@digipen.edu ) [ 30% ]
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

int currentLevel = 1;
bool hasGameEnded = false;

float GetAngleFromDirection(Direction dir) {
	switch (dir) {
	case RIGHT:
		return 0.0f;
	case LEFT:
		return 3.1415926f;
	case UP:
		return 3.1415926f / 2;
	case DOWN:
		return 3 * 3.1415926f / 2;
	default:
		return 0.0f;
	}
}

Direction GetDirectionFromAngle(float visionDirection) {
	// Normalize the angle to be within [0, 2π)
	visionDirection = fmod(visionDirection, 2 * 3.1415926f);
	if (visionDirection < 0) visionDirection += 2 * 3.1415926f;

	// Define the angle ranges for each direction
	constexpr float rightRange = 0.785398f; // π/4 (45 degrees)
	constexpr float leftRange = 3.92699f;   // 5π/4 (225 degrees)
	constexpr float downRange = 5.49779f;   // 7π/4 (315 degrees)

	// Determine the direction based on the angle
	if (visionDirection < rightRange || visionDirection >= downRange) {
		return RIGHT;
	}
	else if (visionDirection < 3.1415926f - rightRange) {
		return UP;
	}
	else if (visionDirection < leftRange) {
		return LEFT;
	}
	else {
		return DOWN;
	}
}

bool IsPlayerInVisionCone(AEVec2& guardPos, f32 visionDirection, f32 visionRange) {
	if (player->exposed) {
		f32 distanceToPlayer = AEVec2Distance(&guardPos, &player->pos);
		if (distanceToPlayer > visionRange - 44.f) return false;

		// Normalize direction vectors
		AEVec2 dirToPlayer = { player->pos.x - guardPos.x, player->pos.y - guardPos.y };
		AEVec2Normalize(&dirToPlayer, &dirToPlayer);
		AEVec2 guardDirection = { cos(visionDirection), sin(visionDirection) };

		// Calculate the dot product
		f32 dotProduct = AEVec2DotProduct(&dirToPlayer, &guardDirection);

		// Check if the player is within the 45-degree cone (cos(45 degrees) = 0.707)
		return dotProduct > 0.707f;
	}
	return false;
}

void SetVisionConeColor(bool isPlayerInCone, Entity* enemy) {

	AEGfxSetBlendMode(AE_GFX_BM_BLEND); // Enable blending
	
	if (enemy->isDisabled) {
		AEGfxSetColorToMultiply(0.5f, 0.5f, 0.5f, 0.5f); // Medium grey
	}
	else {
		if (isPlayerInCone) { // Player inside vision cone
			AEGfxSetColorToMultiply(1.f, 0.016f, 0.016f, 0.5f); // Red Color
		}
		else {
			AEGfxSetColorToMultiply(1.0f, 0.9f, 0.3f, 0.5f); // Translucent Yellowish Light Color
		}
	}
}

float GetRotationAngle(f32 enemyDirection) {
	using namespace std::chrono;
	auto now = steady_clock::now().time_since_epoch();
	f32 seconds = duration_cast<duration<float>>(now).count();
	// Calculate a rotation angle that oscillates between -45 and +45 degrees
	return enemyDirection + std::sin(seconds * 0.5f) * 0.785392f; // 0.785392f is pi/2 (45 degrees in radians)
}

void SetCCTVDirection(Entity* cctv, int tileX, int tileY) {
	// Convert tileY to map row index (since map is stored with top row first)
	int mapRow = MAP_HEIGHT - 1 - tileY;

	// Top row (first row in map data): face down
	if (mapRow == 0) {
		cctv->visionDirection = GetAngleFromDirection(DOWN);
		return;
	}
	// Last row (bottom row in map data): face up
	else if (mapRow == MAP_HEIGHT - 1) {
		cctv->visionDirection = GetAngleFromDirection(UP);
		return;
	}

	// For other rows, check surrounding tiles
	// Check the tile to the right
	if (tileX < MAP_WIDTH - 1 && currentMap->map[mapRow][tileX + 1] == ' ') {
		cctv->visionDirection = GetAngleFromDirection(RIGHT);
	}
	// Check the tile below
	else if (mapRow < MAP_HEIGHT - 1 && currentMap->map[mapRow + 1][tileX] == ' ') {
		cctv->visionDirection = GetAngleFromDirection(DOWN);
	}
	// Check the tile to the left
	else if (tileX > 0 && currentMap->map[mapRow][tileX - 1] == ' ') {
		cctv->visionDirection = GetAngleFromDirection(LEFT);
	}
	// Default to up
	else {
		cctv->visionDirection = GetAngleFromDirection(UP);
	}
}

void renderSpotlight(AEGfxTexture* spotlightTex, AEGfxVertexList* fullScreenMesh, f32 spotlight_radius, AEVec2 spotlightXY)
{
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEMtx33 spot_scale = { 0 };
	AEMtx33Scale(&spot_scale, spotlight_radius, spotlight_radius);
	AEMtx33 spot_translate = { 0 };
	AEMtx33Trans(&spot_translate, spotlightXY.x, spotlightXY.y);
	AEMtx33 spot_transform = { 0 };
	AEMtx33Concat(&spot_transform, &spot_translate, &spot_scale);
	AEGfxSetTransform(spot_transform.m);

	AEGfxTextureSet(spotlightTex, 0.0f, 0.0f);
	AEGfxSetTransparency(0.3f);
	AEGfxMeshDraw(fullScreenMesh, AE_GFX_MDM_TRIANGLES);

	AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
	AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	AEGfxSetTransparency(1.0f);
}


// to handle the spotlight effect rendering or not 
void handleSpotlight(AEGfxVertexList* mesh, AEGfxTexture* tex, AEVec2 spotlightXY, f32 spotlight_radius, f32 posX, f32 posY)
{
	if (spotlight_radius < 0.f) // if i set less than 0.f means i wan disable it #dont remove this
	{
		// Set up transformations (position and scale)
		AEMtx33 scale, tran, transform;
		AEMtx33Scale(&scale, TILE_SIZE, TILE_SIZE);  // Scale the tile
		AEMtx33Trans(&tran, posX, posY);             // Translate the tile to the correct position
		AEMtx33Concat(&transform, &tran, &scale);    // Combine translation and scaling

		// Apply the transformation matrix
		AEGfxSetTransform(transform.m);

		// Bind the texture for drawing
		AEGfxTextureSet(tex, 0, 0);

		// Render the tile mesh
		AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
		return;
	}

	//if (Calc_Dist_P2P(posX, posY, spotlightXY.x, spotlightXY.y) <= (spotlight_radius * spotlight_radius))
	if (abs(posX - spotlightXY.x) + abs(posY - spotlightXY.y) < spotlight_radius)
	{
		// Set up transformations (position and scale)
		AEMtx33 scale, tran, transform;
		AEMtx33Scale(&scale, TILE_SIZE, TILE_SIZE);  // Scale the tile
		AEMtx33Trans(&tran, posX, posY);             // Translate the tile to the correct position
		AEMtx33Concat(&transform, &tran, &scale);    // Combine translation and scaling

		// Apply the transformation matrix
		AEGfxSetTransform(transform.m);

		// Bind the texture for drawing
		AEGfxTextureSet(tex, 0, 0);

		// Render the tile mesh
		AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
		return;
	}
}


bool IsAreaHovered(float area_center_x, float area_center_y, float area_width, float area_height, s32 click_x, s32 click_y)
{
	AEVec2 top_left = { area_center_x - area_width * 0.5f, area_center_y - area_height * 0.5f };

	return top_left.x <= click_x && click_x < top_left.x + area_width && top_left.y <= click_y 
		&& click_y < top_left.y + area_height;
}

bool IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, s32 click_x, s32 click_y)
{
	return IsAreaHovered(area_center_x, area_center_y, area_width, area_height, click_x, click_y) 
		&& static_cast<bool>(AEInputCheckTriggered(AEVK_LBUTTON));
}

bool IsCircleHovered(float center_x, float center_y, f32 radius, s32 click_x, s32 click_y)
{
	float sq_dist = (click_x - center_x) * (click_x - center_x) + (click_y - center_y) * (click_y - center_y);
	return sq_dist <= (radius * radius);
}

bool IsCircleClicked(float center_x, float center_y, f32 radius, s32 click_x, s32 click_y)
{
	return IsCircleHovered(center_x, center_y, radius, click_x, click_y)
		&& static_cast<bool>(AEInputCheckTriggered(AEVK_LBUTTON));
}

// given assumes top left + lazy ver aka takes std::pair< (x, y), (w, h)> :D
bool IsAreaHovered_TopLeft(std::pair<AEVec2, AEVec2> a, s32 click_x, s32 click_y)
{
	return a.first.x <= click_x && click_x < a.first.x + a.second.x
		&& a.first.y <= click_y && click_y < a.first.y + a.second.y;
}

bool IsAreaClicked_TopLeft(std::pair<AEVec2, AEVec2> a, s32 click_x, s32 click_y)
{
	return IsAreaHovered_TopLeft(a, click_x, click_y)
		&& static_cast<bool>(AEInputCheckTriggered(AEVK_LBUTTON));
}
////

// converts normalised coordinates ( top left is -1,1 ) to world coordinates ( top left is 0,0 ) returns pair of {x,y},{w,h}
std::pair<AEVec2, AEVec2> Normalised_to_WorldCoordinate(float nx, float ny, float scale)
{
	float game_width = static_cast<float>(AEGfxGetWindowWidth()), game_height = static_cast<float>(AEGfxGetWindowHeight());

	// non-zero XY cases
	float W = fabs((game_width * 0.5f) * scale * 0.7f);
	float H = fabs((game_height * 0.5f) * scale * 0.2f);
	float X = (game_width * 0.5f) + (game_width * 0.5f * nx);
	float Y = (game_height * 0.5f) - (game_height * 0.5f * ny) - H;

	if (nx == 0.0f) // zero X case
	{
		W = fabs((game_width * 0.5f) * scale * 0.25f * 0.75f);
		X = (game_width * 0.5f);
	}
	if (ny == 0.f) // zero Y case 
	{
		H = fabs((game_height * 0.5f) * scale * 0.25f * 0.5f);
		Y = (game_height * 0.5f) - H;
	}

	//std::cout << X << ", " << Y << ", " << W << ", " << H << "\n";
	return { { X, Y },{ W, H } };
}

// converts world to normalized
AEVec2 World_to_NormalisedCoordinate(float x, float y)
{
	float game_width = static_cast<float>(AEGfxGetWindowWidth()), game_height = static_cast<float>(AEGfxGetWindowHeight());

	f32 normX = (2.f * x) / game_width - 1.f;
	f32 normY = 1.f - (2.f * y) / game_height;
	return { normX, normY };
}

// returns squared distance
f32 Calc_Dist_P2P(f32 p1_x, f32 p1_y, f32 p2_x, f32 p2_y)
{
	return (p2_x - p1_x) * (p2_x - p1_x) + (p2_y - p1_y) * (p2_y - p1_y);
}

AEVec2 Calc_MidPoint(f32 p1_x, f32 p1_y, f32 p2_x, f32 p2_y)
{
	return { (p2_x + p1_x) / 2.f, (p2_y + p1_y) / 2.f };
}

// Text x,y is 0,0 is center, top left is -1,-1
void drawMessageBox(const char* text, float x, float y, AEGfxTexture* cobbleWallTex, AEGfxVertexList* rect_mesh, Timer* timerOFT, f64 dt, s8 Font)
{
	f32 game_width = static_cast<float>(AEGfxGetWindowWidth());
	f32 game_height = static_cast<float>(AEGfxGetWindowHeight());
	AEInputShowCursor(1);
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEMtx33 rect_scale = { 0 };
	AEMtx33Scale(&rect_scale, (game_width * 0.5f), (game_height * 0.30f));
	AEGfxSetTransform(rect_scale.m);

	AEGfxTextureSet(cobbleWallTex, 0.0f, 0.0f);
	AEGfxSetColorToMultiply(0.4f, 0.4f, 0.4f, 1.0f); // makes texture darker n nicer
	AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

	AEGfxSetRenderMode(AE_GFX_RM_COLOR);
	AEMtx33 inner_scale = { 0 };
	AEMtx33Scale(&inner_scale, (game_width * 0.22f), (game_height * 0.12f));
	AEGfxSetTransform(inner_scale.m);

	AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 1.0f); // black
	AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

	if (!timerOFT) return;
	timerOFT->set(2);
	timerOFT->update(dt);
	timerOFT->check();

	AEGfxPrint(Font, text, x, y, 0.5f, 1.f, 1.f, 1.f, 1.f);

	if (timerOFT->times_up == true)
		ChangeState(MenuInit, MenuUpdate, MenuExit);
}
