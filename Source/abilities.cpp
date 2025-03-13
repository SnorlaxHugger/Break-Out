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
	 {{TILE_SIZE * -13 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 6 - TILE_SIZE / 2.f - 2.f},
	  TILE_SIZE,
	  {TILE_SIZE * -13 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 5 - TILE_SIZE / 2.f - 2.f},
	  false },

	  // Vent 4
	 {{TILE_SIZE * 6 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 2 - TILE_SIZE / 2.f - 2.f},
		TILE_SIZE,
		{TILE_SIZE * 8 - TILE_SIZE / 2.f - 1.5f, TILE_SIZE * 2 - TILE_SIZE / 2.f - 2.f},
		false }
};


//{ X-axis, Y-axis, scale,in_use}
Ability_Item screwdriver[MAX_OBJECT] = {
	//screwdriver 1
	{ TILE_SIZE * -4 - TILE_SIZE / 2.f , TILE_SIZE * 4 - TILE_SIZE / 2.f ,TILE_SIZE, false},

	//screwdriver 2
	{ TILE_SIZE * 8 - TILE_SIZE / 2.f , TILE_SIZE * 0 - TILE_SIZE / 2.f ,TILE_SIZE, false },
	
	//screwdriver 3 
	{ TILE_SIZE * -5 - TILE_SIZE / 2.f , TILE_SIZE * 2 - TILE_SIZE / 2.f ,TILE_SIZE, false},

	//screwdriver 4
	{ TILE_SIZE * 7 - TILE_SIZE / 2.f , TILE_SIZE * 6 - TILE_SIZE / 2.f ,TILE_SIZE, false }
};

Ability_Item towels[MAX_OBJECT] = {
	TILE_SIZE * 0.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * 0.f + TILE_SIZE / 2.f - 2.f, TILE_SIZE, false
};

// to add: Object name_here { X-axis, Y-axis, scale,in_use}
Object chest = { TILE_SIZE * -7.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * 2.f + TILE_SIZE / 2.f - 1.5f , TILE_SIZE, false };
Object box = { TILE_SIZE * 13.f - TILE_SIZE / 2.f - 1.5f ,TILE_SIZE * -5.f + TILE_SIZE / 2.f - 2.f, TILE_SIZE, false };


void UseVent(Vent& vent, Ability_Item& item, Entity_Manager* entity_manager)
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
			vent.in_use = true;
			item.in_use = false;
			item.scale = 0.f;
			DropItem(entity_manager);
		}


		else if (AETestRectToRect(&Player_XY, player->radius, player->radius, &Vent1_XY, vent.scale, vent.scale))
		{
			player->pos.x = vent.position2.x;
			player->pos.y = vent.position2.y;
			vent.in_use = true;
			item.in_use = false; 
			item.scale = 0.f;
			DropItem(entity_manager);
		}
	}

	if (screwdriver_state == false && AETestRectToRect(&Player_XY, player->radius, player->radius, &Screw_XY, item.scale, item.scale))
	{
		screwdriver_state = true;
		//PickUpItem(screwDriver, screwdriverXY.x, screwdriverXY.y, screwdriver_scale); ask kervin about it ;-;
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

	if (object.in_use == true)
	{
		object.in_use = false;						  //chest can be used again
		player->pos.x = object.position.x;			  //return player to infront of the chest
		player->pos.y = object.position.y;			  //return player to infront of the chest

		return;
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

void resetAbility()
{
	for (int i = 0; i < MAX_VENTS; ++i)
	{
		vents[i].in_use = false;
		screwdriver[0].position = { TILE_SIZE * -4 - TILE_SIZE / 2.f , TILE_SIZE * 4 - TILE_SIZE / 2.f };
		screwdriver[1].position = { TILE_SIZE * 8 - TILE_SIZE / 2.f, TILE_SIZE * 0 - TILE_SIZE / 2.f};
		screwdriver[2].position = { TILE_SIZE * -5 - TILE_SIZE / 2.f , TILE_SIZE * 2 - TILE_SIZE / 2.f};
		screwdriver[3].position = { TILE_SIZE * 7 - TILE_SIZE / 2.f , TILE_SIZE * 6 - TILE_SIZE / 2.f };
	}
}