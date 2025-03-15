#pragma once
#include "timer.h"

extern int currentLevel;
extern bool hasGameEnded;

typedef enum {
	RIGHT,
	LEFT,
	UP,
	DOWN
} Direction;

float GetAngleFromDirection(Direction dir);
Direction GetDirectionFromAngle(float visionDirection);

bool IsPlayerInVisionCone(AEVec2& guardPos, f32 visionDirection, f32 visionRange);
float GetRotationAngle(f32 enemyDirection);
void SetVisionConeColor(bool isInside, Entity* enemy);
void SetCCTVDirection(Entity* cctv, int tileX, int tileY);

void renderSpotlight(AEGfxTexture* spotlightTex, AEGfxVertexList* fullScreenMesh, f32 spotlight_radius, AEVec2 spotlightXY);
void handleSpotlight(AEGfxVertexList* texMesh, AEGfxTexture* texToDraw, AEVec2 spotlightXY, f32 spotlight_radius, f32 posX, f32 posY);

bool IsAreaHovered(float area_center_x, float area_center_y, float area_width, float area_height, s32 click_x, s32 click_y);
bool IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, s32 click_x, s32 click_y);

bool IsCircleHovered(float center_x, float center_y, f32 radius, s32 click_x, s32 click_y);
bool IsCircleClicked(float center_x, float center_y, f32 radius, s32 click_x, s32 click_y);

bool IsAreaHovered_TopLeft(std::pair<AEVec2, AEVec2> a, s32 click_x, s32 click_y);
bool IsAreaClicked_TopLeft(std::pair<AEVec2, AEVec2> a, s32 click_x, s32 click_y);

std::pair<AEVec2, AEVec2> Normalised_to_WorldCoordinate(float nx, float ny, float scale);
AEVec2 World_to_NormalisedCoordinate(float x, float y);

f32 Calc_Dist_P2P(f32 p1_x, f32 p1_y, f32 p2_x, f32 p2_y);
AEVec2 Calc_MidPoint(f32 p1_x, f32 p1_y, f32 p2_x, f32 p2_y);

void drawMessageBox(const char* text, float x, float y, AEGfxTexture* cobbleWallTex, AEGfxVertexList* rect_mesh, Timer* timerOFT, f64 dt, s8 Font);

//void RenderVisionCone(AEGfxVertexList* visionConeMesh);
