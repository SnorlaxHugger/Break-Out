#include "pch.h"


s8 pFont = 0;

void MenuInit() 
{
    AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);

    pFont = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);
}

void MenuUpdate() 
{
    AEGfxPrint(pFont, "Hello World", -0.3f, 0.0f, 1.f, 1.f, 1.f, 1.f, 1.f);
    AEGfxPrint(pFont, "<O> to swap bwt player/mouse", -0.95f, -0.7f, 0.2f, 1.f, 1.f, 1.f, 1.f);
    AEGfxPrint(pFont, "<P> to switch on/off light", -0.95f, -0.75f, 0.2f, 1.f, 1.f, 1.f, 1.f);
    AEGfxPrint(pFont, "<Q> to quit", -0.95f, -0.8f, 0.2f, 1.f, 1.f, 1.f, 1.f);
    AEGfxPrint(pFont, "<Space> to go to Game State", -0.95f, -0.85f, 0.2f, 1.f, 1.f, 1.f, 1.f);
    AEGfxPrint(pFont, "<Esc> to go back to Main Menu", -0.95f, -0.9f, 0.2f, 1.f, 1.f, 1.f, 1.f);

    if (AEInputCheckTriggered(AEVK_SPACE)) {
        ChangeState(GameInit, GameUpdate, GameExit);
    }
}

void MenuExit() 
{
    AEGfxDestroyFont(pFont);
}