//---------------------------------------------------------
// credits.cpp
// Code for credits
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

#include "pch.h"

namespace{
	s8 Font = 0;
	s32 mouseX, mouseY;

	Timer* timer;
	Timer* timer2;
	Timer* timer3;
	Timer* timer4;

	AEGfxVertexList* rect_mesh = nullptr;
	AEGfxTexture* teamTex = nullptr;
	AEGfxTexture* nameTex = nullptr;
	AEGfxTexture* facultyTex = nullptr;
	AEGfxTexture* execTex = nullptr;

	f64 dt;
	float game_width = 0.f;
	float game_height = 0.f;
}
void CreditsInit()
{
	timer = new Timer();
	timer2 = new Timer();
	timer3 = new Timer();
	timer4 = new Timer();

	dt = AEFrameRateControllerGetFrameTime();
	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	teamTex = AEGfxTextureLoad("Assets/Images/team.png");
	nameTex = AEGfxTextureLoad("Assets/Images/teamname.png");
	facultyTex = AEGfxTextureLoad("Assets/Images/faculty.png");
	execTex = AEGfxTextureLoad("Assets/Images/executives.png");

	Font = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);

	AEGfxMeshStart();
	AEGfxTriAdd(
		-0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

	AEGfxTriAdd(
		0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
		0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
		-0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
	rect_mesh = AEGfxMeshEnd();
}

void CreditsUpdate()
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	timer->set(1.5); 
	timer->update(dt);
	timer->check();

	timer2->set(3);
	timer2->update(dt);
	timer2->check();

	timer3->set(5.5);
	timer3->update(dt);
	timer3->check();

	timer4->set(8);
	timer4->update(dt);
	timer4->check();

	if (timer->times_up == false)
	{
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
		AEGfxSetTransparency(1.0f);

		AEMtx33 splash_scale = { 0 };
		AEMtx33Scale(&splash_scale, game_width, game_height);
		AEGfxSetTransform(splash_scale.m);

		AEGfxTextureSet(teamTex, 0.f, 0.f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	}
	else if (timer2->times_up == false)
	{
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
		AEGfxSetTransparency(1.0f);

		AEMtx33 splash_scale = { 0 };
		AEMtx33Scale(&splash_scale, game_width, game_height);
		AEGfxSetTransform(splash_scale.m);

		AEGfxTextureSet(nameTex, 0.f, 0.f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	}
	else if (timer3->times_up == false)
	{
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
		AEGfxSetTransparency(1.0f);

		AEMtx33 splash_scale = { 0 };
		AEMtx33Scale(&splash_scale, game_width, game_height);
		AEGfxSetTransform(splash_scale.m);

		AEGfxTextureSet(facultyTex, 0.f, 0.f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	}
	else
	{
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
		AEGfxSetColorToAdd(0.0f, 0.0f, 0.0f, 0.0f);
		AEGfxSetBlendMode(AE_GFX_BM_BLEND);
		AEGfxSetTransparency(1.0f);

		AEMtx33 splash_scale = { 0 };
		AEMtx33Scale(&splash_scale, game_width, game_height);
		AEGfxSetTransform(splash_scale.m);

		AEGfxTextureSet(execTex, 0.f, 0.f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	}


	if(timer4->times_up || AEInputCheckTriggered(AEVK_LBUTTON) || AEInputCheckTriggered(AEVK_RBUTTON) 
		|| AEInputCheckTriggered(AEVK_ESCAPE) || AEInputCheckTriggered(AEVK_SPACE) )
		ChangeState(MenuInit, MenuUpdate, MenuExit);

}

void CreditsExit()
{
	delete timer;
	delete timer2;
	delete timer3;
	delete timer4;

    AEGfxDestroyFont(Font);

	AEGfxMeshFree(rect_mesh);

	AEGfxTextureUnload(teamTex);
	AEGfxTextureUnload(nameTex);
	AEGfxTextureUnload(facultyTex);
	AEGfxTextureUnload(execTex);
}