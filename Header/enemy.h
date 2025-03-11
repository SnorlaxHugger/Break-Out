#pragma once

class Entity_Manager;

void GuardMovement(Entity* guard);
void ChangeDirectionRandomly(Entity* guard);

void DrawStaticVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* entity);
void DrawRotatingVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity* entity);


