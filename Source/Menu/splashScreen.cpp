#include "pch.h"

namespace{
	s8 Font = 0;
	s32 mouseX, mouseY;

	Timer* timer;
	Timer* timer2;

	AEGfxVertexList* rect_mesh = nullptr;
	AEGfxTexture* splashTex = nullptr;

	f64 dt;
	float game_width = 0.f;
	float game_height = 0.f;
}
void SplashScreenInit()
{
	timer = new Timer();
	timer2 = new Timer();

	dt = AEFrameRateControllerGetFrameTime();
	game_width = static_cast<float>(AEGfxGetWindowWidth());
	game_height = static_cast<float>(AEGfxGetWindowHeight());

	//splashTex = AEGfxTextureLoad("Assets/Images/DigiPen_Singapore_WEB_RED.png");
	splashTex = AEGfxTextureLoad("Assets/Images/splash.png");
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

void SplashScreenUpdate()
{
	AEInputGetCursorPosition(&mouseX, &mouseY);
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	timer->set(2.5); 
	timer->update(dt);
	timer->check();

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

		AEGfxTextureSet(splashTex, 0.f, 0.f);
		AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
	}
	else
		AEGfxPrint(Font, "BREAK OUT", -0.3f, 0.1f, 1.4f, 1.f, 1.f, 1.f, 1.f);

	timer2->set(5);
	timer2->update(dt);
	timer2->check();

	if(timer2->times_up || AEInputCheckTriggered(AEVK_LBUTTON) || AEInputCheckTriggered(AEVK_RBUTTON) 
		|| AEInputCheckTriggered(AEVK_ESCAPE) || AEInputCheckTriggered(AEVK_SPACE) )
		ChangeState(MenuInit, MenuUpdate, MenuExit);

}

void SplashScreenExit()
{
	delete timer;
	delete timer2;

    AEGfxDestroyFont(Font);
	AEGfxMeshFree(rect_mesh);
	AEGfxTextureUnload(splashTex);
}