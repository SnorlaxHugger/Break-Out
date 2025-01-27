#include "pch.h"

const u32 spritesheet_rows = 1;
const u32 spritesheet_cols = 4;
const u32 spritesheet_max_sprites = 4;
const f32 sprite_uv_width = 1.f / spritesheet_cols;
const f32 sprite_uv_height = 1.f / spritesheet_rows;
f32 GreenKey = 0;

f32 animation_timer = 0.f;
f32 animation_duration_per_frame = 0.1f; // speed
u32 current_sprite_index = 0; // start from which sprite
f32 current_sprite_uv_offset_x = 0.f;
f32 current_sprite_uv_offset_y = 0.f;

AEGfxVertexList* pMesh = nullptr;
AEGfxVertexList* fullScreenMesh = nullptr;
AEGfxVertexList* ItemMesh = nullptr;
AEGfxTexture* pTex = nullptr;
AEGfxTexture* spotlightTex = nullptr;

s32 mouseX, mouseY;

f32 sprite_center_x = 800.f;
f32 sprite_center_y = 450.f;
f32 spotlight_radius = 200.f;

f32 playerX = 0.0f;
f32 playerY = 0.0f;
f32 movementspeed = 300.0f;
f32 scale_x = 50.0f;
f32 scale_y = 50.0f;
f32 trans_x = -400.0f;
f32 trans_y = -100.0f;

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

void GameInit()
{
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

	//Test small item (small green square)
	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFF000000, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFF000000, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFF000000, 0.0f, 0.0f);

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFF000000, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFF000000, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFF000000, 0.0f, 0.0f);

	// Saving the mesh (list of triangles) in ItemMesh
	 ItemMesh = AEGfxMeshEnd();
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

		//Small green square (act as drop)
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEGfxSetColorToAdd(0.0f, 1.0f, 0.0f, 1.0f);
		AEMtx33 scaleBigGreenSquare, translateBigGreenSquare, transformBigGreenSquare;
		AEMtx33Scale(&scaleBigGreenSquare, scale_x, scale_y);
		AEMtx33Trans(&translateBigGreenSquare, trans_x, trans_y);
		AEMtx33Concat(&transformBigGreenSquare, &translateBigGreenSquare, &scaleBigGreenSquare);
		AEGfxSetTransform(transformBigGreenSquare.m);
		AEGfxMeshDraw(ItemMesh, AE_GFX_MDM_TRIANGLES);

		//player movement keys
		f32 deltaTime = (f32)AEFrameRateControllerGetFrameTime();
		if (AEInputCheckCurr(AEVK_W)) {
			playerY += movementspeed * deltaTime;
		}
		if (AEInputCheckCurr(AEVK_S)) {
			playerY -= movementspeed * deltaTime;
		}
		if (AEInputCheckCurr(AEVK_A)) {
			playerX -= movementspeed * deltaTime;
		}
		if (AEInputCheckCurr(AEVK_D)) {
			playerX += movementspeed * deltaTime;
		}

		//playertransform
		AEGfxSetColorToAdd(0.0f, 0.0f, 1.0f, 1.0f);
		AEMtx33 scalePlayer, translatePlayer, transformPlayer;
		AEMtx33Scale(&scalePlayer, 100.0f, 100.0f);

		AEMtx33Trans(&translatePlayer, playerX, playerY);

		AEMtx33Concat(&transformPlayer, &translatePlayer, &scalePlayer);
		AEGfxSetTransform(transformPlayer.m);
		AEGfxMeshDraw(ItemMesh, AE_GFX_MDM_TRIANGLES);

		//test within player
		AEVec2 playerCenterXY = { playerX, playerY }; //store X and Y center of player
		float playerWidthX = 50.0f;
		float playerHeightY = 50.0f;

		AEVec2 greenSquareCenterXY = { trans_x, trans_y };
		float greenSquareWidthX = 50.0f;
		float greenSquareHeightY = 50.0f;
		
		//collision check with green square
		if (AEInputCheckTriggered(AEVK_G) && GreenKey == 0 && AETestRectToRect(&playerCenterXY, playerWidthX, playerHeightY, &greenSquareCenterXY, greenSquareWidthX, greenSquareHeightY)) {
			printf("player overlap GREEN square \n");
				GreenKey = 1;
				scale_x = 0.0f;
				scale_y = 0.0f;
			
			
		
		}
		else if (GreenKey == 1 && AEInputCheckTriggered(AEVK_H)) {
			GreenKey = 0;
			scale_x = 50.0f;
			scale_y = 50.0f;
			trans_x = playerX;
			trans_y = playerY;
		}




		//spriteRun();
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
	AEGfxMeshFree(ItemMesh);
	AEGfxTextureUnload(pTex);
	AEGfxTextureUnload(spotlightTex);
}