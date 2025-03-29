//---------------------------------------------------------
// gsm.cpp
// Code for game state manager
// 
//  Author: Lai Jun Jie Clement ( junjieclement.lai@digipen.edu )	
// 
//	Collaborators: NILL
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

// function ptrs to manage the current state
static void (*CurrentStateInit)() = nullptr;
static void (*CurrentStateUpdate)() = nullptr;
static void (*CurrentStateExit)() = nullptr;

int gGameRunning;

void ChangeState(void (*init)(), void (*update)(), void (*exit)()) 
{
    if (CurrentStateExit)
        CurrentStateExit();

    CurrentStateInit = init;
    CurrentStateUpdate = update;
    CurrentStateExit = exit;

    if (CurrentStateInit)
        CurrentStateInit();
}

void GameStateManagerInit() 
{
    // this determines the first state on launch of game
    //ChangeState(MenuInit, MenuUpdate, MenuExit);
    ChangeState(SplashScreenInit, SplashScreenUpdate, SplashScreenExit);
}

void GameStateManagerUpdate() 
{
    if (CurrentStateUpdate)
        CurrentStateUpdate();
}

void GameStateManagerShutdown() 
{
    if (CurrentStateExit)
        CurrentStateExit();
}

void RestartState(void (*init)(), void (*update)(), void (*exit)())
{
    ChangeState(init, update, exit);
}

void TerminateEngine()
{
    gGameRunning = 0;
}
