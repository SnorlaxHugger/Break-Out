#include "pch.h"

namespace {
    s8 Font = 0;
    s32 mouseX, mouseY;

    AEGfxVertexList* rect_mesh = nullptr;

    AEGfxTexture* cobbleWallTex = nullptr;

    soundManager* sound_manager;

    f32 dt;
    float game_width = 0.f;
    float game_height = 0.f;
}

void MenuInit()
{
    AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);

    game_width = static_cast<float>(AEGfxGetWindowWidth());
    game_height = static_cast<float>(AEGfxGetWindowHeight());

    cobbleWallTex = AEGfxTextureLoad("Assets/Textures/cobble_wall_tiled.png");

    sound_manager = new soundManager();
    sound_manager->load("Assets/Audio/SND20284.wav", "mmBGM", 0, true);
    sound_manager->play("mmBGM", -1);

    Font = AEGfxCreateFont("Assets/Fonts/liberation-mono.ttf", 72);

    AEGfxMeshStart();
    AEGfxTriAdd(
        -1.0f, -1.0f, 0xFFFFFFFF, 0.0f, 1.0f,  // Bottom left
        1.0f, -1.0f, 0xFFFFFFFF, 1.0f, 1.0f,   // Bottom right
        -1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);  // Top left

    AEGfxTriAdd(
        1.0f, -1.0f, 0xFFFFFFFF, 1.0f, 1.0f,   // Bottom right
        1.0f, 1.0f, 0xFFFFFFFF, 1.0f, 0.0f,    // Top right
        -1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);  // Top left
    rect_mesh = AEGfxMeshEnd();
}

void MenuUpdate()
{
    AEInputGetCursorPosition(&mouseX, &mouseY);

    AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
    AEMtx33 pause_scale = { 0 };
    AEMtx33Scale(&pause_scale, game_width, game_height);
    AEGfxSetTransform(pause_scale.m);

    AEGfxTextureSet(cobbleWallTex, 0.0f, 0.0f);
    AEGfxSetColorToMultiply(0.4f, 0.4f, 0.4f, 1.0f); // makes texture darker n nicer
    AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
    AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

    // start button
    std::pair<AEVec2, AEVec2> start_button = Normalised_to_WorldCoordinate(-0.2f, 0.35f, 0.7f);
    if (IsAreaHovered_TopLeft(start_button, mouseX, mouseY))
        AEGfxPrint(Font, "Start Game", -0.21f, 0.36f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
    else
        AEGfxPrint(Font, "Start Game", -0.2f, 0.35f, 0.7f, 1.f, 1.f, 1.f, 1.f);

    // tutorial button 
    std::pair<AEVec2, AEVec2> tutorial_button = Normalised_to_WorldCoordinate(-0.215f, 0.10f, 0.7f);
    if (IsAreaHovered_TopLeft(tutorial_button, mouseX, mouseY))
        AEGfxPrint(Font, "How To Play", -0.225f, 0.11f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
    else
        AEGfxPrint(Font, "How To Play", -0.215f, 0.10f, 0.7f, 1.f, 1.f, 1.f, 1.f);

    // Options button 
    std::pair<AEVec2, AEVec2> option_button = Normalised_to_WorldCoordinate(-0.14f, -0.15f, 0.7f);
    if (IsAreaHovered_TopLeft(option_button, mouseX, mouseY))
        AEGfxPrint(Font, "Options", -0.15f, -0.14f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
    else
        AEGfxPrint(Font, "Options", -0.14f, -0.15f, 0.7f, 1.f, 1.f, 1.f, 1.f);

    // Quit button 
    std::pair<AEVec2, AEVec2> quit_button = Normalised_to_WorldCoordinate(-0.18f, -0.40f, 0.7f);
    if (IsAreaHovered_TopLeft(quit_button, mouseX, mouseY))
        AEGfxPrint(Font, "Quit Game", -0.19f, -0.39f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
    else
        AEGfxPrint(Font, "Quit Game", -0.18f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);

    // Credits button 
    std::pair<AEVec2, AEVec2> credit_button = Normalised_to_WorldCoordinate(-0.90f, -0.85f, 0.7f);
    if (IsAreaHovered_TopLeft(credit_button, mouseX, mouseY))
        AEGfxPrint(Font, "Credits", -0.89f, -0.84f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
    else
        AEGfxPrint(Font, "Credits", -0.90f, -0.85f, 0.7f, 1.f, 1.f, 1.f, 1.f);


    if (IsAreaClicked_TopLeft(start_button, mouseX, mouseY))
        ChangeState(GameInit, GameUpdate, GameExit);

    //if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
        // todo - add how to play  prob a gif?

    //if (IsAreaClicked_TopLeft(option_button, mouseX, mouseY))
        // todo - add options idk put wat ( prob audio slider? )

    if (IsAreaClicked_TopLeft(quit_button, mouseX, mouseY))
        TerminateEngine();

    if (IsAreaClicked_TopLeft(credit_button, mouseX, mouseY))
        ChangeState(CreditsInit, CreditsUpdate, CreditsExit);

}

void MenuExit()
{
    AEGfxDestroyFont(Font);
    AEGfxMeshFree(rect_mesh);
    AEGfxTextureUnload(cobbleWallTex);

    AEAudioPauseGroup(*(sound_manager->getGrpbyID(0)));
    delete sound_manager;
}