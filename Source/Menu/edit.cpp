#include "pch.h"

namespace{
	s8 Font = 0;
	s32 mouseX, mouseY;

	AEGfxVertexList* rect_mesh = nullptr;

	AEGfxTexture* cobbleWallTex = nullptr;
	AEGfxTexture* nodeTex = nullptr;

	float game_width = 0.f;
	float game_height = 0.f;

	bool draw_weight = true;
	bool draw_UI = true;
	bool pause_menu = false;
	bool isDragging = false;
	bool isLinking = false;
	Node* draggedNode = nullptr;
	Node* link_src_node = nullptr;

	Graph* graph;
}
void EditInit()
{
    AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);

	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	graph = new Graph();
	graph->visible = true;

	cobbleWallTex = AEGfxTextureLoad("Assets/Textures/cobble_wall_tiled.png");
	nodeTex = AEGfxTextureLoad("Assets/Textures/node.png");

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


	graph->readFromFile(); // read node data from file (navMesh.txt)
}

void EditUpdate()
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	if (AEInputCheckTriggered(AEVK_ESCAPE))
		pause_menu = !pause_menu;

//////////////// pause menu //////////////////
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

		// save button
		std::pair<AEVec2, AEVec2> save_button = Normalised_to_WorldCoordinate(-0.6f, -0.25f, 1.f);
		if (IsAreaHovered_TopLeft(save_button, mouseX, mouseY))
			AEGfxPrint(Font, "SAVE", -0.61f, -0.26f, 1.15f, 1.f, 1.f, 0.7f, 1.f);
		else
			AEGfxPrint(Font, "SAVE", -0.6f, -0.25f, 1.f, 1.f, 1.f, 1.f, 1.f);


		if (IsAreaClicked_TopLeft(back_button, mouseX, mouseY))
			pause_menu = !pause_menu;

		if (IsAreaClicked_TopLeft(save_button, mouseX, mouseY))
		{
			// (todo) saves node location into txt file here
		}

		if (IsAreaClicked_TopLeft(leave_button, mouseX, mouseY))
		{
			ChangeState(GameInit, GameUpdate, GameExit);
		}

		if (IsAreaClicked_TopLeft(save_button, mouseX, mouseY))
		{
			graph->saveToFile();
			pause_menu = !pause_menu;
		}

/////////////////////////////////////////////
	}
	else
	{
		//////////////// game loop //////////////////
		AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f); // placeholder for generating the Game Map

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
			graph->saveToFile();
		}

		if (AEInputCheckTriggered(AEVK_P)) // for drawing weight ...
			draw_weight = !draw_weight;
		if (AEInputCheckTriggered(AEVK_O)) // to hide UI
			draw_UI = !draw_UI;

	if(draw_UI)
	{
		// tutorial text XD
			//AEGfxPrint(Font, "Auto Saves on Exit!", -0.1f, -0.95f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<+> to Add Node", -0.95f, -0.7f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<-> to Remove Node", -0.95f, -0.75f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<L Click> to Drag n Drop Nodes", -0.95f, -0.8f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<R Click> to Link Nodes", -0.95f, -0.85f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<P> to Disable Link Weight", -0.95f, -0.9f, 0.2f, 1.f, 1.f, 1.f, 1.f);
		AEGfxPrint(Font, "<O> to Disable UI", -0.95f, -0.95f, 0.2f, 1.f, 1.f, 1.f, 1.f);
	}
/////////////////////////////////////////////
	}
}

void EditExit()
{
	graph->saveToFile();
	pause_menu = false;
	graph->visible = false;
	delete graph;

    AEGfxDestroyFont(Font);
	AEGfxMeshFree(rect_mesh);
	AEGfxTextureUnload(cobbleWallTex);
	AEGfxTextureUnload(nodeTex);
}