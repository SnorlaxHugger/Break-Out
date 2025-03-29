//---------------------------------------------------------
// items.cpp
// Code for items
// 
//  Author: Kervin Ong ( kervinguancheng.ong@edu )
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

//==================================================//
// File brief:
// Contains the item definitions of functions and
// variables relating to the items and doors
//==================================================//


	// Definition of pointer and inventory message
	Item* inventoryItem = nullptr;						// The starting inventory is empty
	std::string inventoryMessage = "Inventory: Empty";  // Default inventory message displayed on screen
	std::string DoorMessage = "Door Status: Locked ";


	// Definitions and deafult init of the item struct for keys
	
	//level 1 stuff (level 1 uses greenDoor and redDoor)
	//greenDoor is the one 
	Item redKey = { "Red Key", false, ITEM_RED_KEY, -626.f, 226.f, 50.f }; //change x and y here (pos of item (spawn))
	Item greenKey = { "Green Key", false, ITEM_GREEN_KEY, 173.f, -373.f, 50.f };
	Door redDoor = { "Red Door", false, DOOR_RED, 623.f, 123.f, 50.f };
	Door greenDoor = { "Green Door", false, DOOR_GREEN, -676.f, -329.f, 50.f };



	//level 2 stuff (blueDoor, blueKey, orangeDoor, orangeKey, yellowDoor, yellowKey)
	Item blueKey = { "Blue Key", false, ITEM_BLUE_KEY, 723.f, 72.f, 50.f }; //color can change in mesh if want
	Door blueDoor = { "Blue Door", false, DOOR_BLUE, 225.f, -280.f, 50.f };

	Item orangeKey = {"Orange Key", false, ITEM_ORANGE_KEY, 723.f, 378.f, 50.f};
	Door orangeDoor = { "Orange Door", false, DOOR_ORANGE, 422.f, -26.f, 50.f };

	Item yellowKey = { "Yellow Key", false, ITEM_YELLOW_KEY, -727.f, 375.f, 50.f };
	Door yellowDoor = { "Yellow Door", false, DOOR_YELLOW, 272.f, 370.f, 50.f };


	//level 3 stuff
	Item brownKey = { "Brown Key", false, ITEM_BROWN_KEY, -726.f, -377.f, 50.f };
	Door brownDoor = { "Brown Door", false, DOOR_BROWN, -426.f, 18.f, 50.f };

	Item whiteKey = { "White Key", false, ITEM_WHITE_KEY, 722.f, -123.f, 50.f };
	Door whiteDoor = { "White Door", false, DOOR_WHITE, 74.f, 319.f, 50.f };

	Item purpleKey = { "Purple Key", false, ITEM_PURPLE_KEY, -627.f, 76.f, 50.f };
	Door purpleDoor = { "Purple Door", false, DOOR_PURPLE, 624.f, 369.f, 50.f };

	Door cyanDoor = { "Cyan Door", false, DOOR_CYAN, -475.f, 269.f, 50.f };
	Door greyDoor = { "Grey Door", false, DOOR_GREY, 474.f, -380.f, 50.f };

	Item screwDriver = { "Screw Driver", false ,ITEM_SCREWDRIVER, 0,TILE_SIZE};

	Item towel = { "Towel", false ,ITEM_TOWEL ,towels->position,TILE_SIZE};






	
	


	// definitions of other variable
	f32 screwdriver_scale = 50.f;
	f32 towel_scale = 50.f;


//==================================================//
//Functions Definition for things relating to items//
//==================================================//

// Pick up an item and store inside inventory
void PickUpItem(Item& item, f32& itemX, f32& itemY, f32& itemScale, Entity_Manager* em) {
	if (inventoryItem == nullptr) { // Check if inventory is free/empty
		inventoryItem = &item;  // Store reference to the item (etc. &redkey), inventoryItem->isPickedUp will cause crash cause is pointing to nullptr
		item.isPickedUp = true; //mark the item as picked up

		//display message on game screen (UI)
		inventoryMessage = "Inventory: " + item.name;

		// Visually show item in the "backpack" (UI) (top left corner of screen)
		itemScale = 80.f;
		itemX = -(AEGfxGetWindowWidth() / 2.0f) + itemScale;
		itemY = (AEGfxGetWindowHeight() / 2.0f) - itemScale;

		for (deadEntity* de : em->dead_entities)
			if(de->iskey)
				if (de->item->id == item.id)
					de->pickedup = true;
	}
	else {
		inventoryMessage = "You are already holding an item!";
	}
}

// Drop item from inventory
void DropItem(Entity_Manager* em ) { //AEVec2& towelXY, AEVec2& screwdriverXY, AEVec2& redKeyXY, AEVec2& greenKeyXY, AEVec2& blueKeyXY
	if (inventoryItem != nullptr) {  // Check if holding an item, if there is item in the inventory

		//display message on screen
		inventoryMessage = "Inventory: Empty";

		// Reset item's pickup status
		inventoryItem->isPickedUp = false;


		// Drop item at player's feet (note: towel and screwdriver need to be of type Item struct)
		inventoryItem->scale = 50.f;
		inventoryItem->pos.x = player->pos.x;
		inventoryItem->pos.y = player->pos.y - 25.f;

		for (deadEntity* de : em->dead_entities)
		{
			if (de->pickedup)
			{
				de->pos = inventoryItem->pos;
				de->pickedup = false;
			}
		}


		inventoryItem = nullptr;  // Empty inventory slot
	}
	else {
		inventoryMessage = "You are not holding anything!";
	}
}



// Unlock door function to check if current item id matches the door id
void UnlockDoor(Item& item, Door& door) {

	if (door.isOpen) {
		
		DoorMessage = door.name + " not locked!";
		return;
	}

	if (item.isPickedUp && item.id == door.id) { //check if isPickedUP = true and item id matches door id

		door.isOpen = true; //Set door status from "Closed" to "Open"

		if (inventoryItem == &redKey) {
			redKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//Green key
		if (inventoryItem == &greenKey) {
			greenKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//Blue key
		if (inventoryItem == &blueKey) {
			blueKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//orange Key
		if (inventoryItem == &orangeKey) {
			orangeKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//yellow key
		if (inventoryItem == &yellowKey) {
			yellowKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//Brown key
		if (inventoryItem == &brownKey) {
			brownKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//white Key
		if (inventoryItem == &whiteKey) {
			whiteKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//purple key
		if (inventoryItem == &purpleKey) {
			purpleKey.scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//display message after key has been used to unlock door
		inventoryMessage = "Inventory: Empty";

		//Can add on to display on game screen
		//std::cout << door.name << " UNLOCKED" << "\n";
		DoorMessage = door.name + " unlocked!";

		inventoryItem = nullptr; //set the inventory back to empty, after the door "eats" the key


		// Define teleport position (simulate like enter the door, assuming that you cant wall through door?)
		float teleportOffset = 50.0f; // Move player slightly past the door

		// Calculate distance in both axes
		float deltaX = fabs(player->pos.x - door.pos.x); //check if player on right or left (+ or -)
		float deltaY = fabs(player->pos.y - door.pos.y); //check if player on top or bottom (+ or -)

		// Prioritize the greater distance to decide whether teleportation happens horizontally or vertically
		if (deltaX > deltaY) {
			// Move horizontally
			if (player->pos.x < door.pos.x) {
				player->pos.x = door.pos.x + teleportOffset; // Teleport to the right
			}
			else {
				player->pos.x = door.pos.x - teleportOffset; // Teleport to the left
			}
		}
		else {
			// Move vertically
			if (player->pos.y < door.pos.y) {
				player->pos.y = door.pos.y + teleportOffset; // Teleport down
			}
			else {
				player->pos.y = door.pos.y - teleportOffset; // Teleport up
			}
		}
		
	}
	

		


	else {

		DoorMessage = "Invalid key for " + door.name;
	}
}

void resetItem() {

		//reset level 1
		// keys
		//reset pickup status and pos
		redKey.isPickedUp = false;
		redKey.pos = { -626.f, 226.f };
		redKey.scale = 50.f;

		greenKey.isPickedUp = false;
		greenKey.pos = { 173.f, -373.f };
		greenKey.scale = 50.f;

		//doors
		//reset door status
		redDoor.isOpen = false;
		greenDoor.isOpen = false;



		//reset level 2
		//keys
		blueKey.isPickedUp = false;
		blueKey.pos = { 723.f, 72.f };
		blueKey.scale = 50.f;

		orangeKey.isPickedUp = false;
		orangeKey.pos = { 723.f, 378.f };
		orangeKey.scale = 50.f;

		yellowKey.isPickedUp = false;
		yellowKey.pos = { -727.f, 375.f };
		yellowKey.scale = 50.f;

		//reset door status
		//doors
		blueDoor.isOpen = false;
		orangeDoor.isOpen = false;
		yellowDoor.isOpen = false;


		//reset level 3
		brownKey.isPickedUp = false;
		brownKey.pos = { -726.f, -377.f };
		brownKey.scale = 50.f;

		whiteKey.isPickedUp = false;
		whiteKey.pos = { 722.f, -123.f };
		whiteKey.scale = 50.f;

		purpleKey.isPickedUp = false;
		purpleKey.pos = { -627.f, 76.f };
		purpleKey.scale = 50.f;

		//reset door status
		//doors
		brownDoor.isOpen = false;
		whiteDoor.isOpen = false;
		purpleDoor.isOpen = false;
		cyanDoor.isOpen = false;
		greyDoor.isOpen = false;


	inventoryItem = nullptr; //reset inventory
	inventoryMessage = "Inventory: Empty";
	DoorMessage = "Door Status: Locked ";

}
