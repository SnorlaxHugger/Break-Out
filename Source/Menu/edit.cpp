#include "pch.h"

namespace{
	s8 Font = 0;
	s32 mouseX, mouseY;

	AEGfxVertexList* rect_mesh = nullptr;

	AEGfxTexture* cobbleWallTex = nullptr;
	AEGfxTexture* nodeTex = nullptr;

	float game_width = 0.f;
	float game_height = 0.f;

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
}

void EditUpdate()
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	if (AEInputCheckTriggered(AEVK_ESCAPE)) {
		pause_menu = !pause_menu;
	}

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


		// back button
		std::pair<AEVec2, AEVec2> back_button = Normalised_to_WorldCoordinate(-0.6f, 0.25f, 1.f);
		if (IsAreaHovered_TopLeft(back_button, mouseX, mouseY))
			AEGfxPrint(Font, "BACK", -0.61f, 0.26f, 1.15f, 1.f, 1.f, 1.f, 1.f);
		else
			AEGfxPrint(Font, "BACK", -0.6f, 0.25f, 1.f, 1.f, 1.f, 1.f, 1.f);

		// leave button 
		std::pair<AEVec2, AEVec2> leave_button = Normalised_to_WorldCoordinate(-0.6f, 0.0f, 1.0f);
		if (IsAreaHovered_TopLeft(leave_button, mouseX, mouseY))
			AEGfxPrint(Font, "LEAVE", -0.61f, 0.01f, 1.15f, 1.f, 1.f, 1.f, 1.f);
		else
			AEGfxPrint(Font, "LEAVE", -0.6f, 0.0f, 1.f, 1.f, 1.f, 1.f, 1.f);

		// save button
		std::pair<AEVec2, AEVec2> save_button = Normalised_to_WorldCoordinate(-0.6f, -0.25f, 1.f);
		if (IsAreaHovered_TopLeft(save_button, mouseX, mouseY))
			AEGfxPrint(Font, "SAVE", -0.61f, -0.26f, 1.15f, 1.f, 1.f, 1.f, 1.f);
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
/////////////////////////////////////////////////
	}
	else
	{
		AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f); // placeholder for generating the Game Map

		graph->draw(rect_mesh, nodeTex); // print nodes in edit mode only

		// clicking " + / = " to add node
		if (AEInputCheckTriggered(AEVK_EQUAL)) 
			graph->add_node();

		for (Node* node : graph->nodes)
		{
			bool isHovered = IsCircleHovered(node->pos.x, node->pos.y, graph->radius, (mouseX - 800), -(mouseY - 450));
			
			// Dragging and Dropping of nodes
			graph->handle_Dragging(node, isDragging, isHovered, draggedNode, mouseX, mouseY); 

			// clicking " - / _ "  to delete node
			if (isHovered && AEInputCheckTriggered(AEVK_MINUS))
				graph->delete_node(node->id);



			// linking of nodes by Right-Click on src and releasing on dst node 
// ( not working WIP )
			if (AEInputCheckCurr(AEVK_RBUTTON) && isHovered)
			{
				if (!isLinking)
				{
					isLinking = true;
					link_src_node = node;
				}
			}
			else if (isLinking && !AEInputCheckCurr(AEVK_RBUTTON))
			{
				isLinking = false;
				link_src_node = nullptr;
			}

			if (isLinking)
			{
				//graph->draw_line(0.f, 0.f, static_cast<f32>((mouseX - 800.f)), static_cast<f32>(-(mouseY - 450.f)));

				AEVec2 norm_mouseXY =  World_to_NormalisedCoordinate(static_cast<f32>(mouseX), static_cast<f32>(mouseY));
				AEVec2 norm_posXY = World_to_NormalisedCoordinate(abs(node->pos.x + 800.f), abs(node->pos.y - 450.f));
				
				//std::cout << node->pos.x << " | " << node->pos.y << std::endl;
				
				graph->draw_line(norm_mouseXY.x, norm_mouseXY.y, norm_posXY.x, norm_posXY.y);

			}
//////////////////////////////////////////////////////////////

		}

	}
}

void EditExit()
{
	pause_menu = false;
	graph->visible = false;
	// b4 delete need save on txt file
	delete graph;

    AEGfxDestroyFont(Font);
	AEGfxMeshFree(rect_mesh);
	AEGfxTextureUnload(cobbleWallTex);
	AEGfxTextureUnload(nodeTex);
}