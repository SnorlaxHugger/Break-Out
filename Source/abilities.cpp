#include "pch.h"

void UseVent(Player& player, Vent& vent, Ability_Item& item, bool& screwdriver_state)
{
	UNREFERENCED_PARAMETER(vent);
	AEVec2 Vent1_XY = { vent.position1.x, vent.position1.y };
	AEVec2 Vent2_XY = { vent.position2.x, vent.position2.y };
	AEVec2 Screw_XY = { item.position.x, item.position.y };

	if (screwdriver_state == true)
	{
		if (AETestRectToRect(&Player_XY, player.radius, player.radius, &Vent2_XY, vent.scale, vent.scale))
		{
			player.position.x = vent.position1.x;
			player.position.y = vent.position1.y;
		}
	}

		else if (AETestRectToRect(&Player_XY, player.radius, player.radius, &Vent1_XY, vent.scale, vent.scale))
		{
			player.position.x = vent.position2.x;
			player.position.y = vent.position2.y;
		}
	}

	if (screwdriver_state == false && AETestRectToRect(&Player_XY, player.radius, player.radius, &Screw_XY, item.scale, item.scale))
	{
		screwdriver_state = true;
		//PickUpItem(screwDriver, screwdriverXY.x, screwdriverXY.y, screwdriver_scale); ask kervin about it ;-;
	}
}


//void hiding(Player& player, AEVec2 Box, bool& box_state)
void hiding(Player& player, AEVec2 BoxXY, int box_scale, bool& box_state)
{
	AEVec2 Player_XY = { player.position.x, player.position.y };
	if (AETestRectToRect(&Player_XY, player.radius, player.radius, &BoxXY, (f32)box_scale, (f32)box_scale))
	{
		if (box_state == false)
		{
			box_state = true;				//box is now in use
			player.radius = 0.f;			//player goes "inside box"
			player.position.x = BoxXY.x;	//player is inside box
			player.position.y = BoxXY.y;	//player is inside box
			return;
		}

	}

	if (box_state == true)
	{
		box_state = false;						 //box can be used again
		player.radius = 25.f;					 //give back original size (how to get it from player.radius)
		player.position.x = BoxXY.x;			 //return player to infront of the box
		player.position.y = BoxXY.y - box_scale; //return player to infront of the box
		return;
	}


}