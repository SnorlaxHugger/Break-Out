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
AEGfxVertexList* oMesh = nullptr;
AEGfxTexture* pTex = nullptr;
AEGfxTexture* spotlightTex = nullptr;

s32 mouseX, mouseY;

f32 sprite_center_x = 800.f;
f32 sprite_center_y = 450.f;

f32 spotlight_radius = 200.f;
f32 spotlight_x, spotlight_y;

Player player;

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

// where the player code will go?
f32 player_scale = 100.f;
f32 player_tranx = 0.f;
f32 player_trany = -50.f;
f32 vent1_scale = 300.f;
f32 vent1_tranx = 400.f;
f32 vent1_trany = -75.f;
f32 vent2_scale = 300.f;
f32 vent2_tranx = -400.f;
f32 vent2_trany = -75.f;
f32 box_scale	= 100.f;
f32 box_tranx	= 0.f;
f32 box_trany	= 250.f;
f32 screwdriver_scale = 50.f;
f32 screwdriver_tranx = 0.f;
f32 screwdriver_trany = 50.f;
f32 raw_player_speed = 300.f; // movement speed without dt ( do not use unless u *dt first)

//Items 
int box = 0, screwdriver = 0, tower = 0;
int red_key = 0, green_key = 0, blue_Key = 0;

bool testingswitch = false; // for turning off the spotlight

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
	InitPlayer(&player);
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


	// We inform Alpha Engine that we are going to create a mesh
		AEGfxMeshStart();

	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	// Saving the mesh (list of triangles) in oMesh
	oMesh = AEGfxMeshEnd();

}

void GameUpdate() 
{
	AEGfxSetBackgroundColor(0.f, 0.f, 0.f);

	// testing spotlight effect
	AEInputGetCursorPosition(&mouseX, &mouseY);

	AEGfxSetBlendMode(AE_GFX_BM_BLEND);
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

	// testing button for swapping spotlight anchor
	if (AEInputCheckTriggered(AEVK_O))
	{
		testingswap = !testingswap;
	}

	// for testing on off switch
	if (AEInputCheckTriggered(AEVK_P))
	{
		testingswitch = !testingswitch;
	}

	if (testingswap)
	{
		spotlight_x = player.position.x;
		spotlight_y = player.position.y;
	}
	else
	{
		spotlight_x = mouseX - 800.f;
		spotlight_y = -(mouseY - 450.f);
	}

	if (testingswitch)
	{
		AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);
		//AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		//spriteRun(sprite_center_x, sprite_center_y);

		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		EnemyAutoMovement();
		PlayerControl(&player);
		DrawPlayerPosition(circleMesh, circleTransforms, &player);
		DrawVisionCone(DOWN, visionConeMesh, visionConeTransforms, &player);
		DrawEnemyPosition(circleMesh, circleTransforms);
	}
	else
	{
		AEMtx33 spot_scale = { 0 };
		AEMtx33Scale(&spot_scale, 200.f, 200.f);
		AEMtx33 spot_translate = { 0 };
		AEMtx33Trans(&spot_translate, spotlight_x, spotlight_y); 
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

		// Calculate the distance between the player and the spotlight center aka mouse for now
		f32 dx = spotlight_x - player.position.x;
		f32 dy = spotlight_y - player.position.y;
		f32 distance = abs(dx) + abs(dy);

		// only when in "spotlight" it renders
		if (distance <= spotlight_radius)
		{
			// everything inside
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			PlayerControl(&player);
			DrawPlayerPosition(circleMesh, circleTransforms, &player);
			//spriteRun(sprite_center_x, sprite_center_y);
		}
	}
	else if (AEInputCheckTriggered(AEVK_P) && testingswitch == true)
	{
		testingswitch = false;
	}

	if (testingswitch)
	{
		AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);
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

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	f32 dt = (f32)AEFrameRateControllerGetFrameTime(); // this is how to get dt (returns the time taken to render the previous frame)
	float player_speed = raw_player_speed * dt;

	//movement keys
	u8 AEInputCheckCurr(u8 key);  // Check if a keyboard button is being pressed.

	if (AEInputCheckCurr(AEVK_W))
	{
		player_trany += player_speed;
	}

	if (AEInputCheckCurr(AEVK_S))
	{
		player_trany -= player_speed;
	}

	if (AEInputCheckCurr(AEVK_A))
	{
		player_tranx -= player_speed;
	}

	if (AEInputCheckCurr(AEVK_D))
	{
		player_tranx += player_speed;
	}


	AEGfxSetRenderMode(AE_GFX_RM_COLOR);
	////where the player mesh will be?
	AEVec2 PlayerXY = { player_tranx, player_trany };
	AEVec2 ScrewdriverXY = { screwdriver_tranx, screwdriver_trany };
	AEVec2 Vent1XY = { vent1_tranx, vent1_trany };
	AEVec2 Vent2XY = { vent2_tranx, vent2_trany };
	AEVec2 BoxXY = { box_tranx, box_trany };


	//vent 1 mesh
	AEMtx33 scale, translate, transform;
	AEMtx33Identity(&transform);
	AEMtx33Scale(&scale, vent1_scale, vent1_scale);
	AEMtx33Trans(&translate, vent1_tranx, vent1_trany);
	AEMtx33Concat(&transform, &translate, &scale);
	AEGfxSetTransform(transform.m);
	AEGfxSetColorToMultiply(0.0f, 0.0f, 1.0f, 1.0f);
	AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

	//vent 2 mesh
	scale, translate, transform; //to store the resultant matrices
	AEMtx33Identity(&transform);
	AEMtx33Scale(&scale, vent2_scale, vent2_scale);
	AEMtx33Trans(&translate, vent2_tranx, vent2_trany);
	AEMtx33Concat(&transform, &translate, &scale);
	AEGfxSetTransform(transform.m);
	AEGfxSetColorToMultiply(0.0f, 0.0f, 1.0f, 1.0f);
	AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

	//box mesh
	scale, translate, transform; //to store the resultant matrices
	AEMtx33Identity(&transform);
	AEMtx33Scale(&scale, box_scale, box_scale);
	AEMtx33Trans(&translate, box_tranx, box_trany);
	AEMtx33Concat(&transform, &translate, &scale);
	AEGfxSetTransform(transform.m);
	AEGfxSetColorToMultiply(1.f, 0.1f, 0.0f, 1.0f);
	AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

	//player mesh
	scale, translate, transform ; //to store the resultant matrices
	AEMtx33Identity(&transform);
	AEMtx33Scale(&scale, player_scale, player_scale);
	AEMtx33Trans(&translate, player_tranx, player_trany);
	AEMtx33Concat(&transform, &translate, &scale);
	AEGfxSetTransform(transform.m);
	AEGfxSetColorToMultiply(1.0f, 1.0f, 0.0f, 1.0f);
	// Tell Alpha Engine to draw the mesh with the above settings.
	AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

	//screwdriver mesh
	scale, translate, transform;
	AEMtx33Identity(&transform);
	AEMtx33Scale(&scale, screwdriver_scale, screwdriver_scale);
	AEMtx33Trans(&translate, screwdriver_tranx, screwdriver_trany);
	AEMtx33Concat(&transform, &translate, &scale);
	AEGfxSetTransform(transform.m);
	AEGfxSetColorToMultiply(0.0f, 1.0f, 0.5f, 1.0f);
	AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

	// Abilities: Venting
	// if u press E and its touching the screwdriver, u got the key
	if(AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player_scale, player_scale, &ScrewdriverXY,screwdriver_scale, screwdriver_scale))
	{
		screwdriver = 1;
		screwdriver_scale = 0.f;
	}

	// if you have the key and press G, you drop the key at ur feet
	else if (screwdriver == 1 && AEInputCheckTriggered(AEVK_G))
	{
		screwdriver = 0;
		screwdriver_scale = 50.f;
		screwdriver_tranx = player_tranx;
		screwdriver_trany = player_trany-25.f;
	}

	// if you press E when u are at the vent, it will teleport u to the other vent,(vent 2)
	else if (AEInputCheckTriggered(AEVK_E) && screwdriver == 1 && AETestRectToRect(&PlayerXY, player_scale, player_scale, &Vent2XY, vent2_scale, vent2_scale))
	{
		player_tranx = 400.f; // name it vent 2 next time
		player_trany = -75.f;
	}

	//for vent 2 
	else if (AEInputCheckTriggered(AEVK_E) && screwdriver == 1 && AETestRectToRect(&PlayerXY, player_scale, player_scale, &Vent1XY, vent1_scale, vent1_scale))
	{
		player_tranx = -400.f; // name it vent 1 next time
		player_trany = -75.f;
	}

	if (AEInputCheckTriggered(AEVK_E) && box == 0 && AETestRectToRect(&PlayerXY, player_scale, player_scale, &BoxXY, box_scale, box_scale))
	{
		box = 1;
		player_scale = 0.0f;
	}

	else if (AEInputCheckTriggered(AEVK_E) && box == 1 )
	{
		box = 0;
		player_scale = 100.f;
		player_tranx = box_tranx;
		player_trany = box_trany - 100.f;
	}



	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (AEInputCheckTriggered(AEVK_ESCAPE)) {
		ChangeState(MenuInit, MenuUpdate, MenuExit);
	}
}


void GameExit() 
{
	AEGfxMeshFree(oMesh);
	AEGfxMeshFree(pMesh);
	AEGfxMeshFree(fullScreenMesh);
	AEGfxMeshFree(circleMesh);
	AEGfxMeshFree(visionConeMesh);
	AEGfxTextureUnload(pTex);
	AEGfxTextureUnload(spotlightTex);
}