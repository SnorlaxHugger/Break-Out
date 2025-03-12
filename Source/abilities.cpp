#include "pch.h"

//vent array
//const int MAX_VENTS = 8;  // 8 vent in game
Vent add_vents[MAX_VENTS];
Ability_Item add_screw[MAX_OBJECT];

//Entity* player
//player -> pos.x
void UseVent(Vent& vent, Ability_Item& item)
{
	UNREFERENCED_PARAMETER(vent); 

	if (item.in_use == true || vent.in_use == true)
	{
		if (AETestRectToRect(&player->pos, player->radius, player->radius, &vent.position2, vent.scale, vent.scale))
		{
			player->pos.x = vent.position1.x;
			player->pos.y = vent.position1.y;
			vent.in_use = true;
			item.scale = 0.f;
			item.in_use = false;
			//ask kervin to drop the item.
		}


		else if (AETestRectToRect(&player->pos, player->radius, player->radius, &vent.position1, vent.scale, vent.scale))
		{
			player->pos.x = vent.position2.x;
			player->pos.y = vent.position2.y;
			vent.in_use = true;
			item.scale = 0.f;
			item.in_use = false; 
		}
	}

	
}



void hiding(Object& chest)
{
	AEVec2 Player_XY = { player->pos.x, player->pos.y };
	AEVec2 chest_XY = {  chest.position.x, chest.position.y };
	if (AETestRectToRect(&Player_XY, player->radius, player->radius, &chest_XY, chest.scale, chest.scale))
	{
		if (chest.in_use == false)
		{
			chest.in_use = true;				//chest is now in use
			
			player->pos.x = chest.position.x;	//player is inside chest
			player->pos.y = chest.position.y;	//player is inside chest
			
			//// or the detection is turned off?
			return;
		}
	}	


	if (chest.in_use == true)
	{
		chest.in_use = false;						  //chest can be used again
		
		player->pos.x = chest.position.x;			  //return player to infront of the chest
		player->pos.y = chest.position.y - TILE_SIZE; //return player to infront of the chest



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

void cover_cctv(Object& towel)
{

	if (AETestRectToRect(&player->pos, player->radius, player->radius, &towel.position, towel.scale, towel.scale))
	{
		towel.in_use == true;
		// towel is dropped and place on cctv
		// disable cam here; 

	}
}