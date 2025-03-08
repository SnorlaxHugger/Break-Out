#pragma once

class Entity_Manager;

void GuardMovement(Entity* guard);
void ChangeDirectionRandomly(Entity* guard);
void moveEnemy(Entity* e, f32 normX, f32 normY, f32 speed, f32 dt);

void DrawStaticVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* entity);
void DrawRotatingVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* entity);


