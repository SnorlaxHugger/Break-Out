#include "pch.h"

//Entity* player
//player -> pos.x
void UseVent(Entity* player, Vent& vent, Ability_Item& item)
{
	UNREFERENCED_PARAMETER(vent); 

	if (item.status == true)
	{
		if (AETestRectToRect(&player->pos, player->radius, player->radius, &vent.position2, vent.scale, vent.scale))
		{
			player->pos.x = vent.position1.x;
			player->pos.y = vent.position1.y;
			// make item mesh disappear but have aceess on this particular item
			vent.status = true;
			
		}


		else if (AETestRectToRect(&player->pos, player->radius, player->radius, &vent.position1, vent.scale, vent.scale))
		{
			player->pos.x = vent.position2.x;
			player->pos.y = vent.position2.y;
			// make mesh disappear but have aceess on this particular item
			vent.status = true;
			
		}
	}

	
}



void hiding(Entity* player, Object& chest)
{
	AEVec2 Player_XY = { player->pos.x, player->pos.y };
	AEVec2 chest_XY = {  chest.position.x, chest.position.y };
	if (AETestRectToRect(&Player_XY, player->radius, player->radius, &chest_XY, chest.scale, chest.scale))
	{
		if (chest.status == false)
		{
			chest.status = true;				//chest is now in use
			player->radius = 0.f;				//player goes "inside chest"
			player->pos.x = chest.position.x;	//player is inside chest
			player->pos.y = chest.position.y;	//player is inside chest
			return;
		}
	}	


	if (chest.status == true)
	{
		chest.status = false;						 //chest can be used again
		player->radius = 25.f;					 //give back original size (how to get it from player.radius)
		player->pos.x = chest.position.x;			 //return player to infront of the chest
		player->pos.y = chest.position.y - chest.scale; //return player to infront of the chest
		return;
	}


}