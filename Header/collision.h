#ifndef COLLISION_H
#define COLLISION_H

#include "pch.h"

//bool CheckCollision(const Player* player, const Map* map, float deltaX, float deltaY);
bool CanMove(const Map* map, float deltaX, float deltaY, Entity_Manager* entitymanager, Graph* graph);
bool CanEnemyMove(const Map* map, float deltaX, float deltaY, Entity* enemy);

#endif // COLLISION_H
