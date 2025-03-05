#include "pch.h"

namespace{
	s8 Font = 0;
	s32 mouseX, mouseY;
	f32 spotlight_radius = 120.f;
	AEVec2 spotlightXY = { 0, 0 };

	AEGfxVertexList* rect_mesh = nullptr;
	AEGfxVertexList* visionConeMesh = 0;
	AEGfxVertexList* circleMesh = 0;

	AEGfxTexture* cobbleWallTex = nullptr;
	AEGfxTexture* nodeTex = nullptr;
	AEGfxTexture* spotlightTex = nullptr;

	f32 dt;
	float game_width = 0.f;
	float game_height = 0.f;

	bool disable_spotlight = true;
	bool draw_playerLink = true;
	bool enable_aggro = true;
	bool draw_weight = true;
	bool draw_UI = true;
	bool pause_menu = false;
	bool isDragging = false;
	bool isLinking = false;
	Node* draggedNode = nullptr;
	Node* link_src_node = nullptr;

	Graph* graph;
	Entity_Manager* entity_manager;
	spriteManager* sprite_manager;

	AEMtx33 circleTransforms[3] = { 0 };
	AEMtx33 visionConeTransforms[5] = { 0 };

	int currentLevel = 1;
}
void EditInit()
{
    AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);

	dt = static_cast<f32>(AEFrameRateControllerGetFrameTime());
	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	graph = new Graph();
	graph->visible = true;
	graph->readFromFile(currentLevel);

	entity_manager = new Entity_Manager();
	entity_manager->readFromFile();

	InitPlayer(entity_manager);
	InitEnemy(entity_manager);

	sprite_manager = new spriteManager();
	sprite_manager->load("Assets/Sprites/player_running.png", "playerRun", 1, 6, 6);
	sprite_manager->load("Assets/Sprites/player_idle.png", "playerIdle", 1, 6, 6);
	sprite_manager->load("Assets/Sprites/warden_running.png", "enemyRun", 1, 6, 6);
	sprite_manager->load("Assets/Sprites/warden_idle.png", "enemyIdle", 1, 6, 6);

	cobbleWallTex = AEGfxTextureLoad("Assets/Textures/cobble_wall_tiled.png");
	nodeTex = AEGfxTextureLoad("Assets/Textures/node.png");
	spotlightTex = AEGfxTextureLoad("Assets/Textures/spotlight_smaller.png");

    Font = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);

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


	AEGfxMeshStart();
	const int numSegments = 50; // Number of triangles to approximate the circle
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


	AEGfxMeshStart();
	const int VnumSegments = 50; // Number of triangles to approximate the circle
	const f32 Vradius = 0.5f; // Radius of the circle
	const uint32_t Vcolor = 0xFFFFFFFF; // Color of the vertices

	for (int i = 0; i < VnumSegments; ++i) {
		// Calculate angle for vertices
		const f32 coneAngle = 0.3f * 3.1415926f; // Vision cone angle/size
		f32 theta1 = -(coneAngle / 2) + coneAngle * f32(i) / f32(VnumSegments); // Set direction as UP
		f32 theta2 = -(coneAngle / 2) + coneAngle * f32(i + 1) / f32(VnumSegments);

		// X and Y coordinate of the vertices
		f32 x1 = Vradius * cosf(theta1);
		f32 y1 = Vradius * sinf(theta1);
		f32 x2 = Vradius * cosf(theta2);
		f32 y2 = Vradius * sinf(theta2);

		AEGfxTriAdd(
			0.0f, 0.0f, Vcolor, 0.5f, 0.5f, // Center of the circle
			x1, y1, Vcolor, (x1 + 0.5f) / 1.0f, (y1 + 0.5f) / 1.0f,
			x2, y2, Vcolor, (x2 + 0.5f) / 1.0f, (y2 + 0.5f) / 1.0f);
	}
	visionConeMesh = AEGfxMeshEnd();

	////////////// MAP ///////////////////
// Load the first map
	LoadNewMap("Assets/Maps/map1.txt");
}

void EditUpdate()
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	spotlightXY.x = player->pos.x;
	spotlightXY.y = player->pos.y;

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);


	////////////// pause menu ////////////////
	if (pause_menu) // games paused
	{    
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

		// exit button 
		std::pair<AEVec2, AEVec2> exit_button = Normalised_to_WorldCoordinate(-0.8f, -0.40f, 0.7f);
		if (IsAreaHovered_TopLeft(exit_button, mouseX, mouseY))
			AEGfxPrint(Font, "Back to Game", -0.8f, -0.39f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "Back to Game", -0.8f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);


		if (IsAreaClicked_TopLeft(resume_button, mouseX, mouseY))
			pause_menu = !pause_menu;

		if (IsAreaClicked_TopLeft(restart_button, mouseX, mouseY))
		{
			pause_menu = !pause_menu;

			graph->saveToFile(currentLevel);
			LoadNewMap("Assets/Maps/map1.txt");
			currentLevel = 1;
			graph->readFromFile(currentLevel);

			RestartState(EditInit, EditUpdate, EditExit);
		}

		//if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
			// todo - add how to play  prob a gif?

		if (IsAreaClicked_TopLeft(exit_button, mouseX, mouseY))
			ChangeState(GameInit, GameUpdate, GameExit);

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

			graph->saveToFile(currentLevel);
			LoadNewMap("Assets/Maps/map1.txt");
			currentLevel = 1;
			graph->readFromFile(currentLevel);

			RestartState(EditInit, EditUpdate, EditExit);
	}

		//if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
			// todo - add how to play  prob a gif?

		if (IsAreaClicked_TopLeft(exit_button, mouseX, mouseY))
			ChangeState(MenuInit, MenuUpdate, MenuExit);

#endif
		/////////////////////////////////////////////////
	}
	else
	{
		////////////////// Game Loop //////////////////
				//AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f); // placeholder for generating the Game Map
		RenderMap(spotlightXY, spotlight_radius);
		//renderSpotlight(spotlightTex, rect_mesh, spotlight_radius + 10.f, spotlightXY);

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
			spotlight_radius = 100.f;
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

		graph->handle_all(rect_mesh, nodeTex, Font, draggedNode, link_src_node, isDragging, isLinking, draw_weight, mouseX, mouseY);

		if (draw_UI)
		{
			// clear button
			std::pair<AEVec2, AEVec2> clear_button = Normalised_to_WorldCoordinate(0.87f, 0.9f, 0.4f);
			if (IsAreaHovered_TopLeft(clear_button, mouseX, mouseY))
				AEGfxPrint(Font, "CLEAR", 0.88f, 0.91f, 0.42f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "CLEAR", 0.87f, 0.9f, 0.4f, 1.f, 1.f, 1.f, 1.f);

			if (IsAreaClicked_TopLeft(clear_button, mouseX, mouseY))
				graph->clearNodes();

			// extra save button
			std::pair<AEVec2, AEVec2> save_button = Normalised_to_WorldCoordinate(0.87f, -0.95f, 0.4f);
			if (IsAreaHovered_TopLeft(save_button, mouseX, mouseY))
				AEGfxPrint(Font, "SAVE", 0.88f, -0.96f, 0.42f, 1.f, 1.f, 0.7f, 1.f);
			else
				AEGfxPrint(Font, "SAVE", 0.87f, -0.95f, 0.4f, 1.f, 1.f, 1.f, 1.f);

			if (IsAreaClicked_TopLeft(save_button, mouseX, mouseY))
				graph->saveToFile(currentLevel);
		}

		if (AEInputCheckTriggered(AEVK_P)) // for drawing weight ...
			draw_weight = !draw_weight;
		if (AEInputCheckTriggered(AEVK_O)) // to hide UI
		{
			draw_UI = !draw_UI;
			disable_spotlight = !disable_spotlight;
		}

		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
		//DrawPlayerPosition(circleMesh, circleTransforms);
		PlayerControl(currentMap);

		renderSpotlight(spotlightTex, rect_mesh, spotlight_radius, spotlightXY);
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

		if (player->exposed)  // player
			sprite_manager->handlePlayer(dt);

		//DrawRotatingVisionCone(visionConeMesh, visionConeTransforms, entity_manager);
		//DrawEnemyPosition(circleMesh, circleTransforms, entity_manager);
		DrawAllEnemies(visionConeMesh, circleMesh, visionConeTransforms, circleTransforms, entity_manager, 1);
		//DrawRotatingVisionCone(visionConeMesh, visionConeTransforms, entity_manager);
		//DrawEnemyPosition(circleMesh, circleTransforms, entity_manager);

		sprite_manager->handlePlayer(dt);

		if (enable_aggro)
		{
			for (Entity* guard : entity_manager->entities)
				if (!guard->isPlayer && guard->exposed)
				{
					DrawRotatingVisionCone(visionConeMesh, visionConeTransforms, entity_manager);
					//DrawEnemyPosition(circleMesh, circleTransforms, entity_manager);
					if (IsPlayerInVisionCone(guard->pos, GetRotationAngle(guard->visionDirection), 100.f))
					{
						graph->Chaser2Runner(guard, player, draw_playerLink, Font, dt);
						sprite_manager->handleEnemy(guard, dt);  // this draws the enemy instead
					}
					else
						sprite_manager->afkEnemy(guard, dt); // this draws the enemy also but afk 
				}
		}
		else
			for (Entity* guard : entity_manager->entities)
				if (!guard->isPlayer && guard->exposed)
				{
					graph->Chaser2Runner(guard, player, draw_playerLink, Font, dt);
					sprite_manager->handleEnemy(guard, dt);  // this draws the enemy instead
				}


		if (AEInputCheckTriggered(AEVK_L)) // to hide player link thingy
			draw_playerLink = !draw_playerLink;

		if (AEInputCheckTriggered(AEVK_K)) // to Force Enemy to always Aggro
			enable_aggro = !enable_aggro;

		if (AEInputCheckTriggered(AEVK_1))
		{
			graph->saveToFile(currentLevel);
			LoadNewMap("Assets/Maps/map1.txt");
			currentLevel = 1;
			graph->readFromFile(currentLevel);
		}

		if (AEInputCheckTriggered(AEVK_2))
		{
			graph->saveToFile(currentLevel);
			LoadNewMap("Assets/Maps/map2.txt");
			currentLevel = 2;
			graph->readFromFile(currentLevel);
		}

	if(draw_UI)
	{
		// tutorial text XD
		//AEGfxPrint(Font, "Auto Saves on Exit!", -0.1f, -0.95f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<+> to Add Node", -0.95f, -0.8f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<-> to Remove Node", -0.95f, -0.85f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<L Click> to Drag n Drop Nodes", -0.95f, -0.9f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<R Click> to Link Nodes", -0.95f, -0.95f, 0.2f, 1.f, 1.f, 1.f, 1.f);

		AEGfxPrint(Font, "<O> to Disable UI", -0.95f, 0.95f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<P> to Disable Link Weight", -0.95f, 0.9f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<L> to Disable Player Link", -0.95f, 0.85f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<K> to Force Enemy to always Aggro", -0.95f, 0.80f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<1> to Open Level 1", -0.95f, 0.75f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<2> to Open Level 2", -0.95f, 0.70f, 0.2f, 1.f, 1.f, 1.f, 1.f);
	}


	////////////////// Entity Manager Demo //////////////////
	if (AEInputCheckTriggered(AEVK_H) && entity_manager->numOfEntities() > 0)
	{
		int lastEID = entity_manager->valid_ids.back();
		if(entity_manager->getEntityById(lastEID)->isPlayer == false)
			entity_manager->kill(lastEID);
	}
	if (AEInputCheckTriggered(AEVK_G))
		entity_manager->add();

	/////////////// End of Entity Manager Demo ///////////////

		if (AEInputCheckTriggered(AEVK_ESCAPE)) {
			pause_menu = !pause_menu;
		}
	}

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f); // for pause menu AND spotlight
/////////////// End of Game Loop ///////////////
}

void EditExit()
{
	graph->saveToFile(currentLevel);
	graph->visible = false;
	delete graph;

	entity_manager->saveToFile();
	for (Entity* entities : entity_manager->entities) {
		entity_manager->kill(entities->id);
	}
	delete entity_manager;

	delete sprite_manager;

	pause_menu = false;

    AEGfxDestroyFont(Font);
	AEGfxMeshFree(rect_mesh);
	AEGfxMeshFree(circleMesh);
	AEGfxMeshFree(visionConeMesh);
	AEGfxTextureUnload(cobbleWallTex);
	AEGfxTextureUnload(nodeTex);
	AEGfxTextureUnload(spotlightTex);
}