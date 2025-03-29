//---------------------------------------------------------
// abilities.cpp
// Code for abilities
// 
//  Author: Rachael Chia ( c.weixuanrachael@digipen.edu )
// 
//	Collaborators: 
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

//{ X-axis, Y-axis, scale , X-axis of 2nd vent, Y-axis of 2nd vent}
Vent vents[MAX_VENTS] = {
	// Vent 1
	{ {TILE_SIZE * 0 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 8 - TILE_SIZE / 2.f - 2.f},
	  TILE_SIZE,
	  {TILE_SIZE * 2 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 8 - TILE_SIZE / 2.f - 2.f},
	  false },

	  // Vent 2
	  { {TILE_SIZE * -2 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -2 - TILE_SIZE / 2.f - 2.f},
		 TILE_SIZE,
		 {TILE_SIZE * 0 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -2 - TILE_SIZE / 2.f - 2.f},
		 false },

		 // Vent 3
		 {{TILE_SIZE * -13 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 5 - TILE_SIZE / 2.f - 2.f},
		  TILE_SIZE,
		  {TILE_SIZE * -13 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 7 - TILE_SIZE / 2.f - 2.f},
		  false },

		 // Vent 4
		 {{TILE_SIZE * 6 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 2 - TILE_SIZE / 2.f - 2.f},
			TILE_SIZE,
			{TILE_SIZE * 8 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 2 - TILE_SIZE / 2.f - 2.f},
			false },

		 // Vent 5
		 {{TILE_SIZE * -5 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 8 - TILE_SIZE / 2.f - 2.f},
			TILE_SIZE,
			{TILE_SIZE * -7 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 8 - TILE_SIZE / 2.f - 2.f},
			false },

		 // Vent 6
		 {{TILE_SIZE * -6 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -6 - TILE_SIZE / 2.f - 2.f},
			TILE_SIZE,
			{TILE_SIZE * -8 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * -7 - TILE_SIZE / 2.f - 2.f},
			false },

};


//{ X-axis, Y-axis, scale,in_use}
Ability_Item screwdriver[MAX_ITEM] = {
	//screwdriver 1
	{ TILE_SIZE * -4 - TILE_SIZE / 2.f , TILE_SIZE * 4 - TILE_SIZE / 2.f ,TILE_SIZE, false},

	//screwdriver 2
	{ TILE_SIZE * 8 - TILE_SIZE / 2.f , TILE_SIZE * 0 - TILE_SIZE / 2.f ,TILE_SIZE, false },

	//screwdriver 3 
	{ TILE_SIZE * -5 - TILE_SIZE / 2.f , TILE_SIZE * 2 - TILE_SIZE / 2.f ,TILE_SIZE, false},

	//screwdriver 4
	{ TILE_SIZE * 7 - TILE_SIZE / 2.f , TILE_SIZE * 6 - TILE_SIZE / 2.f ,TILE_SIZE, false },

	//screwdriver 5
	{ TILE_SIZE * -1 - TILE_SIZE / 2.f , TILE_SIZE * 4 - TILE_SIZE / 2.f ,TILE_SIZE, false },

	//screwdriver 6
	{ TILE_SIZE * -13 - TILE_SIZE / 2.f , TILE_SIZE * -2 - TILE_SIZE / 2.f ,TILE_SIZE, false }
};

Ability_Item towels[MAX_ITEM] = {
	{TILE_SIZE * 1.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * 1.f + TILE_SIZE / 2.f - 2.f, TILE_SIZE, false}
};

// to add: Object name_here { X-axis, Y-axis, scale,in_use}
Object chest[MAX_OBJECT] = {
	{TILE_SIZE * -7.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * 2.f + TILE_SIZE / 2.f - 1.5f , TILE_SIZE, false},

	{TILE_SIZE * -11.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * -3.f + TILE_SIZE / 2.f - 1.5f , TILE_SIZE, false},
};

Object box[MAX_OBJECT] = { 
	{TILE_SIZE * 13.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * -5.f + TILE_SIZE / 2.f - 2.f, TILE_SIZE, false},

	{TILE_SIZE * 11.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * -5.f + TILE_SIZE / 2.f - 1.5f , TILE_SIZE, false},
};

bool cctv_checker = false;


void UseVent(Vent& vent, Ability_Item& item, Entity_Manager* entity_manager)
{
	UNREFERENCED_PARAMETER(vent);

	if (item.in_use == true || vent.in_use == true)
	{
		if (AETestRectToRect(&player->pos, player->radius, player->radius, &vent.position2, vent.scale, vent.scale))
		{
			player->pos.x = vent.position1.x;
			player->pos.y = vent.position1.y;
			vent.in_use = true;
			if (item.in_use == true)
			{
				DropItem(entity_manager);
			}
			item.in_use = false;

		}


		else if (AETestRectToRect(&player->pos, player->radius, player->radius, &vent.position1, vent.scale, vent.scale))
		{
			player->pos.x = vent.position2.x;
			player->pos.y = vent.position2.y;
			vent.in_use = true;
			if (item.in_use == true)
			{
				DropItem(entity_manager);
			}
			item.in_use = false; 
		}
	}


}


void hiding(Object& object)
{
	if (AETestRectToRect(&player->pos, player->radius, player->radius, &object.position, object.scale, object.scale))
	{
		if (object.in_use == false)
		{
			object.in_use = true;				//chest is now in use
			player->pos.x = object.position.x;	//player is inside chest
			player->pos.y = object.position.y;	//player is inside chest


			return;
		}
	}

	if (object.in_use == true)
	{
		object.in_use = false;						  //chest can be used again
		player->pos.x = object.position.x;			  //return player to infront of the chest
		player->pos.y = object.position.y;			  //return player to infront of the chest

		return;
	}
}

void drop_ability_item(Ability_Item& item)
{
	if (item.in_use == true)
	{
		item.in_use = false;
		item.position.x = player->pos.x;
		item.position.y = player->pos.y;
		item.scale = TILE_SIZE;
	}

}

void cover_cctv(Ability_Item& item,Entity_Manager* entity_manager)
{
	for (Entity* entity : entity_manager->entities)
	{
		if (entity->isCCTV && entity->exposed)
		{
			f32 distance = AEVec2Distance(&player->pos, &entity->pos);
			if(distance <= 125 && item.in_use == true)
			{
				entity->isDisabled = true;
				DropItem(entity_manager);
				item.in_use = false;
				cctv_checker = true;
			}
		}
	}
}

void resetAbility()
{
	for (int i = 0; i < MAX_VENTS; ++i)
	{
		chest[i].in_use = false;
		box[i].in_use = false;
		vents[i].in_use = false;

		towels[i].in_use = false;
		towels[0].position = {TILE_SIZE * 1.f - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 1.f + TILE_SIZE / 2.f - 2.f};
		towels[i].scale = TILE_SIZE;

		screwdriver[i].in_use = false;
		screwdriver[0].position = { TILE_SIZE * -4 - TILE_SIZE / 2.f , TILE_SIZE * 4 - TILE_SIZE / 2.f };
		screwdriver[1].position = { TILE_SIZE * 8 - TILE_SIZE / 2.f, TILE_SIZE * 0 - TILE_SIZE / 2.f };
		screwdriver[2].position = { TILE_SIZE * -5 - TILE_SIZE / 2.f , TILE_SIZE * 2 - TILE_SIZE / 2.f };
		screwdriver[3].position = { TILE_SIZE * 7 - TILE_SIZE / 2.f , TILE_SIZE * 6 - TILE_SIZE / 2.f };
		screwdriver[4].position = { TILE_SIZE * -1 - TILE_SIZE / 2.f , TILE_SIZE * 4 - TILE_SIZE / 2.f };
		screwdriver[5].position = { TILE_SIZE * -13 - TILE_SIZE / 2.f , TILE_SIZE * -2 - TILE_SIZE / 2.f };
		screwdriver[i].scale = TILE_SIZE;
		
	}
}