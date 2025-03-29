//---------------------------------------------------------
// enemy.cpp
// Code for enemy
// 
//  Author: Lee Hwee Min ( l.hweemin@digipen.edu )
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

//////////////////////// GUARD MOVEMENT //////////////////////////

void GuardMovement(Entity* guard) {
	f32 speedDelta = 50.f;
	f32 dt = (f32)AEFrameRateControllerGetFrameTime();

	f32 deltaX = 0.f;
	f32 deltaY = 0.f;

	if (guard->visionDirection == GetAngleFromDirection(RIGHT)) {
		deltaX += speedDelta * dt;
	}

	else if (guard->visionDirection == GetAngleFromDirection(LEFT)) {
		deltaX -= speedDelta * dt;
	}
	else if (guard->visionDirection == GetAngleFromDirection(DOWN)) {
		deltaY -= speedDelta * dt;
	}
	else if (guard->visionDirection == GetAngleFromDirection(UP)) {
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

	Direction currentDir = GetDirectionFromAngle(guard->visionDirection);

	for (int attempts = 0; attempts < 4; attempts++) {
		int dir = rand() % 4; // 0: Right, 1: Left, 2: Down, 3: Up
		Direction newDir = static_cast<Direction>(dir);

		if (newDir != currentDir) {
			guard->visionDirection = GetAngleFromDirection(newDir);
		}
	}
}

////////////////////////// Draw Vision Cone //////////////////////////

void DrawVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, const AEVec2& pos, f32 radius, f32 visionDirection, bool isPlayerInCone, Entity* enemy) {
	AEGfxSetRenderMode(AE_GFX_RM_COLOR);

	// Set the vision cone color based on player detection && if is disabled
	SetVisionConeColor(isPlayerInCone, enemy);

	// Transform and draw the vision cone
	AEMtx33 scale, tran, rotate;
	AEMtx33Scale(&scale, radius, radius);
	AEMtx33Rot(&rotate, visionDirection); // Rotate to face the vision direction
	AEMtx33Trans(&tran, pos.x, pos.y);

	AEMtx33Concat(&visionConeTransforms[0], &rotate, &scale);
	AEMtx33Concat(&visionConeTransforms[0], &tran, &visionConeTransforms[0]);

	AEGfxSetTransform(visionConeTransforms[0].m);
	AEGfxMeshDraw(visionConeMesh, AE_GFX_MDM_TRIANGLES);
}

void DrawStaticVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* guard) {
	
	// Set the position and radius of the vision cone
	AEVec2 pos = guard->pos;
	f32 radius = (!guard->isCCTV) ? 100.0f : 120.0f;
	
	bool isPlayerInCone = IsPlayerInVisionCone(pos, guard->visionDirection, radius);
	if (isPlayerInCone && !guard->isDisabled) {
		// If player is in the cone, guard's vision direction will face the player
		AEVec2 dirToPlayer = { (player->pos.x - pos.x), (player->pos.y - pos.y) };
		guard->visionDirection = atan2(dirToPlayer.y, dirToPlayer.x);
	}
	else{
		// If the player is not in the cone, snap the vision direction to the nearest discrete direction (UP, DOWN, LEFT, RIGHT)
		Direction snappedDir = GetDirectionFromAngle(guard->visionDirection);
		guard->visionDirection = GetAngleFromDirection(snappedDir);
	}

	DrawVisionCone(visionConeMesh, visionConeTransforms, pos, radius, guard->visionDirection, isPlayerInCone, guard);
}

void DrawRotatingVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* cctv) {
	if (cctv->exposed && !cctv->isDisabled) {

		// Calculate the current rotation angle
		f32 visionDirection = GetRotationAngle(cctv->visionDirection);

		// Set the position and radius of the vision cone
		AEVec2 pos = cctv->pos;
		f32 radius = 120.0f;

		bool isPlayerInCone = IsPlayerInVisionCone(pos, visionDirection, radius);
		DrawVisionCone(visionConeMesh, visionConeTransforms, pos, radius, visionDirection, isPlayerInCone, cctv);
	}
}