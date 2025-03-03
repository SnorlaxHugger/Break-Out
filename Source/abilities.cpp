#include "pch.h"

//Entity* player
//player -> pos.x
void UseVent(Entity* player, Vent& vent, Ability_Item& item, bool& screwdriver_state)
{
	UNREFERENCED_PARAMETER(vent); 
	AEVec2 Player_XY = {player->pos.x, player->pos.y};
	AEVec2 Vent1_XY = { vent.position1.x, vent.position1.y };
	AEVec2 Vent2_XY = { vent.position2.x, vent.position2.y };
	AEVec2 Screw_XY = { item.position.x, item.position.y };

	if (screwdriver_state == true)
	{
		if (AETestRectToRect(&Player_XY, player->radius, player->radius, &Vent2_XY, vent.scale, vent.scale))
		{
			player->pos.x = vent.position1.x;
			player->pos.y = vent.position1.y;
		}


		else if (AETestRectToRect(&Player_XY, player->radius, player->radius, &Vent1_XY, vent.scale, vent.scale))
		{
			player->pos.x = vent.position2.x;
			player->pos.y = vent.position2.y;
		}
	}

	if (screwdriver_state == false && AETestRectToRect(&Player_XY, player->radius, player->radius, &Screw_XY, item.scale, item.scale))
	{
		screwdriver_state = true;
		//PickUpItem(screwDriver, screwdriverXY.x, screwdriverXY.y, screwdriver_scale); ask kervin about it ;-;
	}
}


//void hiding(Player& player, AEVec2 Box, bool& box_state)
void hiding(Entity* player, Object& box)
{
	AEVec2 Player_XY = { player->pos.x, player->pos.y };
	AEVec2 Box_XY = {  box.position.x, box.position.y };
	if (AETestRectToRect(&Player_XY, player->radius, player->radius, &Box_XY, box.scale, box.scale))
	{
		if (box.status == false)
		{
			box.status = true;				//box is now in use
			player->radius = 0.f;			//player goes "inside box"
			player->pos.x = box.position.x;	//player is inside box
			player->pos.x = box.position.y;	//player is inside box
			return;
		}

	}

	if (box.status == true)
	{
		box.status = false;						 //box can be used again
		player->radius = 25.f;					 //give back original size (how to get it from player.radius)
		player->pos.x = box.position.x;			 //return player to infront of the box
		player->pos.y = box.position.y - box.scale; //return player to infront of the box
		return;
	}


}