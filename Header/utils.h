#pragma once
bool IsPlayerInVisionCone(Player player, Enemy visonCone, Direction dir, float angleOfCone);

void renderSpotlight(AEGfxTexture* spotlightTex, AEGfxVertexList* fullScreenMesh, f32 spotlight_radius, AEVec2 spotlightXY);

bool IsAreaHovered(float area_center_x, float area_center_y, float area_width, float area_height, s32 click_x, s32 click_y);
bool IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, s32 click_x, s32 click_y);

bool IsCircleHovered(float center_x, float center_y, f32 radius, s32 click_x, s32 click_y);
bool IsCircleClicked(float center_x, float center_y, f32 radius, s32 click_x, s32 click_y);

bool IsAreaHovered_TopLeft(std::pair<AEVec2, AEVec2> a, s32 click_x, s32 click_y);
bool IsAreaClicked_TopLeft(std::pair<AEVec2, AEVec2> a, s32 click_x, s32 click_y);

std::pair<AEVec2, AEVec2> Normalised_to_WorldCoordinate(float nx, float ny, float scale);
AEVec2 World_to_NormalisedCoordinate(float x, float y);

