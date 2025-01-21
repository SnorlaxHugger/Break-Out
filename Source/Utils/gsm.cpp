#include "pch.h"

// function ptrs to manage the current state
static void (*CurrentStateInit)() = nullptr;
static void (*CurrentStateUpdate)() = nullptr;
static void (*CurrentStateExit)() = nullptr;


void ChangeState(void (*init)(), void (*update)(), void (*exit)()) 
{
    if (CurrentStateExit) {
        CurrentStateExit();
    }

    CurrentStateInit = init;
    CurrentStateUpdate = update;
    CurrentStateExit = exit;

    if (CurrentStateInit) {
        CurrentStateInit();
    }
}

void GameStateManagerInit() 
{
    // this determines the first state on launch of game
    ChangeState(MenuInit, MenuUpdate, MenuExit);
}

void GameStateManagerUpdate() 
{
    if (CurrentStateUpdate) {
        CurrentStateUpdate();
    }
}

void GameStateManagerShutdown() 
{
    if (CurrentStateExit) {
        CurrentStateExit();
    }
}