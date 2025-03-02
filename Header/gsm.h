#ifndef GAME_STATE_MANAGER_H
#define GAME_STATE_MANAGER_H

extern int gGameRunning;

void ChangeState(void (*init)(), void (*update)(), void (*exit)());

void GameStateManagerInit();

void GameStateManagerUpdate();

void GameStateManagerShutdown();

void RestartState(void (*init)(), void (*update)(), void (*exit)());

void TerminateEngine();

#endif // GAME_STATE_MANAGER_H