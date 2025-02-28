#pragma once

enum ItemID {
	ITEM_NONE = 0,
	ITEM_RED_KEY = 1,
	ITEM_GREEN_KEY = 2,
	ITEM_BLUE_KEY = 3
};

enum DoorID {
	DOOR_NONE = 0,
	DOOR_RED = 1,
	DOOR_GREEN = 2,
	DOOR_BLUE = 3
};

struct Item {
	std::string name;   // Name of the item
	bool isPickedUp;    // Whether the player is holding it
	ItemID id;//maybe add an ID to check if it matches the door ID?
};

struct Door {
	std::string name;
	bool isOpen;
	DoorID id;
};

extern std::string inventoryMessage;
extern Item* inventoryItem;  // The one item the player can hold

extern Item redKey;
extern Item greenKey;
extern Item blueKey;
extern Item screwDriver;

extern f32 screwdriver_scale;
extern f32 redkey_scale;
extern f32 greenkey_scale;
extern f32 bluekey_scale;

void PickUpItem(Item& item, f32& itemX, f32& itemY, f32& itemScale);
void DropItem(AEVec2& screwdriverXY, AEVec2& redKeyXY, AEVec2& greenKeyXY, AEVec2& blueKeyXY, Player& player);
void UnlockDoor(Item& item, Door& door);