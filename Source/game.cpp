#include "pch.h"

const u32 spritesheet_rows = 1;
const u32 spritesheet_cols = 4;
const u32 spritesheet_max_sprites = 4;
const f32 sprite_uv_width = 1.f / spritesheet_cols;
const f32 sprite_uv_height = 1.f / spritesheet_rows;

f32 animation_timer = 0.f;
f32 animation_duration_per_frame = 0.1f; // speed
u32 current_sprite_index = 0; // start from which sprite
f32 current_sprite_uv_offset_x = 0.f;
f32 current_sprite_uv_offset_y = 0.f;

AEGfxVertexList* pMesh = nullptr;
AEGfxVertexList* fullScreenMesh = nullptr;
AEGfxTexture* pTex = nullptr;
AEGfxTexture* spotlightTex = nullptr;

s32 mouseX, mouseY;

f32 sprite_center_x = 800.f;
f32 sprite_center_y = 450.f;

f32 spotlight_radius = 200.f;
f32 spotlight_x, spotlight_y;

////////////////////////////////////// for testing ////////////////////////////////////////////////
bool testingswitch = false;
bool testingswap = false;

void spriteRun(f32 x, f32 y)
{
	animation_timer += (f32)AEFrameRateControllerGetFrameTime();
	if (animation_timer >= animation_duration_per_frame) {
		// When the time is up go to the next sprite.

		// Reset the timer.
		animation_timer = 0;

		// Calculate the next sprite UV
		current_sprite_index = ++current_sprite_index % spritesheet_max_sprites;

		u32 current_sprite_row = current_sprite_index / spritesheet_cols;
		u32 current_sprite_col = current_sprite_index % spritesheet_cols;

		current_sprite_uv_offset_x = sprite_uv_width * current_sprite_col;
		current_sprite_uv_offset_y = sprite_uv_height * current_sprite_row;
	}

	// TRS
	AEGfxTextureSet(pTex, current_sprite_uv_offset_x, current_sprite_uv_offset_y);
	AEMtx33 scale = { 0 };
	AEMtx33Scale(&scale, 200.f, 200.f);
	AEMtx33 translate = { 0 };
	AEMtx33Trans(&translate, x - 800.f, -(y - 450.f));
	AEMtx33 transform = { 0 };
	AEMtx33Concat(&transform, &translate, &scale);

	AEGfxSetTransform(transform.m);
	AEGfxMeshDraw(pMesh, AE_GFX_MDM_TRIANGLES);
}
/////////////////////////////////////////////////////////////////////////

AEGfxVertexList* circleMesh = 0;
AEMtx33 circleTransforms[3] = { 0 };

AEGfxVertexList* visionConeMesh = 0;
AEMtx33 visionConeTransforms[3] = { 0 };

bool testingswitch = false;

////////////////////////////////////// for testing ////////////////////////////////////////////////
void spriteRun()
{
	animation_timer += (f32)AEFrameRateControllerGetFrameTime();
	if (animation_timer >= animation_duration_per_frame) {
		// When the time is up go to the next sprite.

		// Reset the timer.
		animation_timer = 0;

		// Calculate the next sprite UV
		current_sprite_index = ++current_sprite_index % spritesheet_max_sprites;

		u32 current_sprite_row = current_sprite_index / spritesheet_cols;
		u32 current_sprite_col = current_sprite_index % spritesheet_cols;

		current_sprite_uv_offset_x = sprite_uv_width * current_sprite_col;
		current_sprite_uv_offset_y = sprite_uv_height * current_sprite_row;
	}

	AEGfxTextureSet(pTex, current_sprite_uv_offset_x, current_sprite_uv_offset_y);
	AEMtx33 scale = { 0 };
	AEMtx33Scale(&scale, 200.f, 200.f);
	AEGfxSetTransform(scale.m);
	AEGfxMeshDraw(pMesh, AE_GFX_MDM_TRIANGLES);
}
/////////////////////////////////////////////////////////////////////////



void RenderCircle() {
	AEGfxMeshStart();
	const int numSegments = 200; // Number of triangles to approximate the circle
	const f32 radius = 0.5f; // Radius of the circle
	const uint32_t color = 0xFFFFFFFF; // Color of the vertices

	for (int i = 0; i < numSegments; ++i) {
		// Calculate angle for vertices
		f32 theta1 = 2.0f * 3.1415926f * f32(i) / f32(numSegments);
		f32 theta2 = 2.0f * 3.1415926f * f32(i + 1) / f32(numSegments);

		// X and Y coordinate of the vertices
		f32 x1 = radius * cosf(theta1);
		f32 y1 = radius * sinf(theta1);
		f32 x2 = radius * cosf(theta2);
		f32 y2 = radius * sinf(theta2);

		AEGfxTriAdd(
			0.0f, 0.0f, color, 0.5f, 0.5f, // Center of the circle
			x1, y1, color, (x1 + 0.5f) / 1.0f, (y1 + 0.5f) / 1.0f,
			x2, y2, color, (x2 + 0.5f) / 1.0f, (y2 + 0.5f) / 1.0f);
	}
	circleMesh = AEGfxMeshEnd();
}

void RenderVisionCone() {
	AEGfxMeshStart();
	const int numSegments = 50; // Number of triangles to approximate the circle
	const f32 radius = 0.5f; // Radius of the circle
	const uint32_t color = 0xFFFFFFFF; // Color of the vertices

	for (int i = 0; i < numSegments; ++i) {
		// Calculate angle for vertices
		const f32 coneAngle = 0.3f * 3.1415926f; // Vision cone angle/size
		f32 theta1 = -(coneAngle / 2) + coneAngle * f32(i) / f32(numSegments); // Set direction as UP
		f32 theta2 = -(coneAngle / 2) + coneAngle * f32(i + 1) / f32(numSegments);

		// X and Y coordinate of the vertices
		f32 x1 = radius * cosf(theta1);
		f32 y1 = radius * sinf(theta1);
		f32 x2 = radius * cosf(theta2);
		f32 y2 = radius * sinf(theta2);

		AEGfxTriAdd(
			0.0f, 0.0f, color, 0.5f, 0.5f, // Center of the circle
			x1, y1, color, (x1 + 0.5f) / 1.0f, (y1 + 0.5f) / 1.0f,
			x2, y2, color, (x2 + 0.5f) / 1.0f, (y2 + 0.5f) / 1.0f);
	}

	visionConeMesh = AEGfxMeshEnd();
}

void GameInit() 
{
	InitPlayer();
	InitEnemy();
	RenderCircle();
	RenderVisionCone();

    // gif mesh
	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, sprite_uv_height, // bottom left
		0.5f, -0.5f, 0xFFFFFFFF, sprite_uv_width, sprite_uv_height, // bottom right 
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);  // top left

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, sprite_uv_width, sprite_uv_height, // bottom right 
		0.5f, 0.5f, 0xFFFFFFFF, sprite_uv_width, 0.0f,   // top right
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);  // bottom left
	pMesh = AEGfxMeshEnd(); 

	pTex = AEGfxTextureLoad("Assets/Sprites/kuru-kuru.png");

	//spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight.png");
	spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight_smaller.png");

	// fullscreen mesh
	AEGfxMeshStart();
	AEGfxTriAdd(
		-1.0f, -1.0f, 0xFFFFFFFF, 0.0f, 1.0f,  // Bottom left
		1.0f, -1.0f, 0xFFFFFFFF, 1.0f, 1.0f,   // Bottom right
		-1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);  // Top left

	AEGfxTriAdd(
		1.0f, -1.0f, 0xFFFFFFFF, 1.0f, 1.0f,   // Bottom right
		1.0f, 1.0f, 0xFFFFFFFF, 1.0f, 0.0f,    // Top right
		-1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);  // Top left
	fullScreenMesh = AEGfxMeshEnd();
}

void GameUpdate() 
{
	AEGfxSetBackgroundColor(0.f, 0.f, 0.f);

	// testing spotlight effect
	AEInputGetCursorPosition(&mouseX, &mouseY);

	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

	// for testing on off switch
	if (AEInputCheckTriggered(AEVK_P) && testingswitch == false)
	{
		testingswitch = true;
	}
	else if (AEInputCheckTriggered(AEVK_P) && testingswitch == true)
	{
		testingswitch = false;
	}

	if (testingswitch)
	{
		AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);
		//AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		//spriteRun();

		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		EnemyAutoMovement();
		PlayerControl();
		DrawPlayerPosition(circleMesh, circleTransforms);
		DrawVisionCone(DOWN, visionConeMesh, visionConeTransforms);
		DrawEnemyPosition(circleMesh, circleTransforms);
	}
	else
	{
		AEMtx33 spot_scale = { 0 };
		AEMtx33Scale(&spot_scale, 200.f, 200.f);
		AEMtx33 spot_translate = { 0 };
		AEMtx33Trans(&spot_translate, mouseX - 800.f, -(mouseY - 450.f));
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

		// Calculate the distance between the sprite and the spotlight center aka mouse for now
		f32 dx = mouseX - sprite_center_x;
		f32 dy = mouseY - sprite_center_y;
		f32 distance = sqrt(dx * dx + dy * dy);

		// only when in "spotlight" it renders
		if (distance <= spotlight_radius) {
			// everything inside
			spriteRun();
		}
	}

	if (AEInputCheckTriggered(AEVK_ESCAPE)) {
		ChangeState(MenuInit, MenuUpdate, MenuExit);
	}
}


void GameExit() 
{
	AEGfxMeshFree(pMesh);
	AEGfxMeshFree(fullScreenMesh);
	AEGfxMeshFree(circleMesh);
	AEGfxMeshFree(visionConeMesh);
	AEGfxTextureUnload(pTex);
	AEGfxTextureUnload(spotlightTex);
}