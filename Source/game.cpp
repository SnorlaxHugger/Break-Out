#include "pch.h"

namespace {
	///////////////////////////////// Struct/Class Init /////////////////////////////////////////
	Player player;
	Vent vent;
	Ability_Item ability_item;

	///////////////////////////////// for sprite code in future /////////////////////////////////
	//AEGfxVertexList* pMesh = nullptr;
	//AEGfxTexture* pTex = nullptr;
	//const u32 spritesheet_rows = 1;
	//const u32 spritesheet_cols = 4;
	//const u32 spritesheet_max_sprites = 4;
	//const f32 sprite_uv_width = 1.f / spritesheet_cols;
	//const f32 sprite_uv_height = 1.f / spritesheet_rows;
	//f32 GreenKey = 0;
	//
	//f32 animation_timer = 0.f;
	//f32 animation_duration_per_frame = 0.1f; // speed
	//u32 current_sprite_index = 0; // start from which sprite
	//f32 current_sprite_uv_offset_x = 0.f;
	//f32 current_sprite_uv_offset_y = 0.f;
	//f32 sprite_center_x = 800.f;
	//f32 sprite_center_y = 450.f;

	///////////////////////////////// Mesh + Texture + Matrix + Fonts Init //////////////////////////////
	AEGfxVertexList* rect_mesh = nullptr;
	AEGfxVertexList* oMesh = nullptr;
	AEGfxVertexList* ItemMesh = nullptr;
	AEGfxVertexList* circleMesh = 0;
	AEGfxVertexList* visionConeMesh = 0;

	AEGfxTexture* spotlightTex = nullptr;
	AEGfxTexture* boxTex = nullptr;
	AEGfxTexture* keyTex = nullptr;
	AEGfxTexture* ventTex = nullptr;
	AEGfxTexture* cobbleWallTex = nullptr;

	AEMtx33 circleTransforms[3] = { 0 };
	AEMtx33 visionConeTransforms[3] = { 0 };

	s8 Font = 0;

	///////////////////////////////// Spotlight var Init ////////////////////////////////////////
	s32 mouseX, mouseY;

	f32 spotlight_radius = 200.f;
	AEVec2 spotlightXY = { 0, 0 };

	///////////////////////////////// Abilities + items var init ////////////////////////////////
	// Rachel pls make a struct/class for ur ability var
	f32 vent1_scale = 100.f;
	f32 vent1_tranx = 400.f;
	f32 vent1_trany = -75.f;
	f32 vent2_scale = 100.f;
	f32 vent2_tranx = -400.f;
	f32 vent2_trany = -75.f;
	f32 box_scale = 100.f;
	f32 box_tranx = 0.f;
	f32 box_trany = 250.f;
	//f32 screwdriver_scale = 50.f;
	f32 screwdriver_tranx = 0.f;
	f32 screwdriver_trany = 50.f;
	f32 towel_tranx = 0.f;
	f32 towel_trany = 50.f;

	//keys var
	//f32 redkey_scale = 50.f;
	f32 redkey_tranx = 100.f;
	f32 redkey_trany = 50.f;

	//f32 greenkey_scale = 50.f;
	f32 greenkey_tranx = -100.f;
	f32 greenkey_trany = 50.f;

	//f32 bluekey_scale = 50.f;
	f32 bluekey_tranx = -200.f;
	f32 bluekey_trany = 50.f;


	//Doors var
	f32 redDoor_scale = 100.f;
	f32 redDoor_tranx = 800.f - redDoor_scale / 2.f;
	f32 redDoor_trany = 175.f;

	//greendoor
	f32 greenDoor_scale = 100.f;
	f32 greenDoor_tranx = 800.f - greenDoor_scale / 2.f;
	f32 greenDoor_trany = -175.f;

	//bluedoor
	f32 blueDoor_scale = 100.f;
	f32 blueDoor_tranx = 800.f - blueDoor_scale / 2.f;
	f32 blueDoor_trany = 0.f;


	f32 scale_x = 50.0f;
	f32 scale_y = 50.0f;
	f32 trans_x = -400.0f;
	f32 trans_y = -100.0f;

	AEVec2 PlayerXY = { player.position.x, player.position.y };
	AEVec2 screwdriverXY = { screwdriver_tranx, screwdriver_trany };
	AEVec2 towelXY = { towel_tranx,towel_trany };
	

	//Vents
	AEVec2 Vent1XY = { vent1_tranx, vent1_trany };
	AEVec2 Vent2XY = { vent2_tranx, vent2_trany };

	//Object to hide in
	AEVec2 BoxXY = { box_tranx, box_trany };

	//keys
	AEVec2 redKeyXY = { redkey_tranx, redkey_trany };
	AEVec2 greenKeyXY = { greenkey_tranx, greenkey_trany };
	AEVec2 blueKeyXY = { bluekey_tranx, bluekey_trany };

	//doors
	AEVec2 redDoorXY = { redDoor_tranx, redDoor_trany };
	AEVec2 greenDoorXY = { greenDoor_tranx, greenDoor_trany };
	//bluedoor
	AEVec2 blueDoorXY = { blueDoor_tranx, blueDoor_trany };


	//Items 
	bool screwdriver_state = false;
	bool box_state = false;
	bool towel_state = false;

	Door redDoor = { "Red Door", false, DOOR_RED };
	Door greenDoor = { "Green Door", false, DOOR_GREEN };
	Door blueDoor = { "Blue Door", false, DOOR_BLUE };

	////////////////////////////////////// Other Vars //////////////////////////////////////////
	bool pause_menu = false;

	float game_width = 0.f;
	float game_height = 0.f;

	////////////////////////////////////// for testing //////////////////////////////////////////
	bool testingswitch = false;
	bool testingswap = false;


	//void spriteRun(f32 x, f32 y)
	//{
	//	animation_timer += (f32)AEFrameRateControllerGetFrameTime();
	//	if (animation_timer >= animation_duration_per_frame) {
	//		// When the time is up go to the next sprite.
	//
	//		// Reset the timer.
	//		animation_timer = 0;
	//
	//		// Calculate the next sprite UV
	//		current_sprite_index = ++current_sprite_index % spritesheet_max_sprites;
	//
	//		u32 current_sprite_row = current_sprite_index / spritesheet_cols;
	//		u32 current_sprite_col = current_sprite_index % spritesheet_cols;
	//
	//		current_sprite_uv_offset_x = sprite_uv_width * current_sprite_col;
	//		current_sprite_uv_offset_y = sprite_uv_height * current_sprite_row;
	//	}
	//
	//	// TRS
	//	AEGfxTextureSet(pTex, current_sprite_uv_offset_x, current_sprite_uv_offset_y);
	//	AEMtx33 scale = { 0 };
	//	AEMtx33Scale(&scale, 200.f, 200.f);
	//	AEMtx33 translate = { 0 };
	//	AEMtx33Trans(&translate, x - 800.f, -(y - 450.f));
	//	AEMtx33 transform = { 0 };
	//	AEMtx33Concat(&transform, &translate, &scale);
	//
	//	AEGfxSetTransform(transform.m);
	//	AEGfxMeshDraw(pMesh, AE_GFX_MDM_TRIANGLES);
	//}

	/////////////////////////////////////////////////////////////////////////////////////////////
}

// pls put into utils in future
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

// pls put into utils in future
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

AEVec2 normalizeXY(AEVec2 XY)
{
	AEVec2 normXY = { 0, 0 };
	normXY.x = ((XY.x + 800.f) / (game_width / 2.0f)) - 1.0f;
	normXY.y = ((XY.y - 450.f) / (game_height / 2.0f)) - 1.0f;
	return normXY;
}




void GameInit()
{
	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	InitPlayer(&player);
	InitEnemy();
	RenderCircle();
	RenderVisionCone();

	Font = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);

	// gif mesh
	//AEGfxMeshStart();
	//AEGfxTriAdd(
	//	-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, sprite_uv_height, // bottom left
	//	0.5f, -0.5f, 0xFFFFFFFF, sprite_uv_width, sprite_uv_height, // bottom right 
	//	-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);  // top left

	//AEGfxTriAdd(
	//	0.5f, -0.5f, 0xFFFFFFFF, sprite_uv_width, sprite_uv_height, // bottom right 
	//	0.5f, 0.5f, 0xFFFFFFFF, sprite_uv_width, 0.0f,   // top right
	//	-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);  // bottom left
	//pMesh = AEGfxMeshEnd();

	//pTex = AEGfxTextureLoad("Assets/Sprites/kuru-kuru.png");


	////////////////////////////////////// Textures ////////////////////////////////////////////////

	//spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight.png");
	spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight_smaller.png");
	boxTex = AEGfxTextureLoad("Assets/Textures/box.png");
	keyTex = AEGfxTextureLoad("Assets/Textures/key_grey.png");
	ventTex = AEGfxTextureLoad("Assets/Textures/vent.png");
	cobbleWallTex = AEGfxTextureLoad("Assets/Textures/cobble_wall_tiled.png");

	////////////////////////////////////// Meshes ////////////////////////////////////////////////

	// fullscreen mesh for spotlight use
	AEGfxMeshStart();
	AEGfxTriAdd(
		-1.0f, -1.0f, 0xFFFFFFFF, 0.0f, 1.0f,  // Bottom left
		1.0f, -1.0f, 0xFFFFFFFF, 1.0f, 1.0f,   // Bottom right
		-1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);  // Top left

	AEGfxTriAdd(
		1.0f, -1.0f, 0xFFFFFFFF, 1.0f, 1.0f,   // Bottom right
		1.0f, 1.0f, 0xFFFFFFFF, 1.0f, 0.0f,    // Top right
		-1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);  // Top left
	rect_mesh = AEGfxMeshEnd();

	// abilities temp square mesh
	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	oMesh = AEGfxMeshEnd();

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
	ItemMesh = AEGfxMeshEnd();
}

void GameUpdate()
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f); // for pause menu AND spotlight

	////////////// pause menu ////////////////
	if (pause_menu) // games paused
	{
		// idk how make game paused with translucent overlay .-. so heres a normal pause menu
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEMtx33 pause_scale = { 0 };
		AEMtx33Scale(&pause_scale, (game_width * 0.5f), (game_height * 0.25f));
		AEGfxSetTransform(pause_scale.m);

		AEGfxTextureSet(cobbleWallTex, 0.0f, 0.0f);
		AEGfxSetColorToMultiply(0.4f, 0.4f, 0.4f, 1.0f); // makes texture darker n nicer
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

#ifdef _DEBUG
		// back button
		std::pair<AEVec2, AEVec2> back_button = Normalised_to_WorldCoordinate(-0.6f, 0.25f, 1.f);
		if (IsAreaHovered_TopLeft(back_button, mouseX, mouseY))
			AEGfxPrint(Font, "BACK", -0.61f, 0.26f, 1.15f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "BACK", -0.6f, 0.25f, 1.f, 1.f, 1.f, 1.f, 1.f);

		// leave button 
		std::pair<AEVec2, AEVec2> leave_button = Normalised_to_WorldCoordinate(-0.6f, 0.0f, 1.0f);
		if (IsAreaHovered_TopLeft(leave_button, mouseX, mouseY))
			AEGfxPrint(Font, "LEAVE", -0.61f, 0.01f, 1.15f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "LEAVE", -0.6f, 0.0f, 1.f, 1.f, 1.f, 1.f, 1.f);

		// edit button
		std::pair<AEVec2, AEVec2> edit_button = Normalised_to_WorldCoordinate(-0.6f, -0.25f, 1.f);
		if (IsAreaHovered_TopLeft(edit_button, mouseX, mouseY))
			AEGfxPrint(Font, "EDIT", -0.61f, -0.26f, 1.15f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "EDIT", -0.6f, -0.25f, 1.f, 1.f, 1.f, 1.f, 1.f);


		if (IsAreaClicked_TopLeft(back_button, mouseX, mouseY))
			pause_menu = !pause_menu;

		if (IsAreaClicked_TopLeft(edit_button, mouseX, mouseY))
			ChangeState(EditInit, EditUpdate, EditExit);

		if (IsAreaClicked_TopLeft(leave_button, mouseX, mouseY))
		{
			//pause_menu = !pause_menu; // this line causes pause menu text to have some weird white lines SOMETIMES
			ChangeState(MenuInit, MenuUpdate, MenuExit);
		}

#else
		// back button
		std::pair<AEVec2, AEVec2> back_button = Normalised_to_WorldCoordinate(-0.6f, 0.2f, 1.f);
		if (IsAreaHovered_TopLeft(back_button, mouseX, mouseY))
			AEGfxPrint(Font, "BACK", -0.61f, 0.21f, 1.15f, 1.f, 1.f, 1.f, 1.f);
		else
			AEGfxPrint(Font, "BACK", -0.6f, 0.2f, 1.f, 1.f, 1.f, 1.f, 1.f);

		if (IsAreaClicked_TopLeft(back_button, mouseX, mouseY))
			pause_menu = !pause_menu;

		// leave button 
		std::pair<AEVec2, AEVec2> leave_button = Normalised_to_WorldCoordinate(-0.6f, -0.2f, 1.f);
		if (IsAreaHovered_TopLeft(leave_button, mouseX, mouseY))
			AEGfxPrint(Font, "LEAVE", -0.61f, -0.21f, 1.15f, 1.f, 1.f, 1.f, 1.f);
		else
			AEGfxPrint(Font, "LEAVE", -0.6f, -0.2f, 1.f, 1.f, 1.f, 1.f, 1.f);

		if (IsAreaClicked_TopLeft(leave_button, mouseX, mouseY))
		{
			pause_menu = !pause_menu;
			ChangeState(MenuInit, MenuUpdate, MenuExit);
		}
#endif
		/////////////////////////////////////////////////
	}
	else
	{
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

		// constantly reupdates vec playerXY with new player pos
		PlayerXY = { player.position.x, player.position.y };

		// testing button for swapping spotlight anchor
		if (AEInputCheckTriggered(AEVK_O))
			testingswap = !testingswap;

		// for testing on off switch
		if (AEInputCheckTriggered(AEVK_P))
			testingswitch = !testingswitch;

		if (testingswap)
		{
			spotlightXY.x = player.position.x;
			spotlightXY.y = player.position.y;
		}
		else
		{
			spotlightXY.x = mouseX - 800.f;
			spotlightXY.y = -(mouseY - 450.f);
		}

		if (testingswitch)
		{
			AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f); // greyish 
			//AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

					//AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

			//vent 1 mesh
			AEMtx33 scale, translate, transform;
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, vent1_scale, vent1_scale);
			AEMtx33Trans(&translate, vent1_tranx, vent1_trany);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);
			//AEGfxSetColorToMultiply(0.0f, 0.3f, 0.3f, 1.0f);
			AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			//vent 2 mesh
			scale, translate, transform; //to store the resultant matrices
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, vent2_scale, vent2_scale);
			AEMtx33Trans(&translate, vent2_tranx, vent2_trany);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);
			//AEGfxSetColorToMultiply(0.0f, 0.3f, 0.3f, 1.0f);
			AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			//box mesh
			scale, translate, transform; //to store the resultant matrices
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, box_scale, box_scale);
			AEMtx33Trans(&translate, box_tranx, box_trany);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);
			//AEGfxSetColorToMultiply(1.f, 0.1f, 0.0f, 1.0f);
			AEGfxTextureSet(boxTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			//screwdriver mesh
			scale, translate, transform;
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, screwdriver_scale, screwdriver_scale);
			AEMtx33Trans(&translate, screwdriverXY.x, screwdriverXY.y);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);
			//AEGfxSetColorToMultiply(0.0f, 1.0f, 0.5f, 1.0f);
			AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);


			//red Key mesh
			scale, translate, transform;
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, redkey_scale, redkey_scale);
			AEMtx33Trans(&translate, redKeyXY.x, redKeyXY.y);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);

			AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color

			AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes


			//green key mesh
			scale, translate, transform;
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, greenkey_scale, greenkey_scale);
			AEMtx33Trans(&translate, greenKeyXY.x, greenKeyXY.y);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);

			AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

			AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes


			//blue key mesh
			scale, translate, transform;
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, bluekey_scale, bluekey_scale);
			AEMtx33Trans(&translate, blueKeyXY.x, blueKeyXY.y);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);

			AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

			AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes


			//red door mesh
			scale, translate, transform; //to store the resultant matrices
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, redDoor_scale, redDoor_scale);
			AEMtx33Trans(&translate, redDoor_tranx, redDoor_trany);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);

			AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color

			AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes


			//green door mesh
			scale, translate, transform; //to store the resultant matrices
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, greenDoor_scale, greenDoor_scale);
			AEMtx33Trans(&translate, greenDoor_tranx, greenDoor_trany);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);

			AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

			AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes


			//blue door mesh
			scale, translate, transform; //to store the resultant matrices
			AEMtx33Identity(&transform);
			AEMtx33Scale(&scale, blueDoor_scale, blueDoor_scale);
			AEMtx33Trans(&translate, blueDoor_tranx, blueDoor_trany);
			AEMtx33Concat(&transform, &translate, &scale);
			AEGfxSetTransform(transform.m);

			AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

			AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

			AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes


			// Abilities: Venting
			// if u press E and its touching the screwdriver, u got the key		

			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &screwdriverXY, screwdriver_scale, screwdriver_scale) && inventoryItem == nullptr)
			{
				PickUpItem(screwDriver, screwdriverXY.x, screwdriverXY.y, screwdriver_scale);
			}

			//if press E, check for the other color keys (RED)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &redKeyXY, redkey_scale, redkey_scale) && inventoryItem == nullptr)
			{
				PickUpItem(redKey, redKeyXY.x, redKeyXY.y, redkey_scale);

			}

			//if press E, check for other color keys (GREEN)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &greenKeyXY, greenkey_scale, greenkey_scale) && inventoryItem == nullptr)
			{
				PickUpItem(greenKey, greenKeyXY.x, greenKeyXY.y, greenkey_scale);

			}

			//if press E, check for other color keys (BLUE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &blueKeyXY, bluekey_scale, bluekey_scale) && inventoryItem == nullptr)
			{
				PickUpItem(blueKey, blueKeyXY.x, blueKeyXY.y, bluekey_scale);

			}

			// if you have the key and press G, you drop the key at ur feet
			if (AEInputCheckTriggered(AEVK_G))
			{
			
				DropItem(towelXY, screwdriverXY,redKeyXY,greenKeyXY,blueKeyXY,player);

			}

			//Check interaction with door (RED)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &redDoorXY, redDoor_scale, redDoor_scale) && inventoryItem != nullptr) {

				UnlockDoor(*inventoryItem, redDoor);
			}

			//Check interaction with door (GREEN)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &greenDoorXY, greenDoor_scale, greenDoor_scale) && inventoryItem != nullptr) {

				UnlockDoor(*inventoryItem, greenDoor);
			}

			//Check interaction with door (BLUE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &blueDoorXY, blueDoor_scale, blueDoor_scale) && inventoryItem != nullptr) {

				UnlockDoor(*inventoryItem, blueDoor);
			}

			//Check all doors have been unlocked, then move on to next level
			//if (redDoor.isOpen && greenDoor.isopen && blueDoor.isopen){ //code to move on to next level }


			// if you press E when u are at the vent, it will teleport u to the other vent,(vent 2)
			if (AEInputCheckTriggered(AEVK_E) && inventoryItem == &screwDriver && AETestRectToRect(&PlayerXY, player.radius, player.radius, &Vent2XY, vent2_scale, vent2_scale))
			{
				player.position.x = 400.f; // name it vent 2 next time
				player.position.y = -75.f;
			}

			//for vent 2 
			if (AEInputCheckTriggered(AEVK_E) && inventoryItem == &screwDriver && AETestRectToRect(&PlayerXY, player.radius, player.radius, &Vent1XY, vent1_scale, vent1_scale))
			{
				player.position.x = -400.f; // name it vent 1 next time
				player.position.y = -75.f;
			}

			 
			
			//new hiding system 
			if (AEInputCheckReleased(AEVK_E))
			{
				//UseVent(player, vent, ability_item, screwdriver_state); STILL A WOKE IN PROGRESS
				hiding(player, BoxXY, box_scale, box_state);
			}
			/* Notes for myself: - make all item into a enum, then make a struct for its XY,scale and anything else.
			*					 - make all pick up item into a a single function (for loop of item?)
								 - mall all unlock door into a single function
								 - remove all the hardcode and make them flexible
								 - last one: get towel sprite in and enable it to disable CCTV.
			*/
			
			//player and enemy 
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			EnemyAutoMovement();
			PlayerControl(&player);
			//DrawOtherMesh(); // to store any other mesh 
			DrawPlayerPosition(circleMesh, circleTransforms, &player);
			//DrawItemAbovePlayer();// to draw any item that needs to be ontop of player
			DrawVisionCone(DOWN, visionConeMesh, visionConeTransforms, &player);
			DrawEnemyPosition(circleMesh, circleTransforms);
		}
		else
		{
			renderSpotlight(spotlightTex, rect_mesh, spotlight_radius, spotlightXY);

			PlayerControl(&player);
			// Calculate the distance between the player and the spotlight center aka mouse for now
			f32 distance = AECalcDistCircleToCircle(&spotlightXY, spotlight_radius, &PlayerXY, player.radius);
			// only when in "spotlight" it renders
			if (distance < 0)
			{
				// everything inside
				AEGfxSetRenderMode(AE_GFX_RM_COLOR);
				DrawPlayerPosition(circleMesh, circleTransforms, &player);
				//spriteRun(sprite_center_x, sprite_center_y);
			}
		}

		//UI for inventory to display text of the current item inside inventory
		AEGfxPrint(Font, inventoryMessage.c_str(), -0.98f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);

		AEGfxPrint(Font, "<E> to pickup item / interact", -0.95f, -0.65f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<G> to drop item", -0.95f, -0.7f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<O> to swap bwt player/mouse", -0.95f, -0.75f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<P> to switch on/off light", -0.95f, -0.8f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<Esc> to pause", -0.95f, -0.9f, 0.2f, 1.f, 1.f, 1.f, 1.f);
	}

	if (AEInputCheckTriggered(AEVK_ESCAPE)) {
		pause_menu = !pause_menu;
		//ChangeState(MenuInit, MenuUpdate, MenuExit);
	}
}


void GameExit()
{
	pause_menu = false;
	AEGfxMeshFree(oMesh);
	//AEGfxMeshFree(pMesh); // used for sprite testing
	//AEGfxTextureUnload(pTex); // used for sprite testing
	AEGfxMeshFree(rect_mesh);
	AEGfxMeshFree(circleMesh);
	AEGfxMeshFree(visionConeMesh);
	AEGfxMeshFree(ItemMesh);
	AEGfxTextureUnload(spotlightTex);
	AEGfxTextureUnload(cobbleWallTex);
	AEGfxTextureUnload(boxTex);
	AEGfxTextureUnload(keyTex);
	AEGfxTextureUnload(ventTex);
	AEGfxDestroyFont(Font);
}