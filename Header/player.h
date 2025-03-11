#pragma once
#include "pch.h"
#include "map.h"

class Entity_Manager;
class Entity;
class Graph;

void InitPlayer(Entity_Manager* entity_manager);
void PlayerControl(const Map* map, Entity_Manager* entitymanager, Graph* graph);

extern Entity* player; // Declare the global player pointer
