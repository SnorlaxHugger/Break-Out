#include "pch.h"
#include <algorithm>
#include <set>
#include <chrono>

Enemy enemy;
bool enemyInitialized = false; 

float SetRotation(Direction dir) {
	switch (dir) {
	case RIGHT:
		return 0.0f;
	case LEFT:
		return 3.1415926f;
	case UP:
		return 3.1415926f / 2;
	case DOWN:
		return 3 * 3.1415926f / 2;
	default:
		return 0.0f;
	}
}

void InitEnemy(Entity_Manager* entity_manager, const std::string& mapFilePath) {
	std::ifstream file(mapFilePath);
	if (!file.is_open()) {
		InitTestMode(entity_manager, 3); // Init 3 guards in test mode
		return;
	}
	if (!enemyInitialized) {
		std::vector<std::pair<int, int>> paths;
		std::vector<std::pair<int, int>> cctvs;
		ParseMapFile(file, paths, cctvs);
		file.close();

		InitGuards(entity_manager, paths);
		InitCCTVs(entity_manager, cctvs);

		enemyInitialized = true;
	}
}


void ParseMapFile(std::ifstream& file, std::vector<std::pair<int,int>>& paths, std::vector<std::pair<int,int>>& cctvs) {
	std:: string line;
	int row = 0;

	while (std::getline(file, line)) {
		for (int col = 0; col < line.length(); ++col) {
			if (line[col] == '0') {
				paths.emplace_back(row, col);
			}
			else if (line[col] == 'C') {
				cctvs.emplace_back(row, col);
			}
		}
		++row;
	}
}

void InitGuards(Entity_Manager* entity_manager, const std::vector<std::pair<int, int>>& paths) {
	std::set<int> rowsWithZeros;
	for (const auto& path : paths) {
		rowsWithZeros.insert(path.first);
	}

	int guardCount = 0;
	for (int row : rowsWithZeros) {
		for (int i = 0; i < 3; ++i) { // Spawn 3 guards per row
			AEVec2 pos = { (i * 100.f) + 100.f, row * 50.f }; // Example scaling and positioning
			guardCount++;
			int guardID = entity_manager->add(guardCount, false, pos, 25.f, SetRotation(RIGHT));
			UNREFERENCED_PARAMETER(guardID);
			//Entity* newGuard = entity_manager->getEntityById(guardID);
		}
	}	
}

void InitCCTVs(Entity_Manager* entity_manager, const std::vector<std::pair<int, int>>& cctvs) {
	int entityCount = entity_manager->numOfEntities();
	for (const auto& cctv : cctvs) {
		AEVec2 pos = { cctv.second * 50.f, cctv.first * 50.f }; // Example scaling
		entityCount++;
		entity_manager->add(entityCount, false, pos, 25.f, SetRotation(DOWN)); // CCTV as non-playable entity
	}
}

void InitTestMode(Entity_Manager* entity_manager, int numGuards) {
	for (int i = 1; i < numGuards + 1; ++i) {
		AEVec2 pos = { static_cast<float>(i * 100), 100.f }; // Example positions
		int guardID = entity_manager->add(i + 1, false, pos, 25.f, SetRotation(RIGHT));
		UNREFERENCED_PARAMETER(guardID);
		//Entity* newGuard = entity_manager->getEntityById(guardID);
	}
}

void DrawEnemyPosition(AEGfxVertexList* circleMesh, AEMtx33* circleTransforms, Entity_Manager* entity_manager) {
	for (Entity* guard : entity_manager->entities) {
		if (!guard->isPlayer && guard->exposed) {
			AEGfxSetRenderMode(AE_GFX_RM_COLOR);
			AEGfxSetColorToMultiply(1.f, 0.016f, 0.016f, 1.f); // Red Color

			AEMtx33 scale, tran, rot;
			AEMtx33Scale(&scale, guard->diameter(), guard->diameter());
			AEMtx33Rot(&rot, guard->visionDirection);
			AEMtx33Trans(&tran, guard->pos.x, guard->pos.y);
			AEMtx33Concat(&circleTransforms[1], &rot, &scale);
			AEMtx33Concat(&circleTransforms[1], &tran, &circleTransforms[1]);

			AEGfxSetTransform(circleTransforms[1].m);
			AEGfxMeshDraw(circleMesh, AE_GFX_MDM_TRIANGLES);
		}
	}
}


void UpdateGuards(Entity_Manager* entity_manager, const std::vector<std::vector<char>>& map) {
	f32 deltaTime = (f32)AEFrameRateControllerGetFrameTime();

	for (Entity* guard : entity_manager->entities) {
		if (!guard->isPlayer) {
			//int row = static_cast<int>(guard->pos.y / 50.f);
			//int col = static_cast<int>(guard->pos.x / 50.f);

			// Calculate the next position
			float nextPosX = guard->pos.x + cos(guard->visionDirection) * 100.0f * deltaTime;
			float nextPosY = guard->pos.y + sin(guard->visionDirection) * 100.0f * deltaTime;
			int nextRow = static_cast<int>(nextPosY / 50.f);
			int nextCol = static_cast<int>(nextPosX / 50.f);

			// Check if the next position is within the path '0'
			if (nextRow >= 0 && nextRow < map.size() && nextCol >= 0 && nextCol < map[nextRow].size() && map[nextRow][nextCol] == '0') {
				guard->pos.x = nextPosX;
				guard->pos.y = nextPosY;
			}
			else {
				// Change direction if next position is not '0'
				guard->visionDirection = 180.0f - guard->visionDirection;
			}

			// Boundary check: Reverse direction upon hitting the boundary
			if (guard->pos.x <= -800.0f || guard->pos.x >= 800.0f) {
				guard->visionDirection = 3.1415927f - guard->visionDirection; // pi radians = 180 degrees
			}

			if (guard->pos.y <= -450.0f || guard->pos.y >= 450.0f) {
				guard->visionDirection = -guard->visionDirection;
			}

			// Check for collisions with other guards
			for (Entity* otherGuard : entity_manager->entities) {
				if (!otherGuard->isPlayer && otherGuard != guard) {
					float dx = guard->pos.x - otherGuard->pos.x;
					float dy = guard->pos.y - otherGuard->pos.y;
					float distance = std::sqrt(dx * dx + dy * dy);

					if (distance < 2 * guard->radius) {
						// Adjust positions to avoid overlap
						float overlap = 2 * guard->radius - distance;
						float adjustmentX = (dx / distance) * overlap / 2;
						float adjustmentY = (dy / distance) * overlap / 2;

						guard->pos.x += adjustmentX;
						guard->pos.y += adjustmentY;
						otherGuard->pos.x -= adjustmentX;
						otherGuard->pos.y -= adjustmentY;

						// Change directions
						guard->visionDirection = 180.0f - guard->visionDirection;
						otherGuard->visionDirection = 180.0f - otherGuard->visionDirection;
					}
				}
			}
		}
	}
}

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

float GetRotationAngle(f32 enemyDirection) {
	using namespace std::chrono;
	auto now = steady_clock::now().time_since_epoch();
	f32 seconds = duration_cast<duration<float>>(now).count();
	// Calculate a rotation angle that oscillates between -45 and +45 degrees
	return enemyDirection + std::sin(seconds * 0.5f) * 0.785392f; // 0.785392f is pi/2 (45 degrees in radians)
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
