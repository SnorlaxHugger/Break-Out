//---------------------------------------------------------
// items.h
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

#pragma once

//==================================================//
// File brief:
// Contains the item declarations of functions and
// variables relating to the items and doors
//==================================================//

//enum to contain the unique id for each key
enum ItemID {
	ITEM_NONE = 0,
	ITEM_RED_KEY = 1,
	ITEM_GREEN_KEY = 2,
	ITEM_BLUE_KEY = 3,
	ITEM_SCREWDRIVER = 4,
	ITEM_TOWEL = 5,
	ITEM_ORANGE_KEY = 6,
	ITEM_YELLOW_KEY = 7,
	ITEM_BROWN_KEY = 8,
	ITEM_WHITE_KEY = 9,
	ITEM_PURPLE_KEY = 10

};

//enum to contain the unique id for each door
enum DoorID {
	DOOR_NONE = 0,
	DOOR_RED = 1,
	DOOR_GREEN = 2,
	DOOR_BLUE = 3,
	DOOR_ORANGE = 6,
	DOOR_YELLOW = 7,
	DOOR_BROWN = 8,
	DOOR_WHITE = 9,
	DOOR_PURPLE = 10,
	DOOR_CYAN = 11,
	DOOR_GREY = 12

};

//struct to contain item members
struct Item {
	std::string name;   // Name of the item (will be used to display in game message on screen)
	bool isPickedUp;    // Whether the player is holding it
	ItemID id;			// Unique item ID to check if it matches the door ID
	AEVec2 pos;
	f32 scale;
};

//struct to contain door members
struct Door {
	std::string name; // Name of the door (Etc. "Red Door", will be used to display in game message on screen)
	bool isOpen;	  // Status of the door, if it is current opened(true) or closed(false)
	DoorID id;		  // Unique door ID to check if it matches with the item ID
	AEVec2 pos;
	f32 scale;
};



//==================================================//
//Variable declarations for things relating to items//
//==================================================//

extern std::string inventoryMessage; //  string to contain the current status of the item in inventory (etc. Empty when inventoryItem == nullptr)
									 //  Used to display in game message on screen
extern Item* inventoryItem;			 //  Pointer to the item struct (The one item the player can hold at a time)
extern std::string DoorMessage;

//Keys
extern Item redKey;					 //  Declaration of Item struct named redKey
extern Item greenKey;
extern Item blueKey;
extern Item screwDriver;
extern Item towel;
extern Item orangeKey;
extern Item yellowKey;
extern Item brownKey;
extern Item whiteKey;
extern Item purpleKey;



//doors
extern Door redDoor;
extern Door greenDoor;
extern Door blueDoor;
extern Door orangeDoor;
extern Door yellowDoor;
extern Door brownDoor;
extern Door whiteDoor;
extern Door purpleDoor;
extern Door cyanDoor;
extern Door greyDoor;




extern f32 screwdriver_scale;		 //  Declaration of screwdriver_scale
extern f32 towel_scale;




//==================================================//
//Functions Declaration for things relating to items//
//==================================================//

// Brief: 
// Picks up item if inventory is empty (inventoryItem == nullptr)
// Visually displays item and inventory message on the game screen
void PickUpItem(Item& item, f32& itemX, f32& itemY, f32& itemScale, Entity_Manager* em);


// Brief:
// Drops item if inventory is not empty (etc. inventoryItem == &redKey)
// Visually displays dropped item and inventory message on game screen
void DropItem(Entity_Manager* em); //AEVec2& towelXY, AEVec2& screwdriverXY, AEVec2& redKeyXY, AEVec2& greenKeyXY, AEVec2& blueKeyXY

// Brief:
// Checks if current item ID in inventory matches door ID
// Door "eats" the key if it matches
void UnlockDoor(Item& item, Door& door);

void resetItem();

