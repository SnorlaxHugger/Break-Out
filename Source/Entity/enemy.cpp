#include "pch.h"
#include <algorithm>
#include <set>
#include <chrono>


bool enemyInitialized = false; 

//////////////////////// GUARD MOVEMENT //////////////////////////

void GuardMovement(Entity* guard) {
	f32 speedDelta = 200.f;
	f32 dt = (f32)AEFrameRateControllerGetFrameTime();

	f32 deltaX = 0.f;
	f32 deltaY = 0.f;

	if (guard->visionDirection == SetRotation(RIGHT)) {
		deltaX += speedDelta * dt;
	}

	else if (guard->visionDirection == SetRotation(LEFT)) {
		deltaX -= speedDelta * dt;
	}
	else if (guard->visionDirection == SetRotation(DOWN)) {
		deltaY -= speedDelta * dt;
	}
	else if (guard->visionDirection == SetRotation(UP)) {
		deltaY += speedDelta * dt;
	}

	if (CanEnemyMove(currentMap, deltaX, deltaY, guard)) {
		guard->pos.x += deltaX;
		guard->pos.y += deltaY;
	}
	else {
		ChangeDirectionRandomly(guard);
	}
}

void ChangeDirectionRandomly(Entity* guard) {
	// Seed the random number generator
	static bool seeded = false;
	if (!seeded) {
		srand(static_cast<unsigned int>(time(0)));
		seeded = true;
	}

	float currentDir = guard->visionDirection;
	while (true) {
		int dir = rand() % 4; // 0: Right, 1: Left, 2: Down, 3: Up
		float newDir = SetRotation(static_cast<Direction>(dir));

		// If the new direction is different from the current direction
		if (newDir != currentDir) {
			guard->visionDirection = newDir;
			break;
		}
	}
}

void moveEnemy(Entity* e, f32 normX, f32 normY, f32 speed, f32 dt)
{
	f32 deltaX = 0.f;
	f32 deltaY = 0.f;
	deltaX += normX * dt;
	deltaY += normY * dt;
	if (CanEnemyMove(currentMap, deltaX, deltaY, e))
	{
		e->pos.x += normX * speed * dt;
		e->pos.y += normY * speed * dt;
	}
}


////////////////////////// Draw Vision Cone //////////////////////////

void DrawStaticVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity_Manager* entity_manager) {
	for (Entity* guard : entity_manager->entities) {
		if (!guard->isPlayer) {
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			float rotation = guard->visionDirection;

			// Set the position and radius of the vision cone
			AEVec2 pos = guard->pos;
			f32 radius = 100.0f;

			bool isPlayerInCone = IsPlayerInVisionCone(pos, guard->visionDirection, radius);
			SetVisionConeColor(isPlayerInCone);

			// Transform and draw the vision cone
			AEMtx33 scale, tran, rotate;
			AEMtx33Scale(&scale, radius, radius);
			AEMtx33Rot(&rotate, rotation); // Rotate to face the guard's vision direction
			AEMtx33Trans(&tran, pos.x, pos.y);

			AEMtx33Concat(&visionConeTransforms[0], &rotate, &scale);
			AEMtx33Concat(&visionConeTransforms[0], &tran, &visionConeTransforms[0]);

			AEGfxSetTransform(visionConeTransforms[0].m);
			AEGfxMeshDraw(visionConeMesh, AE_GFX_MDM_TRIANGLES);
		}
	}
}

void DrawRotatingVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity_Manager* entity_manager) {
	for (Entity* guard : entity_manager->entities) {
		if (!guard->isPlayer && guard->exposed) {
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			// Calculate the current rotation angle

			f32 rotation = GetRotationAngle(guard->visionDirection);

			// Set the position and radius of the vision cone
			AEVec2 pos = guard->pos;
			f32 radius = 100.0f;

			// Update the vision direction to reflect the current rotation
			f32 visionDirection = rotation;

			bool isPlayerInCone = IsPlayerInVisionCone(pos, visionDirection, radius);
			SetVisionConeColor(isPlayerInCone);
			
			// Transform and draw the vision cone
			AEMtx33 scale, tran, rotate;
			AEMtx33Scale(&scale, radius, radius);
			AEMtx33Rot(&rotate, rotation); // Rotate to face the guard's vision direction
			AEMtx33Trans(&tran, pos.x, pos.y);

			AEMtx33Concat(&visionConeTransforms[0], &rotate, &scale);
			AEMtx33Concat(&visionConeTransforms[0], &tran, &visionConeTransforms[0]);

			AEGfxSetTransform(visionConeTransforms[0].m);
			AEGfxMeshDraw(visionConeMesh, AE_GFX_MDM_TRIANGLES);
		}
	}
}