//---------------------------------------------------------
// spriteManager.h
// implementation of sprite manager
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu )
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

#pragma once

class sprite {
public:
	const char* filename;
	u32 spritesheet_rows, spritesheet_cols, spritesheet_max_sprites, current_sprite_index;
	f32 sprite_uv_width, sprite_uv_height;
	f32 animation_timer, animation_duration_per_frame, current_sprite_uv_offset_x, current_sprite_uv_offset_y;
	AEGfxVertexList* pMesh;
	AEGfxTexture* pTex;

	~sprite() // Dtor
	{
		AEGfxMeshFree(pMesh);
		AEGfxTextureUnload(pTex);
	}

	// Ctor
	sprite(const char* filename,
		u32 rows,
		u32 cols,
		u32 max_sprites,
		f32 animation_timer,
		f32 animation_duration_per_frame,
		u32 current_sprite_index,
		f32 current_sprite_uv_offset_x,
		f32 current_sprite_uv_offset_y,
		AEGfxVertexList* pMesh,
		AEGfxTexture* pTex
	) :
		filename{ filename },
		spritesheet_rows{ rows },
		spritesheet_cols{ cols },
		spritesheet_max_sprites{ max_sprites },
		animation_timer{ animation_timer },
		animation_duration_per_frame{ animation_duration_per_frame },
		current_sprite_index{ current_sprite_index },
		current_sprite_uv_offset_x{ current_sprite_uv_offset_x },
		current_sprite_uv_offset_y{ current_sprite_uv_offset_y },
		pMesh{ pMesh }, pTex{ pTex }
	{ 
		/*std::cout << "ctor called!\n";*/ 
		sprite_uv_width = 1.f / cols;
		sprite_uv_height = 1.f / rows;
	};

	void add(AEGfxVertexList* mesh, AEGfxTexture* tex)
	{
		pMesh = mesh;
		pTex = tex;
	};

};


class spriteManager{
public:
	std::vector<std::pair<std::string, sprite*>> spriteList; // name of sprite | sprite ptr
	enum Dir { UP, DOWN, LEFT, RIGHT, IDLE };

	// no ctor

	~spriteManager()
	{
		//std::cout << "dtor called!\n";
		for (std::pair<std::string, sprite*> s : spriteList)
			delete s.second;
	}

	//sprite_name is liek a string key 
	void load(const char* filename, std::string sprite_name, 
		u32 rows,
		u32 cols,
		u32 max_sprites,
		f32 animation_timer = 0.f,
		f32 animation_duration_per_frame = 0.1f,
		u32 current_sprite_index = 0,
		f32 current_sprite_uv_offset_x = 0.f,
		f32 current_sprite_uv_offset_y = 0.f
	) {
		sprite* newSprite = new sprite( filename,
			rows, cols, max_sprites,
			animation_timer, animation_duration_per_frame,
			current_sprite_index, current_sprite_uv_offset_x, current_sprite_uv_offset_y, nullptr, nullptr
		);

		// gif mesh
		AEGfxMeshStart();
		AEGfxTriAdd(
			-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, newSprite->sprite_uv_height, // bottom left
			0.5f, -0.5f, 0xFFFFFFFF, newSprite->sprite_uv_width, newSprite->sprite_uv_height, // bottom right 
			-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);  // top left

		AEGfxTriAdd(
			0.5f, -0.5f, 0xFFFFFFFF, newSprite->sprite_uv_width, newSprite->sprite_uv_height, // bottom right 
			0.5f, 0.5f, 0xFFFFFFFF, newSprite->sprite_uv_width, 0.0f,   // top right
			-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);  // bottom left
		AEGfxVertexList* pMesh = AEGfxMeshEnd();
		AEGfxTexture* pTex = AEGfxTextureLoad(newSprite->filename);

		newSprite->add(pMesh, pTex);
		spriteList.push_back({sprite_name, newSprite});
	}

	//sprite_name is liek a string key 
	// XY pos is middle (0,0) and top left is (-800, 450) 
	void play(std::string sprite_name, f64 dt, f32 width, f32 height, f32 x = 0.f, f32 y = 0.f, Dir dir = IDLE)
	{
		if (dir == LEFT)
			width = -width;

		for (std::pair<std::string, sprite*>& s : spriteList)
		{
			sprite* Sprite = s.second;
			if (sprite_name == s.first)
			{
				AEGfxSetBlendMode(AE_GFX_BM_BLEND);
				AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);

				Sprite->animation_timer += (f32)(dt);
				if (Sprite->animation_timer >= Sprite->animation_duration_per_frame) {
					// When the time is up go to the next sprite.

					Sprite->animation_timer = 0;

					// Calculate the next sprite UV
					Sprite->current_sprite_index = ++Sprite->current_sprite_index % Sprite->spritesheet_max_sprites;

					u32 current_sprite_row = Sprite->current_sprite_index / Sprite->spritesheet_cols;
					u32 current_sprite_col = Sprite->current_sprite_index % Sprite->spritesheet_cols;

					Sprite->current_sprite_uv_offset_x = Sprite->sprite_uv_width * current_sprite_col;
					Sprite->current_sprite_uv_offset_y = Sprite->sprite_uv_height * current_sprite_row;
				}

				// TRS
				AEGfxTextureSet(Sprite->pTex, Sprite->current_sprite_uv_offset_x, Sprite->current_sprite_uv_offset_y);
				AEMtx33 scale = { 0 };
				AEMtx33Scale(&scale, width * 2.f, height * 2.f);
				AEMtx33 translate = { 0 };
				AEMtx33Trans(&translate, x, y);
				AEMtx33 transform = { 0 };
				AEMtx33Concat(&transform, &translate, &scale);

				AEGfxSetTransform(transform.m);
				AEGfxMeshDraw(Sprite->pMesh, AE_GFX_MDM_TRIANGLES);
			}
		}

	}

	void handlePlayer(f64 dt)
	{
		if (AEInputCheckCurr(AEVK_W))
			play("playerRun", dt, player->radius, player->radius, player->pos.x, player->pos.y, UP);
		else if (AEInputCheckCurr(AEVK_A))
			play("playerRun", dt, player->radius, player->radius, player->pos.x, player->pos.y, LEFT);
		else if (AEInputCheckCurr(AEVK_S))
			play("playerRun", dt, player->radius, player->radius, player->pos.x, player->pos.y, DOWN);
		else if (AEInputCheckCurr(AEVK_D))
			play("playerRun", dt, player->radius, player->radius, player->pos.x, player->pos.y, RIGHT);
		else // play idle
			play("playerIdle", dt, player->radius, player->radius, player->pos.x, player->pos.y, IDLE);
	}

	void handleEnemy(Entity* e, f64 dt)
	{
		f32 dx = player->pos.x - e->pos.x;
		f32 dy = player->pos.y - e->pos.y;
		
		Dir enemyDir;
		if (fabs(dx) > fabs(dy))
			enemyDir = (dx > 0) ? RIGHT : LEFT;
		else
			enemyDir = (dy > 0) ? UP : DOWN;

		e->radius = 10.f;
		play("enemyRun", dt, e->radius, e->radius, e->pos.x, e->pos.y, enemyDir);
		//play("enemyIdle", dt, e->radius, e->radius, e->pos.x, e->pos.y, IDLE);
	}

	void afkEnemy(Entity* e, f64 dt)
	{
		e->radius = 10.f;
		play("enemyIdle", dt, e->radius, e->radius, e->pos.x, e->pos.y, IDLE);
	}

	void moveBwtNodes(Entity* e, Entity* p, Graph* graph, int dstNodeID, s8& font, f32 dt)
	{
		std::pair<int, f32> src = graph->link_Entity(e->pos, false, font);
		std::pair<int, f32> dst = { dstNodeID, 0.f };
		graph->AStar(src, dst, e, dt, p);
	}


	/*  list of sprite names XD cos i have goldfish memory
	* 
	*	kurukuru  <---- testing sprite
	*	playerRun <---- player running sprite
	*	playerIdle <--- player idle sprite
	*	enemyRun <---- enemy running sprite
	*	enemyIdle <--- enemy idle sprite
	* 
	*/

};
