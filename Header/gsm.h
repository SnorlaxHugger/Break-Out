#ifndef GAME_STATE_MANAGER_H
#define GAME_STATE_MANAGER_H

void ChangeState(void (*init)(), void (*update)(), void (*exit)());

void GameStateManagerInit();

void GameStateManagerUpdate();

void GameStateManagerShutdown();

#endif // GAME_STATE_MANAGER_H