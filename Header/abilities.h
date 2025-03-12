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
const int MAX_VENTS = 2;  // 4 vent in game
extern Vent vents[MAX_VENTS];
extern Vent vents2[MAX_VENTS];

const int MAX_OBJECT = 2;  // 4 vent in game
extern Ability_Item screwdriver[MAX_OBJECT];
extern Ability_Item screwdriver2[MAX_OBJECT];
extern Ability_Item towels[MAX_OBJECT];

extern Object chest;
extern Object box;

void UseVent(Vent& vent, Ability_Item& item, Entity_Manager* entity_manager);
void hiding(Object& chest);
void drop_ability_item(Ability_Item& item);
void cover_cctv(Object& towel);
void resetAbility();