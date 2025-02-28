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
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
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


<<<<<<< Updated upstream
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
	float W = abs((game_width * 0.5f) * nx * scale * 0.5f);
	float H = abs((game_height * 0.5f) * ny * scale * 0.5f);
	float X = (game_width * 0.5f) + (game_width * 0.5f * nx);
	float Y = (game_height * 0.5f) - (game_height * 0.5f * ny) - H;

	if (nx == 0.0f) // zero X case
	{
		W = abs((game_width * 0.5f) * scale * 0.25f * 0.5f);
		X = (game_width * 0.5f);
	}
	if (ny == 0.f) // zero Y case 
	{
		H = abs((game_height * 0.5f) * scale * 0.25f * 0.5f);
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
=======
>>>>>>> Stashed changes
