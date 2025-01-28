#include "pch.h"

bool IsPlayerInVisionCone(Player player, Enemy visionCone, Direction dir, float angleOfCone) {

	float deltaX = player.position.x - visionCone.position.x;
	float deltaY = player.position.y - visionCone.position.y;
	float angle = abs(atan2f(deltaY, deltaX));

	// default check is right
	if (dir == LEFT)
	{
		deltaX = -deltaX;
		deltaY = -deltaY;
	}
	else if (dir == UP)
	{
		angle = abs(atan2f(deltaX, deltaY));
	}
	else if (dir == DOWN)
	{
		deltaX = -deltaX;
		deltaY = -deltaY;
		angle = abs(atan2f(deltaX, deltaY));
	}
	// this check is static, shd change to dynamic check in future

	// check radius (aka front check)
	float distance = AECalcDistCircleToCircle(&player.position, player.radius, &visionCone.position, visionCone.radius);


	if (distance < 0) { // Player inside radius
		// aka side check
		if (angle < (angleOfCone * 2))
		{
			return true;
		}
	}

	return false;
}

void renderSpotlight(AEGfxTexture* spotlightTex, AEGfxVertexList* fullScreenMesh, f32 spotlight_radius, AEVec2 spotlightXY)
{
	AEMtx33 spot_scale = { 0 };
	AEMtx33Scale(&spot_scale, spotlight_radius, spotlight_radius);
	AEMtx33 spot_translate = { 0 };
	AEMtx33Trans(&spot_translate, spotlightXY.x, spotlightXY.y);
	AEMtx33 spot_transform = { 0 };
	AEMtx33Concat(&spot_transform, &spot_translate, &spot_scale);
	AEGfxSetTransform(spot_transform.m);

	AEGfxTextureSet(spotlightTex, 0.0f, 0.0f);
	AEGfxSetTransparency(0.5f);
	AEGfxMeshDraw(fullScreenMesh, AE_GFX_MDM_TRIANGLES);

	AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
	AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	AEGfxSetTransparency(1.0f);
}
