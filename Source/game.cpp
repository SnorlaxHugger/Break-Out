//---------------------------------------------------------
// game.cpp
// code of the main backbone game file
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu ) [ 40% ]
// 
//	Collaborators: 
//      Kervin Ong ( kervinguancheng.ong@edu ) [ 25% ]
//      Rachael Chia ( c.weixuanrachael@digipen.edu ) [ 25% ]
//      Lee Hwee Min ( l.hweemin@digipen.edu ) [ 5% ]
//		Brian Lim ( lim.c@digipen.edu ) [ 5% ]
// 
//---------------------------------------------------------
// MIT License
// 
// Copyright © 2025 DigiPen Institute of Technology
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//---------------------------------------------------------

#include "pch.h"

int LEVELFLAG = 0;

namespace {
	///////////////////////////////// Struct/Class Init /////////////////////////////////////////
	spriteManager* sprite_manager;
	Timer* timer;
	Timer* timerOFT;
	//Player player;
	Entity_Manager* entity_manager;
	Graph* graph;
	//Entity* player;
	soundManager* sound_manager;

	///////////////////////////////// Mesh + Texture + Matrix + Fonts Init //////////////////////////////
	AEGfxVertexList* rect_mesh = nullptr;
	AEGfxVertexList* oMesh = nullptr;
	AEGfxVertexList* ItemMesh = nullptr;
	AEGfxVertexList* circleMesh = 0;
	AEGfxVertexList* visionConeMesh = 0;

	AEGfxTexture* spotlightTex = nullptr;
	AEGfxTexture* ochestTex = nullptr;
	AEGfxTexture* cchestTex = nullptr;
	AEGfxTexture* towelTex = nullptr;
	extern AEGfxTexture* boxTex = nullptr;
	AEGfxTexture* keyTex = nullptr;
	AEGfxTexture* cobbleWallTex = nullptr;
	AEGfxTexture* tutTex = nullptr;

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
	////////////////////////////////////// Other Vars //////////////////////////////////////////
	bool pause_menu = false;

	float game_width = 0.f;
	float game_height = 0.f;
	float musicVol, gameVol;

	f64 dt = 0.f;

	f32 doorDetectionArea = TILE_SIZE / 2.f;

	////////////////////////////////////// Bools //////////////////////////////////////////
	bool disable_spotlight = false;
	bool areYouSure = false;
	bool areYouSure2 = false;
	bool lose2touch = false;
	bool tutorial = false;
	extern bool isPlayerExpose = true;
	bool god = false;
}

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
	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	currentLevel = 1;

	graph = new Graph();
	graph->visible = false;
	graph->readFromFile();

	entity_manager = new Entity_Manager();
	entity_manager->readFromFile();

	InitPlayer(entity_manager);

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
	tutTex = AEGfxTextureLoad("Assets/Images/tutorial.png");

	timer = new Timer();
	timerOFT = new Timer();
	dt = AEFrameRateControllerGetFrameTime();

	////////////// MAP ///////////////////
// Load the first map
	if (currentLevel == 1)
		LoadNewMap("Assets/Maps/map1.txt");
	else if (currentLevel == 2)
		LoadNewMap("Assets/Maps/map2.txt");
	else if (currentLevel == 3)
		LoadNewMap("Assets/Maps/map3.txt");

	Font = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);

	lose2touch = false;
	hasGameEnded = false;

	////////////////////////////////////// Textures ////////////////////////////////////////////////
	spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight_smaller.png");
	ochestTex = AEGfxTextureLoad("Assets/Textures/open_chest.png");
	cchestTex = AEGfxTextureLoad("Assets/Textures/closed_chest.png");
	towelTex = AEGfxTextureLoad("Assets/Textures/Towel.png");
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
 
// Rachael item inits
	entity_manager->add_deadEntity("vent1", vents[0].position1.x, vents[0].position1.y, VENT, 0, false, vents[0].position2);
	entity_manager->add_deadEntity("vent2", vents[1].position2.x, vents[1].position2.y, VENT, 0, false, vents[1].position1);
	entity_manager->add_deadEntity("vent3", vents[2].position1.x, vents[2].position1.y, VENT, 0, false, vents[2].position2);
	entity_manager->add_deadEntity("vent4", vents[3].position1.x, vents[3].position1.y, VENT, 0, false, vents[3].position2);
	entity_manager->add_deadEntity("vent5", vents[4].position1.x, vents[4].position1.y, VENT, 0, false, vents[4].position2);
	entity_manager->add_deadEntity("vent6", vents[5].position1.x, vents[5].position1.y, VENT, 0, false, vents[5].position2);
	entity_manager->add_deadEntity("chest1", chest[0].position.x, chest[0].position.y, CHEST, 0);
	entity_manager->add_deadEntity("chest2", chest[1].position.x, chest[1].position.y, CHEST, 0);
	entity_manager->add_deadEntity("box1", box[0].position.x, box[0].position.y, BOX, 0);
	entity_manager->add_deadEntity("box2", box[1].position.x, box[1].position.y, BOX, 0);
	entity_manager->add_deadEntity("screwdriver1", screwdriver[0].position.x, screwdriver[0].position.y, MISC, 0);
	entity_manager->add_deadEntity("screwdriver2", screwdriver[1].position.x, screwdriver[1].position.y, MISC, 0);
	entity_manager->add_deadEntity("screwdriver3", screwdriver[2].position.x, screwdriver[2].position.y, MISC, 0);
	entity_manager->add_deadEntity("screwdriver4", screwdriver[3].position.x, screwdriver[3].position.y, MISC, 0);
	entity_manager->add_deadEntity("screwdriver5", screwdriver[4].position.x, screwdriver[4].position.y, MISC, 0);
	entity_manager->add_deadEntity("screwdriver6", screwdriver[5].position.x, screwdriver[5].position.y, MISC, 0);
	entity_manager->add_deadEntity("towels", towels[0].position.x, towels[0].position.y, MISC2, 0);

// Kervin item inits
	entity_manager->add_deadEntity("redkey", redKey.pos.x, redKey.pos.y, KEY, &redKey, true);
	entity_manager->add_deadEntity("greenkey", greenKey.pos.x, greenKey.pos.y, KEY, &greenKey, true);
	entity_manager->add_deadEntity("bluekey", blueKey.pos.x, blueKey.pos.y, KEY, &blueKey, true);
	entity_manager->add_deadEntity("reddoor", redDoor.pos.x, redDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("greendoor", greenDoor.pos.x, greenDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("bluedoor", blueDoor.pos.x, blueDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("orangekey", orangeKey.pos.x, orangeKey.pos.y, KEY, &orangeKey, true);
	entity_manager->add_deadEntity("orangedoor", orangeDoor.pos.x, orangeDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("yellowkey", yellowKey.pos.x, yellowKey.pos.y, KEY, &yellowKey, true);
	entity_manager->add_deadEntity("yellowdoor", yellowDoor.pos.x, yellowDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("brownkey", brownKey.pos.x, brownKey.pos.y, KEY, &brownKey, true);
	entity_manager->add_deadEntity("browndoor", brownDoor.pos.x, brownDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("whitekey", whiteKey.pos.x, whiteKey.pos.y, KEY, &whiteKey, true);
	entity_manager->add_deadEntity("whitedoor", whiteDoor.pos.x, whiteDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("purplekey", purpleKey.pos.x, purpleKey.pos.y, KEY, &purpleKey, true);
	entity_manager->add_deadEntity("purpledoor", purpleDoor.pos.x, purpleDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("cyandoor", cyanDoor.pos.x, cyanDoor.pos.y, DOOR, 0);
	entity_manager->add_deadEntity("greydoor", greyDoor.pos.x, greyDoor.pos.y, DOOR, 0);

}

void GameUpdate()
{
	AEInputShowCursor(0);
	AEInputGetCursorPosition(&mouseX, &mouseY);

////////////////////////////////////// Confirmation ////////////////////////////////////////////////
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
	else if (areYouSure2)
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
			areYouSure2 = false;
			TerminateEngine();
		}

		// No button
		std::pair<AEVec2, AEVec2> no_button = Normalised_to_WorldCoordinate(0.35f, -0.15f, 0.4f);
		if (IsAreaHovered_TopLeft(no_button, mouseX, mouseY))
			AEGfxPrint(Font, "NO", 0.36f, -0.16f, 0.5f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "NO", 0.35f, -0.15f, 0.4f, 1.f, 1.f, 1.f, 1.f);

		if (IsAreaClicked_TopLeft(no_button, mouseX, mouseY))
		{
			areYouSure2 = false;
		}

	}
	else if (hasGameEnded) {  //// Win msg trigger
		drawMessageBox("YOU WON!", -0.28f, 0.01f, cobbleWallTex, rect_mesh, timerOFT, dt, Font);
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

			if (tutorial)
			{
				// encompassing box
				AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
				AEMtx33 rect_scale = { 0 };
				AEMtx33Scale(&rect_scale, (game_width * 0.40f), (game_height * 0.35f));
				AEGfxSetTransform(rect_scale.m);
				AEGfxTextureSet(tutTex, 0.0f, 0.0f);
				AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);

				// Back button 
				std::pair<AEVec2, AEVec2> back_button = Normalised_to_WorldCoordinate(0.60f, 0.55f, 0.6f);
				if (IsAreaHovered_TopLeft(back_button, mouseX, mouseY))
					AEGfxPrint(Font, "Back", 0.61f, 0.56f, 0.7f, 0.6f, 0.f, 0.f, 1.f);
				else
					AEGfxPrint(Font, "Back", 0.60f, 0.55f, 0.6f, 1.0f, 0.f, 0.f, 1.f);


				if (AEInputCheckTriggered(AEVK_ESCAPE) || IsAreaClicked_TopLeft(back_button, mouseX, mouseY))
					tutorial = !tutorial;
			}
			else
			{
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

				// quit button 
				std::pair<AEVec2, AEVec2> quit_button = Normalised_to_WorldCoordinate(0.8f, -0.40f, 0.7f);
				if (IsAreaHovered_TopLeft(quit_button, mouseX, mouseY))
					AEGfxPrint(Font, "Quit", 0.8f, -0.39f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
				else
					AEGfxPrint(Font, "Quit", 0.8f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);


				if (IsAreaClicked_TopLeft(resume_button, mouseX, mouseY))
					pause_menu = !pause_menu;

				if (IsAreaClicked_TopLeft(restart_button, mouseX, mouseY))
				{
					pause_menu = !pause_menu;

					LoadNewMap("Assets/Maps/map1.txt");
					currentLevel = 1;
					graph->readFromFile();
					entity_manager->readFromFile();
					resetItem();
					resetAbility();

					RestartState(GameInit, GameUpdate, GameExit);
				}

				if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
					tutorial = !tutorial;

				if (IsAreaClicked_TopLeft(exit_button, mouseX, mouseY))
					areYouSure = true;

				if (IsAreaClicked_TopLeft(edit_button, mouseX, mouseY))
					ChangeState(EditInit, EditUpdate, EditExit);

				if (IsAreaClicked_TopLeft(quit_button, mouseX, mouseY))
					areYouSure2 = true; 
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

				// quit button 
				std::pair<AEVec2, AEVec2> quit_button = Normalised_to_WorldCoordinate(0.8f, -0.40f, 0.7f);
				if (IsAreaHovered_TopLeft(quit_button, mouseX, mouseY))
					AEGfxPrint(Font, "Quit", 0.8f, -0.39f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
				else
					AEGfxPrint(Font, "Quit", 0.8f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);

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

				if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
					tutorial = !tutorial;

				if (IsAreaClicked_TopLeft(exit_button, mouseX, mouseY))
					areYouSure = true;

				if (IsAreaClicked_TopLeft(quit_button, mouseX, mouseY))
					areYouSure2 = true;
			
#endif
/////////////////// End Of Pause Menu ///////////////////////
			}
		}
		else
		{   
		////////////////// Game Loop //////////////////	

						//// lose condition 1 //// <-- out of time
			if (timer->time_elapsed > 600) // 10mins
			{
				drawMessageBox("YOU RAN OUT OF TIME!", -0.28f, 0.01f, cobbleWallTex, rect_mesh, timerOFT, dt, Font);
				resetItem();
				resetAbility();
			}			////                  ////
			else if (lose2touch)	//// lose condition 2 //// <-- enemy touch player
			{
				drawMessageBox("YOU GOT CAUGHT! GAME OVER!", -0.35f, 0.01f, cobbleWallTex, rect_mesh, timerOFT, dt, Font);
				resetItem();
				resetAbility();
			}						////                  ////
			else
			{
////////////////////////////////////// Game Loop ////////////////////////////////////////////////
				PlayerXY = { player->pos.x, player->pos.y };

				RenderMap(spotlightXY, spotlight_radius);  // render the full map
				graph->handle_all_client();

				// printing and drawing of items and abilities
				for (deadEntity* e : entity_manager->dead_entities)
				{
					if (e->exposed)
					{
						switch (e->type)
						{

						case VENT:
						{
							int i = -1;
							if (currentLevel == 1)
							{
								if (e->strID == "vent1")
									i = 0;
								if (e->strID == "vent2")
									i = 1;
								if (i < 0)
								{
									break;
								}

								//vent 1 & 2 mesh
								AEMtx33 scale, translate, transform;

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

							else if (currentLevel == 2)
							{

								if (e->strID == "vent3")
									i = 2;
								if (e->strID == "vent4")
									i = 3;

								if (i < 0)
								{
									break;
								}
								//vent 3 & 4 mesh
								AEMtx33 scale, translate, transform;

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

							else if (currentLevel == 3)
							{

								if (e->strID == "vent5")
									i = 4;
								if (e->strID == "vent6")
									i = 5;

								if (i < 0)
								{
									break;
								}
								//vent 5 & 6 mesh
								AEMtx33 scale, translate, transform;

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

							break;
						}

						case CHEST:
						{
							if (currentLevel == 1 && e->strID == "chest1")
							{
								if (chest[0].in_use == false)
								{

									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, chest[0].scale, chest[0].scale);
									AEMtx33Trans(&translate, chest[0].position.x, chest[0].position.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);
									AEGfxTextureSet(ochestTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

								else if (chest[0].in_use == true)
								{

									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, chest[0].scale, chest[0].scale);
									AEMtx33Trans(&translate, chest[0].position.x, chest[0].position.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);
									AEGfxTextureSet(cchestTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}	
							}

							if (currentLevel == 3 && e->strID == "chest2")
							{
								if (chest[1].in_use == false)
								{

									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, chest[1].scale, chest[1].scale);
									AEMtx33Trans(&translate, chest[1].position.x, chest[1].position.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);
									AEGfxTextureSet(ochestTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

								else if (chest[1].in_use == true)
								{

									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, chest[1].scale, chest[1].scale);
									AEMtx33Trans(&translate, chest[1].position.x, chest[1].position.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);
									AEGfxTextureSet(cchestTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}
							}

							break;
						}

						case BOX:
						{

							if (currentLevel == 1 && e->strID == "box1")
							{

								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, box[0].scale, box[0].scale);
								AEMtx33Trans(&translate, box[0].position.x, box[0].position.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);
								AEGfxTextureSet(boxTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}

							else if (currentLevel == 3 && e->strID == "box2")
							{
								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, box[1].scale, box[1].scale);
								AEMtx33Trans(&translate, box[1].position.x, box[1].position.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);
								AEGfxTextureSet(boxTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}

							break;
						}


						case MISC:
						{
							int i = -1;
							if (currentLevel == 1)
							{
								if (e->strID == "screwdriver1" && vents[0].in_use == false)
									i = 0;
								if (e->strID == "screwdriver2" && vents[1].in_use == false)
									i = 1;
								if (i < 0)
								{
									break;
								}
								//screwdriver mesh
								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, screwdriver[i].scale, screwdriver[i].scale);
								AEMtx33Trans(&translate, screwdriver[i].position.x, screwdriver[i].position.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);
								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}

							else if (currentLevel == 2)
							{
								if (e->strID == "screwdriver3" && vents[2].in_use == false)
									i = 2;
								if (e->strID == "screwdriver4" && vents[3].in_use == false)
									i = 3;
								if (i < 0)
								{
									break;
								}
								//screwdriver mesh
								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, screwdriver[i].scale, screwdriver[i].scale);
								AEMtx33Trans(&translate, screwdriver[i].position.x, screwdriver[i].position.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);
								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes

							}

							else if (currentLevel == 3)
							{
								if (e->strID == "screwdriver5" && vents[4].in_use == false)
									i = 4;
								if (e->strID == "screwdriver6" && vents[5].in_use == false)
									i = 5;
								if (i < 0)
								{
									break;
								}
								//screwdriver mesh
								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, screwdriver[i].scale, screwdriver[i].scale);
								AEMtx33Trans(&translate, screwdriver[i].position.x, screwdriver[i].position.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);
								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes

							}

							break;
						}

						case MISC2:
						{
							if (currentLevel == 3 && e->strID == "towels" && cctv_checker == false)
							{
								//towel mesh
								AEMtx33 scale, translate, transform;
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, towels[0].scale, towels[0].scale);
								AEMtx33Trans(&translate, towels[0].position.x, towels[0].position.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);
								//AEGfxSetColorToMultiply(0.0f, 1.0f, 0.5f, 1.0f);
								AEGfxTextureSet(towelTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}
							break;
						}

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

							else if (e->strID == "brownkey" && currentLevel == 3)
							{
								//brown key mesh
								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, brownKey.scale, brownKey.scale);
								AEMtx33Trans(&translate, brownKey.pos.x, brownKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.8f, 0.5f, 0.0f, 1.0f); //brown tint color

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}
							else if (e->strID == "whitekey" && currentLevel == 3)
							{
								//white key mesh
								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, whiteKey.scale, whiteKey.scale);
								AEMtx33Trans(&translate, whiteKey.pos.x, whiteKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f);

								AEGfxTextureSet(keyTex, 0.0f, 0.0f); // setting texture
								AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

								AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
							}
							else if (e->strID == "purplekey" && currentLevel == 3)
							{
								//purple key mesh
								AEMtx33 scale, translate, transform; //to store the resultant matrices
								AEMtx33Identity(&transform);
								AEMtx33Scale(&scale, purpleKey.scale, purpleKey.scale);
								AEMtx33Trans(&translate, purpleKey.pos.x, purpleKey.pos.y);
								AEMtx33Concat(&transform, &translate, &scale);
								AEGfxSetTransform(transform.m);

								AEGfxSetColorToMultiply(0.5f, 0.0f, 0.0f, 1.0f);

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

									
									AEGfxSetColorToMultiply(0.5f, 0.6f, 0.0f, 1.0f); //orange tint color

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}

							else if (e->strID == "browndoor" && currentLevel == 3)
							{
								//brown door mesh
								if (brownDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, brownDoor.scale, brownDoor.scale);
									AEMtx33Trans(&translate, brownDoor.pos.x, brownDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.8f, 0.5f, 0.0f, 1.0f); //brown tint color


									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}
								if (brownDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, brownDoor.scale, brownDoor.scale);
									AEMtx33Trans(&translate, brownDoor.pos.x, brownDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.8f, 0.5f, 0.0f, 1.0f); //brown tint color


									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}
							else if (e->strID == "whitedoor" && currentLevel == 3)
							{
								//white door mesh
								if (whiteDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, whiteDoor.scale, whiteDoor.scale);
									AEMtx33Trans(&translate, whiteDoor.pos.x, whiteDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f);


									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}
								if (whiteDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, whiteDoor.scale, whiteDoor.scale);
									AEMtx33Trans(&translate, whiteDoor.pos.x, whiteDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.5f, 0.5f, 1.0f, 1.0f);


									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}
							else if (e->strID == "purpledoor" && currentLevel == 3)
							{
								//purple door mesh
								if (purpleDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, purpleDoor.scale, purpleDoor.scale);
									AEMtx33Trans(&translate, purpleDoor.pos.x, purpleDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.5f, 0.0f, 0.0f, 1.0);


									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}
								if (purpleDoor.isOpen == true) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, purpleDoor.scale, purpleDoor.scale);
									AEMtx33Trans(&translate, purpleDoor.pos.x, purpleDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.5f, 0.0f, 0.0f, 1.0f);

									AEGfxTextureSet(exitTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}
							else if (e->strID == "cyandoor" && currentLevel == 3)
							{
								//cyan door mesh
								if (cyanDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, cyanDoor.scale, cyanDoor.scale);
									AEMtx33Trans(&translate, cyanDoor.pos.x, cyanDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 0.5f);


									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}
							else if (e->strID == "greydoor" && currentLevel == 3)
							{
								//grey door mesh
								if (greyDoor.isOpen == false) {
									AEMtx33 scale, translate, transform; //to store the resultant matrices
									AEMtx33Identity(&transform);
									AEMtx33Scale(&scale, greyDoor.scale, greyDoor.scale);
									AEMtx33Trans(&translate, greyDoor.pos.x, greyDoor.pos.y);
									AEMtx33Concat(&transform, &translate, &scale);
									AEGfxSetTransform(transform.m);

									
									AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 0.5f);


									AEGfxTextureSet(doorTex, 0.0f, 0.0f); // setting texture
									AEGfxMeshDraw(oMesh, AE_GFX_MDM_TRIANGLES);

									AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); //reset color so wont affect other meshes
								}

							}

							break;
						}

						
						}
					}
				}

				if (disable_spotlight) // disable spotlight for debugging ( only in debug mode ln 1525 )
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

					for (int i = 0; i < MAX_ITEM; ++i)
					{
						if (screwdriver[i].in_use == true)
						{
							for (deadEntity* e : entity_manager->dead_entities)
							{
								switch (i)
								{
									case 0:
										if (e->strID == "screwdriver1")
											e->pickedup = true;
										break;
									case 1:
										if (e->strID == "screwdriver2")
											e->pickedup = true;
										break;
									case 2:
										if (e->strID == "screwdriver3")
											e->pickedup = true;
										break;
									case 3:
										if (e->strID == "screwdriver4")
											e->pickedup = true;
										break;
									case 4:
										if (e->strID == "screwdriver5")
											e->pickedup = true;
										break;
									case 5:
										if (e->strID == "screwdriver6")
											e->pickedup = true;
										break;
								}
								
							}
						}
					} 

					for (int i = 0; i < MAX_ITEM; ++i)
					{
						if (towels[i].in_use == true)
						{
							for (deadEntity* e : entity_manager->dead_entities)
							{
								switch (i)
								{
								case 0:
									if (e->strID == "towels")
										e->pickedup = true;
									break;
								}
							}
						}
					}

					for (deadEntity* e : entity_manager->dead_entities)
					{
						if (e->strID.find("key") != std::string::npos && e->item->isPickedUp)
							continue;
						
						if (e->strID.find("screwdriver") != std::string::npos && e->pickedup)
							continue;

						if (e->strID.find("towels") != std::string::npos && e->pickedup)
							continue;
						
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
				player->exposed = !(chest[0].in_use || box[0].in_use || chest[1].in_use || box[1].in_use);
				if (player->exposed )
					sprite_manager->handlePlayer(dt);

				if (AEInputCheckTriggered(AEVK_C)) // god mode
				{ 
					god = !god; 
				}

				for (Entity* guard : entity_manager->entities)
				{
					if (!guard->isPlayer && guard->exposed)
					{
						if (player->exposed && !guard->isCCTV && IsPlayerInVisionCone(guard->pos, GetRotationAngle(guard->visionDirection), 120.f))
						{
							graph->Chaser2Runner_client(guard, player, static_cast<f32>(dt));
							sprite_manager->handleEnemy(guard, dt);  // this draws the enemy instead
							DrawStaticVisionCone(visionConeMesh, visionConeTransforms, guard);
							if (AETestCircleToCircle(&player->pos, player->radius, &guard->pos, guard->radius))
							{
								//lose2touch = true; 
								if (god) lose2touch = false; 
								else if (!god) lose2touch = true; 
							}
						}
						else
						{
							if (guard->isCCTV && !guard->isDisabled) {
								DrawRotatingVisionCone(visionConeMesh, visionConeTransforms, guard);  // Draw rotating vision cone for active CCTV
							}
							else if (guard->isCCTV && guard->isDisabled) {
								DrawStaticVisionCone(visionConeMesh, visionConeTransforms, guard);  // Draw static vision cone for non-CCTV or disabled CCTV
							}
							else {
								if (!guard->isCCTV) {
									sprite_manager->handleEnemy(guard, dt);  // Draw the enemy
								}
								GuardMovement(guard);
								DrawStaticVisionCone(visionConeMesh, visionConeTransforms, guard);  // Draw static vision cone for non-CCTV or disabled CCTV
							}
						}
					}
					else if (!guard->isPlayer)
						GuardMovement(guard); // moves out of fog
				}
				AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
			}

#pragma region input_handling
			//if press E, check for the other color keys (RED)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &redKey.pos, redKey.scale, redKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(redKey, redKey.pos.x, redKey.pos.y, redKey.scale, entity_manager);
			}

			//if press E, check for other color keys (GREEN)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &greenKey.pos, greenKey.scale, greenKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(greenKey, greenKey.pos.x, greenKey.pos.y, greenKey.scale, entity_manager);

			}

			//if press E, check for other color keys (BLUE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &blueKey.pos, blueKey.scale, blueKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(blueKey, blueKey.pos.x, blueKey.pos.y, blueKey.scale, entity_manager);

			}
			//if press E, check for other color keys (ORANGE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &orangeKey.pos, orangeKey.scale, orangeKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(orangeKey, orangeKey.pos.x, orangeKey.pos.y, orangeKey.scale, entity_manager);

			}
			//if press E, check for other color keys (YELLOW)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &yellowKey.pos, yellowKey.scale, yellowKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(yellowKey, yellowKey.pos.x, yellowKey.pos.y, yellowKey.scale, entity_manager);

			}
			//if press E, check for other color keys (BROWN)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &brownKey.pos, brownKey.scale, brownKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(brownKey, brownKey.pos.x, brownKey.pos.y, brownKey.scale, entity_manager);

			}

			//if press E, check for other color keys (WHITE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &whiteKey.pos, whiteKey.scale, whiteKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(whiteKey, whiteKey.pos.x, whiteKey.pos.y, whiteKey.scale, entity_manager);

			}

			//if press E, check for other color keys (PURPLE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius, player->radius, &purpleKey.pos, purpleKey.scale, purpleKey.scale) && inventoryItem == nullptr)
			{
				PickUpItem(purpleKey, purpleKey.pos.x, purpleKey.pos.y, purpleKey.scale, entity_manager);

			}


			// if you have the key and press G, you drop the key at ur feet
			if (AEInputCheckTriggered(AEVK_G))
			{
				DropItem(entity_manager); //towelXY, screwdriverXY, redKey.pos, greenKey.pos, blueKey.pos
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

			//Check interaction with door (BROWN)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &brownDoor.pos, brownDoor.scale, brownDoor.scale) && inventoryItem != nullptr) {

				UnlockDoor(*inventoryItem, brownDoor);
			}

			//Check interaction with door (WHITE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &whiteDoor.pos, whiteDoor.scale, whiteDoor.scale) && inventoryItem != nullptr) {

				UnlockDoor(*inventoryItem, whiteDoor);
			}

			//Check interaction with door (PURPLE)
			if (AEInputCheckTriggered(AEVK_E) && AETestRectToRect(&PlayerXY, player->radius + doorDetectionArea, player->radius + doorDetectionArea, &purpleDoor.pos, purpleDoor.scale, purpleDoor.scale) && inventoryItem != nullptr) {

				UnlockDoor(*inventoryItem, purpleDoor);
			}

					
			//level 1 abilities
			if (currentLevel == 1)
			{
				if (AEInputCheckTriggered(AEVK_E))
				{
					for (int i = 0; i < 2; ++i)
					{
						UseVent(vents[i], screwdriver[i], entity_manager);

						if (AETestRectToRect(&PlayerXY, player->radius, player->radius, &screwdriver[i].position, screwdriver[i].scale, screwdriver[i].scale) && inventoryItem == nullptr)
						{
							PickUpItem(screwDriver, screwdriver[i].position.x, screwdriver[i].position.y, screwdriver[i].scale, entity_manager);
							screwdriver[i].in_use = true;
						}
					}
					hiding(chest[0]);
					hiding(box[0]);
				}
			}
	
			//level 2 abilities
			if (currentLevel == 2)
			{
				if (AEInputCheckTriggered(AEVK_E))
				{
					for (int i = 2; i < 4; ++i)
					{
						UseVent(vents[i], screwdriver[i], entity_manager);

						if (AETestRectToRect(&PlayerXY, player->radius, player->radius, &screwdriver[i].position, screwdriver[i].scale, screwdriver[i].scale) && inventoryItem == nullptr)
						{
							PickUpItem(screwDriver, screwdriver[i].position.x, screwdriver[i].position.y, screwdriver[i].scale, entity_manager);
							screwdriver[i].in_use = true;
						}
					}
				}
			}

			//level 3 abilities
			if (currentLevel == 3)
			{
				if (AEInputCheckTriggered(AEVK_E))
				{
					for (int i = 4; i < MAX_VENTS; ++i)
					{
						UseVent(vents[i], screwdriver[i], entity_manager);
									

						if (AETestRectToRect(&PlayerXY, player->radius, player->radius, &screwdriver[i].position, screwdriver[i].scale, screwdriver[i].scale) && inventoryItem == nullptr)
						{
							PickUpItem(screwDriver, screwdriver[i].position.x, screwdriver[i].position.y, screwdriver[i].scale, entity_manager);
							screwdriver[i].in_use = true;
						}
									
					}
					hiding(chest[1]);
					hiding(box[1]);
					if (AETestRectToRect(&PlayerXY, player->radius, player->radius, &towels->position, towels[0].scale, towels[0].scale) && inventoryItem == nullptr)
					{
						PickUpItem(towel, towels[0].position.x, towels[0].position.y, towels[0].scale, entity_manager);
						towels[0].in_use = true;
					}
					cover_cctv(towels[0], entity_manager);
				}
			}
	
			// if you have the key and press G, you drop the key at ur feet
			if (AEInputCheckTriggered(AEVK_G))
			{
				DropItem(entity_manager); 
				for (int i = 0; i < MAX_ITEM; ++i)
				{
					drop_ability_item(screwdriver[i]);
					drop_ability_item(towels[i]);
				}
	
			}
#pragma endregion
	
			//player and enemy 
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		
			if (chest[0].in_use == false && box[0].in_use == false && chest[1].in_use == false && box[1].in_use == false)
			{
				PlayerControl(currentMap, graph, entity_manager, god);
			}

			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
	//UI for inventory to display text of the current item inside inventory
			AEGfxPrint(Font, inventoryMessage.c_str(), -0.98f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);
			AEGfxPrint(Font, DoorMessage.c_str(), 0.5f, 0.95f, 0.35f, 1.0f, 1.0f, 1.0f, 1.0f);
					

			timer->printTimer(Font);
		}
	}
	if (AEInputCheckTriggered(AEVK_ESCAPE)) pause_menu = !pause_menu;

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f); // for out of spotlight color
//////////////////////////////////// End Of Game Loop //////////////////////////////////////////////
}




void GameExit()
{
	pause_menu = false;

	delete sprite_manager;
	delete timer;
	delete timerOFT;

	UnloadTextures();
	FreeMesh();

	AEGfxTextureUnload(spotlightTex);
	AEGfxTextureUnload(cobbleWallTex);
	AEGfxTextureUnload(tutTex);
	AEGfxTextureUnload(ochestTex);
	AEGfxTextureUnload(towelTex);
	AEGfxTextureUnload(cchestTex);
	AEGfxTextureUnload(boxTex);
	AEGfxTextureUnload(keyTex);

	AEGfxMeshFree(oMesh);
	AEGfxMeshFree(rect_mesh);
	AEGfxMeshFree(circleMesh);
	AEGfxMeshFree(visionConeMesh);
	AEGfxMeshFree(ItemMesh);

	AEGfxDestroyFont(Font);

	delete entity_manager;
	delete graph;

	AEAudioPauseGroup(*(sound_manager->getGrpbyID(1)));
	delete sound_manager;
}