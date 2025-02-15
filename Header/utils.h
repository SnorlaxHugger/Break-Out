#pragma once
bool IsPlayerInVisionCone(Player player, Enemy visonCone, Direction dir, float angleOfCone);

void renderSpotlight(AEGfxTexture* spotlightTex, AEGfxVertexList* fullScreenMesh, f32 spotlight_radius, AEVec2 spotlightXY);

bool IsAreaHovered(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);
bool IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);

bool IsAreaHovered_TopLeft(std::pair<AEVec2, AEVec2> a, float click_x, float click_y);
bool IsAreaClicked_TopLeft(std::pair<AEVec2, AEVec2> a, float click_x, float click_y);

std::pair<AEVec2, AEVec2> Normalised_to_WorldCoordinate(float nx, float ny, float scale);

