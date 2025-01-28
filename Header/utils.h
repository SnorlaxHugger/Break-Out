#pragma once
bool IsPlayerInVisionCone(Player player, Enemy visonCone, Direction dir, float angleOfCone);

void renderSpotlight(AEGfxTexture* spotlightTex, AEGfxVertexList* fullScreenMesh, f32 spotlight_radius, AEVec2 spotlightXY);
