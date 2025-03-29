//---------------------------------------------------------
// mainmenu.cpp
// Code for main menu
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

namespace {
    s8 Font = 0;
    s32 mouseX, mouseY;

    AEGfxVertexList* rect_mesh = nullptr;

    AEGfxTexture* cobbleWallTex = nullptr;
    AEGfxTexture* tutTex = nullptr;

    soundManager* sound_manager;

    f32 dt;
    f32 game_width = 0.f;
    f32 game_height = 0.f;
    bool options = false;
    bool tutorial = false;
    bool areYouSure = false;

    bool musicTabClicked = false;
    AEVec2 musicTab = { 175.f, 60.f };
    f32 musicTabR = 0.38f;
    f32 musicO_Len = 0.f;

    bool gameTabClicked = false;
    AEVec2 gameTab = { 175.f, -125.f };
    f32 gameTabR = 0.38f;
    f32 gameO_Len = 0.f;

    float musicVol, gameVol;
}

void MenuInit()
{
    game_width = static_cast<f32>(AEGfxGetWindowWidth());
    game_height = static_cast<f32>(AEGfxGetWindowHeight());

    musicO_Len = game_width * 0.125f;
    gameO_Len = game_width * 0.125f;

    cobbleWallTex = AEGfxTextureLoad("Assets/Textures/cobble_wall_tiled.png");
    tutTex = AEGfxTextureLoad("Assets/Images/tutorial.png");

    sound_manager = new soundManager();
    sound_manager->load("Assets/Audio/SND20284.wav", "mmBGM", 0, true);
    sound_manager->play("mmBGM", -1);

    sound_manager->readFromFile();
    musicVol = sound_manager->musicVol;
    musicO_Len = musicVol * (game_width * 0.25f);
    musicTab.x = (musicVol * (game_width * 0.5f)) - (game_width * 0.125f) - 25.f;
    sound_manager->setGroupVol(0, musicVol);

    gameVol = sound_manager->gameVol;
    gameO_Len = gameVol * (game_width * 0.25f);
    gameTab.x = (gameVol * (game_width * 0.5f)) - (game_width * 0.125f) - 25.f;
    sound_manager->setGroupVol(1, gameVol);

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

    AEGfxSetBackgroundColor(0.4f, 0.4f, 0.4f);
    AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
    AEMtx33 pause_scale = { 0 };
    AEMtx33Scale(&pause_scale, game_width, game_height);
    AEGfxSetTransform(pause_scale.m);

    AEGfxTextureSet(cobbleWallTex, 0.0f, 0.0f);
    AEGfxSetColorToMultiply(0.4f, 0.4f, 0.4f, 1.0f); // makes texture darker n nicer
    AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
    AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

    if (areYouSure)
    {
        AEGfxSetRenderMode(AE_GFX_RM_COLOR);
        AEMtx33 border_scale = { 0 };
        AEMtx33Scale(&border_scale, (game_width * 0.25f), (game_height * 0.15f));
        AEGfxSetTransform(border_scale.m);

        AEGfxSetColorToMultiply(0.9f, 0.9f, 0.0f, 1.0f); // yellow
        AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
        AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

        AEGfxSetRenderMode(AE_GFX_RM_COLOR);
        AEMtx33 inner_scale = { 0 };
        AEMtx33Scale(&inner_scale, (game_width * 0.22f), (game_height * 0.12f));
        AEGfxSetTransform(inner_scale.m);

        AEGfxSetColorToMultiply(0.0f, 0.0f, 0.0f, 1.0f); // blackr
        AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
        AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

        AEGfxPrint(Font, "ARE YOU SURE?", -0.18f, 0.1f, 0.5f, 1.f, 1.f, 1.f, 1.f);

        // Yes button
        std::pair<AEVec2, AEVec2> yes_button = Normalised_to_WorldCoordinate(-0.35f, -0.15f, 0.4f);
        if (IsAreaHovered_TopLeft(yes_button, mouseX, mouseY))
            AEGfxPrint(Font, "YES", -0.36f, -0.16f, 0.5f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "YES", -0.35f, -0.15f, 0.4f, 1.f, 1.f, 1.f, 1.f);

        if (IsAreaClicked_TopLeft(yes_button, mouseX, mouseY))
        {
            areYouSure = false;
            TerminateEngine();
        }

        // No button
        std::pair<AEVec2, AEVec2> no_button = Normalised_to_WorldCoordinate(0.35f, -0.15f, 0.4f);
        if (IsAreaHovered_TopLeft(no_button, mouseX, mouseY))
            AEGfxPrint(Font, "NO", 0.36f, -0.16f, 0.5f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "NO", 0.35f, -0.15f, 0.4f, 1.f, 1.f, 1.f, 1.f);

        if (IsAreaClicked_TopLeft(no_button, mouseX, mouseY))
        {
            areYouSure = false;
        }

    }
    else {
        // start button
        std::pair<AEVec2, AEVec2> start_button = Normalised_to_WorldCoordinate(-0.2f, 0.35f, 0.7f);
        if (IsAreaHovered_TopLeft(start_button, mouseX, mouseY))
            AEGfxPrint(Font, "Start Game", -0.21f, 0.35f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "Start Game", -0.2f, 0.35f, 0.7f, 1.f, 1.f, 1.f, 1.f);

        // tutorial button 
        std::pair<AEVec2, AEVec2> tutorial_button = Normalised_to_WorldCoordinate(-0.215f, 0.10f, 0.7f);
        if (IsAreaHovered_TopLeft(tutorial_button, mouseX, mouseY))
            AEGfxPrint(Font, "How To Play", -0.225f, 0.10f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "How To Play", -0.215f, 0.10f, 0.7f, 1.f, 1.f, 1.f, 1.f);

        // Options button 
        std::pair<AEVec2, AEVec2> option_button = Normalised_to_WorldCoordinate(-0.14f, -0.15f, 0.7f);
        if (IsAreaHovered_TopLeft(option_button, mouseX, mouseY))
            AEGfxPrint(Font, "Options", -0.15f, -0.15f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "Options", -0.14f, -0.15f, 0.7f, 1.f, 1.f, 1.f, 1.f);

        // Quit button 
        std::pair<AEVec2, AEVec2> quit_button = Normalised_to_WorldCoordinate(-0.18f, -0.40f, 0.7f);
        if (IsAreaHovered_TopLeft(quit_button, mouseX, mouseY))
            AEGfxPrint(Font, "Quit Game", -0.19f, -0.40f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "Quit Game", -0.18f, -0.40f, 0.7f, 1.f, 1.f, 1.f, 1.f);

        // Credits button 
        std::pair<AEVec2, AEVec2> credit_button = Normalised_to_WorldCoordinate(-0.90f, -0.85f, 0.7f);
        if (IsAreaHovered_TopLeft(credit_button, mouseX, mouseY))
            AEGfxPrint(Font, "Credits", -0.89f, -0.85f, 0.8f, 1.f, 1.f, 0.7f, 1.f);
        else
            AEGfxPrint(Font, "Credits", -0.90f, -0.85f, 0.7f, 1.f, 1.f, 1.f, 1.f);


        if (options)
        {
            // encompassing box
            AEGfxSetRenderMode(AE_GFX_RM_COLOR);
            AEMtx33 rect_scale = { 0 };
            AEMtx33Scale(&rect_scale, (game_width * 0.40f), (game_height * 0.35f));
            AEGfxSetTransform(rect_scale.m);
            AEGfxSetColorToMultiply(0.3f, 0.3f, 0.3f, 1.0f);
            AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);
            AEGfxSetColorToMultiply(1.f, 1.f, 1.f, 1.0f); // reset

            // Back button 
            std::pair<AEVec2, AEVec2> back_button = Normalised_to_WorldCoordinate(0.60f, 0.55f, 0.6f);
            if (IsAreaHovered_TopLeft(back_button, mouseX, mouseY))
                AEGfxPrint(Font, "Back", 0.61f, 0.56f, 0.7f, 1.f, 1.f, 0.7f, 1.f);
            else
                AEGfxPrint(Font, "Back", 0.60f, 0.55f, 0.6f, 1.f, 1.f, 1.f, 1.f);

            AEGfxPrint(Font, "Settings", -0.18f, 0.55f, 0.8f, 1.f, 1.f, 1.f, 1.f);
            AEGfxPrint(Font, "Music", -0.62f, 0.1f, 0.6f, 1.f, 1.f, 1.f, 1.f);
            AEGfxPrint(Font, "Game ", -0.62f, -0.3f, 0.6f, 1.f, 1.f, 1.f, 1.f);

            sound_manager->drawMusicSlider(game_width, game_height, musicO_Len, musicTab, musicTabR, rect_mesh);
            sound_manager->drawGameSlider(game_width, game_height, gameO_Len, gameTab, gameTabR, rect_mesh);


            // music tab function
            if (IsAreaHovered(musicTab.x + (game_width * 0.5f), (game_height * 0.5f) - musicTab.y, (game_width * 0.024f), (game_height * 0.1f), mouseX, mouseY))
                musicTabR = 0.3f;
            else
                musicTabR = 0.38f;

            if (musicTabClicked)
            {
                f32 musicOuterX = (game_width * 0.5f) - 225.f;
                f32 musicOuterW = game_width * 0.5f;
                if (mouseX >= musicOuterX && mouseX <= musicOuterX + musicOuterW)
                {
                    musicTab.x = mouseX - (game_width * 0.5f);
                    musicO_Len = fabs(mouseX - musicOuterX) * 0.5f;
                }
            }
            else if (IsAreaClicked(musicTab.x + (game_width * 0.5f), (game_height * 0.5f) - musicTab.y, (game_width * 0.024f), (game_height * 0.1f), mouseX, mouseY))
                musicTabClicked = true;
            else if (IsAreaClicked((game_width * 0.5f) - 175.f, (game_height * 0.5f) - 60.f, game_width, (game_height * 0.06f), mouseX, mouseY))
            {
                f32 musicOuterX = (game_width * 0.5f) - 225.f;
                f32 musicOuterW = game_width * 0.5f;
                if (mouseX >= musicOuterX && mouseX <= musicOuterX + musicOuterW)
                {
                    musicTab.x = mouseX - (game_width * 0.5f);
                    musicO_Len = fabs(mouseX - musicOuterX) * 0.5f;
                }
            }
            if (AEInputCheckReleased(AEVK_LBUTTON))
                musicTabClicked = false;

            // game tab function
            if (IsAreaHovered(gameTab.x + (game_width * 0.5f), (game_height * 0.5f) - gameTab.y, (game_width * 0.024f), (game_height * 0.1f), mouseX, mouseY))
                gameTabR = 0.3f;
            else
                gameTabR = 0.38f;

            if (gameTabClicked)
            {
                f32 gameOuterX = (game_width * 0.5f) - 225.f;
                f32 gameOuterW = game_width * 0.5f;
                if (mouseX >= gameOuterX && mouseX <= gameOuterX + gameOuterW)
                {
                    gameTab.x = mouseX - (game_width * 0.5f);
                    gameO_Len = fabs(mouseX - gameOuterX) * 0.5f;
                }
            }
            else if (IsAreaClicked(gameTab.x + (game_width * 0.5f), (game_height * 0.5f) - gameTab.y, (game_width * 0.024f), (game_height * 0.1f), mouseX, mouseY))
                gameTabClicked = true;
            else if (IsAreaClicked((game_width * 0.5f) - 175.f, (game_height * 0.5f) + 125.f, game_width, (game_height * 0.06f), mouseX, mouseY))
            {
                f32 gameOuterX = (game_width * 0.5f) - 225.f;
                f32 gameOuterW = game_width * 0.5f;
                if (mouseX >= gameOuterX && mouseX <= gameOuterX + gameOuterW)
                {
                    gameTab.x = mouseX - (game_width * 0.5f);
                    gameO_Len = fabs(mouseX - gameOuterX) * 0.5f;
                }
            }
            if (AEInputCheckReleased(AEVK_LBUTTON))
                gameTabClicked = false;

            musicVol = musicO_Len / (game_width * 0.25f);
            gameVol = gameO_Len / (game_width * 0.25f);

            if (AEInputCheckTriggered(AEVK_ESCAPE) || IsAreaClicked_TopLeft(back_button, mouseX, mouseY))
                options = !options;

        }
        else if (tutorial)
        {
            // encompassing box
            AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
            AEMtx33 rect_scale = { 0 };
            AEMtx33Scale(&rect_scale, (game_width * 0.40f), (game_height * 0.35f));
            AEGfxSetTransform(rect_scale.m);
            AEGfxTextureSet(tutTex, 0.0f, 0.0f);
            AEGfxMeshDraw(rect_mesh, AE_GFX_MDM_TRIANGLES);

            // Back button 
            std::pair<AEVec2, AEVec2> back_button = Normalised_to_WorldCoordinate(0.60f, 0.55f, 0.6f);
            if (IsAreaHovered_TopLeft(back_button, mouseX, mouseY))
                AEGfxPrint(Font, "Back", 0.61f, 0.56f, 0.7f, 0.6f, 0.f, 0.f, 1.f);
            else
                AEGfxPrint(Font, "Back", 0.60f, 0.55f, 0.6f, 1.0f, 0.f, 0.f, 1.f);


            if (AEInputCheckTriggered(AEVK_ESCAPE) || IsAreaClicked_TopLeft(back_button, mouseX, mouseY))
                tutorial = !tutorial;
        }
        else
        {
            if (IsAreaClicked_TopLeft(start_button, mouseX, mouseY))
                ChangeState(GameInit, GameUpdate, GameExit);

            if (IsAreaClicked_TopLeft(tutorial_button, mouseX, mouseY))
                tutorial = true;

            if (IsAreaClicked_TopLeft(option_button, mouseX, mouseY))
                options = true;

            if (IsAreaClicked_TopLeft(quit_button, mouseX, mouseY))
                areYouSure = true;
        }

        if (IsAreaClicked_TopLeft(credit_button, mouseX, mouseY))
            ChangeState(CreditsInit, CreditsUpdate, CreditsExit);
    }
}

void MenuExit()
{
    options = false;
    AEGfxDestroyFont(Font);
    AEGfxMeshFree(rect_mesh);
    AEGfxTextureUnload(cobbleWallTex);
    AEGfxTextureUnload(tutTex);

    sound_manager->saveToFile(musicVol, gameVol);
    AEAudioPauseGroup(*(sound_manager->getGrpbyID(0)));
    delete sound_manager;
}