#include "pch.h"



int LEVELFLAG = 0;

namespace {
	///////////////////////////////// Struct/Class Init /////////////////////////////////////////
	Player old_player;
	spriteManager* sprite_manager;
	Timer* timer;
	Timer* timerOFT;
	//Player player;
	Entity_Manager* entity_manager;
	Graph* graph;
	//Entity* player;
	soundManager* sound_manager;

	//{ X-axis, Y-axis, scale , X-axis of 2nd vent, Y-axis of 2nd vent}
	Vent vents[MAX_VENTS] = {
		// Vent 1
		{ {TILE_SIZE * 0 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -7 - TILE_SIZE / 2.f - 2.f},
		  TILE_SIZE,
		  {TILE_SIZE * 2 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -7 - TILE_SIZE / 2.f - 2.f},
		  false },

		  // Vent 2
		  { {TILE_SIZE * -2 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 3 - TILE_SIZE / 2.f - 2.f},
			TILE_SIZE,
			{TILE_SIZE * 0 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 3 - TILE_SIZE / 2.f - 2.f},
			false }
	};

	//{ X-axis, Y-axis, scale,in_use}
	Ability_Item screwdriver[MAX_OBJECT] = {
		//screwdriver 1
		{ TILE_SIZE * -3 - TILE_SIZE / 2.f , TILE_SIZE * -3 - TILE_SIZE / 2.f ,TILE_SIZE, false},

		//screwdriver 2
		{ TILE_SIZE * 8 - TILE_SIZE / 2.f , TILE_SIZE * 1 - TILE_SIZE / 2.f ,TILE_SIZE, false }
	};

	Vent vents2[MAX_VENTS] = {
		// Vent 1
		{ {TILE_SIZE * -13 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -5 - TILE_SIZE / 2.f - 2.f},
		  TILE_SIZE,
		  {TILE_SIZE * -13 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -4 - TILE_SIZE / 2.f - 2.f},
		  false },

		  // Vent 2
		  { {TILE_SIZE * 6 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -1 - TILE_SIZE / 2.f - 2.f},
			TILE_SIZE,
			{TILE_SIZE * 8 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -1 - TILE_SIZE / 2.f - 2.f},
			false }
	};

	//{ X-axis, Y-axis, scale,in_use}
	Ability_Item screwdriver2[MAX_OBJECT] = {
		//screwdriver 1
		{ TILE_SIZE * -5 - TILE_SIZE / 2.f , TILE_SIZE * -1 - TILE_SIZE / 2.f ,TILE_SIZE, false},

		//screwdriver 2
		{ TILE_SIZE * 7 - TILE_SIZE / 2.f , TILE_SIZE * -5 - TILE_SIZE / 2.f ,TILE_SIZE, false }
	};


	

	// to add: Object name_here { X-axis, Y-axis, scale,in_use}
	Object chest = { TILE_SIZE * 13.f - TILE_SIZE/2.f - 1.5f ,TILE_SIZE * 4.f + TILE_SIZE/2.f - 1.5f ,TILE_SIZE, false};
	Object box = { TILE_SIZE * -6.f - TILE_SIZE / 2.f -1.5f ,TILE_SIZE * -3.f + TILE_SIZE/2.f -1.5f,TILE_SIZE, false };


	///////////////////////////////// Mesh + Texture + Matrix + Fonts Init //////////////////////////////
	AEGfxVertexList* rect_mesh = nullptr;
	AEGfxVertexList* oMesh = nullptr;
	AEGfxVertexList* ItemMesh = nullptr;
	AEGfxVertexList* circleMesh = 0;
	AEGfxVertexList* visionConeMesh = 0;

	AEGfxTexture* spotlightTex = nullptr;
	extern AEGfxTexture* ochestTex = nullptr;
	extern AEGfxTexture* cchestTex = nullptr;
	extern AEGfxTexture* boxTex = nullptr;
	AEGfxTexture* keyTex = nullptr;
	AEGfxTexture* cobbleWallTex = nullptr;

	AEMtx33 circleTransforms[5] = { 0 };
	AEMtx33 visionConeTransforms[5] = { 0 };

	s8 Font = 0;

	///////////////////////////////// Spotlight var Init ////////////////////////////////////////
	s32 mouseX, mouseY;

	f32 spotlight_radius = 0.f;
	AEVec2 spotlightXY = { 0, 0 };

	///////////////////////////////// Abilities + items var init ////////////////////////////////
	f32 scale_x = 50.0f;
	f32 scale_y = 50.0f;
	f32 trans_x = -400.0f;
	f32 trans_y = -100.0f;

	//XY coords
	//AEVec2 PlayerXY = {player->pos.x, player->pos.y};
	AEVec2 screwdriverXY = { screwdriver.position.x, screwdriver.position.y };
	AEVec2 towelXY = { 0.f,0.f };
	AEVec2 Vent1XY = { vent_pair1.position1.x, vent_pair1.position1.y };
	AEVec2 Vent2XY = { vent_pair1.position2.x, vent_pair1.position2.y };
	AEVec2 BoxXY = { box1.position.x, box1.position.y };

	//Items 
	bool screwdriver_state = false;
	bool box_state = false;
	bool towel_state = false;


	////////////////////////////////////// Other Vars //////////////////////////////////////////
	bool pause_menu = false;

	float game_width = 0.f;
	float game_height = 0.f;
	float musicVol, gameVol;

	f64 dt = 0.f;

	f32 doorDetectionArea = 15.0f;

	////////////////////////////////////// for testing //////////////////////////////////////////
	bool disable_spotlight = false;
	bool areYouSure = false;
	bool lose2touch = false;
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

//AEVec2 normalizeXY(AEVec2 XY)
//{
//	AEVec2 normXY = { 0, 0 };
//	normXY.x = ((XY.x + 800.f) / (game_width / 2.0f)) - 1.0f;
//	normXY.y = ((XY.y - 450.f) / (game_height / 2.0f)) - 1.0f;
//	return normXY;
//}


void GameInit()
{
	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	graph = new Graph();
	graph->visible = false;
	graph->readFromFile();

	entity_manager = new Entity_Manager();
	entity_manager->readFromFile();

	InitPlayer(entity_manager);
	//InitEnemy(entity_manager, "");

	sound_manager = new soundManager();
	sound_manager->load("Assets/Audio/SND112595.wav", "gameBGM", 1, true);
	sound_manager->play("gameBGM", -1);

	sound_manager->readFromFile();
	gameVol = sound_manager->gameVol;
	sound_manager->setGroupVol(1, gameVol);

	RenderCircle();
	RenderVisionCone();

	sprite_manager = new spriteManager();
	sprite_manager->load("Assets/Sprites/kuru-kuru.png", "kurukuru", 1, 4, 4);
	sprite_manager->load("Assets/Sprites/player_running.png", "playerRun", 1, 6, 6);
	sprite_manager->load("Assets/Sprites/player_idle.png", "playerIdle", 1, 6, 6);
	sprite_manager->load("Assets/Sprites/warden_running.png", "enemyRun", 1, 6, 6);
	sprite_manager->load("Assets/Sprites/warden_idle.png", "enemyIdle", 1, 6, 6);

	timer = new Timer();
	timerOFT = new Timer();
	dt = AEFrameRateControllerGetFrameTime();

	////////////// MAP ///////////////////
// Load the first map
	if (currentLevel == 1)
		LoadNewMap("Assets/Maps/map1.txt");
	else if (currentLevel == 2)
		LoadNewMap("Assets/Maps/map2.txt");

	Font = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);

	lose2touch = false;

	////////////////////////////////////// Textures ////////////////////////////////////////////////
	spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight_smaller.png");
	ochestTex = AEGfxTextureLoad("Assets/Textures/open_chest.png");
	cchestTex = AEGfxTextureLoad("Assets/Textures/closed_chest.png");
	boxTex = AEGfxTextureLoad("Assets/Textures/box.png");
	keyTex = AEGfxTextureLoad("Assets/Textures/key_grey.png");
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

	//entity_manager->add_deadEntity("vent1", vent_pair1.position1.x, vent_pair1.position1.y, VENT);
	//entity_manager->add_deadEntity("vent2", vent_pair1.position2.x, vent_pair1.position2.y, VENT);
	//entity_manager->add_deadEntity("box", box1.position.x, box1.position.y, BOX);
	//entity_manager->add_deadEntity("screwdriver", screwdriverXY.x, screwdriverXY.y, MISC)
	entity_manager->add_deadEntity("redkey", redKey.pos.x, redKey.pos.y, KEY);
	entity_manager->add_deadEntity("greenkey", greenKey.pos.x, greenKey.pos.y, KEY);
	entity_manager->add_deadEntity("bluekey", blueKey.pos.x, blueKey.pos.y, KEY);
	entity_manager->add_deadEntity("reddoor", redDoor.pos.x, redDoor.pos.y, DOOR);
	entity_manager->add_deadEntity("greendoor", greenDoor.pos.x, greenDoor.pos.y, DOOR);
	entity_manager->add_deadEntity("bluedoor", blueDoor.pos.x, blueDoor.pos.y, DOOR);
	entity_manager->add_deadEntity("orangekey", orangeKey.pos.x, orangeKey.pos.y, KEY);
	entity_manager->add_deadEntity("orangedoor", orangeDoor.pos.x, orangeDoor.pos.y, DOOR);
	entity_manager->add_deadEntity("yellowkey", yellowKey.pos.x, yellowKey.pos.y, KEY);
	entity_manager->add_deadEntity("yellowdoor", yellowDoor.pos.x, yellowDoor.pos.y, DOOR);

}

void GameUpdate()
{
	AEInputShowCursor(0);
	AEInputGetCursorPosition(&mouseX, &mouseY);

	if (areYouSure)
	{
		AEInputShowCursor(1);
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEMtx33 rect_scale = { 0 };
		AEMtx33Scale(&rect_scale, (game_width * 0.5f), (game_height * 0.30f));
		AEGfxSetTransform(rect_scale.m);

		AEGfxTextureSet(cobbleWallTex, 0.0f, 0.0f);
		AEGfxSetColorToMultiply(0.4f, 0.4f, 0.4f, 1.0f); // makes texture darker n nicer
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEMtx33 border_scale = { 0 };
		AEMtx33Scale(&border_scale, (game_width * 0.25f), (game_height * 0.15f));
		AEGfxSetTransform(border_scale.m);

		AEGfxSetColorToMultiply(0.9f, 0.9f, 0.0f, 1.0f); // yellow
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		AEMtx33 inner_scale = { 0 };
		AEMtx33Scale(&inner_scale, (game_width * 0.22f), (game_height * 0.12f));
		AEGfxSetTransform(inner_scale.m);

		AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 1.0f); // blackr
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
		AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

		AEGfxPrint(Font, "ARE YOU SURE?", -0.18f, 0.1f, 0.5f, 1.f, 1.f, 1.f, 1.f);

		// Yes button
		std::pair<AEVec2, AEVec2> yes_button = Normalised_to_WorldCoordinate(-0.35f, -0.15f, 0.4f);
		if (IsAreaHovered_TopLeft(yes_button, mouseX, mouseY))
			AEGfxPrint(Font, "YES", -0.36f, -0.16f, 0.5f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "YES", -0.35f, -0.15f, 0.4f, 1.f, 1.f, 1.f, 1.f);

		if (IsAreaClicked_TopLeft(yes_button, mouseX, mouseY))
		{
			areYouSure = false;
			currentLevel = 1;
			ChangeState(MenuInit, MenuUpdate, MenuExit);
		}

		// No button
		std::pair<AEVec2, AEVec2> no_button = Normalised_to_WorldCoordinate(0.35f, -0.15f, 0.4f);
		if (IsAreaHovered_TopLeft(no_button, mouseX, mouseY))
			AEGfxPrint(Font, "NO", 0.36f, -0.16f, 0.5f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "NO", 0.35f, -0.15f, 0.4f, 1.f, 1.f, 1.f, 1.f);

		if (IsAreaClicked_TopLeft(no_button, mouseX, mouseY))
		{
			areYouSure = false;
		}

	}
	else
	{
		if (currentLevel != 1)
			timer->printTimer(Font);
		timer->update(dt);

		AEVec2 PlayerXY = { player->pos.x, player->pos.y };

		spotlightXY.x = player->pos.x;
		spotlightXY.y = player->pos.y;


		////////////// pause menu ////////////////
		if (pause_menu) // games paused
		{
			AEInputShowCursor(1);
			AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
			AEMtx33 pause_scale = { 0 };
			AEMtx33Scale(&pause_scale, (game_width * 0.5f), (game_height * 0.30f));
			AEGfxSetTransform(pause_scale.m);

			AEGfxTextureSet(cobbleWallTex, 0.0f, 0.0f);
			AEGfxSetColorToMultiply(0.4f, 0.4f, 0.4f, 1.0f); // makes texture darker n nicer
			AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
			AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

#ifdef _DEBUG
			// back button
			std::pair<AEVec2, AEVec2> resume_button = Normalised_to_WorldCoordinate(-0.8f, 0.35f, 0.7f);
			if (IsAreaHovered_TopLeft(resume_button, mouseX, mouseY))
				AEGfxPrint(Font, "Resume Game", -0.81f, 0.36f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Resume Game", -0.8f, 0.35f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// restart button 
			std::pair<AEVec2, AEVec2> restart_button = Normalised_to_WorldCoordinate(-0.8f, 0.10f, 0.7f);
			if (IsAreaHovered_TopLeft(restart_button, mouseX, mouseY))
				AEGfxPrint(Font, "Restart Game", -0.81f, 0.11f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Restart Game", -0.8f, 0.10f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// tutorial button 
			std::pair<AEVec2, AEVec2> tutorial_button = Normalised_to_WorldCoordinate(-0.8f, -0.15f, 0.7f);
			if (IsAreaHovered_TopLeft(tutorial_button, mouseX, mouseY))
				AEGfxPrint(Font, "How To Play", -0.8f, -0.14f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "How To Play", -0.8f, -0.15f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// edit button
			std::pair<AEVec2, AEVec2> edit_button = Normalised_to_WorldCoordinate(0.3f, 0.35f, 0.7f);
			if (IsAreaHovered_TopLeft(edit_button, mouseX, mouseY))
				AEGfxPrint(Font, "Enter Edit Mode", 0.31f, 0.36f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Enter Edit Mode", 0.3f, 0.35f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// exit button 
			std::pair<AEVec2, AEVec2> exit_button = Normalised_to_WorldCoordinate(-0.8f, -0.40f, 0.7f);
			if (IsAreaHovered_TopLeft(exit_button, mouseX, mouseY))
				AEGfxPrint(Font, "Exit to Main Menu", -0.8f, -0.39f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Exit to Main Menu", -0.8f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);


			if (IsAreaClicked_TopLeft(resume_button, mouseX, mouseY))
				pause_menu = !pause_menu;

			if (IsAreaClicked_TopLeft(restart_button, mouseX, mouseY))
			{
				pause_menu = !pause_menu;

				LoadNewMap("Assets/Maps/map1.txt");
				currentLevel = 1;
				graph->readFromFile();
				entity_manager->readFromFile();

				RestartState(GameInit, GameUpdate, GameExit);
			}

			//if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
				// todo - add how to play  prob a gif?

			if (IsAreaClicked_TopLeft(exit_button, mouseX, mouseY))
			{
				areYouSure = true;
			}

			if (IsAreaClicked_TopLeft(edit_button, mouseX, mouseY))
				ChangeState(EditInit, EditUpdate, EditExit);

#else

			// back button
			std::pair<AEVec2, AEVec2> resume_button = Normalised_to_WorldCoordinate(-0.8f, 0.35f, 0.7f);
			if (IsAreaHovered_TopLeft(resume_button, mouseX, mouseY))
				AEGfxPrint(Font, "Resume Game", -0.81f, 0.36f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Resume Game", -0.8f, 0.35f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// restart button 
			std::pair<AEVec2, AEVec2> restart_button = Normalised_to_WorldCoordinate(-0.8f, 0.10f, 0.7f);
			if (IsAreaHovered_TopLeft(restart_button, mouseX, mouseY))
				AEGfxPrint(Font, "Restart Game", -0.81f, 0.11f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Restart Game", -0.8f, 0.10f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// tutorial button 
			std::pair<AEVec2, AEVec2> tutorial_button = Normalised_to_WorldCoordinate(-0.8f, -0.15f, 0.7f);
			if (IsAreaHovered_TopLeft(tutorial_button, mouseX, mouseY))
				AEGfxPrint(Font, "How To Play", -0.8f, -0.14f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "How To Play", -0.8f, -0.15f, 0.7f, 1.f, 1.f, 1.f, 1.f);

			// exit button 
			std::pair<AEVec2, AEVec2> exit_button = Normalised_to_WorldCoordinate(-0.8f, -0.40f, 0.7f);
			if (IsAreaHovered_TopLeft(exit_button, mouseX, mouseY))
				AEGfxPrint(Font, "Exit to Main Menu", -0.8f, -0.39f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "Exit to Main Menu", -0.8f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);


			if (IsAreaClicked_TopLeft(resume_button, mouseX, mouseY))
				pause_menu = !pause_menu;

			if (IsAreaClicked_TopLeft(restart_button, mouseX, mouseY))
			{
				pause_menu = !pause_menu;

				LoadNewMap("Assets/Maps/map1.txt");
				currentLevel = 1;
				graph->readFromFile();
				entity_manager->readFromFile();

				RestartState(GameInit, GameUpdate, GameExit);
			}

			//if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
				// todo - add how to play  prob a gif?

			if (IsAreaClicked_TopLeft(exit_button, mouseX, mouseY))
				ChangeState(MenuInit, MenuUpdate, MenuExit);

#endif
			/////////////////////////////////////////////////
		}
		else
		{   ////////////////// Game Loop //////////////////	

			  //// lose condition 1 //// <-- out of time
			if (timer->time_elapsed > 600) // 10mins
			{
				drawMessageBox("YOU RAN OUT OF TIME!", -0.28f, 0.01f, cobbleWallTex, rect_mesh, timerOFT, dt, Font);
			}  ////                  ////
			else if (lose2touch)//// lose condition 2 //// <-- enemy touch player
			{
				drawMessageBox("YOU GOT CAUGHT! GAME OVER!", -0.35f, 0.01f, cobbleWallTex, rect_mesh, timerOFT, dt, Font);
			}  ////                  ////
			else
			{
				timer->printTimer(Font);
				timer->update(dt);
				PlayerXY = { player->pos.x, player->pos.y };


				///////////////////////// MAP RENDER ////////////////////////////
				RenderMap(spotlightXY, spotlight_radius);  // render the full map
				graph->handle_all_client();


				if (disable_spotlight)
				{
					spotlight_radius = -1.f;
					for (Entity* e : entity_manager->entities)
						e->exposed = true;

					for (deadEntity* e : entity_manager->dead_entities)
						e->exposed = true;
				}
				else
				{
					spotlight_radius = 150.f;
					for (Entity* e : entity_manager->entities)
					{
						if (Calc_Dist_P2P(e->pos.x, e->pos.y, spotlightXY.x, spotlightXY.y) <= (spotlight_radius * spotlight_radius))
							e->exposed = true;
						else
							e->exposed = false;
					}

					for (deadEntity* e : entity_manager->dead_entities)
					{
						if (Calc_Dist_P2P(e->pos.x, e->pos.y, spotlightXY.x, spotlightXY.y) <= (spotlight_radius * spotlight_radius))
							e->exposed = true;
						else
							e->exposed = false;
					}
				}
#ifdef _DEBUG
				if (AEInputCheckTriggered(AEVK_O)) // to hide UI
				{
					disable_spotlight = !disable_spotlight;
				}
#endif

				if (player->exposed)  // player
					sprite_manager->handlePlayer(dt);

				for (Entity* guard : entity_manager->entities)
				{
					if (!guard->isPlayer && guard->exposed)
					{
						if (!guard->isCCTV && IsPlayerInVisionCone(guard->pos, GetRotationAngle(guard->visionDirection), 120.f))
						{
							graph->Chaser2Runner_client(guard, player, static_cast<f32>(dt));
							sprite_manager->handleEnemy(guard, dt);  // this draws the enemy instead
							DrawStaticVisionCone(visionConeMesh, visionConeTransforms, guard);
							if (AETestCircleToCircle(&player->pos, player->radius, &guard->pos, guard->radius))
								lose2touch = true;
						}
						else
						{
							if (!guard->isCCTV) {
								GuardMovement(guard);
								sprite_manager->handleEnemy(guard, dt);  // this draws the enemy instead
								//sprite_manager->afkEnemy(guard, dt);
								DrawStaticVisionCone(visionConeMesh, visionConeTransforms, guard);
							}
							else {
								DrawRotatingVisionCone(visionConeMesh, visionConeTransforms, guard);
							}
							//sprite_manager->moveBwtNodes(guard, player, graph, 2, Font, static_cast<f32>(dt));
							//sprite_manager->handleEnemy(guard, dt);  // this draws the enemy instead
							//sprite_manager->afkEnemy(guard, dt); // this draws the enemy also but afk 
						}
					}
				}

				AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

				//for (deadEntity* e : entity_manager->dead_entities)
				//{
				//	if (e->exposed)
				//	{
				//		switch (e->type)
				//		{
				//		case VENT:
				//		{
				//			if (e->strID == "vent1")
				//			{
									
								if (currentLevel == 1)
								{
									//vent 1 mesh
									AEMtx33 scale, translate, transform;

									for (int i = 0; i < MAX_VENTS; i++)
									{
										AEMtx33Identity(&transform);
										AEMtx33Scale(&scale, vents[i].scale, vents[i].scale);
										AEMtx33Trans(&translate, vents[i].position1.x, vents[i].position1.y);

										AEMtx33Concat(&transform, &translate, &scale);
										AEGfxSetTransform(transform.m);

										if (vents[i].in_use == false)
										{
											AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color
										}

										else if (vents[i].in_use == true)
										{
											AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color
										}

										AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
										AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
										AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
									}

									//cheese
					//			}
					//			else if (e->strID == "vent2")
					//			{
									//vent 2 mesh
									scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									for (int i = 0; i < MAX_VENTS; i++)
									{
										scale, translate, transform; //to store the resultant matrices
										AEMtx33Identity(&transform);
										AEMtx33Scale(&scale, vents[i].scale, vents[i].scale);
										AEMtx33Trans(&translate, vents[i].position2.x, vents[i].position2.y);
										AEMtx33Concat(&transform, &translate, &scale);
										AEGfxSetTransform(transform.m);

										if (vents[i].in_use == false)
										{
											AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color
										}

										else if (vents[i].in_use == true)
										{
											AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color
										}


										AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
										AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
										AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
									}



									if (chest.in_use == false)
									{
										scale, translate, transform; //to store the resultant matrices
										AEMtx33Identity(&transform);
										AEMtx33Scale(&scale, chest.scale, chest.scale);
										AEMtx33Trans(&translate, chest.position.x, chest.position.y);
										AEMtx33Concat(&transform, &translate, &scale);
										AEGfxSetTransform(transform.m);
										//AEGfxSetColorToMultiply(1.f, 0.1f, 0.0f, 1.0f);
										AEGfxTextureSet(ochestTex, 0.0f, 0.0f); // setting texture
										AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
									}

									else if (chest.in_use == true)
									{
										scale, translate, transform; //to store the resultant matrices
										AEMtx33Identity(&transform);
										AEMtx33Scale(&scale, chest.scale, chest.scale);
										AEMtx33Trans(&translate, chest.position.x, chest.position.y);
										AEMtx33Concat(&transform, &translate, &scale);
										AEGfxSetTransform(transform.m);
										//AEGfxSetColorToMultiply(1.f, 0.1f, 0.0f, 1.0f);
										AEGfxTextureSet(cchestTex, 0.0f, 0.0f); // setting texture
										AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
									}
									//			}
									//			break;
									//		}
									//		case BOX:
									//		{

													//box mesh
									scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, box.scale, box.scale);
									AEMtx33Trans(&translate, box.position.x, box.position.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);
									//AEGfxSetColorToMultiply(1.f, 0.1f, 0.0f, 1.0f);
									AEGfxTextureSet(boxTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);



									//			break;
									//		}
									//		case MISC:
									//		{
									//			if (e->strID == "screwdriver")
									//			{
									for (int i = 0; i < MAX_OBJECT; i++)
									{

										//screwdriver mesh
										scale, translate, transform;
										AEMtx33Identity(&transform);
										AEMtx33Scale(&scale, screwdriver[i].scale, screwdriver[i].scale);
										AEMtx33Trans(&translate, screwdriver[i].position.x, screwdriver[i].position.y);
										AEMtx33Concat(&transform, &translate, &scale);
										AEGfxSetTransform(transform.m);
										//AEGfxSetColorToMultiply(0.0f, 1.0f, 0.5f, 1.0f);
										AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
										AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
									}
								}

								if (currentLevel == 2)
								{
									for (int i = 0; i < MAX_OBJECT; i++)
									{
										AEMtx33 scale, translate, transform;

										for (int i = 0; i < MAX_VENTS; i++)
										{
											AEMtx33Identity(&transform);
											AEMtx33Scale(&scale, vents2[i].scale, vents2[i].scale);
											AEMtx33Trans(&translate, vents2[i].position1.x, vents2[i].position1.y);

											AEMtx33Concat(&transform, &translate, &scale);
											AEGfxSetTransform(transform.m);

											if (vents2[i].in_use == false)
											{
												AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color
											}

											else if (vents2[i].in_use == true)
											{
												AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color
											}

											AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
											AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
											AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
										}

										scale, translate, transform; //to store the resultant matrices
										AEMtx33Identity(&transform);
										for (int i = 0; i < MAX_VENTS; i++)
										{
											scale, translate, transform; //to store the resultant matrices
											AEMtx33Identity(&transform);
											AEMtx33Scale(&scale, vents2[i].scale, vents2[i].scale);
											AEMtx33Trans(&translate, vents2[i].position2.x, vents2[i].position2.y);
											AEMtx33Concat(&transform, &translate, &scale);
											AEGfxSetTransform(transform.m);

											if (vents2[i].in_use == false)
											{
												AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color
											}

											else if (vents2[i].in_use == true)
											{
												AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color
											}


											AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
											AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
											AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
										}

										//screwdriver mesh
										scale, translate, transform;
										AEMtx33Identity(&transform);
										AEMtx33Scale(&scale, screwdriver2[i].scale, screwdriver2[i].scale);
										AEMtx33Trans(&translate, screwdriver2[i].position.x, screwdriver2[i].position.y);
										AEMtx33Concat(&transform, &translate, &scale);
										AEGfxSetTransform(transform.m);
										//AEGfxSetColorToMultiply(0.0f, 1.0f, 0.5f, 1.0f);
										AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
										AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
									}
								}
				//			}
				//			break;
				//		}
				//		case KEY:
				//		{
				//			if (e->strID == "redkey")
				//			{
				//				//red Key mesh
				//				AEMtx33 scale, translate, transform;
				//				AEMtx33Identity(&transform);
				//				AEMtx33Scale(&scale, redKey.scale, redKey.scale);
				//				AEMtx33Trans(&translate, redKey.pos.x, redKey.pos.y);
				//				AEMtx33Concat(&transform, &translate, &scale);
				//				AEGfxSetTransform(transform.m);

				//				AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color

				//				AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
				//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

				//				AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
				//			}
				//			else if (e->strID == "greenkey")
				//			{
				//				//green key mesh
				//				AEMtx33 scale, translate, transform;
				//				AEMtx33Identity(&transform);
				//				AEMtx33Scale(&scale, greenKey.scale, greenKey.scale);
				//				AEMtx33Trans(&translate, greenKey.pos.x, greenKey.pos.y);
				//				AEMtx33Concat(&transform, &translate, &scale);
				//				AEGfxSetTransform(transform.m);

				//				AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

				//				AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
				//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

				//				AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
				//			}
				//			else if (e->strID == "bluekey")
				//			{
				//				//blue key mesh
				//				AEMtx33 scale, translate, transform;
				//				AEMtx33Identity(&transform);
				//				AEMtx33Scale(&scale, blueKey.scale, blueKey.scale);
				//				AEMtx33Trans(&translate, blueKey.pos.x, blueKey.pos.y);
				//				AEMtx33Concat(&transform, &translate, &scale);
				//				AEGfxSetTransform(transform.m);

				//				AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

				//				AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
				//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

				//				AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
				//			}
				//			break;
				//		}
				//		case DOOR:
				//		{
				//			if (e->strID == "reddoor")
				//			{
				//				//red door mesh
				//				AEMtx33 scale, translate, transform; //to store the resultant matrices
				//				AEMtx33Identity(&transform);
				//				AEMtx33Scale(&scale, redDoor.scale, redDoor.scale);
				//				AEMtx33Trans(&translate, redDoor.pos.x, redDoor.pos.y);
				//				AEMtx33Concat(&transform, &translate, &scale);
				//				AEGfxSetTransform(transform.m);

				//				AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color

				//				AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
				//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

				//				AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
				//			}
				//			else if (e->strID == "greendoor")
				//			{
				//				//green door mesh
				//				AEMtx33 scale, translate, transform; //to store the resultant matrices
				//				AEMtx33Identity(&transform);
				//				AEMtx33Scale(&scale, greenDoor.scale, greenDoor.scale);
				//				AEMtx33Trans(&translate, greenDoor.pos.x, greenDoor.pos.y);
				//				AEMtx33Concat(&transform, &translate, &scale);
				//				AEGfxSetTransform(transform.m);

				//				AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

				//				AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
				//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

				//				AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
				//			}
				//			else if (e->strID == "bluedoor")
				//			{
				//				//blue door mesh
				//				AEMtx33 scale, translate, transform; //to store the resultant matrices
				//				AEMtx33Identity(&transform);
				//				AEMtx33Scale(&scale, blueDoor.scale, blueDoor.scale);
				//				AEMtx33Trans(&translate, blueDoor.pos.x, blueDoor.pos.y);
				//				AEMtx33Concat(&transform, &translate, &scale);
				//				AEGfxSetTransform(transform.m);

				//				AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

				//				AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
				//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

				//				AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
				//			}
				//			break;
				//		}
				//		}
				//	}
				//}


			// Abilities: Venting
			//if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player.radius, player.radius, &screwdriverXY, screwdriver_scale, screwdriver_scale) && inventoryItem == nullptr)
			// if u press E and its touching the screwdriver, u got the key
				for (int i = 0; i < MAX_OBJECT; ++i)
				{
					if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &screwdriver[i].position, screwdriver_scale, screwdriver_scale) && inventoryItem == nullptr)
					{
						PickUpItem(screwDriver, screwdriver[i].position.x, screwdriver[i].position.y, screwdriver[i].scale);
						screwdriver[i].in_use = true;
					}

					if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &screwdriver2[i].position, screwdriver_scale, screwdriver_scale) && inventoryItem == nullptr)
					{
						PickUpItem(screwDriver, screwdriver2[i].position.x, screwdriver2[i].position.y, screwdriver2[i].scale);
						screwdriver2[i].in_use = true;
					}

				for (deadEntity* e : entity_manager->dead_entities)
				{
					if (e->exposed)
					{
						switch (e->type)
						{
							//		case VENT:
							//		{
							//			if (e->strID == "vent1")
							//			{
							//				//vent 1 mesh
							//				AEMtx33 scale, translate, transform;
							//				AEMtx33Identity(&transform);
							//				AEMtx33Scale(&scale, vent_pair1.scale, vent_pair1.scale);
							//				AEMtx33Trans(&translate, vent_pair1.position1.x, vent_pair1.position1.y);
							//				AEMtx33Concat(&transform, &translate, &scale);
							//				AEGfxSetTransform(transform.m);
							//				//AEGfxSetColorToMultiply(0.0f, 0.3f, 0.3f, 1.0f);
							//				AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
							//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
							//			}
							//			else if (e->strID == "vent2")
							//			{
							//				//vent 2 mesh
							//				AEMtx33 scale, translate, transform; //to store the resultant matrices
							//				AEMtx33Identity(&transform);
							//				AEMtx33Scale(&scale, vent_pair1.scale, vent_pair1.scale);
							//				AEMtx33Trans(&translate, vent_pair1.position2.x, vent_pair1.position2.y);
							//				AEMtx33Concat(&transform, &translate, &scale);
							//				AEGfxSetTransform(transform.m);
							//				//AEGfxSetColorToMultiply(0.0f, 0.3f, 0.3f, 1.0f);
							//				AEGfxTextureSet(ventTex, 0.0f, 0.0f); // setting texture
							//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
							//			}
							//			break;
							//		}
							//		case BOX:
							//		{
							//			//box mesh
							//			AEMtx33 scale, translate, transform; //to store the resultant matrices
							//			AEMtx33Identity(&transform);
							//			AEMtx33Scale(&scale, box1.scale, box1.scale);
							//			AEMtx33Trans(&translate, box1.position.x, box1.position.y);
							//			AEMtx33Concat(&transform, &translate, &scale);
							//			AEGfxSetTransform(transform.m);
							//			//AEGfxSetColorToMultiply(1.f, 0.1f, 0.0f, 1.0f);
							//			AEGfxTextureSet(boxTex, 0.0f, 0.0f); // setting texture
							//			AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
							//			break;
							//		}
							//		case MISC:
							//		{
							//			if (e->strID == "screwdriver")
							//			{
							//				//screwdriver mesh
							//				AEMtx33 scale, translate, transform;
							//				AEMtx33Identity(&transform);
							//				AEMtx33Scale(&scale, screwdriver_scale, screwdriver_scale);
							//				AEMtx33Trans(&translate, screwdriverXY.x, screwdriverXY.y);
							//				AEMtx33Concat(&transform, &translate, &scale);
							//				AEGfxSetTransform(transform.m);
							//				//AEGfxSetColorToMultiply(0.0f, 1.0f, 0.5f, 1.0f);
							//				AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
							//				AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);
							//			}
							//			break;
							//		}
						case KEY:
						{
							if (e->strID == "redkey" && currentLevel == 1)
							{
								//red Key mesh
								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, redKey.scale, redKey.scale);
								AEMtx33Trans(&translate, redKey.pos.x, redKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color (can remove color later if want)

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}
							else if (e->strID == "greenkey" && currentLevel == 1)
							{
								//green key mesh

								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, greenKey.scale, greenKey.scale);
								AEMtx33Trans(&translate, greenKey.pos.x, greenKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}
							else if (e->strID == "bluekey" && currentLevel == 2)
							{
								//blue key mesh
								//blueKey.pos.x = -175.f;
								//blueKey.pos.y = 122.f;
								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, blueKey.scale, blueKey.scale);
								AEMtx33Trans(&translate, blueKey.pos.x, blueKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}

							else if (e->strID == "orangekey" && currentLevel == 2)
							{
								//orange key mesh
								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, orangeKey.scale, orangeKey.scale);
								AEMtx33Trans(&translate, orangeKey.pos.x, orangeKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.5f, 0.6f, 0.0f, 1.0f); //orange tint color

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}

							else if (e->strID == "yellowkey" && currentLevel == 2)
							{
								//yellow key mesh
								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, yellowKey.scale, yellowKey.scale);
								AEMtx33Trans(&translate, yellowKey.pos.x, yellowKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.5f, 1.0f, 0.0f, 1.0f); //orange tint color

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}
							break;
						}
						case DOOR:
						{
							if (e->strID == "reddoor" && currentLevel == 1)
							{
								//red door mesh
								if (redDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, redDoor.scale, redDoor.scale);
									AEMtx33Trans(&translate, redDoor.pos.x, redDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									//AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color
									AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

								if (redDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, redDoor.scale, redDoor.scale);
									AEMtx33Trans(&translate, redDoor.pos.x, redDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color

									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}
							else if (e->strID == "greendoor" && currentLevel == 1)
							{
								//green door mesh
								if (greenDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, greenDoor.scale, greenDoor.scale);
									AEMtx33Trans(&translate, greenDoor.pos.x, greenDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									AEGfxSetColorToMultiply(0.5f, 1.0f, 0.5f, 1.0f); //greenish tint color

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

								if (greenDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, greenDoor.scale, greenDoor.scale);
									AEMtx33Trans(&translate, greenDoor.pos.x, greenDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									AEGfxSetColorToMultiply(1.0f, 0.5f, 0.5f, 1.0f); //reddish tint color

									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}

							else if (e->strID == "bluedoor" && currentLevel == 2)
							{
								//blue door mesh
								if (blueDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, blueDoor.scale, blueDoor.scale);
									AEMtx33Trans(&translate, blueDoor.pos.x, blueDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes

								}

								if (blueDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, blueDoor.scale, blueDoor.scale);
									AEMtx33Trans(&translate, blueDoor.pos.x, blueDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}


							else if (e->strID == "orangedoor" && currentLevel == 2)
							{
								//orange door mesh
								if (orangeDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, orangeDoor.scale, orangeDoor.scale);
									AEMtx33Trans(&translate, orangeDoor.pos.x, orangeDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									//AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color
									AEGfxSetColorToMultiply(0.5f, 0.6f, 0.0f, 1.0f); //orange tint color

									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}
								if (orangeDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, orangeDoor.scale, orangeDoor.scale);
									AEMtx33Trans(&translate, orangeDoor.pos.x, orangeDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									//AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color
									AEGfxSetColorToMultiply(0.5f, 0.6f, 0.0f, 1.0f); //orange tint color

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}


							else if (e->strID == "yellowdoor" && currentLevel == 2)
							{
								//yellow door mesh
								if (yellowDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, yellowDoor.scale, yellowDoor.scale);
									AEMtx33Trans(&translate, yellowDoor.pos.x, yellowDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									//AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color
									AEGfxSetColorToMultiply(0.5f, 0.6f, 0.0f, 1.0f); //orange tint color

									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}
								if (yellowDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, yellowDoor.scale, yellowDoor.scale);
									AEMtx33Trans(&translate, yellowDoor.pos.x, yellowDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									//AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f); //blueish tint color
									AEGfxSetColorToMultiply(0.5f, 0.6f, 0.0f, 1.0f); //orange tint color

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}
							break;
						}
						}
					}
				}

						// Abilities: Venting
						// if u press E and its touching the screwdriver, u got the key
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &screwdriverXY, screwdriver_scale, screwdriver_scale) && inventoryItem == nullptr)
						{
							PickUpItem(screwDriver, screwdriverXY.x, screwdriverXY.y, screwdriver_scale);
						}

						//if press E, check for the other color keys (RED)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &redKey.pos, redKey.scale, redKey.scale) && inventoryItem == nullptr)
						{
							PickUpItem(redKey, redKey.pos.x, redKey.pos.y, redKey.scale);

						}

						//if press E, check for other color keys (GREEN)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &greenKey.pos, greenKey.scale, greenKey.scale) && inventoryItem == nullptr)
						{
							PickUpItem(greenKey, greenKey.pos.x, greenKey.pos.y, greenKey.scale);

						}

						//if press E, check for other color keys (BLUE)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &blueKey.pos, blueKey.scale, blueKey.scale) && inventoryItem == nullptr)
						{
							PickUpItem(blueKey, blueKey.pos.x, blueKey.pos.y, blueKey.scale);

						}
						//if press E, check for other color keys (ORANGE)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &orangeKey.pos, orangeKey.scale, orangeKey.scale) && inventoryItem == nullptr)
						{
							PickUpItem(orangeKey, orangeKey.pos.x, orangeKey.pos.y, orangeKey.scale);

						}
						//if press E, check for other color keys (YELLOW)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &yellowKey.pos, yellowKey.scale, yellowKey.scale) && inventoryItem == nullptr)
						{
							PickUpItem(yellowKey, yellowKey.pos.x, yellowKey.pos.y, yellowKey.scale);

						}

						// if you have the key and press G, you drop the key at ur feet
						if (AEInputCheckTriggered(AEVK_G))
						{
							DropItem(); //towelXY, screwdriverXY, redKey.pos, greenKey.pos, blueKey.pos
							// old_player
						}

						//Check interaction with door (RED)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &redDoor.pos, redDoor.scale, redDoor.scale) && inventoryItem != nullptr) {

							UnlockDoor(*inventoryItem, redDoor);
						}

						//Check interaction with door (GREEN)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &greenDoor.pos, greenDoor.scale, greenDoor.scale) && inventoryItem != nullptr) {

							UnlockDoor(*inventoryItem, greenDoor);


						}

						//Check interaction with door (BLUE)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &blueDoor.pos, blueDoor.scale, blueDoor.scale) && inventoryItem != nullptr) {

							UnlockDoor(*inventoryItem, blueDoor);
						}


						//Check interaction with door (ORANGE)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &orangeDoor.pos, orangeDoor.scale, orangeDoor.scale) && inventoryItem != nullptr) {

							UnlockDoor(*inventoryItem, orangeDoor);
						}

						//Check interaction with door (YELLOW)
						if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &yellowDoor.pos, yellowDoor.scale, yellowDoor.scale) && inventoryItem != nullptr) {

							UnlockDoor(*inventoryItem, yellowDoor);
						}

						//new hiding system 
						if (AEInputCheckReleased(AEVK_E))
						{
							UseVent(vent_pair1, screwdriver, screwdriver_state);
							hiding(box1);
						}

						AEGfxSetRenderMode(AE_GFX_RM_COLOR);
						PlayerControl(currentMap);


						AEGfxSetRenderMode(AE_GFX_RM_COLOR);
						std::vector<std::vector<char>> mockMap = {
							{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'#', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
							{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
							{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
						};

						//UI for inventory to display text of the current item inside inventory
						AEGfxPrint(Font, inventoryMessage.c_str(), -0.98f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);
						AEGfxPrint(Font, DoorMessage.c_str(), 0.5f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);
					}
				}
				if (AEInputCheckTriggered(AEVK_ESCAPE))
				{
					pause_menu = !pause_menu;
				}

				//if press E, check for other color keys (GREEN)
				if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &greenKey.pos, greenKey.scale, greenKey.scale) && inventoryItem == nullptr)
				{
					PickUpItem(greenKey, greenKey.pos.x, greenKey.pos.y, greenKey.scale);

				}

				//if press E, check for other color keys (BLUE)
				if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &blueKey.pos, blueKey.scale, blueKey.scale) && inventoryItem == nullptr)
				{
					PickUpItem(blueKey, blueKey.pos.x, blueKey.pos.y, blueKey.scale);

				}

				//Check interaction with door (RED)
				if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &redDoor.pos, redDoor.scale, redDoor.scale) && inventoryItem != nullptr) {

					UnlockDoor(*inventoryItem, redDoor);
				}

				//Check interaction with door (GREEN)
				if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &greenDoor.pos, greenDoor.scale, greenDoor.scale) && inventoryItem != nullptr) {

					UnlockDoor(*inventoryItem, greenDoor);


				}

				//Check interaction with door (BLUE)
				if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &blueDoor.pos, blueDoor.scale, blueDoor.scale) && inventoryItem != nullptr) {

					UnlockDoor(*inventoryItem, blueDoor);
				}

				//Check all doors have been unlocked, then move on to next level (ignore)
				//if (redDoor.isOpen && greenDoor.isopen && blueDoor.isopen){ //code to move on to next level }


				if (currentLevel == 1)
				{
					//new hiding system 
					if (AEInputCheckReleased(AEVK_E))
					{
						for (int i = 0; i < MAX_VENTS; ++i)
						{
							UseVent(player, vents[i], screwdriver[i]);
						}

						hiding(player, chest);
						hiding(player, box);
					}
				}

				if (currentLevel == 2)
				{
					//new hiding system 
					if (AEInputCheckReleased(AEVK_E))
					{
						for (int i = 0; i < MAX_VENTS; ++i)
						{
							UseVent(player, vents2[i], screwdriver2[i]);
						}
					}
				}

				// if you have the key and press G, you drop the key at ur feet
				if (AEInputCheckTriggered(AEVK_G))
				{
					DropItem(); //towelXY, screwdriverXY, redKey.pos, greenKey.pos, blueKey.pos
					for (int i = 0; i < MAX_OBJECT; ++i)
					{
						drop_ability_item(player, screwdriver[i]);
						drop_ability_item(player, screwdriver2[i]);
					}

				}

				//player and enemy 
				AEGfxSetRenderMode(AE_GFX_RM_COLOR);
				//EnemyAutoMovement();
				if (chest.in_use == false && box.in_use == false)
				{
					PlayerControl(currentMap);
				}

				//DrawPlayerPosition(circleMesh, circleTransforms, &player);  // sticking sprite to player instead of drawing player

				//AEGfxSetRenderMode(AE_GFX_RM_COLOR);
				//DrawOtherMesh(); // to store any other mesh 
				//DrawPlayerPosition(circleMesh, circleTransforms, &player);
				//DrawItemAbovePlayer();// to draw any item that needs to be ontop of player
				//DrawVisionCone(DOWN, visionConeMesh, visionConeTransforms, &player);
				//DrawEnemyPosition(circleMesh, circleTransforms);

				//if (AEInputCheckTriggered(AEVK_E) && box == 0 && AETestRectToRect(&PlayerXY, player->radius, player->radius, &BoxXY, box_scale, box_scale))
				//{
				//	box = 1;
				//	player->radius = 0.0f;
				//}

				// else if (AEInputCheckTriggered(AEVK_E) && box == 1)
				// {
				// 	box = 0;
				// 	player->radius = 25.f;
				// 	player->pos.x = box_tranx;
				// 	player->pos.y = box_trany - 100.f;
				// }

				AEGfxSetRenderMode(AE_GFX_RM_COLOR);
				std::vector<std::vector<char>> mockMap = {
					{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'#', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
					{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'0', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
					{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
				};
				//UpdateGuards(entity_manager, mockMap);


				//renderSpotlight(spotlightTex, rect_mesh, spotlight_radius, spotlightXY);

				//// Calculate the distance between the player and the spotlight center aka mouse for now
				//f32 distance = AECalcDistCircleToCircle(&spotlightXY, spotlight_radius, &PlayerXY, player->radius);
				//// only when in "spotlight" it renders
				//if (distance < 0)
				//{
				//	// everything inside
				//	AEGfxSetRenderMode(AE_GFX_RM_COLOR);
				//	DrawPlayerPosition(circleMesh, circleTransforms);
				//	//spriteRun(sprite_center_x, sprite_center_y);
				//}


				//UI for inventory to display text of the current item inside inventory
				AEGfxPrint(Font, inventoryMessage.c_str(), -0.98f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);
				AEGfxPrint(Font, DoorMessage.c_str(), 0.5f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);

				//AEGfxPrint(Font, "<E> to pickup item / interact", -0.95f, -0.65f, 0.2f, 1.f, 1.f, 1.f, 1.f);
				//AEGfxPrint(Font, "<G> to drop item", -0.95f, -0.7f, 0.2f, 1.f, 1.f, 1.f, 1.f);
				//AEGfxPrint(Font, "<O> to swap bwt player/mouse", -0.95f, -0.75f, 0.2f, 1.f, 1.f, 1.f, 1.f);
				//AEGfxPrint(Font, "<P> to switch on/off light", -0.95f, -0.8f, 0.2f, 1.f, 1.f, 1.f, 1.f);
				//AEGfxPrint(Font, "<Esc> to pause", -0.95f, -0.9f, 0.2f, 1.f, 1.f, 1.f, 1.f);
			}
			if (AEInputCheckTriggered(AEVK_ESCAPE))
			{
				pause_menu = !pause_menu;
			}
		}

		AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f); // for pause menu AND spotlight
	}
}


void GameExit()
{
	pause_menu = false;

	delete sprite_manager;
	delete timer;
	delete timerOFT;

	// Unload textures and free the mesh
	UnloadTextures();
	FreeMesh();

	AEGfxTextureUnload(spotlightTex);
	AEGfxTextureUnload(cobbleWallTex);
	AEGfxTextureUnload(ochestTex);
	AEGfxTextureUnload(cchestTex);
	AEGfxTextureUnload(boxTex);
	AEGfxTextureUnload(keyTex);

	// Free additional meshes
	AEGfxMeshFree(oMesh);
	AEGfxMeshFree(rect_mesh);
	AEGfxMeshFree(circleMesh);
	AEGfxMeshFree(visionConeMesh);
	AEGfxMeshFree(ItemMesh);

	// Destroy the font
	AEGfxDestroyFont(Font);

	delete entity_manager;
	delete graph;

	AEAudioPauseGroup(*(sound_manager->getGrpbyID(1)));
	delete sound_manager;
}