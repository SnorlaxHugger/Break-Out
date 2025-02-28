#include "pch.h"


Item* inventoryItem = nullptr;  // The one item the player can hold
std::string inventoryMessage = "Inventory: Empty";

Item redKey = { "Red Key", false, ITEM_RED_KEY };
Item greenKey = { "Green Key", false, ITEM_GREEN_KEY };
Item blueKey = { "Blue Key", false, ITEM_BLUE_KEY };
Item screwDriver = { "Screw Driver", false };

f32 screwdriver_scale = 50.f;
f32 redkey_scale = 50.f;
f32 greenkey_scale = 50.f;
f32 bluekey_scale = 50.f;


void PickUpItem(Item& item, f32& itemX, f32& itemY, f32& itemScale) {
	if (inventoryItem == nullptr) { // Check if inventory is free
		inventoryItem = &item;  // Store reference to the item
		item.isPickedUp = true; //mark the item as picked up

		//display message on game screen (UI)
		inventoryMessage = "Inventory: " + item.name;

		// Visually show item in the "backpack" (UI) (top left corner of screen)
		itemScale = 80.f;
		itemX = -(AEGfxGetWindowWidth() / 2.0f) + itemScale;
		itemY = (AEGfxGetWindowHeight() / 2.0f) - itemScale;
	}
	else {
		inventoryMessage = "You are already holding an item!";
	}
}

void DropItem(AEVec2& ScrewdriverXY, AEVec2& redKeyXY, AEVec2& greenKeyXY, AEVec2& blueKeyXY, Player& player) {
	if (inventoryItem != nullptr) {  // Check if holding an item

		//display message on screen
		inventoryMessage = "Inventory: Empty";

		// Reset item's pickup status
		inventoryItem->isPickedUp = false;

		// Drop item at player's feet
		if (inventoryItem == &screwDriver) {
			screwdriver_scale = 50.f;
			ScrewdriverXY.x = player.position.x;
			ScrewdriverXY.y = player.position.y - 25.f;
		}

		// Add more items here (e.g. keys)
		if (inventoryItem == &redKey) {
			redkey_scale = 50.f;
			redKeyXY.x = player.position.x;
			redKeyXY.y = player.position.y - 25.f;
		}

		if (inventoryItem == &greenKey) {
			greenkey_scale = 50.f;
			greenKeyXY.x = player.position.x;
			greenKeyXY.y = player.position.y - 25.f;
		}

		if (inventoryItem == &blueKey) {
			bluekey_scale = 50.f;
			blueKeyXY.x = player.position.x;
			blueKeyXY.y = player.position.y - 25.f;
		}


		inventoryItem = nullptr;  // Empty inventory slot (set to 0)
	}
	else {
		inventoryMessage = "You are not holding anything!";
	}
}


//unlock door function to check if current item id matches the door id
void UnlockDoor(Item& item, Door& door) {

	if (door.isOpen) {
		//std::cout << door.name << " is already unlocked" << "\n"; //check if working, maybe need to change to display message on game screen
		return;
	}

	if (item.isPickedUp && item.id == door.id) { //check if isPickedUP = true and item id matches door id

		door.isOpen = true;

		if (inventoryItem == &redKey) {
			redkey_scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//do similar case for green key
		if (inventoryItem == &greenKey) {
			greenkey_scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//same for blue key
		if (inventoryItem == &blueKey) {
			bluekey_scale = 0.f; //visually disappear
			inventoryItem->isPickedUp = false; //reset that item status
		}

		//display message after key has been used to unlock door
		inventoryMessage = "Inventory: Empty";
		//std::cout << door.name << " UNLOCKED" << "\n";

		inventoryItem = nullptr; //set the inventory back to empty
	}
	else {
		std::cout << "Invalid key, find the correct key for this door" << "\n";
	}
}