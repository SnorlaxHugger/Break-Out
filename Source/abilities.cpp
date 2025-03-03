#include "pch.h"

// to add: Vent name_here { X-axis, Y-axis, scale , X-axis of 2nd vent, Y-axis of 2nd vent}
Vent vent_pair1 = { 400.f, -75.f, 100.f , -400.f, -75.f};

// to add: Ability_Item name_here { X-axis, Y-axis, scale}
Ability_Item Screwdriver = {0.f, 50.f, 50.f};
Ability_Item Towel = {}; 

void UseVent(Player& player, Vent& vent , Ability_Item& item1 ,bool& screwdriver_state)
{
	UNREFERENCED_PARAMETER(vent);
	AEVec2 Player_XY = { player.position.x, player.position.y };
	AEVec2 Vent1_XY = { vent_pair1.position1.x, vent_pair1.position1.y };
	AEVec2 Vent2_XY = { vent_pair1.position2.x, vent_pair1.position2.y };
	AEVec2 Screw_XY = { item1.position.x, item1.position.y };

	if (screwdriver_state == true)
	{
		if (AETestRectToRect(&Player_XY, player.radius, player.radius, &Vent2_XY, vent_pair1.scale, vent_pair1.scale))
		{
			player.position.x = vent_pair1.position1.x;
			player.position.y = vent_pair1.position1.y;
		}

		else if (AETestRectToRect(&Player_XY, player.radius, player.radius, &Vent1_XY, vent_pair1.scale, vent_pair1.scale))
		{
			player.position.x = vent_pair1.position2.x;
			player.position.y = vent_pair1.position2.y;
		}
	}

	if (screwdriver_state == false && AETestRectToRect(&Player_XY, player.radius, player.radius, &Screw_XY, item1.scale, item1.scale))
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

		else if (box_state == true)
		{
			box_state = false;						 //box can be used again
			player.radius = 25.f;					 //give back original size (how to get it from player.radius)
			player.position.x = BoxXY.x;			 //return player to infront of the box
			player.position.y = BoxXY.y - box_scale; //return player to infront of the box
			return;
		}
	}


}