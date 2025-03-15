#pragma once

struct Vent {
	AEVec2 position1;  // coords for the 1st vent
	f32 scale;		   // scale of the vent
	AEVec2 position2;  // coords for the 2nd vent 
	bool in_use;
};

struct Ability_Item {
	AEVec2 position;   // coords for item
	f32 scale;		   // scale of the item
	bool in_use;	   // if status = true, item is in used, if status = false, item is not in use
};

struct Object {
	AEVec2 position;   // coords for object to hid in
	f32 scale;		   // scale of the object
	bool in_use;	   // if status = true, object is in used, if status = false, object is not in use
};

//vent array
const int MAX_VENTS = 6;  // 6 vent in game
extern Vent vents[MAX_VENTS];

const int MAX_ITEM = 6;  // 6 item in game
extern Ability_Item screwdriver[MAX_ITEM];
extern Ability_Item towels[MAX_ITEM];

const int MAX_OBJECT = 6;
extern Object chest[MAX_OBJECT];
extern Object box[MAX_OBJECT];

extern bool cctv_checker;

void UseVent(Vent& vent, Ability_Item& item, Entity_Manager* entity_manager);
void hiding(Object& chest);
void drop_ability_item(Ability_Item& item);
void cover_cctv(Ability_Item& item, Entity_Manager* entity_manager);
void resetAbility();