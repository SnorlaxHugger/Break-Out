#pragma once

struct Vent {
	AEVec2 position1;  // coords for the 1st vent
	f32 scale;		   // scale of the vent
	AEVec2 position2;  // coords for the 2nd vent 
};

struct Ability_Item {
	AEVec2 position;   // coords for item
	f32 scale;		   // scale of the item
	bool status;	   // if status = true, item is in used, if status = false, item is not in use
};

struct Object {
	AEVec2 position;   // coords for object to hid in
	f32 scale;		   // scale of the object
	bool status;	   // if status = true, object is in used, if status = false, object is not in use
};

void UseVent(Entity* player, Vent& vent, Ability_Item& item1, bool& screwdriver_state);
void hiding(Entity* player, AEVec2 BoxXY, f32 box_scale, bool& box_state);