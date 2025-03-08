#pragma once

struct Enemy {
	AEVec2 position;
	f32 radius;

	// Function to calculate diameter
	f32 diameter() const {
		return radius * 2;
	}
};

typedef enum {
	RIGHT,
	LEFT,
	UP,
	DOWN
} Direction;

class Entity_Manager;

float SetRotation(Direction dir);

void InitEnemy(Entity_Manager* entity_manager, const std::string& mapFilePath);
void ParseMapFile(std::ifstream& file, std::vector<std::pair<int, int>>& paths, std::vector<std::pair<int, int>>& cctvs);
void InitGuards(Entity_Manager* entity_manager, const std::vector<std::pair<int, int>>& paths);
void InitCCTVs(Entity_Manager* entity_manager, const std::vector<std::pair<int, int>>& cctvs);

void InitTestMode(Entity_Manager* entity_manager, int numGuards);

void DrawEnemyPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms, Entity_Manager* entity_manager);
void UpdateGuards(Entity_Manager* entity_manager, const std::vector<std::vector<char>>& map);
void SetVisionConeColor(bool isInside);
void DrawStaticVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity_Manager* entity_manager);
float GetRotationAngle(f32 enemyDirection);
void DrawRotatingVisionCone(AEGfxVertexList* visionConeMesh, AEMtx33* visionConeTransforms, Entity_Manager* entity_manager);

void moveEnemy(Entity* e, f32 normX, f32 normY, f32 speed, f32 dt);