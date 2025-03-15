#pragma once

class Entity_Manager;

void GuardMovement(Entity* guard);
void ChangeDirectionRandomly(Entity* guard);

void DrawVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, const AEVec2& pos, f32 radius, f32 visionDirection, bool isPlayerInCone, Entity* enemy);
void DrawStaticVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* entity);
void DrawRotatingVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* entity);

