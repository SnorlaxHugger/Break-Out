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
